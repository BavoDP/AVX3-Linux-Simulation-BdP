/// Modbus TCP Client
///
///
/// Acts as a client to a remote Modbus server. DataItems are allocated
/// elsewhere and added to the client using the Add methods. Once polling is
/// started the client  automatically spins over the lists of data items and
/// reads them periodically from the server. Similarly, any data items that
/// need to be written are automatically written to the server at the next
/// opportunity, although the SetCoilWriteNeeded / SetRegisterWriteNeeded
/// methods must be called to let the client know that a write is pending.
///

#include <new>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Memory/Heap.h"

#include "HJTypes/Convert.h"
#include "HJDataUtilities/Convert.h"

#include "ModbusComms/ADU.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/ModbusManager.h"
#include "ModbusComms/ModbusTCPClient.h"

#include "HamRTime/Timing/SystemTick.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;

using HamJet::Types::HJTypes::TimeInterval;
using HamJet::RTE::Math::Max;
using HamJet::RTE::Math::SubtractOnlyToZero;
using HamJet::Types::HJTypes::IPv4Address;
using HamJet::Types::HJTypes::InternetPort;

ModbusTCPClientDiagnostics DefaultModbusTCPClientDiagnostics;

namespace
{
    constexpr uint32_t _InitialLastCycleRequestErrors = UINT32_MAX;
    constexpr uint32_t _CycleWorkTimeSampleCount = 32;
}

ModbusTCPClient* ModbusTCPClient::BuildModbusTCPClient( HamJet::RTE::Memory::Heap& heap,
                                                        IPv4Address address,
                                                        InternetPort port,
                                                        uint16_t maximumRequestGap,
                                                        uint16_t targetCycleTime )
{
    if ( ( address != IPv4Address::Invalid ) &&
         HamJet::Types::IsInRange( port ) )
    {
        // port is checked to be In-Range, which means it's guaranteed to fit within 16 bits here
        const TCPSocket socket { address, static_cast<uint16_t>( port.BaseValue() ) };
        auto pclient = new( heap ) ModbusTCPClient( socket, maximumRequestGap, targetCycleTime );
        _DEBUG_ASSERT_INFO_( pclient != nullptr, "MonitoredModbusInterface: Insufficient Heap" );
        return pclient;
    }
    return nullptr;
}

ModbusTCPClient::ModbusTCPClient( TCPSocket remoteSocket,
                                  uint16_t maximumReadRequestGap, uint16_t targetCycleTime ) :
    _remoteSocket( remoteSocket ),
    _maximumReadRequestGap( maximumReadRequestGap ),
    _targetCycleTime( targetCycleTime ),
    _data(),
    _state( State::NotPolling ),
    _writeNeeded( false ),
    _subsequentWriteCount( 0 ),
    _connectionLost( UINT8_MAX, _ConnectionLostIncrement ),
    _connectionIntermittent( _ConnectionIntermittentIncrement, _ConnectionIntermittentDecrement ),
    _communicationFault( _CommunicationFaultIncrement, _CommunicationFaultDecrement ),
    _lastException( ExceptionCode::NoException ),
    _cycleReadCountState( CycleReadCountState::Invalid ),
    _interReadDelay( _MinimumInterReadDelay ),
    _pnextRead( nullptr ), _pnextWrite( nullptr ),
    _currentTransactionID( 0 ), _retries( 0 ),
    _cycleReadCount( 0 ),
    _thisCycleRequestErrors( 0 ),
    _lastCycleRequestErrors( _InitialLastCycleRequestErrors ),
    _unexpectedADUs( 0 ),
    _exceptionCount( 0 ),
    _averageCycleWorkTime( _CycleWorkTimeSampleCount ),
    _aduSendBuffer{ 0 },
    _aduReceiveBuffer{ 0 },
    _ptcpClient( nullptr ),
    _aduMaker( _aduReceiveBuffer, sizeof( _aduReceiveBuffer ) ),
    _timer(),
    _readDelayTimer(),
    _dataSentHandler( this, &ModbusTCPClient::HandleDataSent ),
    _dataReceivedHandler( this, &ModbusTCPClient::HandleDataReceived )
{
    ModbusManager::Add( *this );
}

ModbusTCPClient::~ModbusTCPClient()
{
    if ( _ptcpClient != nullptr )
    {
        _ptcpClient->Abort();
    }
    ModbusManager::Remove( *this );
}

