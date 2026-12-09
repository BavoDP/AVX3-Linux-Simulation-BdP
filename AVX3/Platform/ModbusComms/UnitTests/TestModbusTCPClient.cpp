///
/// Test the ModbusTCPClient class.
///

// Includes

// For GetTickCount, used to initialise the Random number generator
#include <windows.h>
#include <optional>
#include "HJInternetComms/Dummies/MockTCPService.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HJTypes/Types.h"
#include "HamRTime/Math/Random.h"

#include "ModbusComms/ADU.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "ModbusComms/ModbusManager.h"
#include "Dummies/MockDataItems.h"
#include "ModbusComms/Dummies/MockRemoteModbusServer.h"
#include "Dummies/MockModbusSystemModels.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;

// These tests use the Client-side System Model only:
using ClientSide::MockSystemModel;

// Defines

class TestModbusTCPClient;

HJ_CONTAINS_DEATH( TestModbusTCPClient );

namespace
{
    constexpr uint32_t TargetCycleTime = 100;
    constexpr uint32_t TargetCycleTimePlusGrace = TargetCycleTime + 20;
    constexpr uint32_t TargetCycleTimePlusGracePlusStartupDelay = TargetCycleTime + 20 + ModbusTCPClient::MaximumStartDelay;
}

class TestModbusTCPClient : public testing::Test
{
public:
    TestModbusTCPClient() :
        _clientFactory( this, &TestModbusTCPClient::CreateClient ),
        _dataSentHandler( this, &TestModbusTCPClient::HandleDataSent ),
        _mockTCPService( &_clientFactory )
    {
    }

    ~TestModbusTCPClient() = default;

    static ModbusTCPClient CreateClient( uint32_t maximumRequestGap = 0 )
    {
        return ModbusTCPClient( _RemoteSocket, maximumRequestGap, TargetCycleTime );
    }

protected:
    static inline const IPv4Address _RemoteAddress{ 192, 168, 1, 5 };
    static inline const TCPSocket _RemoteSocket{ _RemoteAddress, 502 };

    static const uint32_t _ClientTimeout = ModbusTCPClient::_ResponseTimeout;

    TCPClient* CreateClient( TCPSocket socket, TCPClient::DataSentHandler* pdataSent, TCPClient::DataReceivedHandler* pdataReceivedHandler )
    {
        CreateClientAttempts++;
        if ( !_mockTCPClient.has_value() )
        {
            _mockTCPClient.emplace( socket, pdataSent, pdataReceivedHandler, &_dataSentHandler );
            return &_mockTCPClient.value();
        }
        return nullptr;
    }

    ErrorNo HandleDataSent( TCPSocket socket, uint8_t* pdata, uint16_t dataLength )
    {
        if ( !_dontCallSendCallback && !_failSendImmediately )
        {
            _mockTCPClient.value().CallDataSent( ErrorOK );
        }
        _dataSent = true;
        return (_failSendImmediately) ? ErrorAgain : ErrorOK;
    }

    void Wait( uint32_t ms )
    {
        for ( uint32_t i = 0; i < ms; i++ )
        {
            MockSystemTick::Tick();
            ModbusManager::Tick();
            if ( ( MockSystemTick::GetTickCount() % 1000 ) == 0 )
            {
                ModbusManager::UpdateLeakyBuckets();
            }

            _dummyRemoteServer.Tick();
        }
    }

    void SpinAndHandleRequests( uint32_t spinTime, uint32_t replyDelayTime=0 )
    {
        while ( spinTime > 0 )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                _dummyRemoteServer.HandleMessage( &_mockTCPClient.value(), replyDelayTime );
            }

