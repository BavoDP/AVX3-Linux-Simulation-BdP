///
/// A BusBridge ...
///

#pragma once

// Includes
#include "HamRTime/Compatibility.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJProtocol/Protocol.h"
#include "HJHAL/HAL.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "HJDataLinkComms/BusBridgeDiagnostics.h"
#include "HJDataLinkComms/CANFramePool.h"


// Defines

class TestBusBridge;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Constant data

    // Types

    /// A BusBridge ...
    ///
    class BusBridge : public ICANFrameBufferPort, public BusBridgeDiagnostics
    {
    public:
        // Filters used to control which frames are bridged from one port to another
        // frame, Source PortID, Target PortID
        //
        using BridgedFrameFilter = HamJet::RTE::Patterns::IFunctor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                   HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort>;

        using BridgedFrameFilterFunction = HamJet::RTE::Patterns::Function<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                           HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort>;

        using BridgedFrameFilterFunctor = HamJet::RTE::Patterns::Functor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                         HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort>;

        using BridgedFrameFilterLambda = HamJet::RTE::Patterns::FunctorLambda<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                              HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort>;

        // Filters used to control which frames are sent on a specific port
        // frame, Target PortID
        //
        using SentFrameFilter = HamJet::RTE::Patterns::IFunctor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                HamJet::Drivers::HWMap::CANPort>;

        using SentFrameFilterFunction = HamJet::RTE::Patterns::Function<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                        HamJet::Drivers::HWMap::CANPort>;

        using SentFrameFilterFunctor = HamJet::RTE::Patterns::Functor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                      HamJet::Drivers::HWMap::CANPort>;

        using SentFrameFilterLambda = HamJet::RTE::Patterns::FunctorLambda<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                           HamJet::Drivers::HWMap::CANPort>;

        // Filters used to filter out frames received on a specific port from being passed up the stack
        // frame, Source PortID
        //
        using ReceivedFrameFilter = HamJet::RTE::Patterns::IFunctor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                    HamJet::Drivers::HWMap::CANPort>;

        using ReceivedFrameFilterFunction = HamJet::RTE::Patterns::Function<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                            HamJet::Drivers::HWMap::CANPort>;

        using ReceivedFrameFilterFunctor = HamJet::RTE::Patterns::Functor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                          HamJet::Drivers::HWMap::CANPort>;

        using ReceivedFrameFilterLambda = HamJet::RTE::Patterns::FunctorLambda<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                               HamJet::Drivers::HWMap::CANPort>;

        // Proxy used to proxy through frames received on a specific port to other ports
        //
        using FrameProxy = HamJet::RTE::Patterns::IFunctor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                           HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort,
                                                           HamJet::Protocols::ISO11783Protocol::Address&>;

        using FrameProxyFunction = HamJet::RTE::Patterns::Function<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                   HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort,
                                                                   HamJet::Protocols::ISO11783Protocol::Address&>;

        using FrameProxyFunctor = HamJet::RTE::Patterns::Functor<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                 HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort,
                                                                 HamJet::Protocols::ISO11783Protocol::Address&>;

        using FrameProxyLambda = HamJet::RTE::Patterns::FunctorLambda<bool, const HamJet::Protocols::ISO11783Protocol::CANFrame&,
                                                                      HamJet::Drivers::HWMap::CANPort, HamJet::Drivers::HWMap::CANPort,
                                                                      HamJet::Protocols::ISO11783Protocol::Address&>;

        /// Create a new BusBridge
        ///
        BusBridge( uint32_t portCount );

        /// Add an ICANFrameBufferPort to the list of frame ports
        /// to bridge between.
        ///
        bool AddCANFrameBufferPort( ICANFrameBufferPort& frameBufferPort );

        /// @see ICANFrameBufferPort::Send
        /// This will send to all the frameBufferPorts
        ///
        bool Send( CANFrameBuffer& frameBuffer ) override;

        /// @see ICANFrameBufferPort::Fetch
        ///
        CANFrameBuffer* Fetch() override;

        /// @see ICANFrameBufferPort::Flush
        ///
        void Flush() override;

        /// @see ICANFrameBufferPort::HasFrameBuffersToFetch
        ///
        bool HasFrameBuffersToFetch() const override;

        /// @see ICANFrameBufferPort::HasFrameBuffersToSend
        ///
        bool HasFrameBuffersToSend() const override;

        /// @see ICANFrameBufferPort::HasCommsConnected
        ///
        bool HasCommsConnected() const override;

        /// CANFrameBufferPortDiagnostics:

        /// @see CANFrameBufferPortDiagnostics::FramesFetched
        ///
        uint32_t FramesFetched() const override { return _fetched; }

        /// @see CANFrameBufferPortDiagnostics::FramesSent
        ///
        uint32_t FramesSent() const override;

        /// @see CANFrameBufferPortDiagnostics::FramesUnsent
        ///
        uint16_t FramesUnsent() const override;

        /// @see CANFrameBufferPortDiagnostics::FramesUnfetched
        ///
        uint16_t FramesUnfetched() const override;

        /// @see ICANFrameBufferPort::DumpCounters
        ///
        void DumpCounters() const override;

        /// Set a filter to control which frames are bridged from one port to another
        /// The filter should return true if the frame should be bridged
        /// This filter is applied independently from the ReceivedFrameFilter
        /// so frames may be bridged but not received, or vice versa
        ///
        void SetBridgedFrameFilter( const BusBridge::BridgedFrameFilter& frameShouldBridge ) { _pframeShouldBridge = &frameShouldBridge; }

        /// Set a filter to control which frames are sent on a port
        /// The filter should return true if the frame should be sent
        /// This filter is applied independently from the BridgedFrameFilter and ReceivedFrameFilter
        /// so frames may be bridged or received but not sent, or vice versa
        ///
        void SetSentFrameFilter( const BusBridge::SentFrameFilter& frameShouldBeSent ) { _pframeShouldBeSent = &frameShouldBeSent; }

        /// Set a filter to control which frames are received and passed up the stack.
        /// The filter should return true if the frame should be received.
        /// This filter is applied independently from the BridgedFrameFilter
        /// so frames may be bridged but not received, or vice versa
        ///
        void SetReceivedFrameFilter( const BusBridge::ReceivedFrameFilter& frameShouldBeReceived )
        {
            _pframeShouldBeReceived = &frameShouldBeReceived;
        }

        /// Set a proxy to control which frames are proxied from one port to another
        /// The proxy should return a valid address for the proxy if the frame should be proxied
        /// Proxy is applied independently from the frame filters.
        ///
        void SetFrameProxy( const BusBridge::FrameProxy& frameShouldProxy ) { _pframeShouldProxy = &frameShouldProxy; }

    protected:
        static const bool _Trace = false;

        virtual void ProcessFrame( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame, HamJet::Drivers::HWMap::CANPort portID )
        {
            (void)frame; (void)portID;
        };

        // Diagnostics
        uint32_t _fetched;

    private:
        uint32_t IncrementRotatingIndex( uint32_t index, uint32_t count );
        HamJet::RTE::Collections::List<ICANFrameBufferPort*> _frameBufferPorts;
        uint32_t _nextInitialFetchPortIndex;
        friend class ::TestBusBridge;

        /// Pointer to Frame filtering function that decides if the frames should be bridged
        ///
        const BridgedFrameFilter* _pframeShouldBridge;

        /// Pointer to Frame filtering function that decides if the frames should be sent
        ///
        const SentFrameFilter* _pframeShouldBeSent;

        /// Pointer to Frame filtering function that decides if the frames should be received
        ///
        const ReceivedFrameFilter* _pframeShouldBeReceived;

        /// Pointer to Frame proxy function that decides if the frames should be proxied
        ///
        const FrameProxy* _pframeShouldProxy;
    };
}
}
}
