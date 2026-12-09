/// STM32F3xx implementation of CAN Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxCANDriver.h"
// Other uP Functions needed to support this Driver
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/OSAL.h"

#include "HJDataUtilities/BitArithmetic.h"

using HamJet::Drivers::STM32F3xxCANDriver;
using HamJet::Drivers::CANRegisters;
using HamJet::RTE::Blocking::ISettable;

using HamJet::Protocols::BaseProtocol::CANFrame;

using namespace HamJet::RTE::Diagnostics;

// Local data
STM32F3xxCANDriver* STM32F3xxCANDriver::_pcan;


// Constant data
CANRegisters* const STM32F3xxCANDriver::CANBase = (struct CANRegisters*)CAN_BASE;


// Global data

// Macros
/// Translate CAN Synchronisation Jump Width for the Bit Timing Register
#define TO_BTR_SJW(x)    (((x) - 1) << BIT_POSN(CAN_BTR_SJW))
/// Translate CAN Time Segment 2 for the Bit Timing Register
#define TO_BTR_TS2(x)    (((x) - 1) << BIT_POSN(CAN_BTR_TS2))
/// Translate CAN Time Segment 1 for the Bit Timing Register
#define TO_BTR_TS1(x)    (((x) - 1) << BIT_POSN(CAN_BTR_TS1))
/// Translate CAN Baud Rate Prescaler for the Bit Timing Register
#define TO_BTR_BRP(x)    (((x) - 1) << BIT_POSN(CAN_BTR_BRP))

// Translate 29-bit and 11-bit CAN Identifiers to 32-bit CAN Peripheral
// 'Identifier'-type register value (and vice versa).
// 'Identifier'-type Registers are: TIxR; RIxR; and FiRx
static_assert(CAN_TI0R_STID == CAN_RI0R_STID, "CAN_TI0R_STID != CAN_RI0R_STID");
static_assert(CAN_TI0R_EXID == CAN_RI0R_EXID, "CAN_TI0R_EXID != CAN_RI0R_EXID");
static_assert(CAN_TI0R_IDE == CAN_RI0R_IDE, "CAN_TI0R_IDE != CAN_RI0R_IDE");
#define ID11_TO_IDREG32(id)     ((id) << BIT_POSN(CAN_TI0R_STID))
#define ID29_TO_IDREG32(id)     (((id) << BIT_POSN(CAN_TI0R_EXID)) | CAN_TI0R_IDE)
#define IDREG32_TO_ID11(reg)    ((reg) >> BIT_POSN(CAN_TI0R_STID))
#define IDREG32_TO_ID29(reg)    ((reg) >> BIT_POSN(CAN_TI0R_EXID))
// Translate CAN DLC value to 32-bit CAN Peripheral 'Data-Length'-type register
// value (and vice versa).
// 'Data-Length'-type Registers are: TDTxR; and RDTxR
static_assert(CAN_TDT0R_DLC == CAN_RDT0R_DLC, "CAN_TDT0R_DLC != CAN_RDT0R_DLC");
#define DLC_TO_DLCREG32(dlc)    (((dlc) << BIT_POSN(CAN_TDT0R_DLC)) & CAN_TDT0R_DLC)
#define DLCREG32_TO_DLC(reg)    (((reg) & CAN_TDT0R_DLC) >> BIT_POSN(CAN_TDT0R_DLC))


// External Functions

extern "C"
{
// 'C' ISR Vectors

void CANTx_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxCANDriver::_pcan->TxIsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(USB_HP_CAN_TX_IRQHandler, CANTx_ISR)

void CANRx0_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxCANDriver::_pcan->Rx0IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(USB_LP_CAN_RX0_IRQHandler, CANRx0_ISR)

void CANRx1_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxCANDriver::_pcan->Rx1IsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(CAN_RX1_IRQHandler, CANRx1_ISR)

void CANSCE_ISR(void)
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F3xxCANDriver::_pcan->StatusIsrFunc();
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(CAN_SCE_IRQHandler, CANSCE_ISR)

}   // extern "C"


