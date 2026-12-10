/// The ModbusTCPClient tests use a MockModbusTCPServer with an independent implementation of the protocol.
/// This is to avoid testing the Modbus Comms library only against itself.
/// Given that we think the library is correct and covered by those tests, as well as full integration testing and experience,
/// we create a functional MockRemoteModbusClient using the full library facilities to test the server.
///

#include <optional>
#include <stdint.h>
#include "HamRTime/Collections/Span.h"
#include "HamRTime/ErrorNo.h"
#include "HJDataUtilities/BigEndianPacker.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/TCPSocket.h"
#include "MockRemoteModbusClient.h"
#include "ModbusComms/ADU.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/Protocol.h"

using namespace HamJet::Comms::Modbus;

namespace
{
    // Unlike the DataMode's Find function that searches for overlaps, this skips to find the first DataItem with an address greater than or equal to the specified address.
    // This means that if the address matches a non-starting location of a DataItem, the resulting DataItem will be the one *after* that one.
    ClientDataItem* SkipUntil( ClientDataItem* pnext, DataItemAddress address )
    {
        while ( ( pnext != nullptr ) && ( pnext->Address() < address ) )
        {
            pnext = pnext->Next();
        }
        return pnext;
    }
}

MockModbusTCPClient::MockModbusTCPClient( HamJet::Comms::Internet::TCPSocket remoteSocket, uint16_t maximumRequestGap ) :
    _remoteSocket( remoteSocket ),
    _pclient( nullptr ),
    _maximumRequestGap( maximumRequestGap ),
    _aduMaker( _aduReceiveBuffer, sizeof( _aduReceiveBuffer ) ),
    _dataReceivedHandler( this, &MockModbusTCPClient::HandleDataReceived ),
    _dataSentHandler( this, &MockModbusTCPClient::HandleDataSent )
{
    if ( !Internet::TCPService::Exists() )
    {
        // Should never happen
        return;
    }

    auto& service = HamJet::Comms::Internet::TCPService::Instance();
    auto* pclient = service.CreateClient( _remoteSocket, &_dataSentHandler, &_dataReceivedHandler );
    // We expect fixtures using this mock to also use the ServerSideMockTCPService,
    // or otherwise ensure this client is actually a MockTCPClient.
    _pclient = static_cast<HamJet::Comms::Internet::MockTCPClient*>( pclient );
}

bool MockModbusTCPClient::IsConnected() const
{
    return ( _pclient != nullptr ) &&
        ( _pclient->ConnectionStatus() == HamJet::Comms::Internet::MockTCPClient::Status::Open );
}

uint32_t MockModbusTCPClient::SentReadRequestCount( PrimaryTable table ) const
{
    return _sentReadRequestCounts[table];
}

uint32_t MockModbusTCPClient::SentWriteRequestCount( PrimaryTable table ) const
{
    return _sentWriteRequestCounts[table];
}

bool MockModbusTCPClient::SendSingleRequest( FunctionCode function, DataItemAddress startAddress, uint16_t maximumCount )
{
    if ( const auto table = TargetTable( function );
         table.has_value() )
    {
        const auto next = SendSingleRequest( function, table.value(), startAddress, maximumCount );
        return next.has_value();
    }
    // Incorrect function code
    return false;
}

bool MockModbusTCPClient::SendMultipleRequests( FunctionCode function )
{
    if ( const auto table = TargetTable( function );
         table.has_value() )
    {
        if ( auto* pdataItem = _data.FirstItem( table.value() );
             pdataItem != nullptr )
        {
            DataItem* pnext = pdataItem;
            while ( pnext != nullptr )
            {
                const auto next = SendSingleRequest( function, table.value(), pnext->Address(),
                                                     Request::MaximumRequestQuantity( function ) );
                // In the Mock environment, at this point our response callback will have been called and the data processed already,
                // as part of the Send call. We don't need to wait for a response, and can simply loop until done.
                if ( next.has_value() )
                {
                    pnext = next.value();
                }
                else
                {
                    // The Read Request failed
                    return false;
                }
            }
            // We've reached the end of the table, so we're done
            return true;
        }
    }
    // Incorrect function code, or no data items in the table
    return false;
}

