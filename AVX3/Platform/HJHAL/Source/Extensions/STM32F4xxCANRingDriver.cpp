/// STM32F4xx implementation of CAN Ring Driver.
///


// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxCANRingDriver.h"
// Other uP Functions needed to support this Driver
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/BitArithmetic.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef CAN1
#undef CAN2

using HamJet::RTE::Blocking::ISettable;
using HamJet::Protocols::BaseProtocol::CANFrame;

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;

/// STM32F4xxCANRingDriver Constructor
///
STM32F4xxCANRingDriver::STM32F4xxCANRingDriver( STM32F4xxCANDriver::Port port1,
                                        STM32F4xxCANDriver::Port port2,
                                        HamJet::RTE::Blocking::ISettable* prxEvent,
                                        HamJet::RTE::Blocking::ISettable* ptxEvent,
                                        uint32_t bitRate,
                                        RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                        CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ )
   : STM32F4xxCANDriver( prxEvent, ptxEvent, rxFrameQueue ),
     _canBase1( *(CANRegisters*)static_cast<uint32_t>(port1) ),
     _canBase2( *(CANRegisters*)static_cast<uint32_t>(port2) ),
    _port( Port::CAN2 ),
    _lastMessageType( MessageType::DuplicateMessage ),
    _lastTxIdentifier( 0 ),
    _lastRxIdentifier( 0 ),
    _txd( false ),
    _brokenRingGraceCount( 0 )
{
    uint32_t count;

    // Assume the ring is working on startup
    SetRingStatus( RingStatus::Working );
    // Un-supported Error Counts:
    // ReceiveErrors
    // TransmitErrors
    // ModeChanges
    // BusOffs
    // MissingAcks

    // However these may be supported from the base CANRingDriver

    // Supported Error Counts
    RxOverruns = 0;

    // AX: The following used to be simplified with two calls to InitialiseCANPeripheral(...)
    //     However that seems to cause problems. See #7731

    // Enable Peripheral Clock for CAN1 and CAN2
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN | RCC_APB1ENR_CAN2EN;
    // Reset CAN peripheral
    RCC->APB1RSTR = RCC_APB1RSTR_CAN1RST | RCC_APB1RSTR_CAN2RST;
    RCC->APB1RSTR = 0;

    // Initialise the CAN Peripherals
    // Enter CAN Init mode and clear all master control bits
    _canBase1.MCR = CAN_MCR_INRQ;
    _canBase2.MCR = CAN_MCR_INRQ;
    count = 0;
    while ( ( ( _canBase1.MSR & CAN_MSR_INAK ) == 0 ) && ( ( _canBase2.MSR & CAN_MSR_INAK ) == 0 ) && count < 100000 )
    {
        count++;
    }
    _DEBUG_ASSERT_( count < 100000 );

    // Time-Triggered CAN Mode = ON
    // Auto Bus-Off Management = ON
    // Auto Wake-Up Mode = OFF
    // Rx FIFO Locked Mode = OFF
    // No Auto Re-Tx = OFF (i.e. - Auto Re-Tx is ON)
    // Tx FIFO Priority = Request Order

    // Time-Triggered CAN Mode = ON
    // Auto Bus-Off Management = ON
    // Auto Wake-Up Mode = OFF
    // No Auto Re-Tx = OFF (i.e. - Auto Re-Tx is ON)
    // Rx FIFO Locked Mode = OFF
    // Tx FIFO Priority = User-defined
    _canBase1.MCR |= CAN_MCR_ABOM | CAN_MCR_TTCM;
    _canBase2.MCR |= CAN_MCR_ABOM | CAN_MCR_TTCM;

    if ( ( config & Config::SendOrder ) == Config::SendOrderChronological )
    {
        _canBase1.MCR |= CAN_MCR_TXFP;
        _canBase2.MCR |= CAN_MCR_TXFP;
    }
    else if ( ( config & Config::SendOrder ) == Config::SendOrderPriority )
    {
        // Do nothing - leave as Identifier-based Priority Order
    }
    else
    {
        // Unsupported Send Order - Assert
        _DEBUG_ASSERT_( false );
    }

    _canBase1.BTR = DetermineBTR( STM32F4xxuPClockDriver::GetInstance()->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 ), bitRate );
    _canBase2.BTR = DetermineBTR( STM32F4xxuPClockDriver::GetInstance()->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 ), bitRate );
    if ( ( config & Config::TestMode ) == Config::TestModeLoopback )
    {   // Switch into Loopback mode (self-test with something that ACKs)
        // TODO: Do we need to support this in the CAN Ring?
        _canBase1.BTR |= CAN_BTR_LBKM;
        _canBase2.BTR |= CAN_BTR_LBKM;
    }
    else if ( ( config & Config::TestMode ) == Config::TestModeStandAlone )
    {   // Switch into Loopback + Silent mode (stand-alone self-test)
        // TODO: Do we need to support this in the CAN Ring?
        _canBase1.BTR |= CAN_BTR_LBKM | CAN_BTR_SILM;
        _canBase2.BTR |= CAN_BTR_LBKM | CAN_BTR_SILM;
    }
    else
    {
        // Do nothing
    }

    // Leave Init mode and Enable the CAN
    _canBase1.MCR &= ~CAN_MCR_INRQ;
    _canBase2.MCR &= ~CAN_MCR_INRQ;
    count = 0;
    while ( ( ( _canBase1.MSR & CAN_MSR_INAK ) != 0 ) && ( ( _canBase2.MSR & CAN_MSR_INAK ) != 0 ) && ( count < 100000 ) )
    {
        count++;
    }
    _DEBUG_ASSERT_( count < 100000 );

    // CAN1
    // Setup Filter 0 for 32-bit Id Mask mode : EVERYTHING -> Rx FIFO 0
    _filterIndex = 0;
    STM32F4xxCANDriver::InitialiseExtendedIdFilter( _filterIndex, 0, 0, false );
    // Save the 'this' pointer for the ISRs to use
    _pcan1 = this;
    // Initialise & Enable CAN Interrupts
    NVIC_SetPriority( CAN1_TX_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, TXPrePriority, TXSubPriority ) );
    NVIC_SetPriority( CAN1_RX0_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX0PrePriority, RX0SubPriority ) );
    NVIC_SetPriority( CAN1_RX1_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX1PrePriority, RX1SubPriority ) );
    NVIC_SetPriority( CAN1_SCE_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, SCEPrePriority, SCESubPriority ) );

    NVIC_EnableIRQ( CAN1_TX_IRQn );
    NVIC_EnableIRQ( CAN1_RX0_IRQn );
    NVIC_EnableIRQ( CAN1_SCE_IRQn );

    // CAN2
    // Setup the Filter Master Register to start from Filter 14 for CAN2
    _canBase2.FMR |= ( 14 << BIT_POSN( CAN_FMR_CAN2SB ) );
    // Setup Filter 14 for 32-bit Id Mask mode : Everything -> Rx FIFO 0
    STM32F4xxCANDriver::InitialiseExtendedIdFilter( 14, 0, 0, false );
    // Both _pcan1 and _pcan2 point to the same instance of the CAN Ring driver
    _pcan2 = this;
    // Initialise & Enable CAN Interrupts
    NVIC_SetPriority( CAN2_TX_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, TXPrePriority, TXSubPriority ) );
    NVIC_SetPriority( CAN2_RX0_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX0PrePriority, RX0SubPriority ) );
    NVIC_SetPriority( CAN2_RX1_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX1PrePriority, RX1SubPriority ) );
    NVIC_SetPriority( CAN2_SCE_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, SCEPrePriority, SCESubPriority ) );

    NVIC_EnableIRQ( CAN2_TX_IRQn );
    NVIC_EnableIRQ( CAN2_RX0_IRQn );
    NVIC_EnableIRQ( CAN2_SCE_IRQn );

    // Enable Tx Interrupt; Rx Interrupt for FIFO0; and ERR interrupt (for ALL sources)
    _canBase1.IER = CAN_IER_TMEIE | CAN_IER_FMPIE0 | CAN_IER_ERRIE
                | CAN_IER_BOFIE | CAN_IER_EWGIE | CAN_IER_EPVIE | CAN_IER_LECIE;
    _canBase2.IER = CAN_IER_TMEIE | CAN_IER_FMPIE0 | CAN_IER_ERRIE
                | CAN_IER_BOFIE | CAN_IER_EWGIE | CAN_IER_EPVIE | CAN_IER_LECIE;

}

