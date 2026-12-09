/// Modbus TCP Server
///
/// Acts as a server to a remote Modbus client, or multiple clients.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJInternetComms/TCPServer.h"
#include "HJInternetComms/TCPSocket.h"
#include "ModbusComms/ADU.h"
#include "ModbusComms/ADUMaker.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/DataModel.h"
#include "ModbusComms/ExceptionCode.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/PDU.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/Protocol.h"
#include <optional>


namespace HamJet::Comms::Modbus
{
    class ModbusTCPServer
    {
    public:
        /// What sort of Address Space this Server is configured to expose to Clients.
        /// DataModels are always sparse, but this determines the response to Requests that span gaps in the DataModel.
        ///
        /// Note that all configurations will always respond with:
        /// ExceptionCode::IllegalDataValue for Requests that exceed the maximum request count for the Table, or request any Address after 65535.
        /// ExceptionCode::IllegalDataAddress if any requested Address is past the end of the table.
        enum class AddressSpaceConfiguration
        {
            // The Address Space exactly matches the DataModel, makes no attempt to fill in gaps.
            // Any request that spans a gap will fail with ExceptionCode::IllegalDataAddress.
            Sparse,

            // As long as the request starts and ends on a fitted Address:
            // * Responds to Reads that span gaps with a default value for the Not Fitted Addresses.
            // * Writes that span gaps will still fail with ExceptionCode::IllegalDataAddress.
            // This allows for more efficient batching of Read Requests.
            PermissiveReadsOnly,

            // As long as the request starts and ends on a fitted Address:
            // * Responds to Reads that span gaps with a default value for the NotFitted Addresses.
            // * Responds to Writes that span gaps by appearing to succeed, but discarding the values for the Not Fitted Addresses.
            Permissive,

            // Appears to provide a completely contiguous address space, within the limits of the fitted DataItem addresses.
            // This is one step further than Permissive, in that it allows for requests to start and end in gaps, or be entirely within a gap.
            // It still does not allow requests to overflow off the end of the table.
            Contiguous,
        };

        /// Create a Modbus Server using the given TCP Server, and begin listening for clients
        ///
        ModbusTCPServer( HamJet::Comms::Internet::TCPServer& server, AddressSpaceConfiguration addressSpace );

        /// Destructor
        ///
        ~ModbusTCPServer() = default;

        // Not copyable or movable: the former because we need unique ownership over the TCPServer,
        // the latter because it's a lot of boilerplate to implement (and would still be a lot to copy),
        // and we can work around it anyway.
        ModbusTCPServer( const ModbusTCPServer& other ) = delete;
        ModbusTCPServer( ModbusTCPServer&& other ) = delete;
        ModbusTCPServer& operator=( const ModbusTCPServer& other ) = delete;
        ModbusTCPServer& operator=( ModbusTCPServer&& other ) = delete;

        // Configuration
        /// The Address Space can be changed dynamically at runtime if needed, and will affect how subsequent Requests are handled.
        ///
        void SetAddressSpaceConfiguration( AddressSpaceConfiguration addressSpace ) { _addressSpace = addressSpace; }

        /// Add a Data Item to this Server.
        /// See DataModel::AddDataItem for more details.
        ///
        void AddDataItem( DataItem& dataItem ) { (void)_data.AddDataItem( dataItem ); }

        /// Remove all Data Items from the Server.
        /// Does not close any TCP connections: it is anticipated that new (potentially a different set)
        /// of DataItems will be soon added again.
        ///
        void ClearDataItems();

        /// Once all Data Items have been added, this builds an index of the Data Items for faster lookup.
        ///
        void FinaliseDataItems() { _data.BuildIndices(); }

        // Faults & Diagnostics
        // PENDING: To refine once the shape becomes clearer
        uint32_t ReceivedReadRequestCount( PrimaryTable table ) const
        {
            const auto* pitem = _readRequestCounts.At( table );
            return ( pitem != nullptr ) ? *pitem : 0;
        }

        uint32_t ReceivedWriteRequestCount( PrimaryTable table ) const
        {
            const auto* pitem = _writeRequestCounts.At( table );
            return ( pitem != nullptr ) ? *pitem : 0;
        }

        uint32_t ConnectedClientCount() const
        {
            return _server.ConnectedClientCount();
        }

        uint32_t ExceptionCount( ExceptionCode code ) const;

        FunctionCode LastIllegalFunction() const { return _lastIllegalFunction; }

    private:
        static const bool _Trace = false;

        // Unit IDs are required when bridging between Modbus TCP and Modbus RTU, but in a pure Modbus TCP context we can just set it to 0.
        static constexpr uint8_t _UnitIdentifier = 0;