void ModbusTCPClient::Tick()
{
    if ( _state == State::GoingToReady || _state == State::FailedToClaimTCPClient )
    {
        // PENDING - This only fails if TCPService doesn't have enough memory to
        // allocate a new TCPClient (from it's built in pool). It would be much
        // better if all users of TCPClients allocated memory themselves so that
        // there is always enough, but this is tricky because the size of TCPClient
        // is implementation dependent.
        if ( _ptcpClient == nullptr )
        {
            _ptcpClient = TCPService::Instance().CreateClient( _remoteSocket, &_dataSentHandler, &_dataReceivedHandler );
        }

        if ( _ptcpClient == nullptr )
        {
            // We failed to claim a TCP Client, which probably means there are none available from the pool
            // We'll try again next Tick - someone may have freed one in the meantime
            // Note that this can happen in practice - following a hot re-binding we destroy all the ModbusTCPClients
            // then build new ones, but until the TCPService has been ticked the old clients won't be released
            // back to the pool.
            _state = State::FailedToClaimTCPClient;
        }
        else
        {
            _state = State::Ready;
            // Apply a pseudo-random delay of up to a second to the first poll to avoid all clients polling
            // at the same time. We use the GlobalRandom instance which means that the delays will be
            // the same across power cycles, but unique to each client instance (unless we get really unlucky with the seed),
            // and will also be different following a rebinding.
            uint32_t delay = HamJet::RTE::Math::GlobalRandom.Next( MaximumStartDelay );
            _timer.Start( delay );
        }
    }
    if ( _timer.IsExpired() )
    {
        HandleTimerExpiry();
    }
}

void ModbusTCPClient::UpdateLeakyBuckets()
{
    // Update the leaky buckets for connection lost and intermittent connection
    // The buckets are updated based on the number of successful and failed sends,
    // so we only update them if we have sent something since last time.
    // Note that we do this here rather than at the time of detecting a succesful send/failure
    // because the send rate can vary between clients - from once per second to once per 50 ms -
    // so updating the buckets on a regular basis helps us keep similar fault / detection times.
    // We could update the buckets at teh end of the read cycle, but in the case of a total
    // loss of comms it may take a very long time to get through a cycle.
    if ( _thisSecondSendErrors != 0 || _thisSecondSuccessfulSends != 0 )
    {
        Trace::WriteLineIf( _Debug && _ptcpClient != nullptr && _ptcpClient->RemoteSocket().Port == 30000,
            "%u | errors=%u sends=%u | ConnectionLost faulty=%u increment=%u | ConnectionIntermittent faulty=%u increment=%u",
            SystemTick::GetTickCount(), _thisSecondSendErrors, _thisSecondSuccessfulSends,
            (uint32_t)_connectionLost.IsFaulty(), _thisSecondSuccessfulSends == 0 ? 1 : 0,
            (uint32_t)_connectionIntermittent.IsFaulty(), _connectionLost.IsFaulty() ? 99 : _thisSecondSendErrors > 0 ? 1 : 0 );

        // We increment "connection lost" if we failed to send _anything_.
        _connectionLost.Update( _thisSecondSuccessfulSends == 0 );

        // We update "connection intermittent" if we had any send errors,
        // but only if we have not already detected a total loss of connection.
        // We essentially pause the intermittent connection bucket during a total loss,
        // because in the case of an intermittent connection we may inevitably sometimes detect the connection as lost,
        // and we don't want to totally clear all faults on recovery.
        // PENDING - This approach does mean that at high levels of packet loss, the reported fault may
        // toggle between ConnectionLost and ConnectionIntermittent. This currently doesn't matter because
        // they both map to the same alarm so it won't cause alarm re-triggering, but if we implemented separate
        // "Connection Lost" and "Connection Intermittent" alarms/we'd need to do something different here.
        // One option would be to delay reporting "Connection Lost" if "Connection Intermittent" is already active
        // - in that case I think it would be OK to mask for something like 30s to be really sure the connection is lost.
        // Note that there are a bunch of alarms on loss of functionality that generally trigger before these faults - the "Connection Lost" and "Connection Intermittent"
        // alarms are more about reporting _why_ something is wrong, not alerting the skipper that something is wrong in teh first place.
        if ( !_connectionLost.IsFaulty() )
        {
            _connectionIntermittent.Update( _thisSecondSendErrors > 0 );
        }
    }
    // else we didn't try to send anything, so don't touch the bucket

    _thisSecondSendErrors = 0;
    _thisSecondSuccessfulSends = 0;
}

