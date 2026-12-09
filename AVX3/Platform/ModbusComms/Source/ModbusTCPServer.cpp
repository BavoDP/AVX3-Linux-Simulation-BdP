/// Modbus TCP Server
///
/// Acts as a server to a remote Modbus client, or multiple clients.
///

#include <stdint.h>
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJInternetComms/TCPServer.h"
#include "HJInternetComms/TCPSocket.h"
#include "ModbusComms/ADU.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/ExceptionCode.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/ModbusTCPServer.h"
#include "ModbusComms/PDU.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/Protocol.h"


using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;

using HamJet::RTE::Diagnostics::Trace;
using HamJet::RTE::Timing::SystemTick;
using HamJet::RTE::Math::Abs;

namespace
{
    /// An AddressShim is a synthetic DataItem that accounts for possible mismatches between the first requested address, and the Server's Data Model.
    /// These are not added to the DataModel, they are created temporarily and used only to handle the very start of a specific Request.
    /// Internal and Trailing Gaps, and Requests that end part way through a Data Item are handled by the DataItemUtilities.
    ///
    /// It is created with the start address of the request, and the first Data Item of the Span obtained from the Data Model for that request.
    /// FirstDataItem() returns a pointer to a DataItem to be used to service the request, which may point to the first real Data Item, or to the AddressShim itself.
    ///
    /// If the first Data Item address is equal to the requested address, then this Shim will supply the first Data Item directly, and will be unused.
    ///
    /// If the first Data Item address is less than the requested address, then the request targets a Location within (but not at index 0 of) that Data Item.
    /// The AddressShim will adapt the indices and work as a proxy for that Data Item, and then pass the request to the next item.
    ///
    /// If the first Data Item address is greater than the requested address, there is a leading gap that needs to be covered.
    /// The AddressShim will present itself as a DataItem that covers that gap, then pass the request to the first Data Item.
    ///
    /// The AddressShim does not consider whether the Request is valid, it is the responsibility of the Server to enforce that beforehand.
    ///
    class AddressShim : public DataItem
    {
    public:
        /// Construct with the start address of the request, and the first Data Item.
        /// From these, a AddressShim will present itself correctly via the DataItem interface, if needed.
        ///
        AddressShim( DataItemAddress address, DataItem& firstItem ) :
            DataItem( firstItem.Table(), address ),
            _firstItem( firstItem ),
            // Guaranteed maximum magnitude is UINT16_MAX: (UINT16_MAX - 0) or (0 - UINT16_MAX).
            // In practice it's going to be much smaller than this, as the absolute worst case leading gap is less than the maximum request count.
            _locationCount( firstItem.Address() - address )
        {
            if ( _locationCount == 0 )
            {
                // Nothing to do here
                pNext = nullptr;
            }
            else if ( _locationCount < 0 )
            {
                // We are acting as a proxy to replace the first item, so our Next pointer is the first item's next pointer:
                pNext = firstItem.Next();
            }
            else
            {
                // We are acting as a gap filler, so our Next pointer is the first item itself:
                pNext = static_cast<SinglyLinkedListNode*>( &firstItem );
            }
        }

        /// Get the appropriate first DataItem by reference, which will either be:
        /// * the first item if there's nothing for us to do,
        /// * a pointer to ourselves if we need to cover a gap or act as a proxy for a partial request.
        ///
        DataItem& FirstDataItem()
        {
            return ( _locationCount ==  0 ) ? _firstItem : *this;
        }

        // DataItem implementation:
        uint16_t LocationCount() const override
        {
            // Regardless of whether we are filling a gap or acting as a proxy, the LocationCount is the absolute magnitude.
            // Cast is safe because _locationCount is guaranteed magnitude of UINT16_MAX.
            return static_cast<uint16_t>( Abs( _locationCount ) );
        }