            spinTime--;
        }
    }

    void SpinAndHandleIntermittentReplies( uint32_t ms )
    {
        Random rng( GetTickCount() );

        uint32_t remaining = ms;
        while ( remaining > 0 )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                if ( ( rng.Next( 2 ) ) == 0 )
                {
                    _dummyRemoteServer.HandleMessage( &_mockTCPClient.value() );
                }
            }

            remaining--;
        }
    }

    void SpinAndHandleGarbage( uint32_t ms )
    {
        uint32_t remaining = ms;
        while ( remaining > 0 )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                _dummyRemoteServer.SendGarbageResponse( &_mockTCPClient.value() );
            }

            remaining--;
        }
    }

    void SpinAndHandleSingleRequest( uint32_t maxWait )
    {
        uint32_t remaining = maxWait;
        bool handled = false;
        while ( ( remaining > 0 ) && ( ! handled ) )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                handled = true;
                _dummyRemoteServer.HandleMessage( &_mockTCPClient.value() );
            }
            remaining--;
        }
    }

    void SpinAndSendExceptions( uint32_t ms )
    {
        uint32_t remaining = ms;
        while ( remaining > 0 )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                // Parse the request to get transaction ID and function code
                if ( _mockTCPClient.has_value() && _mockTCPClient.value().pLastSent != nullptr &&
                     _mockTCPClient.value().LastSentLength >= 8 )
                {
                    uint8_t* pdata = _mockTCPClient.value().pLastSent;
                    uint16_t transactionId = ( (uint16_t)pdata[0] << 8 ) | pdata[1];
                    uint8_t functionCode = pdata[7];
                    // Send exception response (IllegalDataAddress = 0x02)
                    _dummyRemoteServer.SendException( transactionId, functionCode, 0x02, &_mockTCPClient.value() );
                }
            }
            remaining--;
        }
    }

    void SpinAndHandleRegisterRequestsOnly( uint32_t spinTime, uint32_t replyDelayTime )
    {
        uint32_t remaining = spinTime;
        while ( remaining > 0 )
        {
            Wait( 1 );
            if ( _dataSent )
            {
                _dataSent = false;
                // Parse the request to determine if it should succeed or fail
                if ( _mockTCPClient.has_value() && _mockTCPClient.value().pLastSent != nullptr &&
                     _mockTCPClient.value().LastSentLength >= 12 )
                {
                    uint8_t* pdata = _mockTCPClient.value().pLastSent;
                    uint16_t transactionId = ( (uint16_t)pdata[0] << 8 ) | pdata[1];
                    uint8_t functionCode = pdata[7];
                    uint16_t startAddress = ( (uint16_t)pdata[8] << 8 ) | pdata[9];

                    // For this test, make reads to discrete tables fail, and register tables succeed.
                    // This creates a mix of fast exceptions and slower successful reads
                    if ( functionCode <= 2 )
                    {
                        // Illegal Function:
                        _dummyRemoteServer.SendException( transactionId, functionCode, 0x01, &_mockTCPClient.value() );
                    }
                    else
                    {
                        _dummyRemoteServer.HandleMessage( &_mockTCPClient.value(), replyDelayTime );
                    }
                }
            }
            remaining--;
        }
    }

    void InvertServerCoils()
    {
        for ( auto& coil : _serverCoils )
        {
            coil = !coil;
        }
    }

    void InvertServerDiscreteInputs()
    {
        for ( auto& discreteInput : _serverDiscreteInputs )
        {
            discreteInput = !discreteInput;
        }
    }

    bool _dataSent = false;

    bool _serverCoils[10]{ false, true, false, true, false, true, false, true, false, true };
    bool _serverDiscreteInputs[2]{ true, false };
    uint16_t _serverHoldingRegisters[10]{ 1, 2, 3, 0, 0, 4, 5, 6, 0, 7 };
    uint16_t _serverInputRegisters[4]{ 11, 12, 13, 0 };

    MockRemoteModbusServer _dummyRemoteServer{ _serverCoils, sizeof( _serverCoils ), _serverDiscreteInputs, sizeof( _serverDiscreteInputs ),
                                               _serverHoldingRegisters, sizeof( _serverHoldingRegisters ), _serverInputRegisters, sizeof( _serverHoldingRegisters ) };


    bool _failSendImmediately = false;
    bool _dontCallSendCallback = false;
    uint32_t CreateClientAttempts = 0;
    // We can only have 0 or 1 client for these tests
    std::optional<MockTCPClient> _mockTCPClient;

private:
    Functor<TestModbusTCPClient, TCPClient*, TCPSocket, TCPClient::DataSentHandler*, TCPClient::DataReceivedHandler*> _clientFactory;
    Functor<TestModbusTCPClient, ErrorNo, TCPSocket, uint8_t*, uint16_t> _dataSentHandler;

    // The Mock TCP service and client will be created and destroyed automatically for each test
    MockTCPService _mockTCPService;
};

// Test at construction all items have Status NeverUpdated and LastUpdated 0
TEST_F( TestModbusTCPClient, TestInitialStatus )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    EXPECT_EQ( DefaultDiscreteInputCount, model.DiscreteInputs.size() );
    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.LastUpdated(), 0 );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    EXPECT_EQ( DefaultCoilCount, model.Coils.size() );
    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.LastUpdated(), 0 );
        EXPECT_EQ( coil.Status(), DataItemStatus::NeverUpdated );
    }

    EXPECT_EQ( DefaultHoldingRegisterCount, model.HoldingRegisters.size() );
    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    EXPECT_EQ( DefaultInputRegisterCount, model.InputRegisters.size() );
    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }
}


// Test that the ModbusTCPClient is sending messages with a plausible
// MBAP header
TEST_F( TestModbusTCPClient, TestValidSendHeader )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    ASSERT_TRUE( _mockTCPClient.has_value() );

    Wait( TargetCycleTimePlusGracePlusStartupDelay  );

    ASSERT_NE( _mockTCPClient->pLastSent, nullptr );

    EXPECT_GE( _mockTCPClient->LastSentLength, ADU::MBAPHeaderLength );

    uint16_t transactionId = ( (uint16_t)_mockTCPClient->pLastSent[0] << 8 ) | _mockTCPClient->pLastSent[1];
    uint16_t protocolId = ( (uint16_t)_mockTCPClient->pLastSent[2] << 8 ) | _mockTCPClient->pLastSent[3];
    uint16_t length = ( (uint16_t)_mockTCPClient->pLastSent[4] << 8 ) | _mockTCPClient->pLastSent[5];
    uint8_t unitId = _mockTCPClient->pLastSent[6];

    EXPECT_EQ( protocolId, ADU::ModbusProtocolIdentifier );
    // Expected length is 6: Unit Identifier (1) + Function Code (1) + Address (2) + Quantity to Read (2)
    const uint32_t expectedLength = 6;
    EXPECT_EQ( length, expectedLength );
    EXPECT_EQ( unitId, 0 );
}

