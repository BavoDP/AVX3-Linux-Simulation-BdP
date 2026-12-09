/// Modbus TCP Client
///
/// Acts as a client to a remote Modbus server. DataItems are allocated
/// elsewhere and added to the client using the Add methods. Once polling is
/// started the client  automatically spins over the lists of data items and
/// reads them periodically from the server. Similarly, any data items that
/// need to be written are automatically written to the server at the next
/// opportunity, although the SetCoilWriteNeeded / SetRegisterWriteNeeded
/// methods must be called to let the client know that a write is pending.
///
#pragma once

#include <stdint.h>
#include <algorithm>

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Memory/Heap.h"

#include "HJDataUtilities/Builder.h"
#include "HJDataUtilities/Convert.h"

#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPService.h"

#include "ModbusComms/ADU.h"
#include "ModbusComms/ADUMaker.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/ModbusTCPClientDiagnostics.h"
#include "ModbusComms/Protocol.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/DataModel.h"

class TestModbusTCPClient;

namespace HamJet::Comms::Modbus
{

class ModbusTCPClient : public ModbusTCPClientDiagnostics, public HamJet::RTE::Collections::SinglyLinkedListNode
{
public:

    // Factory function for constructing a ModbusTCPClient on the specified Heap. Can return nullptr if the Heap is full
    // or the other parameters are invalid.
    static ModbusTCPClient* BuildModbusTCPClient( HamJet::RTE::Memory::Heap& heap,
                                                  HamJet::Types::HJTypes::IPv4Address address,
                                                  HamJet::Types::HJTypes::InternetPort port,
                                                  uint16_t maximumRequestGap,
                                                  uint16_t targetCycleTime );

    /// Create a client for a server at the given socket
    ///
    /// @param remoteSocket       The remote socket to connect to
    /// @param maximumRequestGap  The client will attempt to bunch reads & writes into
    ///                           Read / Write Multiple requests. This parameter specifies
    ///                           the maximum gap of"undefined" addresses may be included in
    ///                           the request. Some servers permit this, but others will return
    ///                           an exception if an undefined address is requested - in this case
    ///                           set maximumRequestGap = 0
    /// @param targetCycleTime    The target cycle time for this client in ms. The client will attempt to
    ///                           apply delays between each read to achieve this cycle time.
    ///                           The target cycle time may not always be achievable (e.g. if it takes longer
    ///                           to read all the registers than the target cycle time). Currently there is no
    ///                           fault raised if the target cycle time cannot be met.
    ///
    ///
    ModbusTCPClient( HamJet::Comms::Internet::TCPSocket remoteSocket,
                     uint16_t maximumRequestGap,
                     uint16_t targetCycleTime );

    /// Destructor
    ///
    ~ModbusTCPClient();

    // Not copyable or movable: the former because we need unique ownership over the TCPClient,
    // the latter because it's a lot of boilerplate to implement (and would still be a lot to copy),
    // and we can work around it by using a Heap and only moving the pointer instead.
    ModbusTCPClient( const ModbusTCPClient& other ) = delete;
    ModbusTCPClient( ModbusTCPClient&& other ) = delete;
    ModbusTCPClient& operator=( const ModbusTCPClient& other ) = delete;
    ModbusTCPClient& operator=( ModbusTCPClient&& other ) = delete;

    /// Tick the client
    /// Called by ModbusManager at a very fast rate (1ms)
    ///
    void Tick();

    /// Tick the client
    /// Called by ModbusManager at 1000 ms rate
    ///
    void UpdateLeakyBuckets();

    /// Remove all Data Items from the Client, and end all pending operations.
    /// Does not close the TCP connection: it is anticipated that new (potentially a different set)
    /// of DataItems will be soon added again.
    /// Stops Polling, and does *not* re-start it.
    /// Polling with an empty table is an invalid operation.
    /// It is up to the caller to populate the client with Data Items again before calling
    /// StartPolling() again.
    ///
    void ClearDataItems();