/// Some requests we haven't yet implemented in the Modbus Protocol.
/// This function allows sending these with convincing data, when we expect these to fail.
///
bool MockModbusTCPClient::SendRawRequest( FunctionCode function, HamJet::RTE::Collections::Span<const uint8_t*> pdu )
{
    _pendingRequest = PendingRequest{ function, _nextTransactionID, nullptr, 0, false };

    // Do the encoding! Copied and modified from ADU.cpp
    HamJet::Data::Utilities::BigEndianPacker packer( _aduSendBuffer, sizeof( _aduSendBuffer ) );

    packer.AddUInt16( _nextTransactionID++ );
    packer.AddUInt16( ADU::ModbusProtocolIdentifier );
    packer.AddUInt16( ADU::UnitIdentifierLength + ADU::FunctionCodeLength + pdu.Count() );
    packer.AddUInt8( _UnitID );

    packer.AddUInt8( (uint8_t)function );
    for ( uint8_t byte : pdu )
    {
        packer.AddUInt8( byte );
    }

    return ( _pclient->Send( _aduSendBuffer, packer.Size() ) == ErrorNo::ErrorOK );
}

std::optional<DataItem*> MockModbusTCPClient::SendSingleRequest( FunctionCode function, PrimaryTable table, DataItemAddress startAddress, uint16_t maximumCount )
{
    switch ( function )
    {
        case FunctionCode::ReadCoils:
        case FunctionCode::ReadDiscreteInputs:
        case FunctionCode::ReadHoldingRegisters:
        case FunctionCode::ReadInputRegisters:
            return SendSingleRequestImpl<ReadRequest>( function, table, startAddress, maximumCount, false );
        case FunctionCode::WriteSingleCoil:
            // PENDING: Implement
            // return SendSingleRequestImpl<WriteSingleCoilRequest>( ... );
            break;
        case FunctionCode::WriteSingleRegister:
            // PENDING: Implement
            // return SendSingleRequestImpl<WriteSingleRegisterRequest>( ...);
            break;
        case FunctionCode::WriteMultipleCoils:
            return SendSingleRequestImpl<WriteMultipleCoilsRequest>( function, table, startAddress, maximumCount, true );
        case FunctionCode::WriteMultipleRegisters:
            return SendSingleRequestImpl<WriteMultipleRegistersRequest>( function, table, startAddress, maximumCount, true );
        default:
            // Unsupported FunctionCode
            break;
    }
    return {};
}

