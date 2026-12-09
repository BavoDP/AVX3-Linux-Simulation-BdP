/// STM32F4xx implementation of CAN Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxCANDriver.h"
// Other uP Functions needed to support this Driver
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/OSAL.h"

#include "HJDataUtilities/BitArithmetic.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef CAN1
#undef CAN2

using HamJet::Drivers::STM32F4xxCANDriver;
using HamJet::Drivers::CANRegisters;
using HamJet::RTE::Blocking::ISettable;

using HamJet::Protocols::BaseProtocol::CANFrame;

using namespace HamJet::RTE::Diagnostics;


// Local data
STM32F4xxCANDriver* STM32F4xxCANDriver::_pcan1;
STM32F4xxCANDriver* STM32F4xxCANDriver::_pcan2;


extern "C"
{
// 'C' ISR Vectors

    void CAN1Tx_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan1->TxIsrFunc( STM32F4xxCANDriver::Port::CAN1 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN1_TX_IRQHandler, CAN1Tx_ISR )

        void CAN1Rx0_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan1->Rx0IsrFunc( STM32F4xxCANDriver::Port::CAN1 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN1_RX0_IRQHandler, CAN1Rx0_ISR )

        void CAN1Rx1_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan1->Rx1IsrFunc( STM32F4xxCANDriver::Port::CAN1 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN1_RX1_IRQHandler, CAN1Rx1_ISR )

        void CAN1SCE_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan1->StatusIsrFunc( STM32F4xxCANDriver::Port::CAN1 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN1_SCE_IRQHandler, CAN1SCE_ISR )

        void CAN2Tx_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan2->TxIsrFunc( STM32F4xxCANDriver::Port::CAN2 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN2_TX_IRQHandler, CAN2Tx_ISR )

        void CAN2Rx0_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan2->Rx0IsrFunc( STM32F4xxCANDriver::Port::CAN2 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'2
    CREATE_ALIAS( CAN2_RX0_IRQHandler, CAN2Rx0_ISR )

        void CAN2Rx1_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan2->Rx1IsrFunc( STM32F4xxCANDriver::Port::CAN2 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN2_RX1_IRQHandler, CAN2Rx1_ISR )

        void CAN2SCE_ISR( void )
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxCANDriver::_pcan2->StatusIsrFunc( STM32F4xxCANDriver::Port::CAN2 );
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS( CAN2_SCE_IRQHandler, CAN2SCE_ISR )

}   // extern "C"


// Class Implementation

void STM32F4xxCANDriver::RawCANFrame::ConvertToCANFrame( CANFrame& canFrame )
{
    if ( Identifier & CAN_TI0R_IDE )
    {
        // 29 Bit Identifier
        canFrame.SetExtendedIdentifier( IDREG32_TO_ID29( Identifier ) );
    }
    else
    {
        // 11 Bit Identifier
        canFrame.SetStandardIdentifier( IDREG32_TO_ID11( Identifier ) );
    }
    canFrame.SetTimeStamp( DLCREG32_TO_TIME( DataLengthAndTimeStamp ) );
    canFrame.SetReceivedPortIndex( ReceivedPortIndex );
    canFrame.SetData( (uint8_t*)Data, DLCREG32_TO_DLC( DataLengthAndTimeStamp ) );
}

/// STM32F4xxCANDriver Constructor
///
STM32F4xxCANDriver::STM32F4xxCANDriver( STM32F4xxCANDriver::Port port,
                                        HamJet::RTE::Blocking::ISettable* prxEvent,
                                        HamJet::RTE::Blocking::ISettable* ptxEvent,
                                        uint32_t bitRate,
                                        RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                        CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ ) :
    CANDriver( prxEvent, ptxEvent ),
    _pcanBase( ( CANRegisters* )static_cast<uint32_t>( port ) ),
    _rxFrameQueue( rxFrameQueue )
{
    // This CAN DOES NOT support these Error Counts...
    // ReceiveErrors
    // MissingAcks

    // But does support these ones...
    TransmitErrors = 0;
    RxOverruns = 0;
    ModeChanges = 0;
    BusOffs = 0;

    InitialiseCANPeripheral( port, bitRate, config );
}

/// STM32F4xxCANDriver constructor without hardware initialisation.
/// Used in extensions based on this driver that will initialise the
/// hardware themselves.
/// NOTE that this leaves _pcanBase UN-INITIALISED (i.e. as 'nullptr').
/// Overriding class will need to ensure it is correctly set before
/// it is used.
///
STM32F4xxCANDriver::STM32F4xxCANDriver( HamJet::RTE::Blocking::ISettable* prxEvent,
                                        HamJet::RTE::Blocking::ISettable* ptxEvent,
                                        RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue ) :
    CANDriver( prxEvent, ptxEvent ),
    _pcanBase( nullptr ),
    _rxFrameQueue( rxFrameQueue )
{

    // This CAN DOES NOT support these Error Counts...
    // ReceiveErrors
    // MissingAcks

    // But does support these ones...
    TransmitErrors = 0;
    RxOverruns = 0;
    ModeChanges = 0;
    BusOffs = 0;
}


void STM32F4xxCANDriver::InitialiseCANPeripheral( STM32F4xxCANDriver::Port port,
                                                  uint32_t bitRate,
                                                  CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ )
{
    uint32_t count;
    CANRegisters* pcanBase = ( CANRegisters* )static_cast<uint32_t>( port );

    // Enable Peripheral Clock
    if ( port == Port::CAN1 )
    {
        RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;
        // Reset CAN peripheral
        RCC->APB1RSTR = RCC_APB1RSTR_CAN1RST; // |= RCC_APB1RSTR_CAN1RST;
        RCC->APB1RSTR = 0; //&= ~RCC_APB1RSTR_CAN1RST;
    }
    else if ( port == Port::CAN2 )
    {
        RCC->APB1ENR |= RCC_APB1ENR_CAN2EN;
        // Reset CAN peripheral
        RCC->APB1RSTR = RCC_APB1RSTR_CAN2RST;
        RCC->APB1RSTR = 0;
    }
    else
    {
        _DEBUG_ASSERT_( false );
    }

    // Initialise the CAN Peripheral
    // Enter CAN Init mode and clear all master control bits
    pcanBase->MCR = CAN_MCR_INRQ;
    count = 0;
    while ( ( ( pcanBase->MSR & CAN_MSR_INAK ) == 0 ) && count < 100000 )
    {
        count++;
    }
    _DEBUG_ASSERT_( count < 100000 );

    // Time-Triggered CAN Mode = OFF
    // Auto Bus-Off Management = ON
    // Auto Wake-Up Mode = OFF
    // Rx FIFO Locked Mode = OFF
    // No Auto Re-Tx = OFF (i.e. - Auto Re-Tx is ON)
    // Tx FIFO Priority = Request Order

    // Time-Triggered CAN Mode = OFF
    // Auto Bus-Off Management = ON
    // Auto Wake-Up Mode = OFF
    // No Auto Re-Tx = OFF (i.e. - Auto Re-Tx is ON)
    // Rx FIFO Locked Mode = OFF
    // Tx FIFO Priority = User-defined
    pcanBase->MCR |= CAN_MCR_ABOM;
    if ( ( config & Config::SendOrder ) == Config::SendOrderChronological )
    {
        pcanBase->MCR |= CAN_MCR_TXFP;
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

    pcanBase->BTR = DetermineBTR( STM32F4xxuPClockDriver::GetInstance()->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 ), bitRate );
    if ( ( config & Config::TestMode ) == Config::TestModeLoopback )
    {   // Switch into Loopback mode (self-test with something that ACKs)
        pcanBase->BTR |= CAN_BTR_LBKM;
    }
    else if ( ( config & Config::TestMode ) == Config::TestModeSilent )
    {   // Switch into Silent mode (Rx Only)
        pcanBase->BTR |= CAN_BTR_SILM;
    }
    else if ( ( config & Config::TestMode ) == Config::TestModeStandAlone )
    {   // Switch into Loopback + Silent mode (stand-alone self-test)
        pcanBase->BTR |= CAN_BTR_LBKM | CAN_BTR_SILM;
    }
    else
    {
        // Do nothing
    }

    // Leave Init mode and Enable the CAN
    pcanBase->MCR &= ~CAN_MCR_INRQ;
    count = 0;
    while ( ( ( pcanBase->MSR & CAN_MSR_INAK ) != 0 ) && ( count < 100000 ) )
    {
        count++;
    }
    _DEBUG_ASSERT_( count < 100000 );

    if ( port == Port::CAN1 )
    {
        // Setup Filter 0 for 32-bit Id Mask mode : EVERYTHING -> Rx FIFO 0
        _filterIndex = 0;
        InitialiseExtendedIdFilter( _filterIndex++, 0, 0, false );
        InitialiseStandardIdFilter( _filterIndex++, 0, 0, false );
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
    }
    else if ( port == Port::CAN2 )
    {
        // Setup the Filter Master Register to start from Filter 14 for CAN2
        pcanBase->FMR |= ( 14 << BIT_POSN( CAN_FMR_CAN2SB ) );
        // Setup Filter 14 for 32-bit Id Mask mode : Everything -> Rx FIFO 0
        _filterIndex = 14;
        InitialiseExtendedIdFilter( _filterIndex++, 0, 0, false );
        InitialiseStandardIdFilter( _filterIndex++, 0, 0, false );
        // Save the 'this' pointer for the ISRs to use
        _pcan2 = this;
        // Initialise & Enable CAN Interrupts
        NVIC_SetPriority( CAN2_TX_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, TXPrePriority, TXSubPriority ) );
        NVIC_SetPriority( CAN2_RX0_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX0PrePriority, RX0SubPriority ) );
        NVIC_SetPriority( CAN2_RX1_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, RX1PrePriority, RX1SubPriority ) );
        NVIC_SetPriority( CAN2_SCE_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, SCEPrePriority, SCESubPriority ) );

        NVIC_EnableIRQ( CAN2_TX_IRQn );
        NVIC_EnableIRQ( CAN2_RX0_IRQn );
        NVIC_EnableIRQ( CAN2_SCE_IRQn );
    }
    else
    {
        _DEBUG_ASSERT_( false );
    }
    // Enable Tx Interrupt; Rx Interrupt for FIFO0; and ERR interrupt (for ALL sources)
    pcanBase->IER = CAN_IER_TMEIE | CAN_IER_FMPIE0 | CAN_IER_ERRIE
        | CAN_IER_BOFIE | CAN_IER_EWGIE | CAN_IER_EPVIE | CAN_IER_LECIE;
}