bool STM32F4xxCANRingDriver::Send(const CANFrame& frame)
{
    bool sent = false;

    if (_ringStatus == RingStatus::Working)
    {
        _pcanBase = &_canBase1;
        sent = STM32F4xxCANDriver::Send(frame);
    }
    else
    {
        // Check if there is a tx mailbox free on both CAN ports before we attempt to send.
        // This is done so if the CAN ring is broken, we actually do send on both ports all the time,
        // rather than only sending on one and reporting that as a success
        bool txMailboxesFree = true;
        _pcanBase = &_canBase1;
        txMailboxesFree &= IsTxMailboxAvailable(frame);
        _pcanBase = &_canBase2;
        txMailboxesFree &= IsTxMailboxAvailable(frame);

        if (txMailboxesFree)
        {
            // Send frame on CAN1
            _pcanBase = &_canBase1;
            bool can1Sent = STM32F4xxCANDriver::Send(frame);

            // Send frame on CAN2
            _pcanBase = &_canBase2;
            bool can2Sent = STM32F4xxCANDriver::Send(frame);

            // Check the send statuses
            // Our system is designed to handle missing messages, but repeated
            // messages may have unpredictable results - therefore we default
            // to allowing missing frames, and try to avoid repeating a message
            // on one bus...
            // If BOTH CANs fail to send, return false.
            // Else, return true.
            if (can1Sent == can2Sent)
            {
                // Either both sends were successful or both failed
                sent = can1Sent;
            }
            else
            {
                // We should never get here as we have checked if there are tx mailboxes available,
                // and the Send functions only fail if there is not a tx mailbox available.
                // However for completeness, if one port succeeds and the other fails we report it as a success.
                sent = true;
                // PENDING: Testing on hardware shows we are very rarely getting here somehow.
                // We should determine why at some point, but it is not causing any issues at the moment.
            }
        }
        else
        {
            // Either one or both CAN ports don't have a tx mailbox available
        }
    }

    return sent;

} // Send


