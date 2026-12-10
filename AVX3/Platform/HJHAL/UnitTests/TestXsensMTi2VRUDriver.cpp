/// Unit tests for XsensMTi2VRUDriver
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HJHAL/Dummies/MockGPIODriver.h"
#include "HJHAL/Dummies/MockExternalInterruptDriver.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Math/Geometry.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Timing/TimerManager.h"

#include "HJHAL/XsensMTi2VRUDriver.h"
#include "XBusMessageID.h"
#include "XBusReducedFrame.h"
#include "XBusMessage.h"
#include "XBusProtocol.h"
#include "XBusMTData2Identifier.h"
#include "MTSSProtocol.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;

constexpr float FIR29CoefficientSum = 0.922149688f;

class TestXsensMTi2VRUDriver : public testing::Test
{
public:
    void SetUp() override
    {
        // Initialise GPIO pins.
        _cs.Write( _CSPin, true );
        _reset.Write( _ResetPin, true );
        _sync.Write( _SyncPin, false );

        // Set the testing data
        _mtData2Message.EulerAngles.Roll = 10.0f;
        _mtData2Message.EulerAngles.Pitch = 20.0f;
        _mtData2Message.EulerAngles.Yaw = 30.0f;

        _mtData2Message.RateOfTurn.X = 11.0f;
        _mtData2Message.RateOfTurn.Y = 21.0f;
        _mtData2Message.RateOfTurn.Z = 31.0f;

        _mtData2Message.Acceleration.X = 12.0f;
        _mtData2Message.Acceleration.Y = 22.0f;
        _mtData2Message.Acceleration.Z = 32.0f;

        _mtData2Message.StatusWord.Status = 0;

        _spi.RxData.Reset();
        _spi.TxData.Reset();
    };

protected:
    // For the unit test to construct XBusAck message
    class XBusAck : public CommandXBusMessage
    {
    public:

        explicit XBusAck( XBusMessageID messageID ) : CommandXBusMessage( messageID ) {};

        uint32_t Length() const override { return 0; };

    private:

        void PackData( uint8_t* pdata, uint32_t dataLen ) const override
        {
            // No data to pack
        };
    };

    // MockedMTData2
    // Provide a PackData method to construct MTData2 message
    class MockedMTData2 : public XBusProtocol::MTData2
    {
    public:

        MockedMTData2() : XBusProtocol::MTData2() {};

        void Encode( XBusReducedFrame& frame ) const
        {
            frame.Identifier = ( uint8_t )XBusMessageID::MTData2;
            frame.DataLength = Length();
            PackData( frame.Data, XBusReducedFrame::DataCapacity );
            frame.SetCheckSum();
        };

    private:

        void PackData( uint8_t* pdata, uint32_t dataLen ) const
        {
            HamJet::Data::Utilities::BigEndianPacker packer( pdata, dataLen );
            packer.AddUInt16( XBusMTData2Identfier::XDI_EulerAngles );
            packer.AddUInt8( sizeof( XBusProtocol::MTData2Packet::EulerAngles ) );
            packer.AddFloat( EulerAngles.Roll );
            packer.AddFloat( EulerAngles.Pitch );
            packer.AddFloat( EulerAngles.Yaw );

            packer.AddUInt16( XBusMTData2Identfier::XDI_Acceleration );
            packer.AddUInt8( sizeof( XBusProtocol::MTData2Packet::Acceleration ) );
            packer.AddFloat( Acceleration.X );
            packer.AddFloat( Acceleration.Y );
            packer.AddFloat( Acceleration.Z );

            packer.AddUInt16( XBusMTData2Identfier::XDI_RateOfTurn );
            packer.AddUInt8( sizeof( XBusProtocol::MTData2Packet::RateOfTurn ) );
            packer.AddFloat( RateOfTurn.X );
            packer.AddFloat( RateOfTurn.Y );
            packer.AddFloat( RateOfTurn.Z );

            packer.AddUInt16( XBusMTData2Identfier::XDI_StatusWord );
            packer.AddUInt8( sizeof( XBusProtocol::MTData2Packet::StatusWord ) );
            packer.AddUInt32( StatusWord.Status );
        };
    };