// Local Functions

// Class Implementation

/// STM32F3xxCANDriver Constructor
///
STM32F3xxCANDriver::STM32F3xxCANDriver(HamJet::RTE::Blocking::ISettable* prxEvent,
                                       HamJet::RTE::Blocking::ISettable* ptxEvent,
                                       uint32_t bitRate,
                                       RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                       CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ )
    : CANDriver(prxEvent, ptxEvent),
    _rxFrameQueue(rxFrameQueue)
{
    uint32_t registerValue;
    uint32_t count;

    // This CAN DOES NOT support these Error Counts...
    // ReceiveErrors
    // MissingAcks

    // But does support these ones...
    TransmitErrors = 0;
    RxOverruns = 0;
    ModeChanges = 0;
    BusOffs = 0;

    // Enable Peripheral Clock
    RCC->APB1ENR |= RCC_APB1ENR_CANEN;
    // Reset CAN Peripheral
    RCC->APB1RSTR = RCC_APB1RSTR_CANRST;
    RCC->APB1RSTR = 0;

    // Initialise the CAN Peripheral
    // Enter CAN Init mode and clear all master control bits
    CANBase->MCR = CAN_MCR_INRQ;
    count = 0;
    while (((CANBase->MSR & CAN_MSR_INAK) == 0) && count < 100000)
    {
        count++;
    }
    _DEBUG_ASSERT_(count < 100000);

    // Time-Triggered CAN Mode = OFF
    // Auto Bus-Off Management = ON
    // Auto Wake-Up Mode = OFF
    // Rx FIFO Locked Mode = OFF
    // No Auto Re-Tx = OFF (i.e. - Auto Re-Tx is ON)
    // Tx FIFO Priority = User-defined
    CANBase->MCR |= CAN_MCR_ABOM;
    if ((config & Config::SendOrder) == Config::SendOrderChronological)
    {
        CANBase->MCR |= CAN_MCR_TXFP;
    }
    else if ((config & Config::SendOrder) == Config::SendOrderPriority)
    {
        // Do nothing - leave as Identifier-based Priority Order
    }
    else
    {
        // Unsupported Send Order - Assert
        _DEBUG_ASSERT_(false);
    }

    CANBase->BTR = DetermineBTR(STM32F3xxuPClockDriver::GetInstance()->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1), bitRate);
    if ((config & Config::TestMode) == Config::TestModeLoopback)
    {   // Switch into Loopback mode (self-test with something that ACKs)
        CANBase->BTR |= CAN_BTR_LBKM;
    }
    else if ((config & Config::TestMode) == Config::TestModeSilent)
    {   // Switch into Silent mode (Rx Only)
        CANBase->BTR |= CAN_BTR_SILM;
    }
    else if ((config & Config::TestMode) == Config::TestModeStandAlone)
    {   // Switch into Loopback + Silent mode (stand-alone self-test)
        CANBase->BTR |= CAN_BTR_LBKM | CAN_BTR_SILM;
    }
    else
    {
        // Do nothing
    }

    // Leave Init mode and Enable the CAN
    CANBase->MCR &= ~CAN_MCR_INRQ;
    count = 0;
    while (((CANBase->MSR & CAN_MSR_INAK) != 0) && (count < 100000))
    {
        count++;
    }
    _DEBUG_ASSERT_(count < 100000);

    // Setup Filter 0 for 32-bit Id Mask mode : EVERYTHING -> Rx FIFO 0
    _filterIndex = 0;
    InitialiseFilter(_filterIndex, 0, 0, false);
    // Save the 'this' pointer for the ISRs to use
    _pcan = this;

    // Initialise & Enable CAN Interrupts
    NVIC_SetPriority(CAN_TX_IRQn, NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, TXPrePriority, TXSubPriority));
    NVIC_SetPriority(CAN_RX0_IRQn, NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, RX0PrePriority, RX0SubPriority));
    NVIC_SetPriority(CAN_RX1_IRQn, NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, RX1PrePriority, RX1SubPriority));
    NVIC_SetPriority(CAN_SCE_IRQn, NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, SCEPrePriority, SCESubPriority));

    NVIC_EnableIRQ(CAN_TX_IRQn);
    NVIC_EnableIRQ(CAN_RX0_IRQn);
    NVIC_EnableIRQ(CAN_SCE_IRQn);

    // Enable Tx Interrupt; Rx Interrupt for FIFO0; and ERR interrupt (for ALL sources)
    CANBase->IER = CAN_IER_TMEIE | CAN_IER_FMPIE0 | CAN_IER_ERRIE
                | CAN_IER_BOFIE | CAN_IER_EWGIE | CAN_IER_EPVIE | CAN_IER_LECIE;
}

