/// STM32F3xx implementation of CAN Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/CANDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Collections/MinQueue.h"

// Types
namespace HamJet {
namespace Drivers
{
    // Forward Declaration of CAN Register structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the register structure - that's the whole point of having a Driver.
    struct CANRegisters;

    /// STM32F3xx CAN Driver interface implementation.
    ///
    class STM32F3xxCANDriver : public CANDriver
    {
    protected:
        /// Forward define for a constructor parameter
        struct RawCANFrame;

     public:
        /// Use this type to construct the rxFrameQueue to pass to the constructor
        /// Declaring a using alias like this means we don't explicitly expose the
        /// RawCANFrame type.
        ///
        template<uint32_t N>
        using RawCANFrameQueue = RTE::Collections::MinQueue<RawCANFrame, N>;

        /// STM32F3xxCANDriver Constructor.
        /// NOTE that the Rx Queue is made on the HEAP
        ///  - HEAP Usage = sizeof(RawCANFrame) * (rxQueueSize + 1)
        ///
        /// @param  prxEvent     Event used to signal messages in the Rx Queue - may be 'nullptr'
        /// @param  ptxEvent     Event used to signal space available in the Tx Mailboxes - may be 'nullptr'
        /// @param  bitRate      CAN bit rate to use in bits per second
        /// @param  rxFrameQueue Receive buffer queue (initialise using RawCANFrameQueue type)
        /// @param  config       The selected configuration options for the driver instance
        ///
        STM32F3xxCANDriver( HamJet::RTE::Blocking::ISettable* prxEvent,
                            HamJet::RTE::Blocking::ISettable* ptxEvent,
                            uint32_t bitRate,
                            RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                            CANDriver::Config config = CANDriver::Config::DefaultConfig );

        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& ) override;
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& ) override;
        bool HasFramesToFetch() override;
        void DumpCounters() override;
        void ApplyFilter( CANFrameFilter filter ) override;
        bool HasFault() const override;

        uint16_t DeviceReceiveErrors() const override;
        uint16_t DeviceTransmitErrors() const override;

    protected:
        // There is only 1 CAN in the F3 so this can be constant - I'd prefer to use
        // a reference (so it can never be NULL), but we can't do a const&
        static CANRegisters* const CANBase;

        // Structure representing a single CAN Frame in the format of the uP
        // registers - i.e. exactly as you would read-out/load-into the CAN
        // peripheral.
        // This is intended to be translated to/from the generic CANFrame structure
        // at a suitable time.
        // This is to make reading out (which is done under interrupt) really fast.
        struct RawCANFrame
        {
            uint32_t Identifier;
            uint32_t DataLength;
            /// The payload in this frame
            uint32_t Data[2];
        };

        /// This CAN Driver uses a Q containing "raw" Rx message frames. They
        /// are read out from the CAN into the Q in the receive interrupt.
        /// Queue depth is set at construction - and it's a MinQueue so the
        /// The queue itself is allocated elsewhere.
        RTE::Collections::BaseMinQueue<RawCANFrame>& _rxFrameQueue;

        uint32_t _filterIndex = 0;

        static uint32_t DetermineBTR(uint32_t pclk, uint32_t bitRate);
        static void InitialiseFilter(uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1);

        // ISR Priorities (Priority 0 = highest; 15 = lowest)
        static const uint32_t TXPrePriority = 1;
        static const uint32_t TXSubPriority = 2;
        static const uint32_t RX0PrePriority = 1;
        static const uint32_t RX0SubPriority = 2;
        static const uint32_t RX1PrePriority = 0;
        static const uint32_t RX1SubPriority = 0;
        static const uint32_t SCEPrePriority = 7;
        static const uint32_t SCESubPriority = 7;

        /// Fixed value of SJW (in Time Quanta)
        static const uint32_t BitRateSJW = 2;
        /// Total Number of Tx Mailboxes available
        static const uint32_t TxMailboxCapacity = 3;

        static const uint32_t PriorityOffset = 26;
        /// Identifiers with a value less than 0x14000000 are high priority and use mailboxes 0 and 1.
        /// Identifiers with a value equal or higher are low priority and use mailbox 2.
        static const uint32_t PriorityThreshold = 5 << PriorityOffset;

        static const uint32_t ErrorActiveThreshold = 96;

    public:
        // These members are public only for access from ISRs.

        /// Instance-specific IRQ handlers.
        /// Virtual so they can be over-ridden by STM32F3xx CAN Driver sub-classes.
        virtual void TxIsrFunc();
        virtual void Rx0IsrFunc();
        virtual void Rx1IsrFunc();
        virtual void StatusIsrFunc();

        /// Store a pointer to this object statically for access from the ISRs.
        static STM32F3xxCANDriver* _pcan;
    };

}
}