// Test reads - after one cycle all of the DataItems should be updated with the correct values
// and reasonable last updated times
TEST_F( TestModbusTCPClient, TestRead )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Value(), _serverCoils[coil.Address()] );
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.Value(), _serverDiscreteInputs[discreteInput.Address()] );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::OK );
    }

    for ( auto& input : model.InputRegisters )
    {
        EXPECT_EQ( input.Value(), _serverInputRegisters[input.Address()] );
        EXPECT_EQ( input.Status(), DataItemStatus::OK );
    }


    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }


    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    // It should have taken 4 reads to read everything (1 for each table)
    EXPECT_EQ( client.CycleReadCount(), 4 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

TEST_F( TestModbusTCPClient, TestReadInverted )
{
    InvertServerCoils();
    InvertServerDiscreteInputs();

    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Value(), _serverCoils[coil.Address()] );
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.Value(), _serverDiscreteInputs[discreteInput.Address()] );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::OK );
    }

    for ( auto& input : model.InputRegisters )
    {
        EXPECT_EQ( input.Value(), _serverInputRegisters[input.Address()] );
        EXPECT_EQ( input.Status(), DataItemStatus::OK );
    }


    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }


    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    // It should have taken 4 reads to read everything (1 for each table)
    EXPECT_EQ( client.CycleReadCount(), 4 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

TEST_F( TestModbusTCPClient, TestCycleTime )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();

    // Run over a few cycles, with a delay of 10ms for each request to simulate a slow server
    SpinAndHandleRequests( TargetCycleTimePlusGrace * 100, 10 );

    // In the Unit Tests, the current and average cycle times should both be very close to the target
    EXPECT_EQ( client.CycleTime().CurrentValue(), TargetCycleTime );
    EXPECT_NEAR( client.CycleTime().Average(), TargetCycleTime, 1 );
    // 4 Reads per cycle, each taking 10ms, results in 40ms of actual work per cycle.
    EXPECT_EQ( client.AverageCycleWorkTime(), 40 );
    // That means the client should calculate a 60ms delay over a full cycle, or 15ms between each read.
    EXPECT_EQ( client.InterReadDelay(), 15 );

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    // It should have taken 4 reads to read everything (1 for each table)
    EXPECT_EQ( client.CycleReadCount(), 4 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


TEST_F( TestModbusTCPClient, TestCycleTimeSingleRegisterClient )
{
    ModbusTCPClient client = CreateClient();
    // Just one holding register
    MockSystemModel<uint16_t> model( 0, 0, 1, 0 );
    model.SetClient( client );

    client.StartPolling();

    // Run over a few cycles, with a delay of 10ms for each request to simulate a slow server
    SpinAndHandleRequests( TargetCycleTimePlusGrace * 100, 10 );

    // Only one read per cycle, so only 10ms of actual work per cycle.
    EXPECT_EQ( client.AverageCycleWorkTime(), 10 );
    // That means the client should calculate a 90ms delay over a full cycle
    EXPECT_EQ( client.InterReadDelay(), 90 );

    // The result is that the current and average cycle times should both be very close to the target
    EXPECT_NEAR( client.CycleTime().CurrentValue(), TargetCycleTime, 1 );
    EXPECT_NEAR( client.CycleTime().Average(), TargetCycleTime, 1 );


    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.CycleReadCount(), 1 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

TEST_F( TestModbusTCPClient, TestCycleTimeWithAllExceptions )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();

    // Send exception responses to all read requests for several cycles, instantly
    SpinAndSendExceptions( TargetCycleTimePlusGracePlusStartupDelay * 20 );
    // Exceptions should have been recorded
    EXPECT_GT( client.ExceptionCount(), 0u );

    // Ensure the measured cycle work time will saturate to 0 rather than underflowing:
    EXPECT_EQ( client.AverageCycleWorkTime(), 0 );
    // The responses are all instant, so with 4 tables the calculated inter-read delay will be 25ms:
    EXPECT_EQ( client.InterReadDelay(), 25 );

    // The result is that the current and average cycle times should both be very close to the target
    EXPECT_NEAR( client.CycleTime().CurrentValue(), TargetCycleTime, 1 );
    EXPECT_NEAR( client.CycleTime().Average(), TargetCycleTime, 1 );
}

TEST_F( TestModbusTCPClient, TestCycleTimeWithSomeExceptions )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();

    // Send exception responses to read requests for discrete tables, instantly.
    // Send actual responses to the register tables, with a 20ms delay to simulate a slow server.
    SpinAndHandleRegisterRequestsOnly( TargetCycleTimePlusGracePlusStartupDelay * 20, 20 );
    // Both successes and exceptions should have occurred
    EXPECT_GT( client.ExceptionCount(), 0u );

    // The measured cycle work time should be 40ms: 20ms for the two tables that respond,
    // and 0ms for the instant exception responses:
    EXPECT_EQ( client.AverageCycleWorkTime(), 40 );
    // The resulting inter-read delay will be 15ms, for 60ms of delay over 4 reads:
    EXPECT_EQ( client.InterReadDelay(), 15 );

    // The result is that the current and average cycle times should both be very close to the target
    EXPECT_NEAR( client.CycleTime().CurrentValue(), TargetCycleTime, 1 );
    EXPECT_NEAR( client.CycleTime().Average(), TargetCycleTime, 1 );
}

// Test write Coils
TEST_F( TestModbusTCPClient, TestWriteCoil )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );
    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    // Do some writes
    model.WriteCoil( 0, true );
    model.WriteCoil( 1, true );
    model.WriteCoil( 2, false );
    model.WriteCoil( 3, true );

    EXPECT_EQ( model.Coils[0].Value(), true);
    EXPECT_EQ( model.Coils[1].Value(), true );
    EXPECT_EQ( model.Coils[2].Value(), false );
    EXPECT_EQ( model.Coils[3].Value(), true );

    for ( uint32_t i = 0; i < std::size( model.Coils ); i++ )
    {
        if ( i < 4 )
        {
            EXPECT_EQ( model.Coils[i].Status(), DataItemStatus::WriteNeeded );
        }
        else
        {
            EXPECT_EQ( model.Coils[i].Status(), DataItemStatus::OK );
        }
    }

    // The writes should be actioned straight within two Ticks
    SpinAndHandleRequests( 1 );

    EXPECT_EQ( _serverCoils[0], true );
    EXPECT_EQ( _serverCoils[1], true );
    EXPECT_EQ( _serverCoils[2], false );
    EXPECT_EQ( _serverCoils[3], true );

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