/// Fetch a single CAN frame from the CAN Device's receive queue.
/// @see    CANDriver::Fetch()
///
bool STM32F3xxCANDriver::Fetch(CANFrame& frame)
{
    bool success = false;

    if (!_rxFrameQueue.IsEmpty())
    {
        RawCANFrame* prxFrame = _rxFrameQueue.Tail();
        if ( prxFrame->Identifier & CAN_TI0R_IDE )
        {
            // 29 Bit Identifier
            frame.SetExtendedIdentifier( IDREG32_TO_ID29( prxFrame->Identifier ) );
        }
        else
        {
            // 11 Bit Identifier
            frame.SetStandardIdentifier( IDREG32_TO_ID11( prxFrame->Identifier ) );
        }
        frame.SetReceivedPortIndex( 0 );
        frame.SetData( (uint8_t*)prxFrame->Data, DLCREG32_TO_DLC( prxFrame->DataLength ) );
        _rxFrameQueue.Dequeue();

        success = true;
    }

    return success;
}

/// Send a single CAN frame via the CAN Device.
/// @see    CANDriver::Send()
///
bool STM32F3xxCANDriver::Send(const CANFrame& frame)
{
    // Boundary checks
    _DEBUG_ASSERT_(frame.DLC() <= 8);

    CAN_TxMailBox_TypeDef* txMailbox = nullptr;

    uint32_t id = frame.IsStandardIdentifier() ? ID11_TO_IDREG32( frame.Identifier() )
                                               : ID29_TO_IDREG32( frame.Identifier() );

    // This doesn't affect the PriorityThreshold check, but this id is compared against what's already in the mailbox,
    // so it needs to be identical to what we put in the mailbox, including the TXRQ flag.
    // Otherwise: http://hamctl/trac/ticket/8366
    id |= CAN_TI0R_TXRQ;

    bool sendByPriority = ((CANBase->MCR & CAN_MCR_TXFP) == 0);

    if (sendByPriority)
    {
        // Standard (11 bit Id) CAN frames do not feature a priority field, so we treat them as low priority and send them chronologically
        if ( ( id < PriorityThreshold ) &&
             ( !frame.IsStandardIdentifier() ) )
        {
            // Frame is high priority - check if mailbox 0 or 1 is free
            if ((CANBase->TSR & CAN_TSR_TME0) != 0)
            {
                // Mailbox 0 is empty.
                txMailbox = &CANBase->sTxMailBox[0];

                if (CANBase->sTxMailBox[1].TIR == id)
                {
                    // Mailbox 1 has the same identifier.
                    // This means we can't fill mailbox 0 with this frame as
                    // frames would get out of order.
                    // Frames with the same identifier need to be sent in chronological order.
                    txMailbox = nullptr;
                }
            }
            else if ((CANBase->TSR & CAN_TSR_TME1) != 0)
            {
                // Mailbox 0 is full but mailbox 1 is empty
                // Use this mailbox for sending.
                txMailbox = &CANBase->sTxMailBox[1];
            }
            else
            {
                // No high priority mailboxes free
            }
        }
        else
        {
            // Frame is low priority - check if mailbox 2 is free
            if ((CANBase->TSR & CAN_TSR_TME2) != 0)
            {
                // Use this mailbox for sending.
                txMailbox = &CANBase->sTxMailBox[2];
            }
            else
            {
                // No low priority mailboxes free
            }
        }
    }
    else
    {
        // Frames are sent in chronological order
        // Check if there is a mailbox free to use
        uint32_t code = (CANBase->TSR & CAN_TSR_CODE) >> BIT_POSN(CAN_TSR_CODE);

        if ((CANBase->TSR & (CAN_TSR_TME0 << code)) != 0)
        {
            // Mailbox indexed by 'TSR:CODE' is empty
            txMailbox = &CANBase->sTxMailBox[code];
        }
    }

    if (txMailbox != nullptr)
    {
        // Load the Tx Mailbox and send it...
        txMailbox->TDTR = (frame.DLC() << BIT_POSN(CAN_TDT0R_DLC)) & CAN_TDT0R_DLC;
        txMailbox->TDLR = frame.DataLow();
        txMailbox->TDHR = frame.DataHigh();

        // Load the Identifier and trigger the send (the TXRQ flag is already set above)
        txMailbox->TIR = id;

        // If there are any Tx Mailboxes still free, signal it...
        if ((CANBase->TSR & CAN_TSR_TME) != 0)
        {
            ISettable::SafeSet(_ptxEvent);
        }

        return true;
    }

    return false;
}