void ModbusTCPClient::ClearDataItems()
{
    // First, stop Polling. This clears out all in-flight references to the Data Items in the tables.
    _timer.Stop();
    _state = State::NotPolling;
    // If we don't also clear out these, we will end up in an inconsistent state when we start polling again
    _pendingOperation.Destroy();
    _pnextWrite = nullptr;
    _pnextRead = nullptr;

    // Then, we need to clear out all Data Items from all Tables:
    _data.Clear();

    // Finally, we need to reset any state that would result in inconsistencies due to this operation.
    // We want this to *almost* match the state just after construction, but without closing the TCP
    // connection, introducing any issues (such as strange jumps from the server's point of view),
    // or losing any diagnostics we don't need to. The goal is just to be able to re-add the Data Items
    // with the least observable impact.
    _writeNeeded = false;
    _cycleReadCountState = CycleReadCountState::Invalid;
    _cycleReadCount = 0;
    _subsequentWriteCount = 0;
    _interReadDelay = _MinimumInterReadDelay;
    _thisCycleRequestErrors = 0;
    _lastCycleRequestErrors = _InitialLastCycleRequestErrors;
    _retries = 0;
    _averageCycleWorkTime.Reset();

    _readDelayTimer.Stop();

    // There is a potential that the ADU has an incomplete frame, but then we stop trying to make ADUs so it remains incomplete,
    // and then the next time we get data it will attempt to use it to complete the old ADU.
    // The result of this would just be the ADUMaker rejecting the first packet of new data and resetting itself.
    // In reality, I think our ADUs always fit inside one TCP frame so this probably never happen,
    // but to be on the safe side, reset the ADUMaker anyway.
    _aduMaker.Clear();

    // BUT we are still talking to the same actual Modbus Server, and we still exist with the same configuration, so don't reset:
    // Config: This doesn't want or need to change.
    //     _remoteSocket
    //     _maximumReadRequestGap
    //     _targetCycleTime
    //     _useHoldingRegistersForReadOnly
    // Client State:
    //     _currentTransactionID: this is only used to generate the next transaction ID, so from the server's point of view,
    //                            we don't want or need to introduce a discontinuity.
    // Diagnostics/Faults to do with the Server/Client connection:
    //     _connectionFault
    //     _lastException
    //     _unexpectedADUs
    //     _exceptionCount
    // Comms with Server: The buffers would be dangerous to clear as there may be data in-flight, and we don't want to reset this anyway.
    //                    Not closing the TCP connection is the major motivation for this function to exist, over just re-constructing.
    //     _aduSendBuffer
    //     _aduReceiveBuffer
    //     _ptcpClient
    // Callback handlers: These are unchanged
    //     _dataReceivedHandler
    //     _dataSentHandler

    // Even after all this, the TCPClient may be holding on to some now obsolete operation ADUs,
    // or may soon receive an unexpected ADU from the Server. For the former, let the TCP Client
    // keep doing what it was doing. The end result no matter where the obsolete ADUs are coming from
    // is the same: we will see them, but as we have no pending operation it won't count towards the
    // "unexpected ADU" counter.

    // Do not re-start Polling, even if we were polling before.
    // Polling with an empty table is an invalid operation.
    // The caller must first populate this client, then resume polling.
}

void ModbusTCPClient::StartPolling()
{
    if ( _state == State::NotPolling )
    {
        _state = State::GoingToReady;
    }
}

uint32_t ModbusTCPClient::ServerIPAddress() const
{
    return HamJet::Types::HJTypes::Convert::IPv4AddressToUInt32( _remoteSocket.Address );
}

uint16_t ModbusTCPClient::ServerPort() const
{
    return _remoteSocket.Port;
}

void ModbusTCPClient::AddDataItem( ClientDataItem& input )
{
    if ( _data.AddDataItem( input ) )
    {
        // We've added registers, so any previous read count is invalid
        _cycleReadCountState = CycleReadCountState::Invalid;
    }
}

void ModbusTCPClient::HandleTimerExpiry()
{
    switch ( _state )
    {
    case State::Ready:
        StartNextTransaction();
        break;
    case State::Sending:
        _thisSecondSendErrors++;
        RetrySend();
        break;
    case State::RetrySend:
        // We have already handled a connection failure to Retry, don't double-count
        RetrySend();
        break;
    case State::AwaitingResponse:
        HandleRequestTimeout();
        break;
    case State::GoingToReady:
    case State::NotPolling:
    default:
        _DEBUG_ASSERT_( false );
        _timer.Stop();
        break;
    }
}