TEST_F( TestModbusTCPClient, TestWriteAllCoils )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );
    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    // Do some writes: the default is false, true, false, so this will invert them
    for ( uint32_t i = 0; i < std::size( model.Coils ); i++ )
    {
        model.WriteCoil( i, ( i % 2 ) == 0 );
        EXPECT_EQ( model.Coils[i].Status(), DataItemStatus::WriteNeeded );
    }

    // The writes should be actioned straight within two Ticks
    SpinAndHandleRequests( 1 );

    for ( uint32_t i = 0; i < std::size( model.Coils ); i++ )
    {
        EXPECT_EQ( _serverCoils[i], ( i % 2 ) == 0 );
    }

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Test write Registers
TEST_F( TestModbusTCPClient, TestWriteRegisters )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    uint16_t writeValues[4] = { 0x0021, 0x1200, 0x1234, 0x0000 };

    for (uint32_t i = 0; i < std::size( writeValues ); i++ )
    {
        model.WriteHoldingRegister( i, writeValues[i] );
    }

    for ( uint32_t i = 0; i < std::size( model.HoldingRegisters ); i++ )
    {
        if ( i < 4 )
        {
            EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::WriteNeeded );
            EXPECT_EQ( model.HoldingRegisters[i].Value(), writeValues[i] );
        }
        else
        {
            EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::OK );
        }
    }

    // Should write within two requests
    SpinAndHandleRequests( 2 );

    for ( uint32_t i = 0; i < std::size( model.HoldingRegisters ); i++ )
    {
        if ( i < 4 )
        {
            EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::OK );
            EXPECT_EQ( model.HoldingRegisters[i].Value(), writeValues[i] );
            EXPECT_EQ( _serverHoldingRegisters[i], writeValues[i] );
        }
        else
        {
            EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::OK );
        }
    }

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Test read uint32_t
TEST_F( TestModbusTCPClient, TestReadUInt32 )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel<uint32_t> model( 0, 0, 2, 2 );
    model.SetClient( client );

    uint32_t holdingRegisterValues[2] = { 0xDEADBEEF, 0xC001BEA5 };
    uint32_t inputRegisterValues[2] = { 0xBABE1234, 0x00120034};

    for ( uint32_t i = 0; i < 2; i++ )
    {
        _serverHoldingRegisters[i * 2] = (uint16_t)( holdingRegisterValues[i] >> 16 );
        _serverHoldingRegisters[i * 2 + 1] = (uint16_t)( holdingRegisterValues[i] & 0xFFFF );
        _serverInputRegisters[i * 2] = (uint16_t)( inputRegisterValues[i] >> 16 );
        _serverInputRegisters[i * 2 + 1] = (uint16_t)( inputRegisterValues[i] & 0xFFFF );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }

    client.StartPolling();
    client.Tick();

    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

    for ( uint32_t i = 0; i < 2; i++ )
    {
        EXPECT_EQ( model.HoldingRegisters[i].Value(), holdingRegisterValues[i] );
        EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::OK );
        EXPECT_EQ( model.InputRegisters[i].Value(), inputRegisterValues[i] );
        EXPECT_EQ( model.InputRegisters[i].Status(), DataItemStatus::OK );
    }


    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Test write uint32_t