/// Returns true if there are frames in the Rx frame queue to fetch
/// @see    CANDriver::HasFramesToFetch()
///
bool STM32F3xxCANDriver::HasFramesToFetch()
{
    return (!_rxFrameQueue.IsEmpty());
}

/// Prints counters for testing purposes
///
void STM32F3xxCANDriver::DumpCounters()
{
    Trace::WriteLine( "STM32F3xxCANDriver:" );
    Trace::WriteLine( "  Received & Queued %d", ReceivedAndQueued );
    Trace::WriteLine( "  RxOverruns        %d", RxOverruns );
    Trace::WriteLine( "  Transmitted       %d", Transmitted );
    Trace::WriteLine( "  TransmitErrors    %d", TransmitErrors );
    Trace::WriteLine( "" );
}

void STM32F3xxCANDriver::ApplyFilter( CANFrameFilter filter )
{
    _DEBUG_ASSERT_(_filterIndex < 28);
    InitialiseFilter(_filterIndex++, filter.Identifier, filter.Mask, false);
}

bool STM32F3xxCANDriver::HasFault() const
{
    uint8_t rec = (CANBase->ESR & CAN_ESR_REC) >> BIT_POSN(CAN_ESR_REC);
    uint8_t tec = (CANBase->ESR & CAN_ESR_TEC) >> BIT_POSN(CAN_ESR_TEC);

    return (rec >= ErrorActiveThreshold) || (tec >= ErrorActiveThreshold);
}

uint16_t STM32F3xxCANDriver::DeviceReceiveErrors() const
{
    return (CANBase->ESR & CAN_ESR_REC) >> BIT_POSN(CAN_ESR_REC);
}

uint16_t STM32F3xxCANDriver::DeviceTransmitErrors() const
{
    return (CANBase->ESR & CAN_ESR_TEC) >> BIT_POSN(CAN_ESR_TEC);
}

