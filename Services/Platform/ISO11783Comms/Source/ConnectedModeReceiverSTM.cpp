/// Connected mode receiver
///
/// @see ConnectedModeOriginatorSTM
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"

#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Types/Types.h"

#include "ISO11783Comms/ConnectedModeReceiverSTM.h"

using namespace HamJet::Comms::DataLink;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols::ISO11783Protocol;
using HamJet::Protocols::ISO11783Protocol::Address;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using HamJet::Types::ISO11783Types::GroupFunction;


ConnectedModeReceiverSTM::ConnectedModeReceiverSTM( IParameterGroupSendFunctor& pgsendfunctor,
                                                    IConnectedModeActivityFunctor* pactivityFunctor ) :
    _pincomingPDU( nullptr ),
    _abortCallback(this, &ConnectedModeReceiverSTM::Abort),
    _ctsCallback(this, &ConnectedModeReceiverSTM::CTSTimerExpiry),
    _abortTimer(_abortCallback),
    _ctsTimer(_ctsCallback),
    _pgSendFunctor(pgsendfunctor),
    _pactivityFunctor(pactivityFunctor),
    _nextExpectedPacketNumber(0),
    _expectedPacketCount(0),
    _expectedByteCount(0)
{
    StartMachine();
}

bool ConnectedModeReceiverSTM::HandleDataTransferMessage( CANFrameBuffer& receivedDT )
{
    if ( receivedDT.CANContent.PGN() != PGNTransportProtocolDataTransfer )
    {
        // The caller is confused
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( receivedDT.CANContent.Destination() == Address::AddressGlobal )
    {
        // The sender is confused
        return false;
    }

    TransportProtocolDataTransfer message;
    if ( !message.UnpackFromBytes( receivedDT.CANContent.Data(), receivedDT.CANContent.DLC() ) )
    {
        // Bung message received! Go no further!
        return false;
    }

    // The naming in the ISO11783 spec sucks... sometimes they say "Sequence Number"
    // and sometimes "Packet Number". The naming of the fields in the Parameter Groups
    // matches what is in the spec (i.e. "Sequence Number" for Data Transfer), but internally this class
    // refers to "Packets" with "Packet Numbers"
    uint_fast8_t packetNumber = message.SequenceNumber;
    if ( packetNumber == 0 )
    {
        Trace::WriteLineIf( _Trace, "%s: Invalid packet number", __FUNCTION__ );
        // In this case (and all the other error cases below) we just ignore
        // the unexpected packet, and keep sending CTSs and hoping for the packet
        // we want. If the Originator doesn't get its act together and send it, we'll
        // eventually hit the Abort timeout and give up
    }
    else if ( packetNumber > _expectedPacketCount )
    {
        Trace::WriteLineIf( _Trace, "%s: Received packet from past the end", __FUNCTION__ );
    }
    else if ( packetNumber < _nextExpectedPacketNumber )
    {
        Trace::WriteLineIf( false, "%s: Received a duplicate earlier packer", __FUNCTION__ );
    }
    else if ( packetNumber != _nextExpectedPacketNumber )
    {
        Trace::WriteLineIf( _Trace, "%s: Received a packet early", __FUNCTION__ );
    }
    else
    {
        Debug::WriteLineIf( _Trace, "%s: In-sequence frame", __FUNCTION__ );

        uint32_t offset = ReceivedPacketCount() * ConnectedModeDefinitions::BytesPerPacket;
        uint32_t remainingBytes = _expectedByteCount - _pincomingPDU->PDUContent.EncodedParameterGroupLength();
        uint32_t bytesToCopy = Min( (uint32_t) message.PacketisedDataCapacity, remainingBytes );
        for ( uint32_t i = 0; i < bytesToCopy; i++ )
        {
            _pincomingPDU->PDUContent.AddByte( offset + i, message.PacketisedData[i] );
        }

        _nextExpectedPacketNumber++;

        // Kick the state machine along. This will trigger sending the next CTS
        // if needed, and will restart the CTS and Abort timers.
        DataReceived();
    }

    return MessageIsComplete();
}

void ConnectedModeReceiverSTM::HandleConnectionManagementMessage( CANFrameBuffer& receivedFrame )
{
    // Note that ALL Connection Management messages have the same PGN
    if ( receivedFrame.CANContent.PGN() != PGNConnectionModeRequestToSend )
    {
        // The caller is confused
        _DEBUG_ASSERT_( false );
        return;
    }
    if ( receivedFrame.CANContent.Destination() == Address::AddressGlobal )
    {
        // The sender is confused
        return;
    }

    uint8_t* pdata = receivedFrame.CANContent.Data();
    if ( pdata == nullptr )
    {
        return;
    }
    // Peek at the first byte to figure out which type of message it is
    switch ( (GroupFunction) pdata[0] )
    {
    case GroupFunction::ConnectionModeRequestToSend:
        HandleRequestToSend( receivedFrame );
        break;
    case GroupFunction::ConnectionAbort:
        PeerAborted();
        break;
    case GroupFunction::ConnectionModeClearToSend:
    case GroupFunction::EndOfMessageAcknowledgement:
        // Nothing to do with us
        break;
    case GroupFunction::BroadcastAnnounceMessage:
        // Not currently supported
        break;
    }
}

PDUBuffer* ConnectedModeReceiverSTM::GetPDU()
{
    PDUBuffer* ppduBuffer = nullptr;
    if ( ( GetState() == State::MessageComplete ) && ( _pincomingPDU != nullptr ) )
    {
        ppduBuffer = _pincomingPDU;
        // Make a new claim on the PDU for the caller, as we will soon Release
        // ours in Reset. Doing it like this means that Reset needn't care about
        // whether the Reset is following an Abort or successful receipt.
        ppduBuffer->RegisterClaim();
        // Kick the state machine along. This will cause "Reset" to be called.
        MessageRead();
    }
    return ppduBuffer;
}

void ConnectedModeReceiverSTM::HandleRequestToSend( CANFrameBuffer& receivedRTS )
{
    ConnectionModeRequestToSend message;
    if ( !message.UnpackFromBytes( receivedRTS.CANContent.Data(), receivedRTS.CANContent.DLC() ) )
    {
        // Bung message received! Go no further!
        return;
    }

    bool established = false;
    if ( GetState() == State::Idle )
    {
        ClaimAndInitalisePDUBuffer( receivedRTS, message );
        if ( _pincomingPDU != nullptr )
        {
            _expectedByteCount = message.TotalMessageSize;
            _expectedPacketCount = message.TotalNumberOfPackets;
            // Good to go!
            established = true;
            _nextExpectedPacketNumber = 1;
            // This will trigger the CTS to be sent
            ConnectionEstablished();
        }
    }
    if ( !established )
    {
        if ( _pincomingPDU != nullptr &&
             receivedRTS.CANContent.Source() == _pincomingPDU->PDUContent.SourceAddress() &&
             message.PacketedPGN == _pincomingPDU->PDUContent.PGN() )
        {
            // This is a RTS for the same PG that we're already receiving from
            // the same source. Don't send an Abort as that will cancel the in-progress connection
            // If the bus was busy could just be that the Originator sent a few RTSes before it
            // got our CTS... so just ignore that this happened and everything should work out fine.
        }
        else
        {
            // ABORT - swap Source and Destination...
            // PENDING - Count rejected connections
            SendAbort( message.PacketedPGN, receivedRTS.CANContent.Source(), receivedRTS.CANContent.Destination());
        }
    };
}

void ConnectedModeReceiverSTM::SendAbort( uint32_t pgn, Address destination, Address source )
{
    ConnectionAbort abortMessage;
    abortMessage.PacketedPGN = pgn;
    _pgSendFunctor( abortMessage, destination, source );
}

void ConnectedModeReceiverSTM::ClaimAndInitalisePDUBuffer( CANFrameBuffer& toSend, ConnectionModeRequestToSend& rtsMessage )
{
    if ( _pincomingPDU == nullptr )
    {
        // -:CONNECTEDMODERXERPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
        _pincomingPDU = ISO11783::PDUPool::Claim();
        if ( _pincomingPDU != nullptr )
        {
            bool initialised = _pincomingPDU->PDUContent.Initialise( rtsMessage.PacketedPGN,
                                                                     toSend.CANContent.Destination(),
                                                                     toSend.CANContent.Source(),
                                                                     rtsMessage.TotalMessageSize,
                                                                     toSend.CANContent.TimeStamp()
            );

            if ( !initialised )
            {
                // The PDU didn't initialise correctly (probably couldn't get a data-block)
                // Release and set to nullptr... CanConnect will return false
                // an the connection won't be established

                // -:CONNECTEDMODERXERPDUOWNERCLAIM:- Search on this text to find all matching claims...
                _pincomingPDU->ReleaseClaim();
                _pincomingPDU = nullptr;
            }
        }
    }
    // else we already have a PDU so refuse to do anything
}

bool ConnectedModeReceiverSTM::MessageIsComplete()
{
    return (_nextExpectedPacketNumber > _expectedPacketCount);
}

bool ConnectedModeReceiverSTM::NewCTSNeeded()
{
    // Sequence number starts at one
    // Next Sequence Number:     1   2   3   4   5   6   7   8   9   10
    //                           |           |           |           |
    // CTS in response to RTS <--/           |           |           |
    //                                       /           /           /
    //               Send CTS <--------------------------------------

    return ( ReceivedPacketCount() % ConnectedModeDefinitions::PacketsPerCTS == 0 );
}

void ConnectedModeReceiverSTM::Reset()
{
    _nextExpectedPacketNumber = 0;
    _expectedPacketCount = 0;
    _expectedByteCount = 0;

    // Release the claim on the PDUBuffer and set to nullptr
    if ( _pincomingPDU != nullptr )
    {
        _pincomingPDU->ReleaseClaim();
    }
    _pincomingPDU = nullptr;
}

void ConnectedModeReceiverSTM::SendCTS()
{
    if ( _pincomingPDU != nullptr )
    {
        ConnectionModeClearToSend message;
        message.NumberOfPackets = Min( ConnectedModeDefinitions::PacketsPerCTS, RemainingPacketCount() );
        message.NextPacket = _nextExpectedPacketNumber;
        message.PacketedPGN = _pincomingPDU->PDUContent.PGN();

        bool sent = _pgSendFunctor( message, _pincomingPDU->PDUContent.SourceAddress(), _pincomingPDU->PDUContent.DestinationAddress() );
        if ( sent && ( _pactivityFunctor != nullptr ) )
        {
            ( *_pactivityFunctor )( _pincomingPDU->PDUContent.PGN(), _pincomingPDU->PDUContent.SourceAddress() );
        }
    }
}

void ConnectedModeReceiverSTM::SendEOM()
{
    EndOfMessageAcknowledgement message( _pincomingPDU->PDUContent.EncodedParameterGroupLength(),
                                         ReceivedPacketCount(), _pincomingPDU->PDUContent.PGN() );

    _pgSendFunctor( message, _pincomingPDU->PDUContent.SourceAddress(), _pincomingPDU->PDUContent.DestinationAddress() );
}

void ConnectedModeReceiverSTM::AbortConnection()
{
    if ( _pincomingPDU == nullptr )
    {
        // Asked to abort an existing connection but the PDU buffer
        // is null so we don't know who the connection was with!
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // ABORT - swap Source and Destination...
        SendAbort( _pincomingPDU->PDUContent.PGN(), _pincomingPDU->PDUContent.SourceAddress(), _pincomingPDU->PDUContent.DestinationAddress() );
    }
    Reset();
}

void ConnectedModeReceiverSTM::ScheduleCTS()
{
    // We need to send a new CTS, but need to add a bit of
    // delay to prevent hogging the bus and getting filtered
    // by bus guardians, so set the CTS timer to expire soon
    _ctsTimer.StartOneShot( _InterCTSDelay );
}

void ConnectedModeReceiverSTM::StartAbortTimerPostData()
{
    _abortTimer.StartOneShot( _AbortTimeoutPostData );
}

void ConnectedModeReceiverSTM::StartAbortTimerPostCTS()
{
    _abortTimer.StartOneShot( _AbortTimeoutPostCTS );
}

void ConnectedModeReceiverSTM::StopAbortTimer()
{
    _abortTimer.Stop();
}

void ConnectedModeReceiverSTM::StartCTSTimer()
{
    _ctsTimer.StartOneShot( _CTSTimeout );
}

void ConnectedModeReceiverSTM::StopCTSTimer()
{
    _ctsTimer.Stop();
}