    MockSPIDriver _spi = MockSPIDriver( SPIMasterDriver::Config::DataBits8 );
    MockGPIODriver _cs;
    MockGPIODriver _reset;
    MockExternalInterruptDriver _drdy;
    MockGPIODriver _sync;

    MockedMTData2 _mtData2Message;

    uint32_t const _CSPin = 0;
    uint32_t const _ResetPin = 0;
    uint32_t const _DRDYPin = 0;
    uint32_t const _SyncPin = 0;

    // Dummy bytes to be consumed when sending the OpCode
    uint8_t const _FourDummyBytes[4] = { 0x00, 0x00, 0x00, 0x00 };

    // Construct a notification message and add to the SPI Rx buffer
    void AddNotificationMessageDataToSPIRx( XBusMessageID messageID )
    {
        XBusAck notificationMessage( messageID );
        XBusReducedFrame messageFrame;
        notificationMessage.Encode( messageFrame );

        MTSSPPipeStatus pipeStatus;
        pipeStatus.NotificationMessageSize = messageFrame.TotalLength();
        pipeStatus.MeasurementMessageSize = 0;

        _spi.RxData.Add( ( uint8_t* )&pipeStatus, sizeof( pipeStatus ) );
        _spi.RxData.Add( ( uint8_t* )&messageFrame, messageFrame.TotalLength() );
        TriggerDataIsReady();
    };

    // Construct a measurement response message and add to the SPI Rx buffer
    void AddMeasurementResponseMessageDatatoSPIRx()
    {
        // Clear the Rx buffer first to make sure there is enough space
        _spi.RxData.Reset();

        XBusReducedFrame frame;
        _mtData2Message.Encode( frame );

        MTSSPPipeStatus pipeStatus;
        pipeStatus.NotificationMessageSize = 0;
        pipeStatus.MeasurementMessageSize = frame.TotalLength();

        _spi.RxData.Add( ( uint8_t* )&pipeStatus, sizeof( pipeStatus ) );
        _spi.RxData.Add( ( uint8_t* )&frame, frame.TotalLength() );
        TriggerDataIsReady();
    };

    void TriggerDataIsReady()
    {
        // Trigger the Data Ready external interrupt
        _drdy.Trigger( _DRDYPin );
        // Start read StatusPipe
        _spi.CompleteOperation( true );
        // Read StatusPipe
        _spi.CompleteOperation( true );
        // Start read Notification Pipe
        _spi.CompleteOperation( true );
        // Read Notification Pipe
        _spi.CompleteOperation( true );
    };

    void QuickDriverSetup( XsensMTi2VRUDriver& vru )
    {
        AddNotificationMessageDataToSPIRx( XBusMessageID::WakeUp );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::GoToConfigAck );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::SetOptionFlagsAck );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::SetSyncSettingsAck );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::SetOutputConfigAck );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::SetAlignmentRotationACK );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::SetAlignmentRotationACK );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::FirmwareRev );
        // Start Write Command Pipe
        _spi.CompleteOperation( true );
        // Write Command Pipe
        _spi.CompleteOperation( true );
        AddNotificationMessageDataToSPIRx( XBusMessageID::GoToMeasurementAck );

        _spi.TxData.Reset();
    };
};

HJ_CONTAINS_DEATH( TestXsensMTi2VRUDriver );