TEST_F( TestModbusTCPClient, TestWriteUInt32 )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel<uint32_t> model( 0, 0, 2, 2 );
    model.SetClient( client );

    uint32_t holdingRegisterValues[2] = { 0xDEADBEEF, 0xC001BEA5 };

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    for ( uint32_t i = 0; i < 2; i++ )
    {
        model.WriteHoldingRegister( i * 2, holdingRegisterValues[i] );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::WriteNeeded );
    }

    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    for ( uint32_t i = 0; i < 2; i++ )
    {
        EXPECT_EQ( model.HoldingRegisters[i].Value(), holdingRegisterValues[i] );
        EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::OK );

        EXPECT_EQ( _serverHoldingRegisters[i*2], (holdingRegisterValues[i] >> 16) );
        EXPECT_EQ( _serverHoldingRegisters[i*2+1], holdingRegisterValues[i] & 0xFFFF );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Test one empty table
// Test reads (coil-less client) - after one cycle all of the DataItems should be updated with the correct values
// and reasonable last updated times
TEST_F( TestModbusTCPClient, TestReadCoillessClient )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel<uint16_t> model( 0, 2, 5, 3 );
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay  );

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.Value(), _serverDiscreteInputs[discreteInput.Address()] );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::OK );
    }

    for ( auto& input : model.InputRegisters )
    {
        EXPECT_EQ( input.Value(), _serverInputRegisters[input.Address()] );
        EXPECT_EQ( input.Status(), DataItemStatus::OK );
    }


    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }


    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Test write Registers
TEST_F( TestModbusTCPClient, TestWriteRegistersCoillessClient )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel<uint16_t> model( 0, 2, 5, 3 );
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay  );
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    model.WriteHoldingRegister( 0, 0x1111 );
    model.WriteHoldingRegister( 1, 0x1122 );
    model.WriteHoldingRegister( 2, 0x2211 );
    model.WriteHoldingRegister( 3, 0x0000 );

    for ( uint32_t i = 0; i < std::size( model.HoldingRegisters ); i++ )
    {
        if ( i < 4 )
        {
            EXPECT_EQ( model.HoldingRegisters[i].Status(), DataItemStatus::WriteNeeded );
        }
    }

    // Run for a cycle
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    // Everything should have been written and read
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( model.HoldingRegisters[0].Value(), 0x1111 );
    EXPECT_EQ( model.HoldingRegisters[1].Value(), 0x1122 );
    EXPECT_EQ( model.HoldingRegisters[2].Value(), 0x2211 );
    EXPECT_EQ( model.HoldingRegisters[3].Value(), 0x0000 );

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

