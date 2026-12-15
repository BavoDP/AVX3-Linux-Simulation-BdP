/// Defines NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
/// over a CANFrameBufferPort.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Random.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJDataLinkComms/ICANFrameBufferPort.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"

#include "NMEA2000Comms/PDUForge.h"
#include "NMEA2000Protocol/Protocol.h"

#include "HJNetworkComms/NetworkOverCANPort.h"
#include "HJNetworkComms/NetworkService.h"


using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;


namespace HamJet::Comms::Network
{
    NetworkOverCANPort::NetworkOverCANPort( ISO11783::AddressClaimSTM* paddressClaimSTM,
                                            DataLink::ICANFrameBufferPort& framePort,
                                            ISettable& txFramesWaitingEvent,
                                            uint32_t txQueueCapacity,
                                            NMEA2000::FastPacketFormat fastPacketFormat /*=FastPacketFormat::HJ*/ ) :
        NetworkPort( paddressClaimSTM ),
        _pdusUnfetched(0),
        _pframeBufferPort( &framePort ),
        _txFramesWaitingEvent( txFramesWaitingEvent ),
        _pduForge( _pgSendFunctor, &_connectedModeReceiverActivityFunctor, txQueueCapacity, fastPacketFormat )
    {
    }

    void NetworkOverCANPort::Tick()
    {
        NetworkPort::Tick();

        CheckFastPacketRxTimeout();
        TickFastPacketTx();
    }

    bool NetworkOverCANPort::HasDataToFetch()
    {
        return _pframeBufferPort->HasFrameBuffersToFetch();
    }

    bool NetworkOverCANPort::RequiresFlush()
    {
        return ( ( _pduForge.FrameBufferQueue().Count() > 0 ) ||
                 ( _pframeBufferPort->HasFrameBuffersToSend() ) );
    }

    bool NetworkOverCANPort::Flush()
    {
        // This is the ONLY spot that CANFrameBuffers are sent via the ICANFrameBufferPort,
        // and it is ONLY called from one thread

        // This takes ALL pending frames out of the PDUForge CANFrameBuffer Queue and
        // sends them on the ICANFrameBufferPort (until it is full or we run out of frames)
        bool sendOk = true;
        DataLink::CANFrameBuffer* pframeBuffer = _pduForge.FrameBufferQueue().Peek();

        while ( sendOk && ( pframeBuffer != nullptr ) )
        {
            sendOk = _pframeBufferPort->Send( *pframeBuffer );

            if ( sendOk )
            {
                DataLink::CANFrameBuffer* pcheck = _pduForge.FrameBufferQueue().Dequeue( true );
                // Check that what we sent is what we dequeued
                _DEBUG_ASSERT_( pcheck == pframeBuffer );

                pframeBuffer = _pduForge.FrameBufferQueue().Peek();
            }
            else
            {
                // Failure to send is tracked by the FrameBuffer Port itself
            }
        }
        // Send any frames that are queued in the FrameBufferPort until the Driver
        // is full.
        _pframeBufferPort->Flush();

        // We've completely flushed everything now (or gave up trying), so return false
        return false;
    }

    bool NetworkOverCANPort::HasCommsConnected()
    {
        return _pframeBufferPort->HasCommsConnected();
    }

    ISO11783::PDUBuffer* NetworkOverCANPort::ProcessStandardFrameBuffer( DataLink::CANFrameBuffer& frameBuffer )
    {
        ISO11783::PDUBuffer *ppduBuffer = nullptr;

        if ( frameBuffer.CANContent.DLC() <= 8 )
        {
            // -:ISOPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
            ppduBuffer = ISO11783::PDUPool::Claim();
            if ( ppduBuffer != nullptr )
            {
                // This is a 'Standard' frame, which has PGN encoded in the 11 bit Identifier field ... so we use Identifier()
                // here, _not_ the ISO11783 PGN() method. This also has bit 32 set, which is required in order to match PG's
                // generated with the use11bitPGN="true' attribute
                bool initialised = ppduBuffer->PDUContent.Initialise( frameBuffer.CANContent.Identifier(),
                                                                      frameBuffer.CANContent.Data(),
                                                                      frameBuffer.CANContent.DLC(),
                                                                      frameBuffer.CANContent.TimeStamp() );

                if ( !initialised )
                {
                    // Give up now
                    // -:ISOPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching claims...
                    ppduBuffer->ReleaseClaim();
                    ppduBuffer = nullptr;
                }
            }
            else
            {
                Trace::WriteLine( "%s: 11bit Single-Frame processing PDU starved!", __FUNCTION__ );
                _pdusUnfetched++;
            }
        }
        return ppduBuffer;
    }