TEST_F( TestXsensMTi2VRUDriver, TestInitialState )
{
    // WHEN1: Create a new XsensMTi2VRUDriver but one invalid comms driver (nullptr)
    // THEN1: Driver's status is ErrorInvalid, reset is high and cs pin is high
    // WHEN2: Create a new XsensMTi2VRUDriver with all valid comms drivers
    // THEN2: Driver's status is ErrorNotInitialised, reset is low and cs pin is high

    // 1
    bool reset = false;
    bool cs = false;
    XsensMTi2VRUDriver invalidVRU( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, nullptr, _SyncPin );
    ASSERT_EQ( invalidVRU.Status(), ErrorInvalid );

    _reset.Read( _ResetPin, reset );
    ASSERT_TRUE( reset );
    _cs.Read( _CSPin, cs );
    ASSERT_TRUE( cs );

    // 2
    XsensMTi2VRUDriver validVRU( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    ASSERT_EQ( validVRU.Status(), ErrorNotInitialised );

    _reset.Read( _ResetPin, reset );
    ASSERT_FALSE( reset );
    _cs.Read( _CSPin, cs );
    ASSERT_TRUE( cs );
}

TEST_F( TestXsensMTi2VRUDriver, TestInitProcedure )
{
    // WHEN 1: An Xsens driver is constructed
    // THEN 1: Driver Status is ErrorNotInitialised
    // WHEN 2: WakeUp notification is received and all ack notifications are received when expected
    //         (Add the mocked data to the mocked SPI data rx buffer in defined order)
    // THEN 2: Status becomes ErrorAgain (waiting for calls to UpdateX to populate the interface)

    // 1
    bool reset = false;
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );
    _reset.Read( _ResetPin, reset );
    ASSERT_FALSE( reset );


    // 2
    // Use the mock SPIDriver to fake the notifications
    AddNotificationMessageDataToSPIRx( XBusMessageID::WakeUp );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::GoToConfigAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetOptionFlagsAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetSyncSettingsAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetOutputConfigAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetAlignmentRotationACK );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetAlignmentRotationACK );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::FirmwareRev );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::GoToMeasurementAck );

    ASSERT_EQ( vru.Status(), ErrorAgain );
}

TEST_F( TestXsensMTi2VRUDriver, TestSetOrientation )
{
    // WHEN 1: An Xsens driver is in measurement mode
    //         SetOrientation is called with a valid orientation
    // THEN 1: At first the Xsens Status returns to ErrorNotInitialised
    //         After receiveing the setup messages it returns to ErrorAgain

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );
    vru.SetOrientation( Quaternion( { 1.0f, 0.0f, 0.0f, 0.0f } ) );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );
    QuickDriverSetup( vru );
    ASSERT_EQ( vru.Status(), ErrorAgain );
}

TEST_F( TestXsensMTi2VRUDriver, TestReadAngularDisplacement )
{
    // WHEN 1: An Xsens driver is in measurement mode
    //         ReadAngularDisplacement is called and the mocked measurement is provided to the SPI
    // THEN 1: Measurements values are as expected
    // WHEN 2: ReadAngularDisplacement is called and no data is received
    // THEN 2:  Measurements values are left un-modified

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    vru.UpdateAngularDisplacement();
    // Add data to SPI - if we spin the same data thru the FIR filter, the result should
    // be 92% (sum of FIR coefficients) of the original data value
    for ( int i = 0; i < 32; ++i )
    {
        AddMeasurementResponseMessageDatatoSPIRx();
    }

    IMUDriver::EulerAngles displacement = { 0.0f, 0.0f, 0.0f, true };
    ASSERT_EQ( vru.ReadAngularDisplacement( displacement ), true );
    ASSERT_NEAR( displacement.Roll, DegreesToRadians( _mtData2Message.EulerAngles.Roll ) * FIR29CoefficientSum, 0.001f );
    ASSERT_NEAR( displacement.Pitch, DegreesToRadians( _mtData2Message.EulerAngles.Pitch ) * FIR29CoefficientSum, 0.001f );
    ASSERT_NEAR( displacement.Yaw, DegreesToRadians( _mtData2Message.EulerAngles.Yaw ) * FIR29CoefficientSum, 0.001f );
    ASSERT_EQ( displacement.Singularity, false );

    vru.UpdateAngularDisplacement();

    // 2
    ASSERT_EQ( vru.ReadAngularDisplacement( displacement ), true );
    ASSERT_NEAR( displacement.Roll, DegreesToRadians( _mtData2Message.EulerAngles.Roll ) * FIR29CoefficientSum, 0.001f );
    ASSERT_NEAR( displacement.Pitch, DegreesToRadians( _mtData2Message.EulerAngles.Pitch ) * FIR29CoefficientSum, 0.001f );
    ASSERT_NEAR( displacement.Yaw, DegreesToRadians( _mtData2Message.EulerAngles.Yaw ) * FIR29CoefficientSum, 0.001f );
    ASSERT_EQ( displacement.Singularity, false );
}