TEST_F( TestModbusTCPClient, TestReadGappy )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    MockSystemModel<uint16_t> model( {}, {}, { 0, 1, 2, 5, 6, 7, 9 }, {} );
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    const uint32_t timeout = 1000;

    // Handle a single request. The request should be to read three registers
    // because we specified MaximumRequestGap = 1 and there are three registers
    // then a gap of two
    SpinAndHandleSingleRequest( timeout );

    EXPECT_EQ( _dummyRemoteServer.LastFunctionCode, 0x3 );
    EXPECT_EQ( _dummyRemoteServer.LastReadRequestCount, 3 );

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        if ( holdingReg.Address() < 3 )
        {
            EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
            EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
        }
        else
        {
            EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
        }
    }

    // Handle next request. The request should be to read the remaining four registers, plus the gap of one
    SpinAndHandleSingleRequest( timeout );

    EXPECT_EQ( _dummyRemoteServer.LastFunctionCode, 0x3 );
    EXPECT_EQ( _dummyRemoteServer.LastReadRequestCount, 5 );

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Write one register - client should only attempt to write one register
TEST_F( TestModbusTCPClient, TestWriteSingle )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    MockSystemModel<uint16_t> model( {}, {}, { 0, 1, 2, 5, 6, 7, 9 }, {} );
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Write register 0
    // The request should be to write one register because only one needs
    // writing
    model.WriteHoldingRegister( 0, 4 );

    // We can't test *exactly* when the writes happen, but they should certainly happen within one cycle
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay  );

    EXPECT_EQ( _dummyRemoteServer.WriteCount, 1 );
    EXPECT_EQ( _dummyRemoteServer.LastWriteRequestCount, 1 );

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        if ( holdingReg.Address() < 1 )
        {
            EXPECT_EQ( holdingReg.Value(), 4 );
            EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
        }
        // Other registers may or may not have been read by now
    }

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Write three registers. The client should attempt to read all three in a single request (but no more)
TEST_F( TestModbusTCPClient, TestWriteBlock )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    std::vector<DataItemAddress> holdingRegisterAddresses{ 0, 1, 2, 5, 6, 7, 9 };
    MockSystemModel<uint16_t> model( {}, {}, holdingRegisterAddresses, {} );
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

    // Write registers 0 to 2. The request should be to write three registers
   model.WriteHoldingRegister( 0, ( holdingRegisterAddresses[0] + 5 ));
   model.WriteHoldingRegister( 1, ( holdingRegisterAddresses[1] + 5 ));
   model.WriteHoldingRegister( 2, ( holdingRegisterAddresses[2] + 5 ));

    const uint32_t timeout = 1000;
    SpinAndHandleSingleRequest( timeout );

    EXPECT_EQ( _dummyRemoteServer.LastFunctionCode, 0x10 );
    EXPECT_EQ( _dummyRemoteServer.LastWriteRequestCount, 3 );


    for ( auto& holdingReg : model.HoldingRegisters )
    {
        if ( holdingReg.Address() < 3 )
        {
            EXPECT_EQ( holdingReg.Value(), holdingReg.Address() + 5 );
            EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
        }
    }

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Write two registers with undefined addresses between them
// The client should NOT attempt to write them in a single request, as writing
// undefined addresses can lead to undefined behaviour
TEST_F( TestModbusTCPClient, TestWriteBlockWithGap )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    std::vector<DataItemAddress> holdingRegisterAddresses{ 0, 1, 2, 5, 6, 7, 9 };
    MockSystemModel<uint16_t> model( {}, {}, holdingRegisterAddresses, {} );
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay  );
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    const uint32_t timeout = 1000;

    // Write registers 2 and 5 (note the register at array index 3 has address
    // 5 as there are gaps). The request should be to write just one register
    // (2)
    model.WriteHoldingRegister( 2, holdingRegisterAddresses[2] + 8 );
    model.WriteHoldingRegister( 5, holdingRegisterAddresses[3] + 8 );

    // The two writes should happen within four requests
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );

    // But we must only have written one register per request
    EXPECT_EQ( _dummyRemoteServer.WriteCount, 2 );
    EXPECT_EQ( _dummyRemoteServer.LastWriteRequestCount, 1 );

    EXPECT_EQ( model.HoldingRegisters[2].Value(), holdingRegisterAddresses[2] + 8 );
    EXPECT_EQ( model.HoldingRegisters[2].Status(), DataItemStatus::OK );

    EXPECT_EQ( model.HoldingRegisters[3].Value(), holdingRegisterAddresses[3] + 8 );
    EXPECT_EQ( model.HoldingRegisters[3].Status(), DataItemStatus::OK );

    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Write two registers with a defined but not written addresses between them
// The client should NOT attempt to write them in a single request.
TEST_F( TestModbusTCPClient, TestWriteNonContiguous )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    std::vector<DataItemAddress> holdingRegisterAddresses{ 0, 1, 2, 5, 6, 7, 9 };
    MockSystemModel<uint16_t> model( {}, {}, holdingRegisterAddresses, {} );
    model.SetClient( client );

    // Read everything
    client.StartPolling();
    SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );
    for ( auto& reg : model.HoldingRegisters )
    {
        EXPECT_EQ( reg.Status(), DataItemStatus::OK );
    }


    const uint32_t timeout = 1000;

    // Write registers 0 and 2. The request should be to write just one register (0)
    // because register 1 doesn't need writing
    model.WriteHoldingRegister( 0, holdingRegisterAddresses[0] + 9 );
    model.WriteHoldingRegister( 2, holdingRegisterAddresses[2] + 9 );

    // Should write everything within four requests
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );
    SpinAndHandleSingleRequest( timeout );

    // Should have done two writes, with the last one for 1 register
    EXPECT_EQ( _dummyRemoteServer.WriteCount, 2 );
    EXPECT_EQ( _dummyRemoteServer.LastWriteRequestCount, 1 );

    EXPECT_EQ( model.HoldingRegisters[0].Value(), holdingRegisterAddresses[0] + 9 );
    EXPECT_EQ( model.HoldingRegisters[0].Status(), DataItemStatus::OK );
    EXPECT_EQ( model.HoldingRegisters[2].Value(), holdingRegisterAddresses[2] + 9 );
    EXPECT_EQ( model.HoldingRegisters[1].Status(), DataItemStatus::OK );
    EXPECT_EQ( model.HoldingRegisters[2].Status(), DataItemStatus::OK );
    // Ensure we've completed a cycle
    SpinAndHandleRequests( TargetCycleTimePlusGrace );

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Constantly create new write requests. Ensure that registers are still read in a reasonable time
TEST_F( TestModbusTCPClient, TestSpamWrite )
{
    // Maximum Request gap of 1
    ModbusTCPClient client = CreateClient( 1 );
    // The defined registers are not contiguous:
    std::vector<DataItemAddress> holdingRegisterAddresses{ 0, 1, 2, 5, 6, 7, 9 };
    MockSystemModel<uint16_t> model( {}, {}, holdingRegisterAddresses, {} );
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Create a write request every Tick over two full cycles
    for ( uint32_t i = 0; i < ModbusTCPClient::MaximumStartDelay +  TargetCycleTimePlusGrace*2; i++ )
    {
        model.WriteHoldingRegister( i % std::size(model.HoldingRegisters), i );
        SpinAndHandleRequests( 1 );
    }

    // We should still have managed to read all registers
    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_TRUE( holdingReg.IsFunctional() );
    }
}


