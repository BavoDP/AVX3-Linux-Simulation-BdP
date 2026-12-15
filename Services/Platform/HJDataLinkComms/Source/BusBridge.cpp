///
/// A BusBridge ....
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Timing/SystemTick.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/BusBridge.h"
#include "HJDataLinkComms/BusPort.h"

#include "ISO11783Protocol/Protocol.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Functions

    /// Create a new BusBridge
    ///
    BusBridge::BusBridge( uint32_t portCount ) :
        _fetched( 0 ),
        _frameBufferPorts( portCount ),
        _nextInitialFetchPortIndex( 0 ),
        _pframeShouldBridge( nullptr ),
        _pframeShouldProxy( nullptr )
    { }


    /// Add an ICANFrameBufferPort to the list of frame ports
    /// to bridge between.
    ///
    bool BusBridge::AddCANFrameBufferPort( ICANFrameBufferPort& frameBufferPort )
    {
        return _frameBufferPorts.Add( &frameBufferPort );
    }


    /// @see ICANFrameBufferPort::Send
    ///
    bool BusBridge::Send( CANFrameBuffer& frameBuffer )
    {
        bool sendOk = false;

        // Send the FrameBuffer on each FrameBuffer Port.
        //
        int notSent = 0;
        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *( _frameBufferPorts.Item( i ) );

            // If the filter function has been assigned then apply the filter
            if ( ( _pframeShouldBeSent == nullptr ) ||
                 ( ( *_pframeShouldBeSent )( frameBuffer.CANContent, pframeBufferPort->PortID ) ) )
            {
                if ( pframeBufferPort->Send( frameBuffer ) )
                {
                    // NOTE: If the FrameBuffer is able to be sent or queued by ONE FrameBuffer
                    // Port then the bridge is deemed to have successfully sent it.
                    // If it was not able to be sent or queued then the FrameBuffer Port is
                    // congested and its queue is full of higher priority FrameBuffers so not
                    // sending on a port under these circumstances is not expected to cause
                    // a significant problem.
                    // This action of considering ONE successful send as overall success is required
                    // to prevent sending the same message twice on a Port - the higher layer
                    // should discard this FrameBuffer if it has gone out ANYWHERE.
                    sendOk = true;
                }
            }
            else
            {
                ++notSent;
            }
        }
        Trace::WriteLineIf( _Trace && sendOk && (notSent != 0), "WARNING! - Frames being dropped during bridging!" );
        return sendOk;
    }


    /// @see ICANFrameBufferPort::Fetch
    ///
    CANFrameBuffer* BusBridge::Fetch()
    {
        CANFrameBuffer* pframeBuffer = nullptr;
        uint32_t fetchPortIndex = _nextInitialFetchPortIndex;
        ICANFrameBufferPort* pfetchBufferPort = *( _frameBufferPorts.Item( fetchPortIndex ) );
        uint32_t count = 0;

        // Find the next framebuffer port with frames to fetch.
        //
        while ( ( !pfetchBufferPort->HasFrameBuffersToFetch() ) &&
                ( count < _frameBufferPorts.Count() ) )
        {
            fetchPortIndex = IncrementRotatingIndex( fetchPortIndex, _frameBufferPorts.Count() );
            pfetchBufferPort = *( _frameBufferPorts.Item( fetchPortIndex ) );
            count++;
        }

        if ( pfetchBufferPort->HasFrameBuffersToFetch() )
        {
            // Fetch a framebuffer from the selected framebuffer port that has framebuffers
            // to fetch
            pframeBuffer = pfetchBufferPort->Fetch();

            if ( pframeBuffer != nullptr )
            {
                // Count fetch
                _fetched++;
                pframeBuffer->CANContent.SetTimeStamp( Timing::SystemTick::GetTickCount() );

                // Pass a const reference for the frame to a function to be processed as needed.
                // (For example monitoring source addresses)
                //
                ProcessFrame( pframeBuffer->CANContent, pfetchBufferPort->PortID );

                // Bridge the CANFrameBuffer to all the other frameBuffer ports within
                // this bridge.
                //
                for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
                {
                    if ( i != fetchPortIndex )
                    {
                        ICANFrameBufferPort* psendBufferPort = *( _frameBufferPorts.Item( i ) );

                        // If the filter function has been assigned then apply the filter
                        if ( ( _pframeShouldBridge == nullptr ) ||
                            ( ( *_pframeShouldBridge )( pframeBuffer->CANContent, pfetchBufferPort->PortID, psendBufferPort->PortID ) ) )

                        {
                            if ( psendBufferPort->Send( *pframeBuffer ) )
                            {
                                // Success!!! Count these separate to 'Sends' (tho' currently only used by Unit Tests...)
                                _bridged++;
                            }
                            else
                            {
                                // Bridge failure - count these separate to 'Send' failures (tho' currently only used by Unit Tests...)
                                _bridgingErrors++;
                            }
                        }
                        else
                        {
                            // Filtered out, never sent
                        }

                        // If the proxy function has been assigned then apply the proxy
                        if ( _pframeShouldProxy != nullptr )
                        {
                            HamJet::Protocols::ISO11783Protocol::Address proxyAddress( HamJet::Protocols::ISO11783Protocol::Address::AddressNull );
                            if ( ( *_pframeShouldProxy )( pframeBuffer->CANContent, pfetchBufferPort->PortID, psendBufferPort->PortID, proxyAddress ) )
                            {
                                auto* ptxFrame = TXCANFramePool::Claim( pframeBuffer->CANContent.Identifier() );
                                if ( ptxFrame != nullptr )
                                {
                                    // Copy data
                                    ptxFrame->CANContent = pframeBuffer->CANContent;
                                    // Change address
                                    ptxFrame->CANContent.SetSource( proxyAddress );
                                    if ( psendBufferPort->Send( *ptxFrame ) )
                                    {
                                        // Success!!! Count these as bridged - create a separate counter if required
                                        _bridged++;
                                    }
                                    else
                                    {
                                        // Bridge failure - count these as bridging errors - create a separate counter if required
                                        _bridgingErrors++;
                                    }

                                    ptxFrame->ReleaseClaim();
                                }
                                else
                                {
                                    // Can't claim - count these as bridging errors - create a separate counter if required
                                    _bridgingErrors++;
                                }
                            }
                        }
                        else
                        {
                            // no proxy
                        }
                    }
                }

                _nextInitialFetchPortIndex = IncrementRotatingIndex( _nextInitialFetchPortIndex, _frameBufferPorts.Count() );

                if ( ( _pframeShouldBeReceived != nullptr ) &&
                    ( !( *_pframeShouldBeReceived )( pframeBuffer->CANContent, pfetchBufferPort->PortID ) ) )

                {
                    // The filter says not to pass this frame up the comms stack

                    // -:BPRXCFBOWNERCLAIM:-
                    // -:GBPRXCFBOWNERCLAIM:-
                    // Finished with the CANFrameBuffer claimed in 'Fetch()' so release it...
                    pframeBuffer->ReleaseClaim();

                    pframeBuffer = nullptr;
                }
            }
        }

        return pframeBuffer;
    }


    /// @see ICANFrameBufferPort::Flush
    ///
    void BusBridge::Flush()
    {
        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *( _frameBufferPorts.Item( i ) );

            pframeBufferPort->Flush();
        }
    }


    /// @see ICANFrameBufferPort::HasFrameBuffersToFetch
    ///
    bool BusBridge::HasFrameBuffersToFetch() const
    {
        bool hasFrameBuffersToFetch = false;

        // See if any framebuffer ports have frame buffers to fetch.
        //
        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *( _frameBufferPorts.Item( i ) );

            if ( pframeBufferPort->HasFrameBuffersToFetch() )
            {
                hasFrameBuffersToFetch = true;
                break;
            }
        }

        return hasFrameBuffersToFetch;
    }


    /// @see ICANFrameBufferPort::HasFrameBuffersToSend
    ///
    bool BusBridge::HasFrameBuffersToSend() const
    {
        bool hasFrameBuffersToSend = false;

        // See if any framebuffer ports have frame buffers to send.
        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *( _frameBufferPorts.Item( i ) );

            if ( pframeBufferPort->HasFrameBuffersToSend() )
            {
                hasFrameBuffersToSend = true;
                break;
            }
        }

        return hasFrameBuffersToSend;
    }


    /// @see ICANFrameBufferPort::HasCommsConnected
    ///
    bool BusBridge::HasCommsConnected() const
    {
        return true;
    }


    /// @see ICANFrameBufferPort::FramesSent
    ///
    uint32_t BusBridge::FramesSent() const
    {
        uint32_t total = 0;

        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *(_frameBufferPorts.Item( i ));

            total += pframeBufferPort->FramesSent();
        }

        return total;
    }

    /// @see ICANFrameBufferPort::FramesUnsent
    ///
    uint16_t BusBridge::FramesUnsent() const
    {
        uint16_t total = 0;

        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *(_frameBufferPorts.Item( i ));

            if ( pframeBufferPort->FramesUnsent() == UINT16_MAX )
            {
                return UINT16_MAX;
            }
            total += pframeBufferPort->FramesUnsent();
        }

        return total;
    }

    /// @see ICANFrameBufferPort::FramesUnfetched
    ///
    uint16_t BusBridge::FramesUnfetched() const
    {
        uint16_t total = 0;

        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *(_frameBufferPorts.Item( i ));

            if ( pframeBufferPort->FramesUnfetched() == UINT16_MAX )
            {
                return UINT16_MAX;
            }
            total += pframeBufferPort->FramesUnfetched();
        }

        return total;
    }

    /// @see ICANFrameBufferPort::DumpCounter
    ///
    void BusBridge::DumpCounters() const
    {
        Trace::WriteLine( "Bus Bridge" );
        Trace::WriteLine( "  FramesFetched  %u", FramesFetched() );
        Trace::WriteLine( "  FramesSent     %u", FramesSent() );
        Trace::WriteLine( "  FramesBridged  %u", _bridged );
        Trace::WriteLine( "  BridgingErrors %d", _bridgingErrors );
        Trace::WriteLine( "" );

        for ( uint32_t i = 0; i < _frameBufferPorts.Count(); i++ )
        {
            ICANFrameBufferPort* pframeBufferPort = *( _frameBufferPorts.Item( i ) );

            pframeBufferPort->DumpCounters();
        }
    }

    uint32_t BusBridge::IncrementRotatingIndex( uint32_t index, uint32_t count )
    {
        _DEBUG_ASSERT_( index < count );
        uint32_t nextIndex = index + 1;

        if ( nextIndex >= count )
        {
            nextIndex = 0;
        }

        return nextIndex;
    }

}
}
}
