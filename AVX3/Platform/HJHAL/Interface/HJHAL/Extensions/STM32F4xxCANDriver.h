/// STM32F4xx implementation of CAN Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/CANDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HJDataUtilities/BitArithmetic.h"

// Types
namespace HamJet {
namespace Drivers
{
    // Forward Declaration of CAN Register structure and CAN Tx Mailbox structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the structures - that's the whole point of having a Driver.
    struct CANRegisters;
    struct CANTxMailbox;

    /// STM32F4xx CAN Driver interface implementation.
    ///
    class STM32F4xxCANDriver : public CANDriver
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

        enum class Port : uint32_t
        {
            CAN1 = 0x40006400,
            CAN2 = 0x40006800
        };

        /// STM32F4xxCANDriver Constructor.
        /// NOTE that the Rx Queue is made on the HEAP
        ///  - HEAP Usage = sizeof(RawCANFrame) * (rxQueueSize + 1)
        ///
        /// @param  port         CAN peripheral to use
        /// @param  prxEvent     Event used to signal messages in the Rx Queue - may be 'nullptr'
        /// @param  ptxEvent     Event used to signal space available in the Tx Mailboxes - may be 'nullptr'
        /// @param  bitRate      CAN bit rate to use in bits per second
        /// @param  rxFrameQueue Receive buffer queue (initialise using RawCANFrameQueue type)
        /// @param  config       The selected configuration options for the driver instance
        ///
        STM32F4xxCANDriver( enum Port port,
                            HamJet::RTE::Blocking::ISettable* prxEvent,
                            HamJet::RTE::Blocking::ISettable* ptxEvent,
                            uint32_t bitRate,
                            RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                            CANDriver::Config config = CANDriver::Config::DefaultConfig );

        /// Constructor to use when we don't want to initialise hardware.
        /// Used in extensions based on this driver that will initialise the
        /// hardware themselves.
        /// NOTE that the Rx Queue is made on the HEAP
        ///  - HEAP Usage = sizeof(RawCANFrame) * (rxQueueSize + 1)
        /// NOTE that this leaves _pcanBase UN-INITIALISED (i.e. as 'nullptr').
        /// Overriding class will need to ensure it is correctly set before
        /// it is used.
        ///
        /// @param  prxEvent     Event used to signal messages in the Rx Queue - may be 'nullptr'
        /// @param  ptxEvent     Event used to signal space available in the Tx Mailboxes - may be 'nullptr'
        /// @param  rxFrameQueue Receive buffer queue (initialise using RawCANFrameQueue type)
        ///
        STM32F4xxCANDriver( HamJet::RTE::Blocking::ISettable* prxEvent,
                            HamJet::RTE::Blocking::ISettable* ptxEvent,
                            RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue );

        // Overides from CANDriver
        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& ) override;
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& ) override;
        bool HasFramesToFetch() override;
        void DumpCounters() override;
        void ApplyFilter( CANFrameFilter filter ) override;
        bool HasFault() const override;

        // Overrides from CANDriverDiagnostics
        uint16_t DeviceReceiveErrors() const override;
        uint16_t DeviceTransmitErrors() const override;

    protected:
        CANRegisters* _pcanBase;

        CANTxMailbox* GetNextTxMailbox( const HamJet::Protocols::BaseProtocol::CANFrame& frame );
        bool IsTxMailboxAvailable( const HamJet::Protocols::BaseProtocol::CANFrame& frame );
        void InitialiseCANPeripheral( STM32F4xxCANDriver::Port port, uint32_t bitRate,
                                      CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ );
        void ReadOutRawFrame( RawCANFrame& rxFrame, CANRegisters* const pcanBase, bool releaseMailBox = true );

        //Helper class
        void SetCANRegister( CANRegisters* const pcanBase );
        uint16_t DeviceRxErrors( CANRegisters& canBase ) const;
        uint16_t DeviceTxErrors( CANRegisters& canBase ) const;

        // Structure representing a single CAN Frame in the format of the uP
        // registers - i.e. exactly as you would read-out/load-into the CAN
        // peripheral.
        // This is intended to be translated to/from the generic CANFrame structure
        // at a suitable time.
        // This is to make reading out (which is done under interrupt) really fast.
        struct RawCANFrame
        {
            uint32_t Identifier;
            uint32_t DataLengthAndTimeStamp;
            uint32_t ReceivedPortIndex;
            /// The payload in this frame
            uint32_t Data[2];

            // Convert our raw frame data into CANFrame
            void ConvertToCANFrame( HamJet::Protocols::BaseProtocol::CANFrame& canFrame );
            static_assert( HamJet::Protocols::BaseProtocol::CANFrame::DataCapacity == sizeof( Data ), "Data capacities do not match!" );
        };

        /// This CAN Driver uses a Q containing "raw" Rx message frames. They
        /// are read out from the CAN into the Q in the receive interrupt.
        /// The queue itself is allocated elsewhere.
        RTE::Collections::BaseMinQueue<RawCANFrame>& _rxFrameQueue;

        uint32_t _filterIndex = 0;

        static uint32_t DetermineBTR( uint32_t pclk, uint32_t bitRate );
        static void InitialiseExtendedIdFilter( uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1 );
        static void InitialiseStandardIdFilter( uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1 );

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
        /// Virtual so they can be over-ridden by STM32F4xx CAN Driver sub-classes.
        virtual void TxIsrFunc( enum Port port );
        virtual void Rx0IsrFunc( enum Port port );
        virtual void Rx1IsrFunc( enum Port port );
        virtual void StatusIsrFunc( enum Port port );

        /// Translate CAN Synchronisation Jump Width for the Bit Timing Register
        static uint32_t TO_BTR_SJW( uint32_t x );
        /// Translate CAN Time Segment 2 for the Bit Timing Register
        static uint32_t TO_BTR_TS2( uint32_t x );
        /// Translate CAN Time Segment 1 for the Bit Timing Register
        static uint32_t TO_BTR_TS1( uint32_t x );
        /// Translate CAN Baud Rate Prescaler for the Bit Timing Register
        static uint32_t TO_BTR_BRP( uint32_t x );


        // Translate 29-bit and 11-bit CAN Identifiers to 32-bit CAN Peripheral
        // 'Identifier'-type register value (and vice versa).
        // 'Identifier'-type Registers are: TIxR; RIxR; and FiRx
        static uint32_t ID11_TO_IDREG32( uint32_t id );
        static uint32_t ID29_TO_IDREG32( uint32_t id );
        static uint32_t IDREG32_TO_ID11( uint32_t reg );
        static uint32_t IDREG32_TO_ID29( uint32_t reg );

        // Translate CAN DLC value to 32-bit CAN Peripheral 'Data-Length'-type register
        // value (and vice versa).
        // 'Data-Length'-type Registers are: TDTxR; and RDTxR
        static uint32_t DLC_TO_DLCREG32( uint32_t dlc );
        static uint32_t DLCREG32_TO_DLC( uint32_t reg );
        static uint32_t TIME_TO_DLCREG32( uint32_t time );
        static uint32_t DLCREG32_TO_TIME( uint32_t reg );

        /// Store a pointer to this object statically for access from the ISRs.
        static STM32F4xxCANDriver* _pcan1;
        static STM32F4xxCANDriver* _pcan2;
    };

}
}