    /// Fetch a single PDU by fetching frames from the frame port and building up a PDU.
    ///
    ISO11783::PDUBuffer* NetworkOverCANPort::Fetch()
    {
        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        DataLink::CANFrameBuffer* pframeBuffer = _pframeBufferPort->Fetch();
        if ( pframeBuffer != nullptr )
        {
            // Address claim or destination addressing not supported in 11bit/Standard Identifier protocols
            if ( pframeBuffer->CANContent.IsStandardIdentifier() )
            {
                ppduBuffer = ProcessStandardFrameBuffer( *pframeBuffer );
                if ( ppduBuffer != nullptr )
                {
                    ppduBuffer->PDUContent.SetSourceCANPort( pframeBuffer->CANContent.SourceCANPort() );
                }
            }
            else
            {
                if ( pframeBuffer->CANContent.PGN() != ISO11783Protocol::PGNAddressClaimed )
                {
                    // Check if there are any Address clashes with ANY of the Address Claim state-machines on this Port
                    ISO11783Protocol::Address sourceAddress = pframeBuffer->CANContent.Source();
                    if ( _paddressClaim != nullptr )
                    {
                        if ( _paddressClaim->CheckIfAddressClashes( sourceAddress ) )
                        {
                            _addressClashes++;
                        }
                        if ( _pextraAddressClaims != nullptr )
                        {
                            for ( auto& iterator : *_pextraAddressClaims )
                            {
                                if ( iterator.Item().CheckIfAddressClashes( sourceAddress ) )
                                {
                                    _addressClashes++;
                                }
                            }
                        }
                    }
                    else
                    {
                        // Do nothing - All is well...
                    }
                }

                // Check if this frame is for this node
                ISO11783Protocol::Address destinationAddress = pframeBuffer->CANContent.Destination();

                // This now checks ALL Addresses claimed by the Port (as well as 'Broadcast')
                if ( AddressMatches( destinationAddress ) )
                {
                    // Frame-buffer is for this node so process it to get a PDU
                    ppduBuffer = _pduForge.ProcessFrameBuffer( *pframeBuffer );
                    if ( ppduBuffer != nullptr )
                    {
                        ppduBuffer->PDUContent.SetSourceCANPort( pframeBuffer->CANContent.SourceCANPort() );
                    }
                }
                else
                {
                    // Frame-buffer is NOT for this node so just drop it
                }
            }

            // -:BPRXCFBOWNERCLAIM:-
            // -:GBPRXCFBOWNERCLAIM:-
            // Finished with the CANFrameBuffer claimed in 'Fetch()' so release it...
            pframeBuffer->ReleaseClaim();
        }

        return HandleFetchedPDU( ppduBuffer );
    }


    /// Send a single PDU by converting into frame-buffers and adding them to the frame-buffer queue
    ///
    bool NetworkOverCANPort::Send( ISO11783::PDUBuffer& pduBuffer )
    {
        bool sendOk = false;

        if ( IsCommsEstablished() )
        {
            sendOk = SendFrom( pduBuffer, LocalAddress() );
        }
        else
        {
            Trace::WriteLine( "%s - Address is NULL", __FUNCTION__ );
        }
        return sendOk;
    }