        bool LocationValue( uint32_t index, uint16_t& value ) const override
        {
            // Check that we should be getting here at all, if the _locationCount is 0 then we won't have been the FirstDataItem, and this is a programming error.
            if ( _locationCount == 0 )
            {
                _DEBUG_ASSERT_( false );
                return false;
            }

            if ( _locationCount > 0 )
            {
                // To match the behaviour of a real Data Item, we still sanity check the index even though we don't actually use it directly ourselves.
                if ( index >= LocationCount() )
                {
                    _DEBUG_ASSERT_( false );
                    return false;
                }
                // Synthetic value for any location in the gap:
                switch ( Table() )
                {
                    case PrimaryTable::DiscreteInput:
                    case PrimaryTable::Coil:
                        value = DiscreteGapFiller;
                        break;
                    case PrimaryTable::InputRegister:
                    case PrimaryTable::HoldingRegister:
                        value = RegisterGapFiller<uint16_t>;
                        break;
                    default:
                        _DEBUG_ASSERT_( false );
                        return false;
                        break;
                }
                return true;
            }
            else
            {
                // Align and forward the call to the real DataItem.
                // Double negative, e.g. _locationCount is -1, and index is 0, we want to forward to the first item's location index 1.
                return _firstItem.LocationValue( index - _locationCount, value );
            }

        }

        void SetLocationValue( uint32_t index, uint16_t value ) override
        {
            // Check that we should be getting here at all, if the _locationCount is 0 then we won't have been the FirstDataItem, and this is a programming error.
            if ( _locationCount == 0 )
            {
                _DEBUG_ASSERT_( false );
                return;
            }

            if ( _locationCount > 0 )
            {
                // The value goes nowhere...
            }
            else
            {
                // Align and forward the call to the real DataItem.
                _firstItem.SetLocationValue( index - _locationCount, value );
            }
        }

    private:
        // We need to store this separately to pNext so we can proxy to this one, while pointing our next at the real next one.
        DataItem& _firstItem;
        // A negative LocationCount means we are operating in "partial request proxy" mode.
        // A positive LocationCount means we are operating in "gap filler" mode.
        const int32_t _locationCount;
    };
}

ModbusTCPServer::ModbusTCPServer( TCPServer& server, ModbusTCPServer::AddressSpaceConfiguration addressSpace ) :
    _addressSpace( addressSpace ),
    _aduSendBuffer{},
    _aduReceiveBuffer{},
    _aduMaker( _aduReceiveBuffer, sizeof( _aduReceiveBuffer ) ),
    _dataSentHandler( this, &ModbusTCPServer::HandleDataSent ),
    _dataReceivedHandler( this, &ModbusTCPServer::HandleDataReceived ),
    _server( server )
{
    _server.Start( &_dataSentHandler, &_dataReceivedHandler );
}

void ModbusTCPServer::ClearDataItems()
{
    _data.Clear();
}

uint32_t ModbusTCPServer::ExceptionCount( ExceptionCode code ) const
{
    if ( const auto key = ExceptionCodeKey::Make( code );
         key.has_value() )
    {
        return _exceptionCounts[key.value()];
    }
    // We don't track this ExceptionCode, so return 0.
    _DEBUG_ASSERT_( false );
    return 0;
}

void ModbusTCPServer::HandleDataSent( const TCPSocket& remoteSocket, uint8_t* pdata, ErrorNo error )
{
    // PENDING: Once we have the complete solution to manage ADU buffers, this is where they will be Released.
    if ( pdata == &_aduSendBuffer[0] )
    {
        // This was our send buffer, so we can release it for use again.
        _aduSendBufferIsLocked = false;
    }
}

void ModbusTCPServer::HandleDataReceived( const TCPSocket& remoteSocket, uint8_t* pdata, uint32_t dataLength )
{
    ADU receivedADU;
    uint32_t nextADUIndex = 0;
    while ( dataLength > 0 )
    {
        if ( _aduMaker.TryMakeADU( pdata, dataLength, receivedADU, nextADUIndex ) )
        {
            ProcessADU( receivedADU, remoteSocket );
        }
        pdata += nextADUIndex;
        dataLength -= nextADUIndex;
    }
}

