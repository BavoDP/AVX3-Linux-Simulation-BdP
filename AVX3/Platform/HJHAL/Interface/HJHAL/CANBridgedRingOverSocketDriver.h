/// CANBridgedRingOverSocketDriver
///   This extends the basic functionality of the socket driver which does the encoding and decoding between CAN and UDP.
///   The driver contains two physical CAN drivers accessing the same physical bus. On a single jet, both drivers are
///   connected to the same physical bus. On multiple jet, the CAN drivers are connected in series to the physical bus
///   following a ring topology.
///   The main feature of this driver is the ability to bridge the CAN frame to the other CANPort to make it visible
///   anywhere on the ring bus. Bridging rules apply based on RingStatus which is influenced by the PropulsionLineLocation.
///
///  Reference: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2020-04 CCU\Work\Network Routing & Bridging Model"

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/HAL.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingDriverCommon.h"

#include "IPCProtocol/Protocol.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{

    class CANBridgedRingOverSocketDriver : public CANOverSocketDriver, public RingDriver
    {

    public:
        CANBridgedRingOverSocketDriver( SocketDriver& start, SocketDriver& end );
        virtual ~CANBridgedRingOverSocketDriver() = default;

        /// @see    CANDriver::Send()
        /// Send CAN frame via the CAN Device.
        /// The implementation differs from the STM32F4 hardware as there is no interrupts.
        /// Four steps involved.
        ///     1. Send out all queued messages for each _port
        ///     2. Save source address information as monitoredAddress. This will be used to detect ring fault
        ///     3. Append the list of SourceAddress to identify frame coming send by this node.
        ///     3. Send out the frame
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::Fetch()
        /// For this driver, the _rxFrameQueue is filled from the call HasFrameToFetch(). Thus in this function
        ///   it fetch a single CAN frame from the receive queue.
        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::HasDataToFetch()
        /// Returns true if there is data to fetch
        ///
        /// Given that there is no thread or interrupt that will fill the rxQueue, it extends this implementation in Win32
        /// to read both socket for can message and fill the _rxFrameQueue
        bool HasFramesToFetch() override;

        /// @see    CANDriver::DumpCounters()
        void DumpCounters() override;

        /// @see    CANDriverDiagnostics::HasFault()
        bool HasFault() const override;

        void SetRingStatus( RingStatus status ) override;

    protected:
        // PENDING: What is the ideal size of MinQueue???
        using CANFrames = HamJet::RTE::Collections::MinQueue<HamJet::Protocols::BaseProtocol::CANFrame, 40>;
        using ISOCANAddress = HamJet::Protocols::ISO11783Protocol::Address;

        enum class CANPortIndex
        {
            CAN1,
            CAN2
        };

        struct CANPort
        {
            explicit CANPort( SocketDriver& socket, CANPortIndex portIndex ) :
                Socket( socket ),
                PortIndex ( portIndex ),
                DroppedBridgedMessageCount( 0 )
            {}

            SocketDriver& Socket;
            CANFrames TxQueue;
            CANPortIndex PortIndex;
            uint32_t DroppedBridgedMessageCount = 0;
        };

        SocketDriver* GetActiveSocket() override;
        bool SendOn( SocketDriver& socket, const HamJet::Protocols::BaseProtocol::CANFrame& frame );
        bool FetchOn( SocketDriver& socket, HamJet::Protocols::BaseProtocol::CANFrame& frame );
        bool BridgeThisFrame( CANPortIndex source, HamJet::Protocols::ISO11783Protocol::CANFrame& isoCANFrame ) const;
        bool AddFrameToTxQueue( CANPort& canPort, const HamJet::Protocols::BaseProtocol::CANFrame& frame );
        bool IsEndPortPowered() const;
        void SendPendingTxFrames();

        CANFrames _rxFrameQueue;
        CANPort _startPort;
        CANPort _endPort;
        SocketDriver* _pactiveSocket;

        static HamJet::Drivers::HWMap::InputPin _powerOnDetectPin;
        HamJet::RTE::Collections::ReferenceVector<CANPort, 2> _canPorts;

        // Ring Fault detection:
        //  A ring fault is detected by recording the SourceAddress of CANFrame then start the timer. When the recorded SourceAddress
        //  match any of the received frame, the timer is stopped and thus message completes a loop. When timer expires, the recorded SourceAddress
        //  did not complete the loop. This indicates that the ring is broken.

        // used for Ring Broken detection and bridge decision (to identify CANFrames not send but this Micro)
        ISOCANAddress _monitoredSourceAddress = ISOCANAddress::AddressNull;
        HamJet::RTE::Timing::ExpiryTimer _ringStatusCheckTimerExpiry;

        //HLDM #579. The expiry timeout is 40 ms for STM32. Set this to 100ms for Simulation
        static constexpr uint32_t _RingCheckForBrokenStatusExpiryTimeout = 100;

        // used for identifying frames sent by this micro.
        CANBridgeRingDriverCommon::AddressBuffer _mySourceAddresses;
    };

}
}