void STM32F4xxCANRingDriver::DumpCounters()
{
    Trace::WriteLine( "STM32F4xxCANRingDriver:" );
    Trace::WriteLine( "  Received & Queued %d", ReceivedAndQueued );
    Trace::WriteLine( "  RxOverruns        %d", RxOverruns );
    Trace::WriteLine( "  Transmitted       %d", Transmitted );
    Trace::WriteLine( "" );

} // DumpCounters


/// Applies an identifier filter on received frames
/// @see CANDriver::ApplyFilter()
///
void STM32F4xxCANRingDriver::ApplyFilter( CANFrameFilter filter )
{
    // CAN1 filter ranges 0-13
    // CAN2 filter ranges 14-27
    // Max filter index of 14 since we are applying the same filter to both CANs
    _DEBUG_ASSERT_(_filterIndex < 14);

    InitialiseExtendedIdFilter(_filterIndex, filter.Identifier, filter.Mask, false);
    InitialiseExtendedIdFilter(_filterIndex + 14, filter.Identifier, filter.Mask, false);

    _filterIndex++;

} // ApplyFilter

bool STM32F4xxCANRingDriver::HasFault() const
{
    bool hasFault = false;
    // CAN1 error counters
    uint16_t rec1 = DeviceRxErrors( _canBase1 );
    uint16_t tec1 = DeviceTxErrors( _canBase1 );

    // CAN2 error counters
    uint16_t rec2 = DeviceRxErrors( _canBase2 );
    uint16_t tec2 = DeviceTxErrors( _canBase2 );

    if ( _ringStatus == RingStatus::Working )
    {
        // When the ring is working, we don't send on CAN2, and therefore the transmit error counters won't clear so ignore them
        hasFault = (rec1 >= ErrorActiveThreshold) || (tec1 >= ErrorActiveThreshold) || (rec2 >= ErrorActiveThreshold);
    }
    else
    {
        // Ring is broken so check both CANs
        hasFault = (rec1 >= ErrorActiveThreshold) ||
            (tec1 >= ErrorActiveThreshold) ||
            (rec2 >= ErrorActiveThreshold) ||
            (tec2 >= ErrorActiveThreshold);
    }

    return hasFault;
}

