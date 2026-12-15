/// Connected Mode Originator
///
/// Originates ISO11783 "Connected Mode" connections. In the spec this is also
/// referred to as "Transport Protocol".
///
/// When given a PDU to send, the Originator will attempt to open a connection
/// with the receiver by sending a "Request to Send" (RTS) message. The
/// receiver will reply with a "Clear To Send" (CTS) if it will accept the
/// connection, or an "Abort" otherwise. The CTS specifies the number of
/// packets ("Transport Protocol Data Frame" PGs) that the Originator can sent.
/// After the Originator has sent the number of packets specified in the CTS,
/// the receiver should send another CTS specifying the Packet Number of the
/// next packet to send, and the number of packets that the Originator can
/// send. This continues until all packets have been sent, at which point the
/// Receiver should send an EndOfMessageAck which completes the connection.
///
/// The Originator will abort the connection if it doesn't get a CTS or Abort
/// or Ack for more than 1250 ms after sending an RTS or the last "cleared"
/// packet (T3 in the spec).
///
/// The Receiver will abort the connection if it doesn't get a data packet for
/// 1250 ms after sending a CTS (T2 in the spec) or 250 ms after the last data
/// packet if more are expected (T1 in the spec)
///
/// The spec also specifies that the Receiver may "pause" the transfer by
/// sending a CTS specifying to send 0 frames. This is supported by the
/// Originator but not currently used by the Receiver as it is not necessary.
///
/// PENDING - Only *one* concurrent outgoing connection and *one* concurrent
/// incoming connections are supported (as long as the
/// ConnectedModeDatablockPool is at least size 2). If multiple concurrent
/// connections are required, some sort of manager class would be needed to
/// route Control Messages to the correct Originator - see bA2 CMManager.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "ISO11783Comms/ConnectedModeOriginatorSTM.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Types/Types.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms::ISO11783;
using HamJet::Types::ISO11783Types::GroupFunction;
using namespace HamJet::Comms;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Protocols::ISO11783Protocol;
using HamJet::Protocols::ISO11783Protocol::Address;


ConnectedModeOriginatorSTM::ConnectedModeOriginatorSTM( IParameterGroupSendFunctor& pgsendfunctor ) :
    _ppduToSend( nullptr ),
    _abortCallback( this, &ConnectedModeOriginatorSTM::Abort ),
    _rtsCallback( this, &ConnectedModeOriginatorSTM::SendRTS ),
    _abortTimer( _abortCallback ),
    _rtsTimer( _rtsCallback ),
    _pgSendFunctor( pgsendfunctor ),
    _nextPacketNumber(0),
    _clearedToSendCount(0)
{
    StartMachine();
}


void ConnectedModeOriginatorSTM::HandleConnectionManagementMessage( CANFrameBuffer& receivedFrame )
{
    // Note that ALL Connection Management messages have the same PGN
    if ( receivedFrame.CANContent.PGN() != PGNConnectionModeClearToSend )
    {
        // The caller is confused
        _DEBUG_ASSERT_( false );
        return;
    }

    uint8_t* pdata = receivedFrame.CANContent.Data();
    if ( pdata == nullptr )
    {
        return;
    }
    // Peek at the first byte to figure out which type of message it is
    switch ( (GroupFunction)pdata[0] )
    {
    case GroupFunction::ConnectionModeClearToSend:
        HandleClearToSend( receivedFrame );
        break;
    case GroupFunction::EndOfMessageAcknowledgement:
        TransferCompleted();
        break;
    case GroupFunction::ConnectionAbort:
        PeerAborted();
        break;
    case GroupFunction::ConnectionModeRequestToSend:
        // Nothing to do with us
        break;
    case GroupFunction::BroadcastAnnounceMessage:
        // Not currently supported
        break;
    }
}