/// Transmit ISR Function.
/// Clears the appropriate TSR RQCPx bits and also sets the Tx Event
/// to allow more frames to be sent.
///
void STM32F3xxCANDriver::TxIsrFunc(void)
{
    // There is no reliable way of telling exactly which Tx mailbox caused
    // the interrupt, so we just clear all those we find to be completed...
    // These register bits are "Read + Clear by writing 1"
    if ((CANBase->TSR & CAN_TSR_RQCP0) != 0)
    {
        if ((CANBase->TSR & CAN_TSR_TXOK0) != 0)
        {
            Transmitted++;
        }
        CANBase->TSR = CAN_TSR_RQCP0;

        ISettable::SafeSet(_ptxEvent);
    }
    if ((CANBase->TSR & CAN_TSR_RQCP1) != 0)
    {
        if ((CANBase->TSR & CAN_TSR_TXOK1) != 0)
        {
            Transmitted++;
        }
        CANBase->TSR = CAN_TSR_RQCP1;

        ISettable::SafeSet(_ptxEvent);
    }
    if ((CANBase->TSR & CAN_TSR_RQCP2) != 0)
    {
        if ((CANBase->TSR & CAN_TSR_TXOK2) != 0)
        {
            Transmitted++;
        }
        CANBase->TSR = CAN_TSR_RQCP2;

        ISettable::SafeSet(_ptxEvent);
    }
}

/// FIFO0 Receive ISR Function.
/// Receives all frames into the Rx frame queue.
///
void STM32F3xxCANDriver::Rx0IsrFunc()
{
    RawCANFrame* prxFrame;

    if (!_rxFrameQueue.IsFull())
    {
        prxFrame = _rxFrameQueue.Head();

        // Read out the frame
        prxFrame->Identifier = CANBase->sFIFOMailBox[0].RIR;
        prxFrame->DataLength = CANBase->sFIFOMailBox[0].RDTR;
        prxFrame->Data[0] = CANBase->sFIFOMailBox[0].RDLR;
        prxFrame->Data[1] = CANBase->sFIFOMailBox[0].RDHR;
        // Release the FIFO Output Mailbox
        CANBase->RF0R = CAN_RF0R_RFOM0;

        ReceivedAndQueued++;

        // Queue the frame as there's room in the Rx Queue
        _rxFrameQueue.Enqueue();

        ISettable::SafeSet(_prxEvent);
    }
    else
    {   // We can't just leave the frame there as it will then keep
        // interrupting us - we have to discard it...
        // Release the FIFO Output Mailbox
        CANBase->RF0R = CAN_RF0R_RFOM0;

        RxOverruns++;
    }
}

/// FIFO1 Receive ISR Function.
/// Not used in base STM32F3xxCANDriver - ALL incoming frames go into FIFO0.
///
void STM32F3xxCANDriver::Rx1IsrFunc()
{
    // Release the FIFO Output Mailbox
    CANBase->RF1R = CAN_RF1R_RFOM1;
}


/// Status Change Error ISR Function.
///
void STM32F3xxCANDriver::StatusIsrFunc(void)
{
    // MSR register bits are "Read + Clear by writing 1"

    // There is no need to test for "Arbitration Lost" (ALSTx) as we have NART
    // turned OFF (i.e. Automatic Re-tries are turned ON)...

    if ((CANBase->MSR & CAN_MSR_ERRI) != 0)
    {
        // Error Interrupt
        if ((CANBase->TSR & (CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2)) != 0)
        {
            // If the Error Passive flag is set and the last error count was No Ack (0x3) we abort
            // transmission request for the mailbox. This is due to going into an infinite loop
            // when the CAN is trying to transmit but is receiving no acknowledgement due to no connection
            if (((CANBase->ESR & CAN_ESR_EPVF) != 0) && (((CANBase->ESR & CAN_ESR_LEC) >> BIT_POSN(CAN_ESR_LEC)) == 0x3))
            {
                // IMPORTANT: This only works when ABRQx is is always 4 bits above TERRx.
                // This will set the correct ABRQx register depending on which mailbox had the error
                CANBase->TSR = (CANBase->TSR & (CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2)) << 4;
            }

            CANBase->TSR = CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2;
            TransmitErrors++;
        }
        else if ((CANBase->ESR & (CAN_ESR_BOFF | CAN_ESR_EWGF | CAN_ESR_EPVF)) != 0)
        {
            ModeChanges++;
            if ((CANBase->ESR & CAN_ESR_BOFF) != 0)
            {
                BusOffs++;
                // BUS OFF!!! Serious Poos!!!
                // Abort ALL the Transmits!!! RFN!!!
                CANBase->TSR |= (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2);
            }
        }
        else
        {
        }
        // Clear the Error Interrupt Flag
        CANBase->MSR = CAN_MSR_ERRI;
    }
    if ((CANBase->MSR & CAN_MSR_WKUI) != 0)
    {
        // Wakeup Interrupt - Clear it
        CANBase->MSR = CAN_MSR_WKUI;
    }
    if ((CANBase->MSR & CAN_MSR_SLAKI) != 0)
    {
        // Sleep Acknowledge Interrupt - Clear it
        CANBase->MSR = CAN_MSR_SLAKI;
    }
}