TEST_F( TestXsensMTi2VRUDriver, TestReadAngularVelocity )
{
    // WHEN 1: An Xsens driver is in measurement mode
    //         ReadAngularVelocity is called and the mocked measurement is provided to the SPI
    // THEN 1: Measurements values are as expected
    // WHEN 2: ReadAngularVelocity is called and no data is received
    // THEN 2:  Measurements values are left un-modified

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    vru.UpdateAngularVelocity();
    // Add data to SPI - if we spin the same data thru the FIR filter, the result should
    // be 92% (sum of FIR coefficients) of the original data value
    for ( int i = 0; i < 32; ++i )
    {
        AddMeasurementResponseMessageDatatoSPIRx();
    }

    IMUDriver::EulerAngles velocity = { 0.0f, 0.0f, 0.0f, true };
    ASSERT_EQ( vru.ReadAngularVelocity( velocity ), true );
    ASSERT_NEAR( velocity.Roll, _mtData2Message.RateOfTurn.X * FIR29CoefficientSum, 0.0001 );
    ASSERT_NEAR( velocity.Pitch, _mtData2Message.RateOfTurn.Y * FIR29CoefficientSum, 0.0001 );
    ASSERT_NEAR( velocity.Yaw, _mtData2Message.RateOfTurn.Z * FIR29CoefficientSum, 0.0001 );
    ASSERT_EQ( velocity.Singularity, false );

    vru.UpdateAngularVelocity();

    // 2
    ASSERT_EQ( vru.ReadAngularVelocity( velocity ), true );
    ASSERT_NEAR( velocity.Roll, _mtData2Message.RateOfTurn.X * FIR29CoefficientSum, 0.0001 );
    ASSERT_NEAR( velocity.Pitch, _mtData2Message.RateOfTurn.Y * FIR29CoefficientSum, 0.0001 );
    ASSERT_NEAR( velocity.Yaw, _mtData2Message.RateOfTurn.Z * FIR29CoefficientSum, 0.0001 );
    ASSERT_EQ( velocity.Singularity, false );
}

TEST_F( TestXsensMTi2VRUDriver, TestReadAcceleration )
{
    // WHEN 1: An Xsens driver is in measurement mode
    //         ReadAcceleration is called and the mocked measurement is provided to the SPI
    // THEN 1: Measurements values are as expected
    // WHEN 2: ReadAcceleration is called and no data is received
    // THEN 2:  Measurements values are left un-modified

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    vru.UpdateAcceleration();
    // Add data to SPI
    AddMeasurementResponseMessageDatatoSPIRx();

    IMUDriver::VesselAxes acceleration = { 0.0f, 0.0f, 0.0f };
    ASSERT_EQ( vru.ReadAcceleration( acceleration ), true );
    ASSERT_EQ( acceleration.X, _mtData2Message.Acceleration.X );
    ASSERT_EQ( acceleration.Y, _mtData2Message.Acceleration.Y );
    ASSERT_EQ( acceleration.Z, _mtData2Message.Acceleration.Z );

    vru.UpdateAcceleration();

    // 2
    ASSERT_EQ( vru.ReadAcceleration( acceleration ), true );
    ASSERT_EQ( acceleration.X, _mtData2Message.Acceleration.X );
    ASSERT_EQ( acceleration.Y, _mtData2Message.Acceleration.Y );
    ASSERT_EQ( acceleration.Z, _mtData2Message.Acceleration.Z );
}