/// Fetch a single CAN frame from the CAN Device's receive queue.
/// @see    CANDriver::Fetch()
///
bool STM32F4xxCANDriver::Fetch( CANFrame& frame )
{
    bool success = false;

    if ( !_rxFrameQueue.IsEmpty() )
    {
        RawCANFrame* prxFrame = _rxFrameQueue.Tail();
        prxFrame->ConvertToCANFrame( frame );
        _rxFrameQueue.Dequeue();

        success = true;
    }

    return success;
}

/// Send a single CAN frame via the CAN Device.
/// @see    CANDriver::Send()
///
bool STM32F4xxCANDriver::Send( const CANFrame& frame )
{
    // Boundary checks
    _DEBUG_ASSERT_( frame.DLC() <= 8 );

    CANTxMailbox* ptxMailbox = GetNextTxMailbox( frame );

    if ( ptxMailbox != nullptr )
    {
        // Load the Tx Mailbox and send it...
        ptxMailbox->TDTR = ( frame.DLC() << BIT_POSN( CAN_TDT0R_DLC ) ) & CAN_TDT0R_DLC;
        ptxMailbox->TDLR = frame.DataLow();
        ptxMailbox->TDHR = frame.DataHigh();

        // Load the Identifier ...
        uint32_t id = frame.IsStandardIdentifier() ? ID11_TO_IDREG32( frame.Identifier() )
            : ID29_TO_IDREG32( frame.Identifier() );
// ... and trigger the send
        ptxMailbox->TIR = id | CAN_TI0R_TXRQ;

        // If there are any Tx Mailboxes still free, signal it...
        // _pcanBase is checked in GetNextTxMailbox() which returns nullptr when _pcanBase is null
        if ( ( _pcanBase->TSR & CAN_TSR_TME ) != 0 )
        {
            ISettable::SafeSet( _ptxEvent );
        }

        return true;
    }

    return false;
}