void ModbusTCPServer::ProcessADU( const ADU& adu, const TCPSocket& remoteSocket )
{
    const auto transactionID = adu.TransactionID();
    const auto function = adu.Function();
    const auto target = TargetTable( function );
    ExceptionCode exception = ExceptionCode::NoException;

    if ( target.has_value() )
    {
        // This function targets one of the Primary Tables:
        const auto table = target.value();
        switch ( function )
        {
            case FunctionCode::ReadCoils:
            case FunctionCode::ReadDiscreteInputs:
            {
                ReadRequest request( transactionID, function );
                const auto result = UnpackRequest( adu, request, table );
                if ( result.Exception == ExceptionCode::NoException )
                {
                    exception = HandleReadDiscreteRequest( request, *result.pDataItem, remoteSocket );
                }
                else
                {
                    exception = result.Exception;
                }
                break;
            }
            case FunctionCode::ReadHoldingRegisters:
            case FunctionCode::ReadInputRegisters:
            {
                ReadRequest request( transactionID, function );
                const auto result = UnpackRequest( adu, request, table );
                if ( result.Exception == ExceptionCode::NoException )
                {
                    exception = HandleReadRegisterRequest( request, *result.pDataItem, remoteSocket );
                }
                else
                {
                    exception = result.Exception;
                }
                break;
            }
            case FunctionCode::WriteMultipleRegisters:
            {
                WriteMultipleRegistersRequest request( transactionID, function );
                const auto result = UnpackRequest( adu, request, table );
                if ( result.Exception == ExceptionCode::NoException )
                {
                    exception = HandleWriteMultipleRequest( adu, request, *result.pDataItem, remoteSocket );
                }
                else
                {
                    exception = result.Exception;
                }
                break;
            }
            case FunctionCode::WriteMultipleCoils:
            {
                WriteMultipleCoilsRequest request( transactionID, function );
                const auto result = UnpackRequest( adu, request, table );
                if ( result.Exception == ExceptionCode::NoException )
                {
                    exception = HandleWriteMultipleRequest( adu, request, *result.pDataItem, remoteSocket );
                }
                else
                {
                    exception = result.Exception;
                }
                break;
            }
            default:
            {
                exception = ExceptionCode::IllegalFunction;
                break;
            }
        }
    }
    else
    {
        // Non-table targeting function. We don't currently implement any of these.
        exception = ExceptionCode::IllegalFunction;
    }

    // The code above either sends a response, or sets the exception code for us to handle here
    if ( exception != ExceptionCode::NoException )
    {
        if ( const auto key = ExceptionCodeKey::Make( exception );
             key.has_value() )
        {
            _exceptionCounts[key.value()]++;
        }

        if ( exception == ExceptionCode::IllegalFunction )
        {
            _lastIllegalFunction = function;

            Trace::WriteLineIf( _Trace, "%u ModbusTCPServer: Unsupported FunctionCode '%u'",
                                SystemTick::GetTickCount(),
                                function );
        }
        ExceptionResponse response( adu.TransactionID(), adu.Function(), exception );
        SendResponse( response, remoteSocket );
    }
}