/// Determine the BTR values for the requested Bit-Rate
///
/// When setting the CAN Bit-Rate, we vary the Prescaler according to the
/// Bit-Rate, and the NTQ according to the Clock Frequency.
/// This allows us to easily scale for different PCLK Frequencies, BUT they
/// must be a round number of MHz.
///
/// The design is for:
///     NTQ = PCLK1 / scale / 1000000
///         where scale is (int) such that NTQ < 22
///     CAN Clock = Baud * NTQ
///         => Prescaler = PCLK1 / (Baud * NTQ)
///     TSEG1 = (uint)(NTQ * 80 %)
///     TSEG2 = NTQ - 1 - TSEG1
///         =>  Sample Point = ((TSEG1 + 1) / NTQ) %
///
/// This means that the Sample Point is ALWAYS >= 80%.
///
/// For a given PCLK, only the Prescaler changes for different Baud
/// rates - the NTQ (and therefore the Sample Point) stays the same.
/// And for a given Baud rate, only the NTQ changes for different PCLK
/// frequencies, the Prescaler stays the same.
///
/// Examples:
/// PCLK1 = 12MHz => NTQ = 12
///     TSEG1 = (uint)(12 * 80%) = 9
///     TSEG2 = 12 - 1 - 9 = 2
///         Sample Point = 10 / 12 = 83.3%
///     If CAN = 125K; CAN Clock = 125K * 12 = 1.5MHz => Prescaler = 8
///     If CAN = 250K; CAN Clock = 250K * 12 = 3MHz => Prescaler = 4
///     If CAN = 500K; CAN Clock = 500K * 12 = 6MHz => Prescaler = 2
///     If CAN = 1MHz; CAN Clock = 1M * 12 = 12MHz => Prescaler = 1
///
/// PCLK1 = 16MHz => NTQ = 16
///     TSEG1 = (uint)(16 * 80%) = 12
///     TSEG2 = 16 - 1 - 12 = 3
///         Sample Point = 13 / 16 = 81.25%
///     If CAN = 125K; CAN Clock = 125K * 16 = 2MHz => Prescaler = 8
///     If CAN = 250K; CAN Clock = 250K * 16 = 4MHz => Prescaler = 4
///     If CAN = 500K; CAN Clock = 500K * 16 = 8MHz => Prescaler = 2
///     If CAN = 1MHz; CAN Clock = 1M * 16 = 16MHz => Prescaler = 1
///
/// PCLK1 = 18MHz => NTQ = 18 (Clock-Scale = 1)
///     TSEG1 = (uint)(18 * 80%) = 14
///     TSEG2 = 18 - 1 - 14 = 3
///         Sample Point = 15 / 18 = 83.33%
///     If CAN = 125K; CAN Clock = 125K * 18 = 2.25MHz => Prescaler = 8
///     If CAN = 250K; CAN Clock = 250K * 18 = 4.5MHz => Prescaler = 4
///     If CAN = 500K; CAN Clock = 500K * 18 = 9MHz => Prescaler = 2
///     If CAN = 1MHz; CAN Clock = 1M * 18 = 18MHz => Prescaler = 1
///
/// PCLK1 = 24MHz => NTQ = 12
///     TSEG1 = (uint)(12 * 80%) = 9
///     TSEG2 = 12 - 1 - 9 = 2
///         Sample Point = 10 / 12 = 83.3%
///     If CAN = 125K; CAN Clock = 125K * 12 = 1.5MHz => Prescaler = 16
///     If CAN = 250K; CAN Clock = 250K * 12 = 3MHz => Prescaler = 8
///     If CAN = 500K; CAN Clock = 500K * 12 = 6MHz => Prescaler = 4
///     If CAN = 1MHz; CAN Clock = 1M * 12 = 12MHz => Prescaler = 2
///
///  PCLK1 = 36MHz => NTQ = 18
///      TSEG1 = (uint)(18 * 80%) = 14
///      TSEG2 = 18 - 1 - 14 = 3
///          Sample Point = 15 / 18 = 83.33%
///      If CAN = 125K; CAN Clock = 125K * 18 = 2.25MHz => Prescaler = 16
///      If CAN = 250K; CAN Clock = 250K * 18 = 4.5MHz => Prescaler = 8
///      If CAN = 500K; CAN Clock = 500K * 18 = 9MHz => Prescaler = 4
///      If CAN = 1MHz; CAN Clock = 1M * 18 = 18MHz => Prescaler = 2
///