/// Returns true if there are frames in the Rx frame queue to fetch
/// @see    CANDriver::HasFramesToFetch()
///
bool STM32F4xxCANDriver::HasFramesToFetch()
{
    return ( !_rxFrameQueue.IsEmpty() );
}

/// Prints counters for testing purposes
///
void STM32F4xxCANDriver::DumpCounters()
{
    Trace::WriteLine( "STM32F4xxCANDriver:" );
    Trace::WriteLine( "  Received & Queued %d", ReceivedAndQueued );
    Trace::WriteLine( "  RxOverruns        %d", RxOverruns );
    Trace::WriteLine( "  Transmitted       %d", Transmitted );
    Trace::WriteLine( "  TransmitErrors    %d", TransmitErrors );
    Trace::WriteLine( "" );
}

/// Applies an identifier filter on received frames
/// @see CANDriver::ApplyFilter()
///
void STM32F4xxCANDriver::ApplyFilter( CANFrameFilter filter )
{
// PENDING: WARNING! - use of this function will require the removal of the previously
//          established 'Accept everything' filters

    if ( _pcan1 == this )
    {
        // CAN1 filter ranges 0-13
        _DEBUG_ASSERT_( _filterIndex < 14 );
    }
    else if ( _pcan2 == this )
    {
        // CAN2 filter ranges 14-27
        _DEBUG_ASSERT_( _filterIndex > 13 && _filterIndex < 28 );
    }
    else
    {
        // Shouldn't get here
        _DEBUG_ASSERT_( false );
    }

    InitialiseExtendedIdFilter( _filterIndex++, filter.Identifier, filter.Mask, false );

} // ApplyFilter