    /// Start Polling
    /// To Stop Polling, the TCP Client can either be destroyed, or ClearDataItems can be called.
    /// In either case, there is currently no feature to temporarily Stop and later resume Polling.
    ///
    void StartPolling();

    /// Notify the client that a write is needed. This must be called AFTER writing
    /// the data item. The table should be writeable: either Coils or HoldingRegisters.
    ///
    /// Note that the implementation of this does not depend on the table. The original
    /// design had separate flags for coil writes and holding register writes,
    /// but this makes the code quite complex and is an optimisation that
    /// probably isn't worth it. However keeping the interface like this allows
    /// to make that optimisation in the future
    ///
    void SetWriteNeeded( PrimaryTable table ) { SetWriteNeeded(); }

    // Faults & Diagnostics

    /// @see ModbusTCPClientDiagnostics::HasConnectionFault
    ///
    bool HasConnectionFault() const override { return _connectionLost.IsFaulty(); }

    /// @see ModbusTCPClientDiagnostics::HasIntermittentConnection
    ///
    bool HasIntermittentConnection() const override { return !HasConnectionFault() &&
                                                             _connectionIntermittent.IsFaulty(); }

    /// @see ModbusTCPClientDiagnostics::HasCommunicationFault
    ///
    bool HasCommunicationFault() const override { return !HasConnectionFault() &&
                                                         !HasIntermittentConnection() &&
                                                         _communicationFault.IsFaulty(); }

    /// Internal fault with the client
    ///
    bool HasInternalFault() const override { return ( _state == State::InternalError ) ||
                                                    ( _state == State::FailedToClaimTCPClient ); }

    /// How many requests timed out or returned an exception during the
    /// last read cycle. Note that this will likely return "0" if HasCommsFault = true
    ///
    uint32_t LastCycleRequestErrors() const override { return _lastCycleRequestErrors; }

    /// How many requests timed out or returned an exception during the
    /// last read cycle. Note that this will likely return "0" if HasCommsFault = true
    ///
    uint16_t CycleReadCount() const override { return _cycleReadCount; }

    /// How long a delay (in ms) is applied between subsequent reads
    /// in order to achieve the desired cycle time
    ///
    HamJet::Types::HJTypes::TimeInterval InterReadDelay() const override { return _interReadDelay; }

    /// How much time it takes, on average, to complete each read cycle, excluding any inter-read delays that were applied to achieve the target cycle time.
    /// This is used to calculate the InterReadDelay that will be applied in the next cycle to attempt to achieve the target cycle time.
    ///
    HamJet::Types::HJTypes::TimeInterval AverageCycleWorkTime() const
    {
        // ActualCycleWriteTime is stored in ms, but the units of TimeInterval is 1s, so we need to "divide" by 1000 here, even though the end result is a no-op.
        return HamJet::Data::Utilities::Convert::FractionTo<HamJet::Types::HJTypes::TimeInterval>( _averageCycleWorkTime.Value(), 1000 );
    }

    /// How many unexpected ADUs have been received
    ///
    uint32_t UnexpectedADUs() const override { return _unexpectedADUs; }

    /// How many exception responses have been received. The most likely cause of
    /// exceptions is requesting to read / write registers that don't exist
    ///
    uint32_t ExceptionCount() const override { return _exceptionCount;  }

    /// Exception code of the last exception
    ///
    ExceptionCode LastException() const override { return _lastException; }

    /// @see ModbusTCPClientDiagnostics::ServerIPAddress
    ///
    uint32_t ServerIPAddress() const override;

    /// @see ModbusTCPClientDiagnostics::ServerPort
    ///
    uint16_t ServerPort() const override;

    // Configuration

    /// Add a Data Item to this Client.
    /// See DataModel::AddDataItem for more details.
    ///
    void AddDataItem( ClientDataItem& dataItem );