uint16_t STM32F4xxCANRingDriver::DeviceReceiveErrors() const
{
    // return CAN1 and CAN2 error counters
    return DeviceRxErrors( _canBase1 ) + DeviceRxErrors( _canBase2 );
}

uint16_t STM32F4xxCANRingDriver::DeviceTransmitErrors() const
{
    uint16_t can1TxError = DeviceTxErrors( _canBase1 );
    if (_ringStatus == RingStatus::Working)
    {
        // When the ring is working, we don't send on CAN2, and therefore the transmit error counters won't clear so ignore them
        return can1TxError;
    }

    uint16_t can2TxError = DeviceTxErrors( _canBase2 );
    uint32_t sumTxError = can1TxError + can2TxError;

    return static_cast<uint16_t>( sumTxError > UINT16_MAX ? UINT16_MAX : sumTxError );
}

/// Transmit ISR Function.
/// Clears the appropriate TSR RQCPx bits and also sets the Tx Event
/// to allow more frames to be sent.
///
void STM32F4xxCANRingDriver::TxIsrFunc(STM32F4xxCANDriver::Port port)
{
    CANRegisters* pcanBase = (CANRegisters*)static_cast<uint32_t>(port);

    // There is no reliable way of telling exactly which Tx mailbox caused
    // the interrupt, so we just clear all those we find to be completed...
    // NOTE that we are assuming that only ONE Tx will be completed at a
    // time. I.e.- we will NEVER come into this ISR with 2 successful transmits
    // in the TSR...
    // These register bits are "Read + Clear by writing 1"
    if ((pcanBase->TSR & CAN_TSR_RQCP0) != 0)
    {
        if ((pcanBase->TSR & CAN_TSR_TXOK0) != 0)
        {
            Transmitted++;
        }

        if (_txd)
        {
            // Broken ring detected - the _txd flag hasn't been cleared since the last Tx interrupt.
            // Check if count is above threshold and set to Broken if so.
            CheckBrokenRingGraceCount();
        }

        _lastTxIdentifier = IDREG32_TO_ID29(_pcanBase->sTxMailBox[0].TIR);
        _txd = true;

        pcanBase->TSR = CAN_TSR_RQCP0;

        ISettable::SafeSet(_ptxEvent);
    }
    if ((pcanBase->TSR & CAN_TSR_RQCP1) != 0)
    {
        if ((pcanBase->TSR & CAN_TSR_TXOK1) != 0)
        {
            Transmitted++;
        }

        if (_txd)
        {
            // Broken ring detected - the _txd flag hasn't been cleared since the last Tx interrupt.
            // Check if count is above threshold and set to Broken if so.
            CheckBrokenRingGraceCount();
        }

        _lastTxIdentifier = IDREG32_TO_ID29(_pcanBase->sTxMailBox[1].TIR);
        _txd = true;

        pcanBase->TSR = CAN_TSR_RQCP1;

        ISettable::SafeSet(_ptxEvent);
    }
    if ((pcanBase->TSR & CAN_TSR_RQCP2) != 0)
    {
        if ((pcanBase->TSR & CAN_TSR_TXOK2) != 0)
        {
            Transmitted++;
        }

        if (_txd)
        {
            // Broken ring detected - the _txd flag hasn't been cleared since the last Tx interrupt.
            // Check if count is above threshold and set to Broken if so.
            CheckBrokenRingGraceCount();
        }

        _lastTxIdentifier = IDREG32_TO_ID29(_pcanBase->sTxMailBox[2].TIR);
        _txd = true;

        pcanBase->TSR = CAN_TSR_RQCP2;

        ISettable::SafeSet(_ptxEvent);
    }
}