bool STM32F4xxCANDriver::HasFault() const
{
    if ( _pcanBase == nullptr )
    {
        return true;
    }

    uint8_t rec = ( _pcanBase->ESR & CAN_ESR_REC ) >> BIT_POSN( CAN_ESR_REC );
    uint8_t tec = ( _pcanBase->ESR & CAN_ESR_TEC ) >> BIT_POSN( CAN_ESR_TEC );

    return ( rec >= ErrorActiveThreshold ) || ( tec >= ErrorActiveThreshold );
}

uint16_t STM32F4xxCANDriver::DeviceReceiveErrors() const
{
    return ( _pcanBase != nullptr ) ? DeviceRxErrors( *_pcanBase ) : 0u;
}

uint16_t STM32F4xxCANDriver::DeviceRxErrors( CANRegisters& canBase ) const
{
    return ( canBase.ESR & CAN_ESR_REC ) >> BIT_POSN( CAN_ESR_REC );
}

uint16_t STM32F4xxCANDriver::DeviceTxErrors( CANRegisters& canBase ) const
{
    return ( canBase.ESR & CAN_ESR_TEC ) >> BIT_POSN( CAN_ESR_TEC );
}

uint16_t STM32F4xxCANDriver::DeviceTransmitErrors() const
{
    return ( _pcanBase != nullptr ) ? DeviceTxErrors( *_pcanBase ) : 0u;
}

bool STM32F4xxCANDriver::IsTxMailboxAvailable( const HamJet::Protocols::BaseProtocol::CANFrame& frame )
{
    return ( GetNextTxMailbox( frame ) != nullptr );
}