void ModbusTCPClient::HandleRequestTimeout()
{
    // Don't count this as a connection fault because we succesfully
    // sent to the server so the connection must be working at some level
    // If the retires all fail we'll count this as a request failure (communications fault)
    if ( !_pendingOperation.Exists() )
    {
        // If we get here it must be due to a bug with this class
        // But go to Ready and try and continue anyway
        _state = State::Ready;
        _DEBUG_ASSERT_( true );
        return;
    }
    if ( _retries <= _RetryRequestCount )
    {
        _retries++;
        SendPendingOperation();
    }
    else
    {
        HandleRequestFailure( true );
    }
}

void ModbusTCPClient::HandleSendFailure()
{
    // If sends fail we just keep on trying forever, although with a fairly
    // long delay between sends if we have detected a total loss. Reason for sends failing could be:
    //   * Lack of TCP/IP stack resources
    //   * Remote host offline or cable unplugged
    // There is no point in moving on to the next item as there's no reason to
    // believe we'd be able to send that either
    _thisSecondSendErrors++;
    _state = State::RetrySend;
    auto retrySendDelay = _connectionLost.IsFaulty() ? _RateLimitedRetrySendDelay : _RetrySendDelay;
    _timer.Start( retrySendDelay );
}

void ModbusTCPClient::HandleRequestFailure( bool timedOut )
{
    // Give up and try the next item ASAP.
    _thisCycleRequestErrors++;
    _state = State::Ready;

    if ( _pendingOperation.Exists() )
    {
        const auto& operation = _pendingOperation.Get();
        if ( operation.IsWrite() )
        {
            // All DataItems here are ClientDataItems, so this cast is safe:
            if ( ClientDataItem* pitem = static_cast<ClientDataItem*>( operation.FirstItem() );
                 pitem != nullptr )
            {
                _data.SignalWriteFailed( *pitem, operation.Quantity() );
            }
        }
        else if ( operation.IsRead() )
        {
            if ( !timedOut )
            {
                _readDelayTimer.Start( _interReadDelay );
            }
            // else: we've already delayed long enough attempting to read this item.
            // Assuming exhausting all retries takes longer than a usual request + inter read delay, don't delay further.
        }
        else
        {
            // Unexpected function
            _DEBUG_ASSERT_( false );
        }
    }

    _pendingOperation.Destroy();

    _timer.Start( 0 );
}

void ModbusTCPClient::HandleRequestSuccess()
{
    _state = State::Ready;

    if ( _pendingOperation.Exists() && _pendingOperation.Get().IsRead() )
    {
        _readDelayTimer.Start( _interReadDelay );
    }

    _pendingOperation.Destroy();

    _timer.Start( 0 );
}

void ModbusTCPClient::StartNextTransaction()
{
    bool readNeeded = !_readDelayTimer.IsActive();
    bool doWrite = _writeNeeded && ( ( _subsequentWriteCount < _MaxSubsequentWrites ) || !readNeeded );
    if ( doWrite )
    {
        _subsequentWriteCount++;
        StartNextWrite();
    }
    else if ( readNeeded )
    {
        _subsequentWriteCount = 0;
        StartNextRead();
    }
    // else nothing to do...
}