ModbusTCPServer::UnpackResult ModbusTCPServer::UnpackRequest( const ADU& adu, Request& request, PrimaryTable table )
{
    if ( request.IsRead() )
    {
        _readRequestCounts[table]++;
    }
    else if ( request.IsWrite() )
    {
        _writeRequestCounts[table]++;
    }
    else
    {
        // This should never happen, as ProcessADU only calls this explicitly for Read and Write Requests.
        // Future implementations to handle Function Codes that are not in the current set of supported
        // Read or Write Requests will either need to use a different Unpack function, or extend this one to support the new functionality.
        _DEBUG_ASSERT_( false );
        return UnpackResult{ ExceptionCode::IllegalFunction };
    }

    bool unpacked = request.UnpackFromBytes( adu.EncodedPDU(), adu.EncodedPDULength() );
    if ( !unpacked || !request.IsValid() )
    {
        return UnpackResult{ ExceptionCode::IllegalDataValue };
    }

    const bool allowAllGaps = ( _addressSpace == AddressSpaceConfiguration::Contiguous );

    // PENDING: We currently have no configuration that allows leading and trailing gaps, but not the entire
    // span being a gap. However provision has been made for that to be added if needed here:
    const bool allowLeadingAndTrailingGaps = allowAllGaps;

    const bool allowInternalGaps =
        ( request.IsRead() && ( _addressSpace == AddressSpaceConfiguration::PermissiveReadsOnly ) ) ||
        ( _addressSpace == AddressSpaceConfiguration::Permissive ) ||
        ( _addressSpace == AddressSpaceConfiguration::Contiguous );



    auto* pfirstItem = _data.FindSpan( table, request.StartingAddress(), request.Quantity(),
                                       allowAllGaps, allowInternalGaps, allowLeadingAndTrailingGaps );

    if ( pfirstItem == nullptr )
    {
        // Couldn't create a valid span to fulfil the request
        return UnpackResult{ ExceptionCode::IllegalDataAddress };
    }

    return UnpackResult{ *pfirstItem };
}

ExceptionCode ModbusTCPServer::HandleReadDiscreteRequest( ReadRequest& request, DataItem& firstItem, const TCPSocket& remoteSocket )
{
    AddressShim shim( request.StartingAddress(), firstItem );
    ReadDiscreteResponse response( request.TransactionID(), request.Function(), shim.FirstDataItem(), request.Quantity() );
    SendResponse( response, remoteSocket );
    return ExceptionCode::NoException;
}

ExceptionCode ModbusTCPServer::HandleReadRegisterRequest( ReadRequest& request, DataItem& firstItem, const TCPSocket& remoteSocket )
{
    AddressShim shim( request.StartingAddress(), firstItem );
    ReadRegisterResponse response( request.TransactionID(), request.Function(), shim.FirstDataItem(), request.Quantity() );
    SendResponse( response, remoteSocket );
    return ExceptionCode::NoException;
}

ExceptionCode ModbusTCPServer::HandleWriteMultipleRequest( const ADU& adu, WriteMultipleRequest& request, DataItem& firstItem, const TCPSocket& remoteSocket )
{
    AddressShim shim( request.StartingAddress(), firstItem );
    request.SetFirstItem( &shim.FirstDataItem() );
    if ( request.Apply( adu.EncodedPDU(), adu.EncodedPDULength() ) )
    {
        WriteMultipleResponse response( request.TransactionID(), request.Function(),
                                        *request.FirstItem(), request.Quantity() );

        SendResponse( response, remoteSocket );
        return ExceptionCode::NoException;
    }
    // Apply shouldn't be able to fail here, we should have covered it all off already in UnpackRequest.
    _DEBUG_ASSERT_( false );
    return ExceptionCode::IllegalDataAddress;
}

void ModbusTCPServer::SendResponse( const PDU& pdu, const TCPSocket& remoteSocket )
{
    // PENDING: To allow a Server to deal with multiple concurrent requests,
    // implement a ADUBufferPool, Arena allocator, per-client mailboxes, or similar.
    // It would be nice to send a canned response here, but they do differ based on the Transaction ID and Function code,
    // so that's not possible. Instead, just rely on the Client timing out and retrying later.
    auto* pclient = _server.ConnectedClient( remoteSocket );
    if ( ( pclient != nullptr ) && !_aduSendBufferIsLocked )
    {
        _aduSendBufferIsLocked = true;
        // Initialise the ADU - this encodes the PDU into the ADUs buffer
        ADU adu;
        adu.Initialise( pdu, _UnitIdentifier, _aduSendBuffer, sizeof( _aduSendBuffer ) );

        // Send the ADUs buffer over TCP
        if ( pclient->Send( adu.EncodedADU(), adu.EncodedADULength() ) != ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%u ModbusTCPServer: Failed to send ADU", SystemTick::GetTickCount() );
        }
    }
}