    /// A (pseudo) random delay is applied when starting polling, to avoid multiple clients
    /// all acting in sync. This is the maximum delay that will be applied, in ms
    ///
    static constexpr uint32_t MaximumStartDelay = 1000;

private:

    static const bool _Debug = false;

    enum class State : uint8_t
    {
        NotPolling,
        GoingToReady,
        Ready,
        Sending,
        RetrySend,
        AwaitingResponse,
        FailedToClaimTCPClient,
        InternalError,
    };

    enum class CycleReadCountState : uint8_t
    {
        Invalid,
        Updating,
        Valid,
    };

    // All these parameters are pulled from thin air, but seem to work in practice

    // How many subsequent write operations may occur before we do a read operation
    // Note that if no read is needed due to a read delay being applied, we will
    // go ahead and write anyway.
    static constexpr uint32_t _MaxSubsequentWrites = 1;
    // Delay in ms before attempting to retry a failed send
    static constexpr uint32_t _RetrySendDelay = 100;
    static constexpr uint32_t _RateLimitedRetrySendDelay = 1000;
    // How long to wait for a send to complete before detecting failure
    // This is quite long, but the TCP/IP stack will normally return a failure before then.
    // lwIP calls the DataSent callback with an error code if the send fails within 1s,
    // so this is sized to be sligly longer.
    static constexpr uint32_t _SendTimeout = 1100;
    // How long to wait for a response to a request before detecting failure
    static constexpr uint32_t _ResponseTimeout = 100;
    // How many times to retry a request before giving up
    static constexpr uint32_t _RetryRequestCount = 3;
    // Minimum delay between requests
    static constexpr uint16_t _MinimumInterReadDelay = 10;

    // Unit IDs are required when bridging between Modbus TCP and Modbus RTU, but in a pure Modbus TCP context we can just set it to 0.
    static constexpr uint8_t _UnitIdentifier = 0;

    // How much to increment the Fault Leaky Buckets.
    // The ConnectionLost and ConnectionIntermittent buckets are incremented every second.
    // We detect ConnectionLost if we don't manage to send anything for a while,
    // and ConnectionLost if we see send failures above a certain low rate.
    // We don't make any attempt here to detect what level of intermittent connection causes a loss of functionality,
    // because this client is used in many different contexts that have different requirements.

    // Fail if we go for 4s without managing to send anything
    static constexpr uint32_t _ConnectionLostIncrement = 64;
    // ... and no decrement because we're using an instantly healing bucket.

    // Fail if we have problems sending for 8 seconds in a row, or if we're failing to send more than 1 in 8 seconds on average.
    // This intentionally takes a bit longer to fail than the ConnectionLost bucket, so that we don't
    // raise ConnectionIntermittent when the connection is lost, but has a long heal time to avoid toggling the fault.
    static constexpr uint32_t _ConnectionIntermittentIncrement = 32;
    // This leads to a heal time of about a minute if the connection has been restored to full health
    // Yes, this is long, but we want to avoid toggling the fault if communications are flakey
    static constexpr uint32_t _ConnectionIntermittentDecrement = 4;

    // Fail if we have experience communications faults for 8 seconds in a row, or if we're failing to send more than 1 in 8 seconds on average.
    // The slowest expected cycle time is around a second, so this leads to a similar fault time to ConnectionIntermittent.
    // For faster cycles faults will be detected - and healed - sooner.
    // Note that the most likely source of communication faults is a server with a buggy Modbus implementation,
    // or just talking garbagr, and in that case we'd expect this fault to be set all the time.
    static constexpr uint32_t _CommunicationFaultIncrement = 32;
    static constexpr uint32_t _CommunicationFaultDecrement = 4;

    void HandleTimerExpiry();
    void HandleRequestTimeout();
    void HandleRequestFailure( bool timedOut );
    void HandleSendFailure();
    void HandleRequestSuccess();