// Test all tables empty
// Initialise a client with no registers or coils defined.
// Expect it not to do much, but not to crash either, even if started and ticked
HJ_DEATH_TEST_F( TestModbusTCPClient, TestAllTablesEmpty )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel<uint16_t> model( 0, 0, 0, 0 );
    model.SetClient( client );

    client.StartPolling();
    EXPECT_HJ_DEBUG_ASSERTS( {
        SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

        EXPECT_EQ( client.HasConnectionFault(), false );
        // In r36145 the ModbusTCPClient was changed to report an internal fault when the table is empty.
        EXPECT_EQ( client.HasInternalFault(), true );
        EXPECT_EQ( client.ExceptionCount(), 0 );
        EXPECT_EQ( client.UnexpectedADUs(), 0 );
        EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
    })
}

// Test no response from Modbus server
TEST_F( TestModbusTCPClient, TestNoResponse )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Wait but don't actually reply to requests
    Wait( _ClientTimeout * 10 );

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.LastUpdated(), 0 );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.LastUpdated(), 0 );
        EXPECT_EQ( coil.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_GE( client.HasInternalFault(), false );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Test fail to send (immediately)
TEST_F( TestModbusTCPClient, TestFailSendImmediately )
{
    _failSendImmediately = true;

    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Wait but don't actually reply to requests
    Wait( _ClientTimeout * 10 );

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.LastUpdated(), 0 );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.LastUpdated(), 0 );
        EXPECT_EQ( coil.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }

    // There is a Leaky Bucket, so we won't see the Connection Fault immediately:
    EXPECT_FALSE( client.HasConnectionFault() );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );

    // We don't want to be sensitive to the Leaky Bucket tune here (otherwise we will require maintenance
    // any time it's changed). As long as the fault is raised after a reasonable time (say, 10s).
    Wait( 10'000 );
    EXPECT_TRUE( client.HasConnectionFault() );
}


// Test fail to send (time-out)
TEST_F( TestModbusTCPClient, TestFailSendTimeout )
{
    _dontCallSendCallback = true;

    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Wait but don't actually reply to requests
    Wait( _ClientTimeout * 10 );

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.LastUpdated(), 0 );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.LastUpdated(), 0 );
        EXPECT_EQ( coil.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }

    // There is a Leaky Bucket, so we won't see the Connection Fault immediately:
    EXPECT_FALSE( client.HasConnectionFault() );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );

    // We don't want to be sensitive to the Leaky Bucket tune here (otherwise we will require maintenance
    // any time it's changed). As long as the fault is raised after a reasonable time (say, 10s).
    Wait( 10'000 );
    EXPECT_TRUE( client.HasConnectionFault() );
}


// Test intermittent response form Modbus server
TEST_F( TestModbusTCPClient, TestIntermittentComms )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Spin but only reply to every other request
    // Spin for a pretty long time - we should get everything by then - but many of the values will be expired
    // so we just check that they're no longer in the NeverUpdated state
    SpinAndHandleIntermittentReplies( TargetCycleTimePlusGracePlusStartupDelay * 100 );

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.Value(), _serverCoils[coil.Address()] );
        EXPECT_NE( coil.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.Value(), _serverDiscreteInputs[discreteInput.Address()] );
        EXPECT_NE( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& input : model.InputRegisters )
    {
        EXPECT_EQ( input.Value(), _serverInputRegisters[input.Address()] );
        EXPECT_NE( input.Status(), DataItemStatus::NeverUpdated );
    }


    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
        EXPECT_NE( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }


    // No comms faults since we're able to Send OK
    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.ExceptionCount(), 0u );
    EXPECT_EQ( client.UnexpectedADUs(), 0u );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}


