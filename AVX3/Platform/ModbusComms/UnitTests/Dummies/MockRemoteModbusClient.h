/// The ModbusTCPClient tests use a MockModbusTCPServer with an independent implementation of the protocol.
/// This is to avoid testing the Modbus Comms library only against itself.
/// Given that we think the library is correct and covered by those tests, as well as full integration testing and experience,
/// we create a functional MockRemoteModbusClient using the full library facilities to test the server.
///

#pragma once

#include <optional>
#include <stdint.h>

#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HJInternetComms/TCPSocket.h"
#include "MockModbusSystemModels.h"
#include "ModbusComms/ADU.h"
#include "ModbusComms/ADUMaker.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/DataModel.h"
#include "ModbusComms/ExceptionCode.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/PDU.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/Protocol.h"

namespace HamJet::Comms::Modbus
{
    // The Mock Modbus TCP Client is an implementation detail of the Mock Remote Modbus Client.
    // The intent is for unit tests that include this file to use the MockRemoteModbusClient.
    class MockModbusTCPClient
    {
    public:
        MockModbusTCPClient( HamJet::Comms::Internet::TCPSocket remoteSocket, uint16_t maximumRequestGap );

        bool IsConnected() const;

        uint32_t SentReadRequestCount( PrimaryTable table ) const;

        uint32_t SentWriteRequestCount( PrimaryTable table ) const;

        bool SendSingleRequest( FunctionCode function, DataItemAddress startAddress, uint16_t maximumCount );

        bool SendMultipleRequests( FunctionCode function );

        /// Some requests we haven't yet implemented in the Modbus Protocol.
        /// This function allows sending these with convincing data, when we expect these to fail.
        ///
        bool SendRawRequest( FunctionCode function, HamJet::RTE::Collections::Span<const uint8_t*> pdu );

        void AddDataItem( ClientDataItem& input )
        {
            _data.AddDataItem( input );
        }

        void ClearDataItems()
        {
            _data.Clear();
        }

        // Test Failure indicators:
        uint32_t ReceivedExpectedADUCount = 0;
        uint32_t ReceivedUnexpectedTransactionCount = 0;
        uint32_t ReceivedUnexpectedFunctionCount = 0;
        ExceptionCode LastException = ExceptionCode::NoException;
        std::optional<ReadDiscreteResponse> LastInvalidReadDiscreteResponse;
        std::optional<ReadRegisterResponse> LastInvalidReadRegisterResponse;
        std::optional<WriteMultipleResponse> LastInvalidWriteMultipleResponse;

        // And a summary, for convenience:
        bool AllRepliesAsExpected() const
        {
            return ( ReceivedUnexpectedTransactionCount == 0 ) &&
                ( ReceivedUnexpectedFunctionCount == 0 ) &&
                ( LastException == ExceptionCode::NoException ) &&
                !LastInvalidReadDiscreteResponse.has_value() &&
                !LastInvalidReadRegisterResponse.has_value() &&
                !LastInvalidWriteMultipleResponse.has_value();
        }

        void ClearIndicators()
        {
            ReceivedExpectedADUCount = 0;
            ReceivedUnexpectedTransactionCount = 0;
            ReceivedUnexpectedFunctionCount = 0;
            LastException = ExceptionCode::NoException;
            LastInvalidReadDiscreteResponse.reset();
            LastInvalidReadRegisterResponse.reset();
            LastInvalidWriteMultipleResponse.reset();
        }


    private:
        std::optional<DataItem*> SendSingleRequest( FunctionCode function, PrimaryTable table, DataItemAddress startAddress, uint16_t maximumCount );

        template<typename RequestT>
        std::optional<DataItem*> SendSingleRequestImpl( FunctionCode function, PrimaryTable table, DataItemAddress startAddress, uint16_t maximumCount, bool isWrite );

        void HandleDataReceived( const HamJet::Comms::Internet::TCPSocket& remoteSocket,
                                 uint8_t* pdata, uint32_t dataLength );

        void HandleDataSent( const HamJet::Comms::Internet::TCPSocket& remoteSocket, uint8_t* pdata, ErrorNo result )
        {
            // Nothing to do in this Mock, but it helps when tracing through the mocking using the debugger to have this implemented,
            // rather than just ending up on a nullptr.
        }

        void ProcessADU( ADU& adu );

        static constexpr uint32_t _UnitID = 0;
        HamJet::Comms::Internet::TCPSocket _remoteSocket;
        HamJet::Comms::Internet::MockTCPClient* _pclient;
        uint16_t _maximumRequestGap;

        ClientDataModel _data;
        TransactionIdentifier _nextTransactionID = 0;
        ADUMaker _aduMaker;

        // This Mock client is able to send more than is allowed, to test how the server responds.
        uint8_t _aduSendBuffer[ADU::MaxADULength * 2] = {};
        uint8_t _aduReceiveBuffer[ADU::MaxADULength * 2] = {};

        struct PendingRequest
        {
            FunctionCode Function = FunctionCode::Invalid;
            TransactionIdentifier TransactionID = 0;
            ClientDataItem* pFirstItem = nullptr;
            uint16_t AddressCount = 0;
            bool IsWrite = false;
        };

        PendingRequest _pendingRequest;

        // Diagnostics:
        HamJet::RTE::Collections::EnumMap<PrimaryTable, uint32_t, PrimaryTableCount> _sentReadRequestCounts;
        HamJet::RTE::Collections::EnumMap<PrimaryTable, uint32_t, PrimaryTableCount> _sentWriteRequestCounts;
        HamJet::RTE::Patterns::Functor<MockModbusTCPClient, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, uint32_t>  _dataReceivedHandler;
        HamJet::RTE::Patterns::Functor<MockModbusTCPClient, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, ErrorNo>  _dataSentHandler;
    };

    /// Wrap up a MockModbusTCPClient implementation and the Client-side System Model into a single class
    template<typename RegisterT>
    class MockRemoteModbusClient : public MockModbusTCPClient
    {
    public:
        MockRemoteModbusClient( HamJet::Comms::Internet::TCPSocket remoteSocket, const ClientSide::MockSystemModel<RegisterT>& model, uint16_t maximumRequestGap ) :
            MockModbusTCPClient( remoteSocket, maximumRequestGap ),
            Model( model )
        {
            // We add the DataItems to the MockClient, but don't call SetClient to set the client pointer as it doesn't need us to signal that writes are needed.
            // Signalling is only required to help the real client manage its automatic scheduling, which the MockClient doesn't do.
            Model.AddDataItems( *this );
        }

        void SynchroniseToModel()
        {
            ClearDataItems();
            Model.AddDataItems( *this );
        }

        ClientSide::MockSystemModel<RegisterT> Model;
    };
}