    void StartNextTransaction();

    void StartNextRead();
    bool CreateReadRequest( FunctionCode function, ClientDataItem& item, uint32_t count );

    void StartNextWrite();
    ClientDataItem* Write( ClientDataItem& item );
    bool CreateWriteRequest( FunctionCode function, ClientDataItem& item, uint32_t count );

    ClientDataItem* FirstItemOfNextReadTable( PrimaryTable previousTable );

    void SetWriteNeeded();
    void UpdateNextWrite();
    ClientDataItem* FirstItemOfNextWriteTable( PrimaryTable previousTable );

    void RetrySend();
    void SendPendingOperation();

    // TCPClient callbacks
    void HandleDataSent( const HamJet::Comms::Internet::TCPSocket& remoteSocket, uint8_t* pdata, ErrorNo error );
    void HandleDataReceived( const HamJet::Comms::Internet::TCPSocket& remoteSocket, uint8_t* pdata, uint32_t dataLength );

    void ProcessADU( ADU& adu, const Request& expected );
    void ProcessRequestResponse( ADU& adu );

    TransactionIdentifier NextTransactionID();
    TransactionIdentifier CurrentTransactionID() { return _currentTransactionID;  }

    // Configuration
    HamJet::Comms::Internet::TCPSocket _remoteSocket;
    uint16_t _maximumReadRequestGap;
    uint16_t _targetCycleTime;
    ClientDataModel _data;

    // Client state
    State _state;
    bool _writeNeeded;
    uint8_t _subsequentWriteCount;
    HamJet::RTE::Utilities::InstantlyHealingLeakyBucket _connectionLost;
    HamJet::RTE::Utilities::SimpleLeakyBucket _connectionIntermittent;
    HamJet::RTE::Utilities::SimpleLeakyBucket _communicationFault;
    ExceptionCode _lastException;
    CycleReadCountState _cycleReadCountState;

    HamJet::Types::HJTypes::TimeInterval _interReadDelay;

    ClientDataItem* _pnextRead;
    ClientDataItem* _pnextWrite;

    HamJet::Data::Utilities::Builder<Request, ReadRequest,
                                     WriteMultipleCoilsRequest, WriteMultipleRegistersRequest>  _pendingOperation;
    static constexpr TransactionIdentifier _MaxTransactionID = sizeof( TransactionIdentifier );
    TransactionIdentifier _currentTransactionID;
    uint32_t _retries;

    // Errors & diagnostics
    uint16_t _cycleReadCount;
    uint32_t _thisSecondSendErrors;
    uint32_t _thisSecondSuccessfulSends;
    uint32_t _thisCycleRequestErrors;
    uint32_t _lastCycleRequestErrors;
    uint32_t _unexpectedADUs;
    uint32_t _exceptionCount;
    // We divide time during each cycle into two categories: time spent during "inter-read delays",
    // and time spent during "work" operations (sending, waiting, and processing responses).
    HamJet::RTE::Utilities::MovingAverageFilter _averageCycleWorkTime;

    // Buffers
    uint8_t _aduSendBuffer[ADU::MaxADULength];
    uint8_t _aduReceiveBuffer[ADU::MaxADULength];

    // Tools
    HamJet::Comms::Internet::TCPClient* _ptcpClient;
    ADUMaker _aduMaker;

    // Timers
    HamJet::RTE::Timing::ExpiryTimer _timer;
    HamJet::RTE::Timing::ExpiryTimer _readDelayTimer;

    // TCP Client functors
    HamJet::RTE::Patterns::Functor<ModbusTCPClient, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, ErrorNo>  _dataSentHandler;
    HamJet::RTE::Patterns::Functor<ModbusTCPClient, void, const HamJet::Comms::Internet::TCPSocket&, uint8_t*, uint32_t>  _dataReceivedHandler;


    // Unit test access
    friend class ::TestModbusTCPClient;
};

}
