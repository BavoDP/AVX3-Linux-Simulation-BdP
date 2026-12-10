// A minimal and hacky Modbus server implementation for use in Unit Tests.
// Intentionally avoids using anything from the real Modbus component. Uses a
// MockTCPClient to pass data to the user of the client (usually a real
// ModbusTCPClient)

#pragma once

#include <stdint.h>
#include <vector>
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HamRTime/Math/Random.h"

namespace HamJet::Comms::Modbus
{

class MockRemoteModbusServer
{
public:
    static constexpr uint32_t HeaderLength = 7;

    // Pass arrays of coil / register values. These arrays will be assumed to
    // represent data items with Modbus addresses corresponding to the array index
    //
    MockRemoteModbusServer( bool* pfirstCoil, uint32_t coilCount,
                            bool* pfirstDiscreteInput, uint32_t discreteInputCount,
                            uint16_t* pfirstHoldingRegister, uint32_t holdingRegisterCount,
                            uint16_t* pfirstInputRegister, uint32_t inputRegisterCount ) :
        _pfirstCoil( pfirstCoil ),
        _coilCount( coilCount ),
        _pfirstDiscreteInput( pfirstDiscreteInput ),
        _discreteInputCount( discreteInputCount ),
        _pfirstHoldingRegister( pfirstHoldingRegister ),
        _holdingRegisterCount( holdingRegisterCount ),
        _pfirstInputRegister( pfirstInputRegister ),
        _inputRegisterCount( inputRegisterCount ),
        _rng( HamJet::RTE::Math::Random::SystemTickSeed )
    {
    }

    void HandleMessage( HamJet::Comms::Internet::MockTCPClient* pclient, uint32_t delayTicks=0 );

    void Tick();

    void SendReadResponse( uint16_t transactionId, uint8_t function, const uint8_t* pdata, uint32_t length, HamJet::Comms::Internet::MockTCPClient* pclient );

    void WriteAndSendResponse( uint16_t transactionId, uint8_t function, const uint8_t* pdata, uint32_t length, HamJet::Comms::Internet::MockTCPClient* pclient );

    void SendException( uint16_t transactionId, uint8_t function, uint8_t exception, HamJet::Comms::Internet::MockTCPClient* pclient );

    void SendGarbageResponse( HamJet::Comms::Internet::MockTCPClient* pclient );

    // Write a uint16_t to pdata starting at a given index
    // Assumes pdata is long enough!
    void WriteUInt16( uint8_t* pdata, uint32_t index, uint16_t value );

    void WriteHeader( uint8_t* pdata, uint16_t transactionId, uint16_t payloadLength );

    static constexpr uint8_t FunctionCodeInvalid = 0xFF;
    static constexpr uint16_t RequestCountInvalid = 0xFFFF;
    uint8_t LastFunctionCode = FunctionCodeInvalid;
    uint16_t LastReadRequestCount = RequestCountInvalid;
    uint16_t LastWriteRequestCount = RequestCountInvalid;

    uint32_t ReadCount = 0;
    uint32_t WriteCount = 0;


private:
    void HandleMessage( const uint8_t* pdata, uint32_t length, HamJet::Comms::Internet::MockTCPClient* pclient );

    bool* _pfirstCoil;
    uint32_t _coilCount;

    bool* _pfirstDiscreteInput;
    uint32_t _discreteInputCount;

    uint16_t* _pfirstHoldingRegister;
    uint32_t _holdingRegisterCount;

    uint16_t* _pfirstInputRegister;
    uint32_t _inputRegisterCount;

    HamJet::RTE::Math::Random _rng;

    struct DelayedMessage
    {
        HamJet::Comms::Internet::MockTCPClient* pClient;
        std::vector<uint8_t> Data;
        uint32_t RemainingTicks;
    };

    using DelayedMessageQueue = std::vector<DelayedMessage>;
    DelayedMessageQueue _delayedMessages;
};

}