HamJet::Drivers::CANTxMailbox* STM32F4xxCANDriver::GetNextTxMailbox( const HamJet::Protocols::BaseProtocol::CANFrame& frame )
{
    if ( _pcanBase == nullptr )
    {
        return nullptr;
    }

    CAN_TxMailBox_TypeDef* ptxMailbox = nullptr;

    uint32_t id = frame.IsStandardIdentifier() ? ID11_TO_IDREG32( frame.Identifier() )
        : ID29_TO_IDREG32( frame.Identifier() );

// This doesn't affect the PriorityThreshold check, but this id is compared against what's already in the mailbox,
// so it needs to be identical to what we put in the mailbox, including the TXRQ flag.
// Otherwise: http://hamctl/trac/ticket/8366
    id |= CAN_TI0R_TXRQ;

    bool sendByPriority = ( ( _pcanBase->MCR & CAN_MCR_TXFP ) == 0 );

    if ( sendByPriority )
    {
        // Standard (11 bit Id) CAN frames do not feature a priority field, so we treat them as low priority and send them chronologically
        if ( ( id < PriorityThreshold ) &&
             ( !frame.IsStandardIdentifier() ) )
        {
            // Frame is high priority - check if mailbox 0 or 1 is free
            if ( ( _pcanBase->TSR & CAN_TSR_TME0 ) != 0 )
            {
                // Mailbox 0 is empty.
                ptxMailbox = &_pcanBase->sTxMailBox[0];
                if ( _pcanBase->sTxMailBox[1].TIR == id )
                {
                    // Mailbox 1 has the same identifier.
                    // This means we can't fill mailbox 0 with this frame as
                    // frames would get out of order.
                    // Frames with the same identifier need to be sent in chronological order.
                    ptxMailbox = nullptr;
                }
            }
            else if ( ( _pcanBase->TSR & CAN_TSR_TME1 ) != 0 )
            {
                // Mailbox 0 is full but mailbox 1 is empty
                // Use this mailbox for sending.
                ptxMailbox = &_pcanBase->sTxMailBox[1];
            }
            else
            {
                // No high priority mailboxes free
            }
        }
        else
        {
            // Frame is low priority - check if mailbox 2 is free
            if ( ( _pcanBase->TSR & CAN_TSR_TME2 ) != 0 )
            {
                // Use this mailbox for sending.
                ptxMailbox = &_pcanBase->sTxMailBox[2];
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
        uint32_t code = ( _pcanBase->TSR & CAN_TSR_CODE ) >> BIT_POSN( CAN_TSR_CODE );

        if ( ( _pcanBase->TSR & ( CAN_TSR_TME0 << code ) ) != 0 )
        {
            // Mailbox indexed by 'TSR:CODE' is empty
            ptxMailbox = &_pcanBase->sTxMailBox[code];
        }
    }

    return (CANTxMailbox*)ptxMailbox;
}

/// Transmit ISR Function.
/// Clears the appropriate TSR RQCPx bits and also sets the Tx Event
/// to allow more frames to be sent.
///
void STM32F4xxCANDriver::TxIsrFunc( enum Port port )
{
    CANRegisters* pcanBase = ( CANRegisters* )static_cast<uint32_t>( port );

    // There is no reliable way of telling exactly which Tx mailbox caused
    // the interrupt, so we just clear all those we find to be completed...
    // These register bits are "Read + Clear by writing 1"
    if ( ( pcanBase->TSR & CAN_TSR_RQCP0 ) != 0 )
    {
        if ( ( pcanBase->TSR & CAN_TSR_TXOK0 ) != 0 )
        {
            Transmitted++;
        }
        pcanBase->TSR = CAN_TSR_RQCP0;

        ISettable::SafeSet( _ptxEvent );
    }
    if ( ( pcanBase->TSR & CAN_TSR_RQCP1 ) != 0 )
    {
        if ( ( pcanBase->TSR & CAN_TSR_TXOK1 ) != 0 )
        {
            Transmitted++;
        }
        pcanBase->TSR = CAN_TSR_RQCP1;

        ISettable::SafeSet( _ptxEvent );
    }
    if ( ( pcanBase->TSR & CAN_TSR_RQCP2 ) != 0 )
    {
        if ( ( pcanBase->TSR & CAN_TSR_TXOK2 ) != 0 )
        {
            Transmitted++;
        }
        pcanBase->TSR = CAN_TSR_RQCP2;

        ISettable::SafeSet( _ptxEvent );
    }
}

/// FIFO0 Receive ISR Function.
/// Receives all frames into the Rx frame queue.
///
void STM32F4xxCANDriver::Rx0IsrFunc( enum Port port )
{
    CANRegisters* pcanBase = ( CANRegisters* )static_cast<uint32_t>( port );

    if ( !_rxFrameQueue.IsFull() )
    {
        RawCANFrame* prxFrame = _rxFrameQueue.Head();
        ReadOutRawFrame( *prxFrame, pcanBase );
        prxFrame->ReceivedPortIndex = 0;
        ReceivedAndQueued++;

        // Queue the frame as there's room in the Rx Queue
        _rxFrameQueue.Enqueue();

        ISettable::SafeSet( _prxEvent );
    }
    else
    {   // We can't just leave the frame there as it will then keep
        // interrupting us - we have to discard it...
        // Release the FIFO Output Mailbox
        pcanBase->RF0R = CAN_RF0R_RFOM0;

        RxOverruns++;
    }
}

/// FIFO1 Receive ISR Function.
/// Not used in base STM32F4xxCANDriver - ALL incoming frames go into FIFO0.
///
void STM32F4xxCANDriver::Rx1IsrFunc( enum Port port )
{
    CANRegisters* pcanBase = ( CANRegisters* )static_cast<uint32_t>( port );
    // Release the FIFO Output Mailbox
    pcanBase->RF1R = CAN_RF1R_RFOM1;
}


/// Status Change Error ISR Function.
///
void STM32F4xxCANDriver::StatusIsrFunc( enum Port port )
{
    CANRegisters* pcanBase = ( CANRegisters* )static_cast<uint32_t>( port );

    // MSR register bits are "Read + Clear by writing 1"

    // There is no need to test for "Arbitration Lost" (ALSTx) as we have NART
    // turned OFF (i.e. Automatic Re-tries are turned ON)...

    if ( ( pcanBase->MSR & CAN_MSR_ERRI ) != 0 )
    {
        // Error Interrupt
        if ( ( pcanBase->TSR & ( CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2 ) ) != 0 )
        {
            // If the Error Passive flag is set and the last error count was No Ack (0x3) we abort
            // transmission request for the mailbox. This is due to going into an infinite loop
            // when the CAN is trying to transmit but is receiving no acknowledgement due to no connection
            if ( ( ( pcanBase->ESR & CAN_ESR_EPVF ) != 0 ) && ( ( ( pcanBase->ESR & CAN_ESR_LEC ) >> BIT_POSN( CAN_ESR_LEC ) ) == 0x3 ) )
            {
                // IMPORTANT: This only works when ABRQx is is always 4 bits above TERRx.
                // This will set the correct ABRQx register depending on which mailbox had the error
                pcanBase->TSR = ( pcanBase->TSR & ( CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2 ) ) << 4;
            }

            pcanBase->TSR = CAN_TSR_TERR0 | CAN_TSR_TERR1 | CAN_TSR_TERR2;
            TransmitErrors++;
        }
        else if ( ( pcanBase->ESR & ( CAN_ESR_BOFF | CAN_ESR_EWGF | CAN_ESR_EPVF ) ) != 0 )
        {
            ModeChanges++;
            if ( ( pcanBase->ESR & CAN_ESR_BOFF ) != 0 )
            {
                BusOffs++;
                // BUS OFF!!! Serious Poos!!!
                // Abort ALL the Transmits!!! RFN!!!
                pcanBase->TSR |= ( CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2 );
            }
        }
        else
        {
        }
        // Clear the Error Interrupt Flag
        pcanBase->MSR = CAN_MSR_ERRI;
    }
    if ( ( pcanBase->MSR & CAN_MSR_WKUI ) != 0 )
    {
        // Wakeup Interrupt - Clear it
        pcanBase->MSR = CAN_MSR_WKUI;
    }
    if ( ( pcanBase->MSR & CAN_MSR_SLAKI ) != 0 )
    {
        // Sleep Acknowledge Interrupt - Clear it
        pcanBase->MSR = CAN_MSR_SLAKI;
    }
}

/// Read out Frame from FIFO mailbox
///
void STM32F4xxCANDriver::ReadOutRawFrame( RawCANFrame& rxFrame, CANRegisters* const pcanBase, bool releaseMailBox /* true */ )
{
    if ( pcanBase != nullptr )
    {
        // Read out the frame
        rxFrame.Identifier = pcanBase->sFIFOMailBox[0].RIR;
        rxFrame.DataLengthAndTimeStamp = pcanBase->sFIFOMailBox[0].RDTR;
        rxFrame.Data[0] = pcanBase->sFIFOMailBox[0].RDLR;
        rxFrame.Data[1] = pcanBase->sFIFOMailBox[0].RDHR;

        if ( releaseMailBox )
        {
            // Release the FIFO Output Mailbox
            pcanBase->RF0R = CAN_RF0R_RFOM0;
        }
    }
}

void STM32F4xxCANDriver::SetCANRegister( CANRegisters* const pcanBase )
{
    _pcanBase = pcanBase;
}


/// Translate CAN Synchronisation Jump Width for the Bit Timing Register
uint32_t STM32F4xxCANDriver::TO_BTR_SJW( uint32_t x )
{
    return ( ( (x)-1 ) << BIT_POSN( CAN_BTR_SJW ) );
}

/// Translate CAN Time Segment 2 for the Bit Timing Register
uint32_t STM32F4xxCANDriver::TO_BTR_TS2( uint32_t x )
{
    return ( ( (x)-1 ) << BIT_POSN( CAN_BTR_TS2 ) );
}

/// Translate CAN Time Segment 1 for the Bit Timing Register
uint32_t STM32F4xxCANDriver::TO_BTR_TS1( uint32_t x )
{
    return ( ( (x)-1 ) << BIT_POSN( CAN_BTR_TS1 ) );
}

/// Translate CAN Baud Rate Prescaler for the Bit Timing Register
///
static_assert( CAN_TI0R_STID == CAN_RI0R_STID, "CAN_TI0R_STID != CAN_RI0R_STID" );
static_assert( CAN_TI0R_EXID == CAN_RI0R_EXID, "CAN_TI0R_EXID != CAN_RI0R_EXID" );
static_assert( CAN_TI0R_IDE == CAN_RI0R_IDE, "CAN_TI0R_IDE != CAN_RI0R_IDE" );
uint32_t STM32F4xxCANDriver::TO_BTR_BRP( uint32_t x )
{
    return ( ( (x)-1 ) << BIT_POSN( CAN_BTR_BRP ) );
}

uint32_t STM32F4xxCANDriver::ID11_TO_IDREG32( uint32_t id )
{
    return ( ( id ) << BIT_POSN( CAN_TI0R_STID ) );
}

uint32_t STM32F4xxCANDriver::ID29_TO_IDREG32( uint32_t id )
{
    return ( ( ( id ) << BIT_POSN( CAN_TI0R_EXID ) ) | CAN_TI0R_IDE );
}

uint32_t STM32F4xxCANDriver::IDREG32_TO_ID11( uint32_t reg )
{
    return ( ( reg ) >> BIT_POSN( CAN_TI0R_STID ) );
}

uint32_t STM32F4xxCANDriver::IDREG32_TO_ID29( uint32_t reg )
{
    return ( ( reg ) >> BIT_POSN( CAN_TI0R_EXID ) );
}

static_assert( CAN_TDT0R_DLC == CAN_RDT0R_DLC, "CAN_TDT0R_DLC != CAN_RDT0R_DLC" );
uint32_t STM32F4xxCANDriver::DLC_TO_DLCREG32( uint32_t dlc )
{
    return ( ( ( dlc ) << BIT_POSN( CAN_TDT0R_DLC ) ) & CAN_TDT0R_DLC );
}

uint32_t STM32F4xxCANDriver::DLCREG32_TO_DLC( uint32_t reg )
{
    return ( ( (reg)&CAN_TDT0R_DLC ) >> BIT_POSN( CAN_TDT0R_DLC ) );
}

uint32_t STM32F4xxCANDriver::TIME_TO_DLCREG32( uint32_t time )
{
    return ( ( ( time ) << BIT_POSN( CAN_TDT0R_TIME ) ) & CAN_TDT0R_TIME );
}

uint32_t STM32F4xxCANDriver::DLCREG32_TO_TIME( uint32_t reg )
{
    return ( ( (reg)&CAN_TDT0R_TIME ) >> BIT_POSN( CAN_TDT0R_TIME ) );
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
///  PCLK1 = 42MHz => NTQ = 21
///      TSEG1 = (uint)(21 * 80%) = 16
///      TSEG2 = 21 - 1 - 16 = 4
///          Sample Point = 17 / 21 = 80.95%
///      If CAN = 125K; CAN Clock = 125K * 21 = 2.625MHz => Prescaler = 16
///      If CAN = 250K; CAN Clock = 250K * 18 = 5.25MHz => Prescaler = 8
///      If CAN = 500K; CAN Clock = 500K * 21 = 10.5MHz => Prescaler = 4
///      If CAN = 1MHz; CAN Clock = 1M * 21 = 21MHz => Prescaler = 2
///

uint32_t STM32F4xxCANDriver::DetermineBTR( uint32_t pclk, uint32_t bitRate )
{
    static_assert( BitRateSJW > 0 && BitRateSJW <= 4, "STM32F4xxCANDriver: Illegal SJW" );
    _DEBUG_ASSERT_( ( pclk % 1000000 ) == 0 );
    uint32_t ntq = pclk / 1000000;
    while ( ntq > 21 )
    {
        ntq = ntq / 2;
    }
    uint32_t bs1 = ntq * 8 / 10;
    _DEBUG_ASSERT_( bs1 != 0 && bs1 <= 16 );
    uint32_t bs2 = ntq - 1 - bs1;
    _DEBUG_ASSERT_( bs2 != 0 && bs2 <= 8 );
    uint32_t prescaler = pclk / ( bitRate * ntq );
    _DEBUG_ASSERT_( prescaler != 0 && prescaler <= 1024 );

    uint32_t result = TO_BTR_SJW( BitRateSJW ) |
        TO_BTR_TS2( bs2 ) |
        TO_BTR_TS1( bs1 ) |
        TO_BTR_BRP( prescaler );
    return result;
}

void STM32F4xxCANDriver::InitialiseExtendedIdFilter( uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1 )
{
    // CAN1 has the filter registers for CAN1 and CAN2 (but the index for CAN2 starts at 14)
    CANRegisters* can1 = ( CANRegisters* )static_cast<uint32_t>( Port::CAN1 );
    // Go into Filter Init mode
    can1->FMR |= CAN_FMR_FINIT;

    // Setup Filter for 32-bit Id Mask mode...
    // Scale = Single 32-bit
    can1->FS1R |= CAN_FS1R_FSC0 << index;
    // Mode = ID Mask
    can1->FM1R &= ~( CAN_FM1R_FBM0 << index );
    // Identifier value (note the ID29_TO_IDREG32 macro sets the IDE bit,
    // so this filter will be limited to extended identifiers)
    can1->sFilterRegister[index].FR1 = ID29_TO_IDREG32( identifier );
    // Mask value
    can1->sFilterRegister[index].FR2 = ID29_TO_IDREG32( mask );
    // Use FIFO 1 (Set the Filter0 bit), or not...
    if ( useFIFO1 )
    {
        can1->FFA1R |= CAN_FFA1R_FFA0 << index;
    }
    // Activate the Filter
    can1->FA1R |= CAN_FA1R_FACT0 << index;

    // Exit Filter Init mode
    can1->FMR &= ~CAN_FMR_FINIT;
}

void STM32F4xxCANDriver::InitialiseStandardIdFilter( uint32_t index, uint32_t identifier, uint32_t mask, bool useFIFO1 )
{
    /* Comment snipped from:
    * https://github.com/nopnop2002/Arduino-STM32-CAN/blob/master/canard/example/src/libcanard/drivers/stm32/canard_stm32.c
    *
    * Converting the ID and the Mask into the representation that can be understood by the hardware.
    * If Mask asks us to accept both STDID and EXTID, we need to use EXT mode on the filter,
    * otherwise it will reject all EXTID frames. This logic is not documented in the RM.
    *
    * The logic of the hardware acceptance filters can be described as follows:
    *
    *  accepted = (received_id & filter_mask) == (filter_id & filter_mask)
    *
    * Where:
    *  - accepted      - if true, the frame will be accepted by the filter.
    *  - received_id   - the CAN ID of the received frame, either 11-bit or 29-bit, with extension bits
    *                    marking extended frames, error frames, etc.
    *  - filter_id     - the value of the filter ID register.
    *  - filter_mask   - the value of the filter mask register.
    *
    * There are special bits that are not members of the CAN ID field:
    *  - IDE - set for extended frames (29-bit), cleared for standard frames (11-bit)
    *  - RTR - like above, indicates Remote Transmission Request frames.
    *
    * The following truth table summarizes the logic (where: FM - filter mask, FID - filter ID, RID - received
    * frame ID, A - true if accepted, X - any state):
    *
    *  FM  FID RID A
    *  0   X   X   1
    *  1   0   0   1
    *  1   1   0   0
    *  1   0   1   0
    *  1   1   1   1
    *
    * One would expect that for the purposes of hardware filtering, the special bits should be treated
    * in the same way as the real ID bits. However, this is not the case with bxCAN. The following truth
    * table has been determined empirically (this behavior was not documented as of 2017):
    *
    *  FM  FID RID A
    *  0   0   0   1
    *  0   0   1   0       <-- frame rejected!
    *  0   1   X   1
    *  1   0   0   1
    *  1   1   0   0
    *  1   0   1   0
    *  1   1   1   1
    */

    // We don't use RTR frames, but must consider the special (undocumented) behaviour of
    // the IDE bit (as per the above comment). So, we use 32bit masked mode, and can use
    // the ID29_TO_IDREG32 and ID11_TO_IDREG32 macros to map ID's, but we ensure the
    // IDE (Extended) bit in the _mask_ is set (FM=1) in both standard and extended filters.

    // CAN1 has the filter registers for CAN1 and CAN2 (but the index for CAN2 starts at 14)
    CANRegisters* can1 = ( CANRegisters* )static_cast<uint32_t>( Port::CAN1 );
    // Go into Filter Init mode
    can1->FMR |= CAN_FMR_FINIT;

    // Setup Filter for 32-bit Id Mask mode...
    // Scale = Single 32-bit
    can1->FS1R |= CAN_FS1R_FSC0 << index;
    // Mode = ID Mask
    can1->FM1R &= ~( CAN_FM1R_FBM0 << index );
    // Identifier value
    can1->sFilterRegister[index].FR1 = ID11_TO_IDREG32( identifier );
    // Mask value - Ensure that the IDE bit is set to 'We Care' (FM=1)
    can1->sFilterRegister[index].FR2 = ID11_TO_IDREG32( mask ) | CAN_TI0R_IDE;
    // Use FIFO 1 (Set the Filter0 bit), or not...
    if ( useFIFO1 )
    {
        can1->FFA1R |= CAN_FFA1R_FFA0 << index;
    }
    // Activate the Filter
    can1->FA1R |= CAN_FA1R_FACT0 << index;

    // Exit Filter Init mode
    can1->FMR &= ~CAN_FMR_FINIT;
}