TEST_F( TestXsensMTi2VRUDriver, TestEnterReset )
{
    // WHEN 1: An Xsens driver is constructed
    // THEN 1: Driver Status is ErrorNotInitialised and reset pin is low
    // WHEN 2: Send ack notifications but part way through the sequence send an unexpected WakeUp
    // THEN 2: Driver goes to reset: Status is ErrorDevice
    //                               Reset pin is high
    // WHEN 3: Call Update to exit Reset
    // THEN 3: Driver Status is ErrorNotInitialised and reset pin is low

    // 1
    bool reset = false;
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );
    _reset.Read( _ResetPin, reset );
    ASSERT_FALSE( reset );

    // 2
    AddNotificationMessageDataToSPIRx( XBusMessageID::WakeUp );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::GoToConfigAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );
    AddNotificationMessageDataToSPIRx( XBusMessageID::SetOptionFlagsAck );
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );

    // Start Write Command Pipe
    _spi.CompleteOperation( true );
    // Write Command Pipe
    _spi.CompleteOperation( true );

    // !!! Unexpected WakeUp !!!
    AddNotificationMessageDataToSPIRx( XBusMessageID::WakeUp );

    ASSERT_EQ( vru.Status(), ErrorDevice );
    _reset.Read( _ResetPin, reset );
    ASSERT_TRUE( reset );

    // 3
    vru.UpdateAcceleration();
    ASSERT_EQ( vru.Status(), ErrorNotInitialised );
    _reset.Read( _ResetPin, reset );
    ASSERT_FALSE( reset );
}

TEST_F( TestXsensMTi2VRUDriver, TestCorruptedMessage )
{
    // WHEN1: An Xsens driver is in measurement mode
    //        ReadAcceleration is called and a corrupted mocked measurement is provided to the SPI
    // THEN1: ReadAcceleration returns false and acceleration values are left un-modified

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    // Clear the Rx buffer first to make sure there is enough space
    _spi.RxData.Reset();

    XBusReducedFrame frame;
    _mtData2Message.Encode( frame );

    MTSSPPipeStatus pipeStatus;
    pipeStatus.NotificationMessageSize = 0;
    pipeStatus.MeasurementMessageSize = frame.TotalLength();

    // Corrupt a random data
    Random random( static_cast <uint32_t>( time( 0 ) ) );
    // This gives a random int from 0 to DataLength
    int randomDataPosition = random.Next( frame.DataLength + 1 );
    frame.Data[randomDataPosition] = frame.Data[randomDataPosition] + 1;

    _spi.RxData.Add( _FourDummyBytes, NUM_ELEMS( _FourDummyBytes ) );
    _spi.RxData.Add( ( uint8_t* )&pipeStatus, sizeof( pipeStatus ) );
    _spi.RxData.Add( _FourDummyBytes, NUM_ELEMS( _FourDummyBytes ) );
    _spi.RxData.Add( ( uint8_t* )&frame, frame.TotalLength() );
    TriggerDataIsReady();

    IMUDriver::VesselAxes acceleration = { 0.0f, 0.0f, 0.0f };
    ASSERT_EQ( vru.ReadAcceleration( acceleration ), false );
    ASSERT_EQ( acceleration.X, 0.0f );
    ASSERT_EQ( acceleration.Y, 0.0f );
    ASSERT_EQ( acceleration.Z, 0.0f );
}

HJ_DEATH_TEST_F( TestXsensMTi2VRUDriver, TestUnexpectedNotification )
{
    // WHEN1: An Xsens driver is in measurement mode
    //        An unexpected notification is received
    // THEN1: The Xsens remains in measurement mode and status is ErrorOK

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    AddMeasurementResponseMessageDatatoSPIRx();
    ASSERT_EQ( vru.Status(), ErrorOK );

    AddNotificationMessageDataToSPIRx( GoToConfigAck );
    ASSERT_EQ( vru.Status(), ErrorOK );
}