        // The result of unpacking a Request from an ADU will either be an ExceptionCode, or a pointer to the DataItem that was found in the table.
        // This Data Item will never be nullptr if the ExceptionCode is NoException.
        // Depending on whether it's allowed by the configuration, the DataItem may be the first item the Request is looking for, or the first fitted item after a leading gap.
        struct UnpackResult
        {
            explicit UnpackResult( ExceptionCode exception ) : Exception( exception ) {}
            explicit UnpackResult( DataItem& dataItem ) : Exception( ExceptionCode::NoException ), pDataItem( &dataItem ) {}

            // This structure is immutable after construction, to enforce the invariant that the result is either an Exception code or a non-null pointer to a DataItem.
            // The implementation here happens to not need to copy-assign these objects,
            // so we can get away with using const as a shortcut rather than making these private and implementing getters.
            const ExceptionCode Exception = ExceptionCode::Invalid;
            DataItem* const pDataItem = nullptr;
        };

        // TCPServer callbacks
        void HandleDataSent( const HamJet::Comms::Internet::TCPSocket& remoteSocket, uint8_t* pdata, ErrorNo error );
        void HandleDataReceived( const HamJet::Comms::Internet::TCPSocket& remoteSocket, uint8_t* pdata, uint32_t dataLength );

        void ProcessADU( const ADU& adu, const HamJet::Comms::Internet::TCPSocket& remoteSocket );
        UnpackResult UnpackRequest( const ADU& adu, Request& request, PrimaryTable table );
        ExceptionCode HandleReadDiscreteRequest( ReadRequest& request, DataItem& firstDataItem, const HamJet::Comms::Internet::TCPSocket& remoteSocket );
        ExceptionCode HandleReadRegisterRequest( ReadRequest& request, DataItem& firstDataItem, const HamJet::Comms::Internet::TCPSocket& remoteSocket );
        ExceptionCode HandleWriteMultipleRequest( const ADU& adu, WriteMultipleRequest& request, DataItem& firstDataItem, const HamJet::Comms::Internet::TCPSocket& remoteSocket );
        void SendResponse( const PDU& pdu, const HamJet::Comms::Internet::TCPSocket& remoteSocket );

        ServerDataModel _data;
        AddressSpaceConfiguration _addressSpace;

        bool _aduSendBufferIsLocked = false;
        uint8_t _aduSendBuffer[ADU::MaxADULength];
        uint8_t _aduReceiveBuffer[ADU::MaxADULength];
        ADUMaker _aduMaker;

        // TCP Server
        HamJet::RTE::Patterns::Functor<ModbusTCPServer, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, ErrorNo> _dataSentHandler;
        HamJet::RTE::Patterns::Functor<ModbusTCPServer, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, uint32_t> _dataReceivedHandler;
        HamJet::Comms::Internet::TCPServer& _server;

        // Errors & diagnostics
        // PENDING: To refine once the shape becomes clearer
        HamJet::RTE::Collections::EnumMap<PrimaryTable, uint32_t, PrimaryTableCount> _readRequestCounts;
        HamJet::RTE::Collections::EnumMap<PrimaryTable, uint32_t, PrimaryTableCount> _writeRequestCounts;
        // We only currently respond with the first 3 exception codes, so we don't need to track more than these:
        //  IllegalFunction = 0x01,
        //  IllegalDataAddress = 0x02,
        //  IllegalDataValue = 0x03,
        // We don't need to track ExceptionCode::NoException (0), so we subtract 1 from the enum value to get the key for the map, and don't need to + 1 for the Count.
        // A small helper class to manage this mapping and ensure only expected ExceptionCodes can be used as keys.
        struct ExceptionCodeKey
        {
            static constexpr ExceptionCode Last = ExceptionCode::IllegalDataValue;
            static constexpr uint32_t Count = static_cast<uint32_t>( Last );

            static std::optional<ExceptionCodeKey> Make( ExceptionCode code )
            {
                if ( ( code > ExceptionCode::NoException ) && ( code <= Last ) )
                {
                    return ExceptionCodeKey{ code };
                }
                return std::nullopt;
            }

            // Enum Map casts to uint32_t to form the index:
            explicit operator uint32_t() const { return static_cast<uint32_t>( _code ) - 1; }

        private:
            ExceptionCodeKey( ExceptionCode code ) : _code( code ) {}
            ExceptionCode _code;
        };

        HamJet::RTE::Collections::EnumMap<ExceptionCodeKey, uint32_t, ExceptionCodeKey::Count> _exceptionCounts;
        // For IllegalFunction, we also track the last FunctionCode that caused it:
        FunctionCode _lastIllegalFunction = FunctionCode::Invalid;
    };
}

