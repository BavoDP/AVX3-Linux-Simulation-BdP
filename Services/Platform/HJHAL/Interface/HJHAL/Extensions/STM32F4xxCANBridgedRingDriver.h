/// STM32F4xxCANBridgedRingDriver
///   This extends the basic functionality of STM32F4xxCANDriver.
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
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJHAL/Extensions/STM32F4xxCANRingDriver.h"
#include "HJHAL/RingDriver.h"
#include "HJHAL/CANBridgedRingDriverCommon.h"

// Types
namespace HamJet {
namespace Drivers
{

    /// STM32F4xx CAN Bridged Ring Driver interface implementation.
    /// This extends the functionality provided by the base STM32F4xxCANDriver.
    ///
    class STM32F4xxCANBridgedRingDriver : public STM32F4xxCANRingDriver
    {
    public:

        /// STM32F4xxCANRingDriver Constructor
        ///
        /// @param  start        CANA peripheral to use
        /// @param  end          CANB peripheral to use
        /// @param  prxEvent     Event used to signal messages in the Rx Queue - may be 'nullptr'
        /// @param  ptxEvent     Event used to signal space available in the Tx Mailboxes - may be 'nullptr'
        /// @param  bitRate      CAN bit rate to use in bits per second
        /// @param  rxFrameQueue Receive buffer queue (initialise using RawCANFrameQueue type)
        /// @param  config       The selected configuration options for the driver instance
        ///
        STM32F4xxCANBridgedRingDriver( STM32F4xxCANDriver::Port start,
                                       STM32F4xxCANDriver::Port end,
                                       HamJet::RTE::Blocking::ISettable* prxEvent,
                                       HamJet::RTE::Blocking::ISettable* ptxEvent,
                                       uint32_t bitRate,
                                       RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                       CANDriver::Config config = CANDriver::Config::DefaultConfig );

        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;
        void DumpCounters() override;
        void SetRingStatus( RingStatus status ) override;


    protected:
        bool SendOn( CANRegisters& canBase, const HamJet::Protocols::BaseProtocol::CANFrame& frame );

    private:
        // PENDING: Really just a random queue size here. To be fine tuned.
        using RawCANFrameQueue = HamJet::RTE::Collections::MinQueue<RawCANFrame, 24>;
        using ISOCANAddress = HamJet::Protocols::ISO11783Protocol::Address;

        struct CANPort
        {
            explicit CANPort( STM32F4xxCANDriver::Port port ) :
                CANBase( *(CANRegisters*)static_cast<uint32_t>(port) ),
                PortIndex( port )
            {}

            CANRegisters& CANBase;
            // Queue for queuing up messages from the application code
            RawCANFrameQueue TxApplicationQueue;
            // Queue for queuing up messages that we need to bridge across to the other CAN port.
            RawCANFrameQueue TxBridgeQueue;
            STM32F4xxCANDriver::Port PortIndex;
            uint32_t DroppedBridgedMessageCount = 0;
        };

        bool AddFrameToTxQueue( CANPort& canPort, const HamJet::Protocols::BaseProtocol::CANFrame& frame );
        bool BridgeThisFrame( STM32F4xxCANDriver::Port port, HamJet::Protocols::ISO11783Protocol::CANFrame& isoCANFrame ) const;
        bool IsEndPortPowered() const;

        /// Return true if all messages in the queue have been sent OK.
        ///
        bool SendQueue( RawCANFrameQueue& queue, CANRegisters& canBase );

        /// Try sending out the queued messages on this port.
        ///
        void SendPendingTxFrames( STM32F4xxCANDriver::Port port );

        CANPort _startPort;
        CANPort _endPort;

        using CANPorts = HamJet::RTE::Collections::ReferenceVector<CANPort, 2>;
        CANPorts _canPorts;

        static HamJet::Drivers::HWMap::InputPin _powerOnDetectPin;

        ISOCANAddress _monitoredSourceAddress = ISOCANAddress::AddressNull;
        HamJet::RTE::Timing::ExpiryTimer _ringStatusCheckTimerExpiry;

        //HLDM #579. 300ms appears to be good with TwinJet CCU and 3 other units (SDU, DLU and HJU)
        //  PENDING: Revisit this value
        static constexpr uint32_t _RingCheckForBrokenStatusExpiryTimeout = 300;

        // used for identifying frames sent by this micro.
        CANBridgeRingDriverCommon::AddressBuffer _mySourceAddresses;

    public:
        // These members are public only for access from ISRs.

        /// Instance-specific IRQ handlers.
        void TxIsrFunc(STM32F4xxCANDriver::Port port) override;
        void Rx0IsrFunc(STM32F4xxCANDriver::Port port) override;
    };
}
}