template<typename RequestT>
std::optional<DataItem*> MockModbusTCPClient::SendSingleRequestImpl( FunctionCode function, PrimaryTable table, DataItemAddress startAddress, uint16_t maximumCount, bool isWrite )
{
    if ( !IsConnected() )
    {
        return {};
    }

    if ( auto* pdataItem = SkipUntil( _data.FirstItem( table ), startAddress );
         pdataItem != nullptr )
    {
        // Writes always have a request gap of 0, and stop if write isn't needed
        uint32_t maximumRequestGap = isWrite ? 0 : _maximumRequestGap;
        DataItem* pnext = nullptr;
        if ( maximumCount == 0 )
        {
            // Special handling for tests: don't call CountAddresses to avoid a well-intentioned DEBUG_ASSERT.
            // We do the same thing though: A count of 0 and advance to the next item regardless.
            _pendingRequest = PendingRequest{ function, _nextTransactionID, pdataItem, 0, isWrite };
            pnext = pdataItem->Next();
        }
        else
        {
            const auto result = _data.CountAddresses( *pdataItem, maximumCount, maximumRequestGap, isWrite );
            _pendingRequest = PendingRequest{ function, _nextTransactionID, pdataItem, result.Count, isWrite };
            pnext = result.pNext;
        }

        if ( isWrite )
        {
            _data.SignalWriteStarted( *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
        }

        RequestT request( _nextTransactionID++,
                          _pendingRequest.Function,
                          *_pendingRequest.pFirstItem,
                          _pendingRequest.AddressCount );

        ADU adu;
        adu.Initialise( request, _UnitID, _aduSendBuffer, sizeof( _aduSendBuffer ) );

        if ( _pclient->Send( adu.EncodedADU(), adu.EncodedADULength() ) != ErrorNo::ErrorOK )
        {
            return {};
        }

        if ( isWrite )
        {
            _sentWriteRequestCounts[table]++;
        }
        else
        {
            _sentReadRequestCounts[table]++;
        }
        return pnext;
    }

    // Not fitted address
    return {};
}

void MockModbusTCPClient::HandleDataReceived( const HamJet::Comms::Internet::TCPSocket& remoteSocket,
                                                 uint8_t* pdata, uint32_t dataLength )
{
    if ( ( _pclient == nullptr ) ||
         ( _pclient->RemoteSocket() != remoteSocket ) ||
         ( pdata == nullptr ) )
    {
        // Invalid arguments, or the callback has been called even though we didn't claim
        // a client which doesn't make sense.
        return;
    }

    ADU receivedADU;
    uint32_t nextADUIndex = 0;
    while ( dataLength > 0 )
    {
        if ( _aduMaker.TryMakeADU( pdata, dataLength, receivedADU, nextADUIndex ) )
        {
            ProcessADU( receivedADU );
        }
        pdata += nextADUIndex;
        dataLength -= nextADUIndex;
    }
}

void MockModbusTCPClient::ProcessADU( ADU& adu )
{
    if ( adu.TransactionID() != _pendingRequest.TransactionID )
    {
        ReceivedUnexpectedTransactionCount++;
    }
    else if ( adu.Function() == ExceptionFunctionCode( _pendingRequest.Function ) )
    {
        ExceptionResponse responsePDU( adu.TransactionID(), adu.Function() );
        responsePDU.UnpackFromBytes( adu.EncodedPDU(), adu.EncodedPDULength() );
        LastException = responsePDU.Exception();
        if ( _pendingRequest.IsWrite )
        {
            _data.SignalWriteFailed( *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
        }

        return;
    }
    else if ( ( _pendingRequest.Function == FunctionCode::Invalid ) ||
              ( _pendingRequest.Function != adu.Function() ) )
    {
        ReceivedUnexpectedFunctionCount++;
        return;
    }
    // else: a reply as expected:
    ReceivedExpectedADUCount++;

    switch ( adu.Function() )
    {
        case FunctionCode::ReadDiscreteInputs:
        case FunctionCode::ReadCoils:
        {
            ReadDiscreteResponse response( adu.TransactionID(), adu.Function(),
                                           *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
            if ( response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() ) )
            {
                response.Apply( adu.EncodedPDU(), adu.EncodedPDULength() );
            }
            else
            {
                LastInvalidReadDiscreteResponse.emplace( response );
            }
            break;
        }
        case FunctionCode::ReadHoldingRegisters:
        case FunctionCode::ReadInputRegisters:
        {
            ReadRegisterResponse response( adu.TransactionID(), adu.Function(),
                                           *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
            if ( response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() ) )
            {
                response.Apply( adu.EncodedPDU(), adu.EncodedPDULength() );
            }
            else
            {
                LastInvalidReadRegisterResponse.emplace( response );
            }
            break;
        }
        case FunctionCode::WriteMultipleRegisters:
        case FunctionCode::WriteMultipleCoils:
        {
            WriteMultipleResponse response( adu.TransactionID(), adu.Function(),
                                            *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
            if ( response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() ) )
            {
                _data.SignalWriteSucceeded( *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );
            }
            else
            {
                _data.SignalWriteFailed( *_pendingRequest.pFirstItem, _pendingRequest.AddressCount );

                LastInvalidWriteMultipleResponse.emplace( response );
            }
            break;
        }
        default:
        {
            // Not a function code that we mock yet.
            // Not counted as unexpected, this is a bug in the Mock Client here, not a test failure.
            break;
        }
    }
}