    bool NetworkOverCANPort::ProcessStandardFramePDU( ISO11783::PDUBuffer& pduBuffer )
    {
        bool pduProcessed = false;

        if ( pduBuffer.PDUContent.EncodedParameterGroupLength() <= 8 )
        {
            // For non-ISO11783 PDUs (i.e. 11bit/StandardAddress frames) we use the PGN as our Scavenging rank - this
            // will have the msb set, so will rank the frame with a lower importance than ALL ISO11783/NMEA2000/etc
            // frames. Right now, this doesn't make much difference because we don't mix 11 and 29 bit CAN frames on
            // a port ... but we (i.e. YOU) might want to revisit the priority if mixing protocols is to be supported.
            // -:ISOFMTXCFBOWNERCLAIM:- Search on this text to find all matching un-claims...
            DataLink::CANFrameBuffer* pframeBuffer = DataLink::TXCANFramePool::Claim( pduBuffer.PDUContent.PGN() );
            if ( pframeBuffer != nullptr )
            {
                pframeBuffer->CANContent.SetStandardIdentifier( pduBuffer.PDUContent.PGN() );
                pframeBuffer->CANContent.SetData( pduBuffer.PDUContent.EncodedParameterGroup(), (uint8_t)pduBuffer.PDUContent.EncodedParameterGroupLength() );
                pframeBuffer->CANContent.SetTimeStamp( pduBuffer.PDUContent.Timestamp() );
                pduProcessed = _pframeBufferPort->Send( *pframeBuffer );

                // -:ISOFMTXCFBOWNERCLAIM:- Frame is either in the Queue, or it wouldn't fit.
                // Either way, we're done with it here...
                pframeBuffer->ReleaseClaim();
            }
        }

        return pduProcessed;
    }

    /// Send a single PDU by converting into FrameBuffers and adding them to the FrameBuffer queue
    ///
    bool NetworkOverCANPort::SendFrom( ISO11783::PDUBuffer& pduBuffer, ISO11783Protocol::Address sourceAddress )
    {
        bool sendOk = false;

        if ( pduBuffer.PDUContent.Is11bitPGN() )
        {
            // This is a 'Standard Identifier' (11 bit ID) PG, There is no addressing - We ignore
            // source/destination addresses - and there is no address claim state machine to be
            // concerned about
            sendOk = ProcessStandardFramePDU( pduBuffer );
            if ( sendOk )
            {
                _pdusSent++;
            }
            else
            {
                _pdusUnsent++;
                Trace::WriteLine( "%s - Unable to process (11bitID) PDU", __FUNCTION__ );
            }
        }
        else
        {
            // Check here for AddressMatches so we ONLY allow sending from Addresses we have claimed, BUT NOT if we're sending an AddressClaim PG - that
            // can go from whatever address it bloody well likes - even 'AddressNull' in the case of sending "Cannot Claim Address"!
            if ( AddressMatches( sourceAddress ) || ( pduBuffer.PDUContent.PGN() == ISO11783Protocol::PGNumber::PGNAddressClaimed ) )
            {
                // Set PDU source address to the specified address
                pduBuffer.PDUContent.SetSourceAddress( sourceAddress );

                if ( _pduForge.ProcessPDU( pduBuffer ) )
                {
                    _pdusSent++;
                    _txFramesWaitingEvent.Set();
                    sendOk = true;
                }
                else
                {
                    _pdusUnsent++;
                    Trace::WriteLine( "%s - Unable to process PDU", __FUNCTION__ );
                }
            }
            else
            {
                Trace::WriteLine( "%s - Invalid source Address (%u)", __FUNCTION__, (uint32_t)sourceAddress );
            }
        }
        return sendOk;
    }

    void NetworkOverCANPort::CheckFastPacketRxTimeout()
    {
        _pduForge.CheckFastPacketRxTimeout();
    }

    void NetworkOverCANPort::TickFastPacketTx()
    {
        _pduForge.TickFastPacketTx();
    }

    void NetworkOverCANPort::DumpCounters() const
    {
        NetworkPort::DumpCounters();
        Trace::WriteLine( "" );
        _pframeBufferPort->DumpCounters();
    }

}
