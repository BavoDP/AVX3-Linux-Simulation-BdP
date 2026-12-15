/// STM32F4xx implementation of CAN Ring Driver.
/// This extends the functionality provided by the base STM32F4xxCANDriver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxCANDriver.h"
#include "HJHAL/RingDriver.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// STM32F4xx CAN Driver interface implementation.
    /// This extends the functionality provided by the base STM32F4xxCANDriver.
    ///
    class STM32F4xxCANRingDriver : public STM32F4xxCANDriver, public RingDriver
    {
    public:

        /// STM32F4xxCANRingDriver Constructor
        ///
        /// @param  portA        CANA peripheral to use
        /// @param  portB        CANB peripheral to use
        /// @param  prxEvent     Event used to signal messages in the Rx Queue - may be 'nullptr'
        /// @param  ptxEvent     Event used to signal space available in the Tx Mailboxes - may be 'nullptr'
        /// @param  bitRate      CAN bit rate to use in bits per second
        /// @param  rxFrameQueue Receive buffer queue (initialise using RawCANFrameQueue type)
        /// @param  config       The selected configuration options for the driver instance
        ///
        STM32F4xxCANRingDriver(STM32F4xxCANDriver::Port portA,
                                STM32F4xxCANDriver::Port portB,
                                HamJet::RTE::Blocking::ISettable* prxEvent,
                                HamJet::RTE::Blocking::ISettable* ptxEvent,
                                uint32_t bitRate,
                                RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                CANDriver::Config config = CANDriver::Config::DefaultConfig );

        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& ) override;
        void DumpCounters() override;
        void ApplyFilter( CANFrameFilter filter ) override;
        bool HasFault() const override;

        uint16_t DeviceReceiveErrors() const override;
        uint16_t DeviceTransmitErrors() const override;

    private:
        static const uint8_t _BrokenRingThreshold = 3;

        enum class MessageType : bool
        {
            NewMessage = false,
            DuplicateMessage = true
        };

        /// Checks to see if the broken ring grace count is less than the threshold.
        /// If it isn't it will set the ring to Broken.
        ///
        void CheckBrokenRingGraceCount();

        CANRegisters& _canBase1;
        CANRegisters& _canBase2;

        STM32F4xxCANDriver::Port _port;
        MessageType _lastMessageType;
        uint32_t _lastTxIdentifier;
        uint32_t _lastRxIdentifier;
        bool _txd;
        uint8_t _brokenRingGraceCount;

    public:
        // These members are public only for access from ISRs.

        /// Instance-specific IRQ handlers.
        void TxIsrFunc(STM32F4xxCANDriver::Port port) override;
        void Rx0IsrFunc(STM32F4xxCANDriver::Port port) override;
    };

}
}