bool ConnectedModeOriginatorSTM::Send( PDUBuffer& toSend )
{
    if ( toSend.PDUContent.DestinationAddress() == Address::AddressGlobal )
    {
        // Can't send Connected-Mode to EVERYONE! That's just madness!!!
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( GetState() != State::Idle )
    {
        // Already a connected mode transfer in process
        // Only ONE concurrent send and ONE concurrent receive is currently supported
        return false;
    }
    _ppduToSend = &toSend;
    _ppduToSend->RegisterClaim();
    InitiateConnection();
    return true;
}

void ConnectedModeOriginatorSTM::HandleClearToSend( CANFrameBuffer& receivedCTS )
{
    if ( GetState() != State::Initiating && GetState() != State::Connected )
    {
        return;
    }
    ConnectionModeClearToSend message;
    if ( !message.UnpackFromBytes( receivedCTS.CANContent.Data(), receivedCTS.CANContent.DLC() ) )
    {
        // Bung message received! Go no further!
        return;
    }

    if ( _ppduToSend != nullptr &&
         receivedCTS.CANContent.Source() == _ppduToSend->PDUContent.DestinationAddress() &&
         message.PacketedPGN == _ppduToSend->PDUContent.PGN() )
    {
        if ( message.NextPacket > _nextPacketNumber )
        {
            // The receiver has skipped some packets! Something is very wrong - abort
            Trace::WriteLineIf( _Trace, "%s: Receiver skipped packets (Requested=%u, expected=%u)",
                                __FUNCTION__, message.NextPacket, _nextPacketNumber );
            Abort();
        }
        else if ( message.NextPacket < _nextPacketNumber )
        {
            // The receiver is asking for an already sent packet again.
            // That's OK, something may have got lost on the bus.
            _nextPacketNumber = message.NextPacket;
            _clearedToSendCount = message.NumberOfPackets;

            Trace::WriteLineIf( _Trace, "%s: Receiver rewound (Requested=%u, expected=%u)",
                                __FUNCTION__, message.NextPacket, _nextPacketNumber );

            // Kick the state-machine along. Will send the data but not restart the Abort timer
            RewindCTS();
        }
        else
        {
            // else the expected next packet

            Trace::WriteLineIf( _Trace, "%s: Valid CTS (Next=%u, NumPackets=%u)",
                __FUNCTION__, message.NextPacket, message.NumberOfPackets );

            _clearedToSendCount = message.NumberOfPackets;
            if ( _nextPacketNumber == 1 )
            {
                // Kick the state machine and cause the next package to be sent
                ConnectionEstablished();
            }
            else
            {
                InOrderCTS();
            }
        }
    }
    // else not the transfer that we're interested in
}

void ConnectedModeOriginatorSTM::SendAbort( Address destination, uint32_t pgn )
{
    ConnectionAbort abortMessage;
    abortMessage.PacketedPGN = pgn;
    _pgSendFunctor( abortMessage, destination, _ppduToSend->PDUContent.SourceAddress() );
}

void ConnectedModeOriginatorSTM::Reset()
{
    _nextPacketNumber = 0;
    _clearedToSendCount = 0;
    // Release the claim on the PDUBuffer and set to nullptr
    if ( _ppduToSend != nullptr )
    {
        _ppduToSend->ReleaseClaim();
    }
    _ppduToSend = nullptr;
}

void ConnectedModeOriginatorSTM::SendRTS()
{
    if ( _ppduToSend != nullptr )
    {
        ConnectionModeRequestToSend message;
        message.TotalMessageSize = _ppduToSend->PDUContent.EncodedParameterGroupLength();
        message.TotalNumberOfPackets = ( _ppduToSend->PDUContent.EncodedParameterGroupLength() + ConnectedModeDefinitions::BytesPerPacket - 1 )
                                       / ConnectedModeDefinitions::BytesPerPacket;
        message.PacketedPGN = _ppduToSend->PDUContent.PGN();

        _pgSendFunctor( message, _ppduToSend->PDUContent.DestinationAddress(), _ppduToSend->PDUContent.SourceAddress() );
        // First packet should have sequence number 1 (not 0)
        _nextPacketNumber = 1;
    }
    StartRTSTimer();
}

void ConnectedModeOriginatorSTM::SendData()
{
    _DEBUG_ASSERT_( _ppduToSend != nullptr );
    if ( _ppduToSend != nullptr )
    {
        // There is a static_assert in our header to ensure that we always send as many
        // messages as we're cleared to here
        for ( uint32_t i = 0; ( i <= ConnectedModeDefinitions::MaximumPacketsSentPerCycle ) && ( _clearedToSendCount > 0 ); i++ )
        {
            TransportProtocolDataTransfer message;
            message.SequenceNumber = _nextPacketNumber;

            // Copy in data
            uint32_t offset = ConnectedModeDefinitions::BytesPerPacket * ( _nextPacketNumber - 1 );
            uint32_t count = Min( ConnectedModeDefinitions::BytesPerPacket, _ppduToSend->PDUContent.EncodedParameterGroupLength() - offset );
            memcpy( message.PacketisedData, _ppduToSend->PDUContent.EncodedParameterGroup() + offset, count );

            _pgSendFunctor( message, _ppduToSend->PDUContent.DestinationAddress(), _ppduToSend->PDUContent.SourceAddress() );
            _clearedToSendCount--;
            _nextPacketNumber++;
        }
    }
}

void ConnectedModeOriginatorSTM::AbortConnection()
{
    if ( _ppduToSend == nullptr )
    {
        // Asked to abort an existing connection but the PDU buffer
        // is null so we don't know who the connection was with!
        _DEBUG_ASSERT_( false );
    }
    else
    {
        SendAbort( _ppduToSend->PDUContent.DestinationAddress(), _ppduToSend->PDUContent.PGN() );
    }
    Reset();
}

void ConnectedModeOriginatorSTM::StartAbortTimer()
{
    _abortTimer.StartOneShot( _AbortTimeout );
}

void ConnectedModeOriginatorSTM::StartAbortTimerPause()
{
    _abortTimer.StartOneShot( _AbortTimeoutPause );
}

void ConnectedModeOriginatorSTM::StopAbortTimer()
{
    _abortTimer.Stop();
}

void ConnectedModeOriginatorSTM::StartRTSTimer()
{
    _rtsTimer.StartOneShot( _RTSTimeout );
}

void ConnectedModeOriginatorSTM::StopRTSTimer()
{
    _rtsTimer.Stop();
}