void ModbusTCPClient::StartNextRead()
{
    if ( _pendingOperation.Exists() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    if ( _pnextRead == nullptr )
    {
        _pnextRead = FirstItemOfNextReadTable( PrimaryTable::First );
    }

    if ( _cycleReadCountState == CycleReadCountState::Updating )
    {
        _cycleReadCount++;
    }

    if ( ( _pnextRead == nullptr ) || ( _ptcpClient == nullptr ) )
    {
        // If it's still nullptr there are NO data items in ANY table
        // This is probably a bug. Go to error as we're unlikely to recover from this
        _DEBUG_ASSERT_( false );
        _state = State::InternalError;
        return;
    }

    // Create Request PDU
    // Request PDU doesn't hold any data, just a pointer to a DataItem and
    // the number of registers to read
    FunctionCode code = FunctionCode::Invalid;
    switch ( _pnextRead->Table() )
    {
    case PrimaryTable::DiscreteInput:
        code = FunctionCode::ReadDiscreteInputs;
        break;
    case PrimaryTable::Coil:
        code = FunctionCode::ReadCoils;
        break;
    case PrimaryTable::HoldingRegister:
        code = FunctionCode::ReadHoldingRegisters;
        break;
    case PrimaryTable::InputRegister:
        code = FunctionCode::ReadInputRegisters;
        break;
    default:
        _DEBUG_ASSERT_( false );
        break;
    }

    auto [readCount, pnext] = _data.CountAddresses( *_pnextRead, Request::MaximumRequestQuantity( code ), _maximumReadRequestGap, false );
    _DEBUG_ASSERT_( readCount != 0 );

    if ( pnext == nullptr )
    {
        pnext = FirstItemOfNextReadTable( _pnextRead->Table() );
    }

    bool success = false;
    if ( code != FunctionCode::Invalid )
    {
        success = CreateReadRequest( code, *_pnextRead, readCount );
    }

    if ( !success )
    {
        // Failed - already sending?
        // Shouldn't really happen, so don't update _pnextRead and try again later
        _DEBUG_ASSERT_( false );
    }
    else
    {
        _retries = 0;
        SendPendingOperation();
        _pnextRead = pnext;
    }
}

bool ModbusTCPClient::CreateReadRequest( FunctionCode function, ClientDataItem& item, uint32_t count )
{
    if ( _pendingOperation.Exists() )
    {
        // Operation already pending
        return false;
    }
    _pendingOperation.Emplace<ReadRequest>( NextTransactionID(), function, item, count );
    return true;
}

void ModbusTCPClient::StartNextWrite()
{
    if ( (_pnextWrite == nullptr ) || ( _ptcpClient == nullptr ) || (!_writeNeeded) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    // Write returns the next data item in the table after the last one written
    _pnextWrite = Write( *_pnextWrite );
    // Call update next write to find the next data item that needs written,
    // if it exists, and set the write flag accordingly
    UpdateNextWrite();
}

ClientDataItem* ModbusTCPClient::Write( ClientDataItem& item )
{
    if ( _ptcpClient == nullptr )
    {
        _DEBUG_ASSERT_( false );
        // Shouldn't get here, but if we do the next Tick should create a client

        return &item;
    }

    // Create Request PDU
    // Request PDU doesn't hold any data, just a pointer to a DataItem and
    // the number of registers to read
    FunctionCode code = FunctionCode::Invalid;
    switch ( item.Table() )
    {
    case PrimaryTable::Coil:
        code = FunctionCode::WriteMultipleCoils;
        break;
    case PrimaryTable::HoldingRegister:
        code = FunctionCode::WriteMultipleRegisters;
        break;
    case PrimaryTable::DiscreteInput:
    case PrimaryTable::InputRegister:
    default:
        _DEBUG_ASSERT_( false );
        break;
    }

    // Writes are always contiguous, so the maximumGap is always 0 and we stop as soon as an item doesn't need a write.
    auto [writeCount, pnext] = _data.CountAddresses( item, Request::MaximumRequestQuantity( code ), 0, true );
    _DEBUG_ASSERT_( writeCount != 0 );
    if ( pnext == nullptr )
    {
        pnext = FirstItemOfNextWriteTable( item.Table() );
    }

    bool success = false;
    if ( code != FunctionCode::Invalid )
    {
        success = CreateWriteRequest( code, item, writeCount );
    }

    if ( !success )
    {
        // Failed - already sending?
        // Shouldn't really happen, so return a pointer to the same item and try again later
        pnext = &item;
        _DEBUG_ASSERT_( false );
        Trace::WriteLineIf( _Debug, "%u ModbusTCPClient: Failed create write request", HamJet::RTE::Timing::SystemTick::GetTickCount() );
    }
    else
    {
        _retries = 0;
        _data.SignalWriteStarted( item, writeCount );
        Trace::WriteLineIf( _Debug, "%u ModbusTCPClient: Created write request: firstReg=%u, count=%u",
                            HamJet::RTE::Timing::SystemTick::GetTickCount(), (uint32_t)item.Address(), (uint32_t) writeCount );
        SendPendingOperation();
    }

    // Return pointer to the next item to read, or nullptr if we're at the end of the list
    // Need to do it like this as we may have read multiples registers
    return pnext;
}

bool ModbusTCPClient::CreateWriteRequest( FunctionCode function, ClientDataItem& item, uint32_t count )
{
    if ( _pendingOperation.Exists() )
    {
        // Operation already pending
        return false;
    }
    // PENDING: WriteSingleCoil/Register if count is 1?
    if ( item.Table() == PrimaryTable::Coil )
    {
        _pendingOperation.Emplace<WriteMultipleCoilsRequest>( NextTransactionID(), function, item, count );
    }
    else
    {
        _pendingOperation.Emplace<WriteMultipleRegistersRequest>( NextTransactionID(), function, item, count );
    }
    return true;
}

ClientDataItem* ModbusTCPClient::FirstItemOfNextReadTable( PrimaryTable lastTable )
{
    // Find the next table that has DataItems
    for ( uint32_t i = 1; i <= DataModel::TableCount; i++ )
    {
        PrimaryTable table = (PrimaryTable)( ( (uint32_t)lastTable + i ) % DataModel::TableCount );

        if ( table == PrimaryTable::First )
        {
            // Note - don't check UnexpectedADUs or ExceptionCount here as otherwise communication faults latch and never heal.
            _communicationFault.Update( _thisCycleRequestErrors > 0 );
            _lastCycleRequestErrors = _thisCycleRequestErrors;
            _thisCycleRequestErrors = 0;

            _cycleTimeDiagnostic.Stop();
            _cycleTimeDiagnostic.Start();

            if ( _cycleReadCountState == CycleReadCountState::Updating )
            {
                // We've gone round a full cycle of counting
                // reads, so the read count is now valid and we can stop counting
                _cycleReadCountState = CycleReadCountState::Valid;
            }
            else if ( _cycleReadCountState == CycleReadCountState::Invalid )
            {
                // The read count is invalid. For the next cycle we'll count
                // how many reads it takes to read the whole server
                _cycleReadCountState = CycleReadCountState::Updating;
                _cycleReadCount = 0;
            }
            // else nothing to do - we handle Valid below as the state may have just changed

            if ( _cycleReadCountState == CycleReadCountState::Valid )
            {
                if ( _cycleReadCount > 0 )
                {
                    // Determine how much delay time we need to add to achieve the target cycle time, by attempting to
                    // determine the amount of actual work time involved in a cycle (subtracting the delays).
                    //
                    // Because we don't add the interReadDelay between reads that fail due to timeouts,
                    // if we ever go through a cycle with read failures that occur faster than the interReadDelay,
                    // the total cycle time could actually be less than the theoretical delay time.
                    // In that case, don't allow this to underflow and pollute the average with a high value.
                    uint16_t cycleTimeWithoutDelay = SubtractOnlyToZero<uint16_t>( _cycleTimeDiagnostic.CurrentValue(),
                                                                                   _interReadDelay * _cycleReadCount );
                    _averageCycleWorkTime.Add( cycleTimeWithoutDelay );


                    if ( _averageCycleWorkTime.Value() >= _targetCycleTime )
                    {
                        // Too slow even without delay - use the minimum delay
                        _interReadDelay = _MinimumInterReadDelay;
                    }
                    else
                    {
                        static_assert( TimeInterval::Scale == 1000, "Assignment assumes base value of TimeInterval is ms" );
                        _interReadDelay = Max( (uint16_t)( ( _targetCycleTime - _averageCycleWorkTime.Value() ) / _cycleReadCount ),
                                               _MinimumInterReadDelay );
                    }

                    Trace::WriteLineIf( _Debug, "ModbusTCPClient Port %u ReadCount %u CycleWorkTime %u InterReadDelay %u",
                                      (uint32_t) _remoteSocket.Port, (uint32_t) _cycleReadCount,
                                        (uint32_t)_averageCycleWorkTime.Value(),
                                      _interReadDelay );
                }
                else
                {
                    // Shouldn't happen - either a bug or we've been configured with zero registers
                    _DEBUG_ASSERT_( false );
                    _interReadDelay = _targetCycleTime;
                }
            }

        }

        if ( auto* pnext = _data.FirstItem( table );
             pnext != nullptr )
        {
            return pnext;
        }
    }

    return nullptr;
}

void ModbusTCPClient::SetWriteNeeded()
{
    if ( !_writeNeeded )
    {
        UpdateNextWrite();
    }
}

void ModbusTCPClient::UpdateNextWrite()
{
    if ( _pnextWrite == nullptr )
    {
        _pnextWrite = FirstItemOfNextWriteTable( PrimaryTable::Coil );
    }
    if ( _pnextWrite == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    _DEBUG_ASSERT_( ( _pnextWrite->Table() == PrimaryTable::Coil ) || ( _pnextWrite->Table() == PrimaryTable::HoldingRegister ) );

    // Find the next data item that needs to be written
    // _pnextWrite indicates the point in the table that we should *start* looking
    // for writes (to ensure fair round-robin scheduling), but the next item that actually needs
    // writing may be *before* that, so if needed we may need to go back to the start
    ClientDataItem* pitem = _pnextWrite;
    ClientDataItem* ptoWrite = nullptr;
    bool looped = false;
    while ( ( ptoWrite == nullptr ) && !looped )
    {
        if ( pitem->WriteNeeded() )
        {
            ptoWrite = pitem;
        }
        else
        {
            if ( pitem->Next() == nullptr )
            {
                pitem = FirstItemOfNextWriteTable( pitem->Table() );
            }
            else
            {
                pitem = pitem->Next();
            }
            if ( pitem == _pnextWrite )
            {
                looped = true;
            }
        }
    }
    _writeNeeded = ( !looped );
    _pnextWrite = pitem;
}

ClientDataItem* ModbusTCPClient::FirstItemOfNextWriteTable( PrimaryTable currentTable )
{
    // If the other writeable table has items, switch to that
    // otherwise just remain with the same table
    if ( currentTable == PrimaryTable::Coil )
    {
        if ( _data.FirstItem( PrimaryTable::HoldingRegister ) != nullptr )
        {
            currentTable = PrimaryTable::HoldingRegister;
        }
    }
    else
    {
        if ( _data.FirstItem( PrimaryTable::Coil ) != nullptr )
        {
            currentTable = PrimaryTable::Coil;
        }
    }
    return _data.FirstItem( currentTable );
}

void ModbusTCPClient::RetrySend()
{
    if ( !_pendingOperation.Exists() )
    {
        // If we get here it must be due to a bug with this class
        // But go to Ready and try and continue anyway
        _state = State::Ready;
        _DEBUG_ASSERT_( true );
        return;
    }
    SendPendingOperation();
}

void ModbusTCPClient::SendPendingOperation()
{
    // Initialise the ADU - this encodes the PDU into the ADUs buffer
    ADU adu;
    adu.Initialise( _pendingOperation.Get(), _UnitIdentifier, _aduSendBuffer, sizeof( _aduSendBuffer ) );

    // Send the ADUs buffer over TCP
    if ( _ptcpClient->Send( adu.EncodedADU(), adu.EncodedADULength() ) != ErrorOK )
    {
        HandleSendFailure();
        Trace::WriteLineIf( _Debug, "%u ModbusTCPClient: Failed to send ADU", HamJet::RTE::Timing::SystemTick::GetTickCount() );
    }
    else
    {
        // The send may have completed straight away as part of a callback
        // triggered by us calling Send... in which case we'll have set the state
        // to AwaitingResponse
        if ( _state != State::AwaitingResponse )
        {
            _state = State::Sending;
        }
        _timer.Start( _SendTimeout );
    }
}
void ModbusTCPClient::HandleDataSent( const TCPSocket& remoteSocket, uint8_t* pdata, ErrorNo error )
{
    if ( !_pendingOperation.Exists() )
    {
        // This could occur if the data was delayed in sending for a really long time
        // and we timed out the pending operation.
        // Just ignore and continue
        return;
    }

    if ( error == ErrorOK )
    {
        _thisSecondSuccessfulSends++;
        _timer.Start( _ResponseTimeout );
        _state = State::AwaitingResponse;
    }
    else
    {
        HandleSendFailure();
    }
}

void ModbusTCPClient::HandleDataReceived( const TCPSocket& remoteSocket, uint8_t* pdata, uint32_t dataLength )
{
    if ( ( _ptcpClient == nullptr ) ||
         ( _ptcpClient->RemoteSocket() != remoteSocket ) ||
         ( pdata == nullptr ) )
    {
        // Invalid arguments, or the callback has been called even though we didn't claim
        // a client which doesn't make sense.
        _DEBUG_ASSERT_( false );
        return;
    }

    ADU receivedADU;
    uint32_t nextADUIndex = 0;
    while ( dataLength > 0 )
    {
        // This check must be inside the loop because if the response is complete, `ProcessADU()`
        // will clear the pending operation and the State, and this may happen before we've consumed all the data.
        if ( ( !_pendingOperation.Exists() ) || ( _state != State::AwaitingResponse ) )
        {
            // Not expecting an ADU right now (or anymore): this doesn't count as an "unexpected ADU":
            // that's only when we get something different to what we were expecting.
            return;
        }

        if ( _aduMaker.TryMakeADU( pdata, dataLength, receivedADU, nextADUIndex ) )
        {
            // Guaranteed _pendingOperation.Exists() by early return above
            ProcessADU( receivedADU, _pendingOperation.Get() );
        }
        pdata += nextADUIndex;
        dataLength -= nextADUIndex;
    }
}

void ModbusTCPClient::ProcessADU( ADU& adu, const Request& expected )
{
    if ( adu.TransactionID() != expected.TransactionID() )
    {
        // Unexpected ADU!
        // If a request is in progress wait until the timeout to see if we get the expected ADU
        _unexpectedADUs++;
        Trace::WriteLine( "Unexpected ADU - transaction ID %d, function code %d", adu.TransactionID(), adu.Function() );
        return;
    }
    if ( adu.Function() == expected.Function() )
    {
        ProcessRequestResponse( adu );
    }
    else if ( adu.Function() == ExceptionFunctionCode( expected.Function() ) )
    {
        ExceptionResponse responsePDU( adu.TransactionID(), adu.Function() );
        responsePDU.UnpackFromBytes( adu.EncodedPDU(), adu.EncodedPDULength() );
        // Failed. Store exception and carry on
        _lastException = responsePDU.Exception();
        _exceptionCount++;
        HandleRequestFailure( false );
    }
    else
    {
        // Unexpected Function Code!
        HandleRequestFailure( false );
    }
}
void ModbusTCPClient::ProcessRequestResponse( ADU& adu )
{
    if ( !_pendingOperation.Exists() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    bool success = false;

    switch ( adu.Function() )
    {
    case FunctionCode::ReadDiscreteInputs:
    case FunctionCode::ReadCoils:
    {
        // PENDING - we already checked that the function code of
        // _ppendingOperation matches the ADU function code, so this cast
        // should always be valid, but it would be safer to implement a
        // specialisation of Builder with a "Cast" method to ensure safety
        // based on function code
        auto& request = static_cast<ReadRequest&>( _pendingOperation.Get() );
        ReadDiscreteResponse response( adu.TransactionID(), adu.Function(), *request.FirstItem(), request.Quantity() );
        success = response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() );
        if ( success )
        {
             response.Apply( adu.EncodedPDU(), adu.EncodedPDULength() );
        }
        break;
    }
    case FunctionCode::ReadHoldingRegisters:
    case FunctionCode::ReadInputRegisters:
    {
        // PENDING - we already checked that the function code of _ppendingOperation
        // matches the ADU function code, so this cast should always be valid, but it
        // would be safer to implement a "Caster" utility to ensure safety based on
        // function code
        auto& request = static_cast<ReadRequest&>( _pendingOperation.Get() );
        ReadRegisterResponse response( adu.TransactionID(), adu.Function(), *request.FirstItem(), request.Quantity() );
        success = response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() );
        if ( success )
        {
            response.Apply( adu.EncodedPDU(), adu.EncodedPDULength() );
        }
        break;
    }
    case FunctionCode::WriteMultipleRegisters:
    case FunctionCode::WriteMultipleCoils:
    {
        // PENDING - we already checked that the function code of _ppendingOperation
        // matches the ADU function code, so this cast should always be valid, but it
        // would be safer to implement a "Caster" utility to ensure safety based on
        // function code
        auto& request = static_cast<WriteMultipleRequest&>( _pendingOperation.Get() );
        // All DataItems here are ClientDataItems, so this cast is safe:
        auto& firstItem = static_cast<ClientDataItem&>( *request.FirstItem() );

        WriteMultipleResponse response( adu.TransactionID(), adu.Function(), firstItem, request.Quantity() );
        success = response.IsValid( adu.EncodedPDU(), adu.EncodedPDULength() );
        // If the write request failed, schedule for retrying
        // PENDING - currently there's no retry limit on failed writes, so one
        // failing write will jam the entire client. This may not be the ideal
        // fault response, but if one write is failing the whole system is
        // likely compromised so it doesn't matter.
        if ( !success )
        {
            _data.SignalWriteFailed( firstItem, request.Quantity() );

            Trace::WriteLineIf( _Debug, "%u ModbusTCPClient: Write failed",
                                HamJet::RTE::Timing::SystemTick::GetTickCount() );
            // No need to call UpdateNextWrite if _writeNeeded is true as that
            // means a write is already scheduled
            if ( !_writeNeeded )
            {
                UpdateNextWrite();
            }
        }
        else
        {
            _data.SignalWriteSucceeded( firstItem, request.Quantity() );

            Trace::WriteLineIf( _Debug, "%u ModbusTCPClient: Write succeeded",
                                HamJet::RTE::Timing::SystemTick::GetTickCount() );
        }
        break;
    }
    default:
    {
        // Not a function code that we support!
        // Leave success at false
        break;
    }
    }

    if ( success )
    {
        HandleRequestSuccess();
    }
    else
    {
        HandleRequestFailure( false );
    }
}

TransactionIdentifier ModbusTCPClient::NextTransactionID()
{
    return ++( _currentTransactionID );
}