// Test the Modbus server sending random garbage
TEST_F( TestModbusTCPClient, TestRandomGarbage )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    client.StartPolling();
    client.Tick();

    // Spin for a long time and reply with garbage every time
    // This needs to be a long time because we will wait for over a second to retry for each failed read
    SpinAndHandleGarbage( TargetCycleTimePlusGrace * 500 );

    for ( auto& discreteInput : model.DiscreteInputs )
    {
        EXPECT_EQ( discreteInput.LastUpdated(), 0 );
        EXPECT_EQ( discreteInput.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& coil : model.Coils )
    {
        EXPECT_EQ( coil.LastUpdated(), 0 );
        EXPECT_EQ( coil.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& holdingReg : model.HoldingRegisters )
    {
        EXPECT_EQ( holdingReg.LastUpdated(), 0 );
        EXPECT_EQ( holdingReg.Status(), DataItemStatus::NeverUpdated );
    }

    for ( auto& inputReg : model.InputRegisters )
    {
        EXPECT_EQ( inputReg.LastUpdated(), 0 );
        EXPECT_EQ( inputReg.Status(), DataItemStatus::NeverUpdated );
    }


    // No comms faults since we're able to Send OK
    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    // Should be at least four Request Errors (one per table)
    EXPECT_GE( client.LastCycleRequestErrors(), 4u );
    EXPECT_EQ( client.ExceptionCount(), 0u );
    EXPECT_EQ( client.UnexpectedADUs(), 0u );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
}

// Test the ability to Clear and then re-init the Modbus client, maintaining the connection to the same server
TEST_F( TestModbusTCPClient, TestClearModbusClient )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    // Below is equivalent to Test Read: Everything going OK
    {
        client.StartPolling();
        client.Tick();

        // Ensure we've completed a cycle
        SpinAndHandleRequests( TargetCycleTimePlusGracePlusStartupDelay );

        for ( auto& coil : model.Coils )
        {
            EXPECT_EQ( coil.Value(), _serverCoils[coil.Address()] );
            EXPECT_EQ( coil.Status(), DataItemStatus::OK );
        }

        for ( auto& discreteInput : model.DiscreteInputs )
        {
            EXPECT_EQ( discreteInput.Value(), _serverDiscreteInputs[discreteInput.Address()] );
            EXPECT_EQ( discreteInput.Status(), DataItemStatus::OK );
        }

        for ( auto& input : model.InputRegisters )
        {
            EXPECT_EQ( input.Value(), _serverInputRegisters[input.Address()] );
            EXPECT_EQ( input.Status(), DataItemStatus::OK );
        }


        for ( auto& holdingReg : model.HoldingRegisters )
        {
            EXPECT_EQ( holdingReg.Value(), _serverHoldingRegisters[holdingReg.Address()] );
            EXPECT_EQ( holdingReg.Status(), DataItemStatus::OK );
        }


        EXPECT_EQ( client.HasConnectionFault(), false );
        EXPECT_EQ( client.HasInternalFault(), false );
        EXPECT_EQ( client.LastCycleRequestErrors(), 0 );
        EXPECT_EQ( client.ExceptionCount(), 0 );
        EXPECT_EQ( client.UnexpectedADUs(), 0 );
        // It should have taken 4 reads to read everything (1 for each table)
        EXPECT_EQ( client.CycleReadCount(), 4 );
        EXPECT_EQ( client.LastException(), ExceptionCode::NoException );
    }

    // Clear the client:
    client.ClearDataItems();

    EXPECT_EQ( client.HasConnectionFault(), false );
    EXPECT_EQ( client.HasInternalFault(), false );
    EXPECT_EQ( client.LastCycleRequestErrors(), UINT32_MAX );
    EXPECT_EQ( client.ExceptionCount(), 0 );
    EXPECT_EQ( client.UnexpectedADUs(), 0 );
    // We no longer have any read count:
    EXPECT_EQ( client.CycleReadCount(), 0 );
    EXPECT_EQ( client.LastException(), ExceptionCode::NoException );

    // Re-add the DataItems and start polling again:
    model.SetClient( client );
    client.StartPolling();

    // Let the server repeat what it sent last. This is a bit of a synthetic test,
    // as in reality the Modbus Client *won't* have recieved this already, but
    // from the point of view of a freshly cleared client, this is effectively the same.
    // The important thing is for us to check that the server doesn't flag such "stale" replies as unexpected.
    _dummyRemoteServer.HandleMessage( &_mockTCPClient.value() );

    EXPECT_EQ( client.UnexpectedADUs(), 0 );
}

TEST_F( TestModbusTCPClient, TestRepeatedStartDoesNotLeakMemory )
{
    ModbusTCPClient client = CreateClient();
    MockSystemModel model;
    model.SetClient( client );

    EXPECT_EQ( 0, CreateClientAttempts );

    // Initial start: client isn't claimed until tick
    client.StartPolling();
    EXPECT_EQ( 0, CreateClientAttempts );
    Wait( 1 );
    EXPECT_EQ( 1, CreateClientAttempts );

    // Stop and wait:
    client.ClearDataItems();
    model.SetClient( client );
    EXPECT_EQ( 1, CreateClientAttempts );
    Wait( 1 );
    EXPECT_EQ( 1, CreateClientAttempts );

    // Re-start: the Modbus TCP Client should still have a valid TCPClient to re-use:
    client.StartPolling();
    EXPECT_EQ( 1, CreateClientAttempts );
    Wait( 1 );
    EXPECT_EQ( 1, CreateClientAttempts );
}