uint32_t STM32F3xxCANDriver::DetermineBTR(uint32_t pclk, uint32_t bitRate)
{
    static_assert(BitRateSJW > 0 && BitRateSJW <= 4, "STM32F3xxCANDriver: Illegal SJW");
    _DEBUG_ASSERT_((pclk % 1000000) == 0);

    uint32_t ntq = pclk / 1000000;
    while (ntq > 21)
    {
        ntq = ntq / 2;
    }
    uint32_t bs1 = ntq * 8 / 10;
    _DEBUG_ASSERT_(bs1 != 0 && bs1 <= 16);
    uint32_t bs2 = ntq - 1 - bs1;
    _DEBUG_ASSERT_(bs2 != 0 && bs2 <= 8);
    uint32_t prescaler = pclk / (bitRate * ntq);
    _DEBUG_ASSERT_(prescaler != 0 && prescaler <= 1024);

    uint32_t result = TO_BTR_SJW(BitRateSJW) |
                      TO_BTR_TS2(bs2) |
                      TO_BTR_TS1(bs1) |
                      TO_BTR_BRP(prescaler);
    return result;
}

void STM32F3xxCANDriver::InitialiseFilter(uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1)
{
    // Go into Filter Init mode
    CANBase->FMR |= CAN_FMR_FINIT;

    // Setup Filter for 32-bit Id Mask mode...
    // Scale = Single 32-bit
    CANBase->FS1R |= CAN_FS1R_FSC0 << index;
    // Mode = ID Mask
    CANBase->FM1R &= ~(CAN_FM1R_FBM0 << index);
    // Identifier value
    CANBase->sFilterRegister[index].FR1 = ID29_TO_IDREG32(identifier);
    // Mask value
    CANBase->sFilterRegister[index].FR2 = ID29_TO_IDREG32(mask);
    // Use FIFO 1 (Set the Filter0 bit), or not...
    if (useFIFO1)
    {
        CANBase->FFA1R |= CAN_FFA1R_FFA0 << index;
    }
    // Activate the Filter
    CANBase->FA1R |= CAN_FA1R_FACT0 << index;

    // Exit Filter Init mode
    CANBase->FMR &= ~CAN_FMR_FINIT;
}