HJ_DEATH_TEST_F( TestXsensMTi2VRUDriver, TestInvalidMessage )
{
    // WHEN1: An Xsens driver is in measurement mode
    //        UpdateAcceleration is called
    //        The mocked measurement is provided to the SPI but pipeStatus gives a huge number on MeasurementMessageSize
    // THEN1: A DEBUG_ASSERT is thrown in debug mode as part of the read sequence. The indicated data size does not fit into XBusReducedFrame
    //        Acceleration values are left un-modified
    // WHEN2: UpdateAcceleration is called
    //        The mocked measurement is provided to the SPI but DataLength in the message frame indicates a shorter length than it should be
    // THEN2: ReadAcceleration returns false. The received measurement cannot be decoded.
    //        Acceleration values are left un-modified

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    // Clear the Rx buffer first to make sure there is enough space
    _spi.RxData.Reset();

    XBusReducedFrame frame;
    _mtData2Message.Encode( frame );

    MTSSPPipeStatus pipeStatus;
    pipeStatus.NotificationMessageSize = 0;
    pipeStatus.MeasurementMessageSize = UINT16_MAX;

    vru.UpdateAcceleration();

    _spi.RxData.Add( ( uint8_t* )&pipeStatus, sizeof( pipeStatus ) );
    _spi.RxData.Add( ( uint8_t* )&frame, frame.TotalLength() );
    ASSERT_HJ_DEBUG_ASSERTS( TriggerDataIsReady() );


    IMUDriver::VesselAxes acceleration = { 0.0f, 1.0f, 2.0f };
    ASSERT_EQ( vru.ReadAcceleration( acceleration ), false );

    ASSERT_EQ( acceleration.X, 0.0f );
    ASSERT_EQ( acceleration.Y, 1.0f );
    ASSERT_EQ( acceleration.Z, 2.0f );

    // 2
    // Clear the Rx buffer first to make sure there is enough space
    _spi.RxData.Reset();

    pipeStatus.NotificationMessageSize = 0;
    pipeStatus.MeasurementMessageSize = frame.TotalLength();

    Random random( static_cast <uint32_t>( time( 0 ) ) );
    // 1 to DataLength:
    int randomLength = (random.Next( frame.DataLength ) ) + 1;
    frame.DataLength -= randomLength;

    vru.UpdateAcceleration();

    _spi.RxData.Add( _FourDummyBytes, NUM_ELEMS( _FourDummyBytes ) );
    _spi.RxData.Add( _FourDummyBytes, NUM_ELEMS( _FourDummyBytes ) );
    TriggerDataIsReady();

    ASSERT_EQ( vru.ReadAcceleration( acceleration ), false );

    ASSERT_EQ( acceleration.X, 0.0f );
    ASSERT_EQ( acceleration.Y, 1.0f );
    ASSERT_EQ( acceleration.Z, 2.0f );
}

TEST_F( TestXsensMTi2VRUDriver, TestDeviceStopsResponding )
{
    // WHEN1: An Xsens driver is in measurement mode
    //        No measurement is provided to the SPI, and the TimerManager is Ticked for up to 50ms
    // THEN1: The device status is still OK
    // WHEN2: No measurement is provided to the SPI, and the TimerManager is Ticked for more than 50ms
    // THEN2: The device status is reset

    // 1
    XsensMTi2VRUDriver vru( &_spi, &_cs, _CSPin, &_reset, _ResetPin, &_drdy, _DRDYPin, &_sync, _SyncPin );
    QuickDriverSetup( vru );

    // Clear the Rx buffer first to make sure there is enough space
    _spi.RxData.Reset();

    // Kick off the first update
    vru.UpdateAll();

    // Add data to SPI, and read it out to get the driver into ErrorOK territory
    AddMeasurementResponseMessageDatatoSPIRx();

    IMUDriver::VesselAxes acceleration = { 0.0f, 0.0f, 0.0f };
    ASSERT_EQ( vru.ReadAcceleration( acceleration ), true );
    ASSERT_EQ( acceleration.X, _mtData2Message.Acceleration.X );
    ASSERT_EQ( acceleration.Y, _mtData2Message.Acceleration.Y );
    ASSERT_EQ( acceleration.Z, _mtData2Message.Acceleration.Z );

    // Now kick off the next update (which we'll deliberately leave unfulfilled)
    vru.UpdateAll();
    // 29 ticks, and on the 30th it Expires and resets
    for ( uint32_t i = 0; i < 29; i++ )
    {
        HamJet::RTE::Timing::TimerManager::TickAll();
        EXPECT_EQ( ErrorNo::ErrorOK, vru.Status() ) << "with i = " << i;
    }

    HamJet::RTE::Timing::TimerManager::TickAll();
    EXPECT_EQ( ErrorNo::ErrorDevice, vru.Status() );
}