/// FIFO0 Receive ISR Function.
/// Filters the frames received on each CAN port and adds valid ones to the
/// rx queue.
///
void STM32F4xxCANRingDriver::Rx0IsrFunc(STM32F4xxCANDriver::Port port)
{
    CANRegisters* pcanBase = (CANRegisters*)static_cast<uint32_t>(port);

    RawCANFrame* prxFrame;

    bool validFrame = true;

    if (!_rxFrameQueue.IsFull())
    {
        prxFrame = _rxFrameQueue.Head();

        // Read out the frame
        ReadOutRawFrame( *prxFrame, pcanBase, false );
        prxFrame->ReceivedPortIndex = 0;
        uint32_t identifier = IDREG32_TO_ID29(prxFrame->Identifier);

        // Check to see if we have received a frame from our transmit (and we are expecting one)
        if (_txd && (identifier == _lastTxIdentifier))
        {
            // Drop frame and reset flag back to false for next tx
            _txd = false;
            validFrame = false;
            SetRingStatus( RingStatus::Working );
            _brokenRingGraceCount = 0;
            _lastMessageType = MessageType::DuplicateMessage;
        }
        else
        {
            // Check for duplicates
            if (_lastMessageType == MessageType::DuplicateMessage)
            {
                // Previous frame was a duplicate, therefore this frame is a new frame
                _lastMessageType = MessageType::NewMessage;
            }
            else
            {
                // Previous frame was a new message
                // Need to check if identifier of previous frame and current frame are from different CAN ports
                if (port != _port)
                {
                    if (identifier == _lastRxIdentifier)
                    {
                        // This is a duplicate message. Ring working as intended. Drop the frame
                        SetRingStatus( RingStatus::Working );
                        _brokenRingGraceCount = 0;
                        _lastMessageType = MessageType::DuplicateMessage;
                        validFrame = false;
                    }
                    else
                    {
                        // Broken ring detected - two new messages on different CAN ports with different identifiers
                        // Check if count is above threshold and set to Broken if so
                        CheckBrokenRingGraceCount();

                        _lastMessageType = MessageType::NewMessage;
                    }
                }
                else
                {
                    // Broken Ring detected - two new messages on same CAN port
                    // Check if count is above threshold and set to Broken if so
                    CheckBrokenRingGraceCount();
                    _lastMessageType = MessageType::NewMessage;
                }
            }
        }

        // Record the port and identifier of the current frame for the next rx interrupt
        _port = port;
        _lastRxIdentifier = identifier;

        // Release the FIFO Output Mailbox
        pcanBase->RF0R = CAN_RF0R_RFOM0;

        if (validFrame)
        {
            ReceivedAndQueued++;

            // Queue the frame if it is valid
            _rxFrameQueue.Enqueue();
        }

        ISettable::SafeSet(_prxEvent);
    }
    else
    {
        // We can't just leave the frame there as it will then keep
        // interrupting us - we have to discard it...
        // Release the FIFO Output Mailbox
        pcanBase->RF0R = CAN_RF0R_RFOM0;

        RxOverruns++;
    }
}

void STM32F4xxCANRingDriver::CheckBrokenRingGraceCount()
{
    // This broken ring threshold is needed as there is a rare occurrence of
    // the Rx interrupt going off before the Tx interrupt - this will cause
    // a false identification of a broken ring.
    if (_brokenRingGraceCount < _BrokenRingThreshold)
    {
        _brokenRingGraceCount++;
    }
    else
    {
        // Passed the threshold for a broken ring - set to broken.
        SetRingStatus( RingStatus::Broken );
    }
}
