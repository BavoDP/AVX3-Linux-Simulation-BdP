/// STM32F4xx implementation of base uP Driver.
/// NOTE that this is a 'Highlander' class.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
// Get the GPIO Driver for MaxPorts and MaxPinsPerPort - used for sanity-checking Boot Instructions.
#include "HJHAL/Extensions/STM32F4xxGPIODriver.h"

#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Utilities/BootInstructionHelper.h"
#include "HamRTime/Math/Arithmetic.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::HJTypes;


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port/Channel enum
#undef TIM1
#undef TIM2
#undef TIM3
#undef TIM4
#undef TIM5
#undef TIM6
#undef TIM7
#undef TIM8
#undef TIM9
#undef TIM10
#undef TIM11
#undef TIM12
#undef TIM13
#undef TIM14


// External data
extern uint16_t BootReset[2];
extern uint16_t CortexMResetVectorId;

extern uint32_t CortexMResetFaultPC;
extern uint32_t CortexMResetFaultLR;
extern uint32_t CortexMResetFaultCFSR;

// These symbols are provided by Linker
// Usage = &__(symbol-name)__ (e.g. &__boot_scratch_start__)
extern uint8_t __boot_scratch_start__;
extern uint8_t __boot_scratch_end__;


// Local data
enum ResetType uPDriver::LastReset;


// Constant data
/// 'Unlock' key that must be in a 'Command Reset Processor' Boot Message for the Reset-To-Boot to be actioned.
/// Key is 5 ASCII readable bytes.
const char* uPDriver::ResetUnlockKey = DoResetKey;
// Addresses from TS_CAL1/TS_CAL2 in the STM32F405xx/STM32F407xx Datasheet (also the same in the STM32F469xx):
const uint16_t* const STM32F4xxuPDriver::_pLowCalibration = reinterpret_cast<uint16_t*>( 0x1FFF7A2C );
const uint16_t* const STM32F4xxuPDriver::_pHighCalibration = reinterpret_cast<uint16_t*>( 0x1FFF7A2E );


// External Functions

extern "C"
{
    /// A reset is produced when the WWDG rolls over from 0x40 to 0x3F (Bit-6 becomes cleared).
    static constexpr uint32_t WWDGResetPoint = 0x40;
    static constexpr uint32_t WWDGDowncounterMaximum = WWDGResetPoint + 0x3F;
    // Number of WWDG Reloads allowed before we Reset. To Reset on the first Expiry, set this to 0.
    // The WWDG Timeout can be roughly calculated as:
    //  WWDG = (WWDGReloadsAllowed + 1) * (0xFF - 0x3F) / (PCLK1 / 4096 / 8)
    // So for 36 MHz PCLK1; WWDG = approx 1747 ms
    static constexpr uint32_t WWDGReloadsAllowed = 9;
    static uint32_t wwdgReloadCounter = WWDGReloadsAllowed;

    // Handler used to track LR and PC for WWDG triggers
    void FaultHandler( uint32_t* stackedRegisters )
    {
        CortexMResetFaultLR = stackedRegisters[5];
        CortexMResetFaultPC = stackedRegisters[6];
    }

    // 'C' ISR Vectors
    void WWDG_ISR( void )
    {
        // Clear the Interrupt Flag
        WWDG->SR = 0;
        // The WWDG has quite a short period - This is configured to have a countdown that resets the
        // WWDG in this ISR until we run out of retries...
        if ( wwdgReloadCounter != 0 )
        {
            WWDG->CR = WWDG_CR_WDGA + ( WWDGDowncounterMaximum << BIT_POSN( WWDG_CR_T ) );
            wwdgReloadCounter--;
            return;
        }
        // Find the right version of the LR and PC
        asm( "tst lr, #4" );
        asm( "ite eq" );
        asm( "mrseq R0, MSP" );
        asm( "mrsne R0, PSP" );
        // Record the LR and PC at the time of this Watchdog (what code was executing when the Watchdog expired)
        asm( "b FaultHandler" );
    }
    // Match this function to the weak symbol in 'STM32F405xx.vec'
    CREATE_ALIAS( WWDG_IRQHandler, WWDG_ISR )

}
// extern "C"


// Class Implementation

/// STM32F4xxuPDriver Constructor
///
STM32F4xxuPDriver::STM32F4xxuPDriver( enum Port port, bool enableDebug, Voltage internalADCVref /*=Voltage::FromConstant( 3.3 )*/ ) :
    _timBase( *(struct TIMRegisters*)port ),
    _bootInstructionsLength( 0 ),
    _TimerWidth( CalculateTimerWidth( port ) ),
    _internalADCVref( internalADCVref )
{
    // Basic/generic uP Initialisation goes here...

    if ( enableDebug )
    {
        DBGMCU->CR |= DBGMCU_CR_DBG_STOP;
        DBGMCU->APB1FZ |= DBGMCU_APB1_FZ_DBG_IWDG_STOP | DBGMCU_APB1_FZ_DBG_WWDG_STOP;
    }

    // Setup the Interrupt Group Priority scheme (AIRCR PRIGROUP[10:8] bits)
    // See:
    // "Cortex M3 - Reference Manual"
    //      - Section 8.2.2 NVIC register descriptions
    //          - Table 8-16 (Page 8-22) Application Interrupt and Reset
    //              Control Register bit assignments
    SCB->AIRCR = SCB_AIRCR_VECTKEY_KEY | ( NVICPriorityGrouping << SCB_AIRCR_PRIGROUP_Pos );

    // Check for M3 reset via normal reset vector - based on reset source register...
    if ( ( RCC->CSR & RCC_CSR_WWDGRSTF ) != 0 )
    {
        LastReset = ResetType::Watchdog;
        // Provide the useful Data!
        // 'ref' ALWAYS holds the Program Counter Register (pc), and for Reset-inducing Faults, 'line' holds the Link Register (lr)
        Trace::SetAssertionRecord( (AssertionReferenceType)CortexMResetFaultPC, CortexMResetFaultLR, CortexMResetFaultCFSR );
    }
    else if ( ( RCC->CSR & RCC_CSR_WDGRSTF ) != 0 )
    {
        LastReset = ResetType::Watchdog;
        Trace::ClearAssertionRecord();
    }
    else if ( ( RCC->CSR & RCC_CSR_SFTRSTF ) != 0 )
    {
        // Check processor reset types based on which CortexM exception vector the
        // Application used (i.e. map the vector to the Reset enum)
        switch ( CortexMResetVectorId & 0xFF )
        {
        case 2:
            // NMI_Handler = 2
            LastReset = ResetType::NonMaskableInterrupt;
            Trace::ClearAssertionRecord();
            break;
        case 3:
            // HardFault_Handler = 3
            LastReset = ResetType::HardFault;
            // Provide the useful Data!
            // 'ref' ALWAYS holds the Program Counter Register (pc), and for Reset-inducing Faults, 'line' holds the Link Register (lr)
            Trace::SetAssertionRecord( (AssertionReferenceType)CortexMResetFaultPC, CortexMResetFaultLR, CortexMResetFaultCFSR );
            break;
        case 4:
            // MemManage_Handler = 4
            // PENDING:(WLF:) Could separate this into Data vs Instruction Access Violations
            // See Cortex-M4 Reference Manual - MMERR / DACCVIOL / IACCVIOL
            LastReset = ResetType::MemManageFault;
            // Provide the useful Data!
            // 'ref' ALWAYS holds the Program Counter Register (pc), and for Reset-inducing Faults, 'line' holds the Link Register (lr)
            Trace::SetAssertionRecord( (AssertionReferenceType)CortexMResetFaultPC, CortexMResetFaultLR, CortexMResetFaultCFSR );
            // NOTE: All STM32F2 have MPU, but we don't use it
            break;
        case 5:
            // BusFault_Handler = 5
            // PENDING:(WLF:) Could separate this into Data vs Instruction Errors
            // See Cortex-M4 Reference Manual - BUSERR / IBUSERR / PRECISERR
            LastReset = ResetType::BusFault;
            // Provide the useful Data!
            // 'ref' ALWAYS holds the Program Counter Register (pc), and for Reset-inducing Faults, 'line' holds the Link Register (lr)
            Trace::SetAssertionRecord( (AssertionReferenceType)CortexMResetFaultPC, CortexMResetFaultLR, CortexMResetFaultCFSR );
            break;
        case 6:
            // UsageFault_Handler = 6
            LastReset = ResetType::UsageFault;
            // Provide the useful Data!
            // 'ref' ALWAYS holds the Program Counter Register (pc), and for Reset-inducing Faults, 'line' holds the Link Register (lr)
            Trace::SetAssertionRecord( (AssertionReferenceType)CortexMResetFaultPC, CortexMResetFaultLR, CortexMResetFaultCFSR );
            break;
        case 11:
            // SVC_Handler = 11
            if ( ( CortexMResetVectorId >> 8 ) == 0 )
            {
                LastReset = ResetType::SoftwareInterrupt;
                Trace::ClearAssertionRecord();
            }
            else
            {
                // Used for ResetProgramAbort
                LastReset = (ResetType)( CortexMResetVectorId >> 8 );
                // DO NOT TOUCH THE Trace Assertion Record!!! It will have been set-up
                // before the Reset by the call to Trace::Assert()
            }
            break;
        default:
            // (CortexMResetVectorId & 0xFF) *should* be 1 - reset was caused by
            // software calling NVIC_SystemReset()
            if ( ( CortexMResetVectorId >> 8 ) == (uint16_t)ResetType::ToBoot )
            {
                // We have just run the Boot-Block by command
                LastReset = ResetType::ToBoot;
            }
            else
            {
                // Nothing special - just a software reset
                LastReset = ResetType::SoftwareReset;
            }
            Trace::ClearAssertionRecord();
            break;
        }
    }
    else
    {
        Trace::ClearAssertionRecord();
        if ( ( RCC->CSR & RCC_CSR_LPWRRSTF ) != 0 )
        {
            LastReset = ResetType::LowPowerManagement;
        }
        // Both POR and PAD(PIN in STM32F407 reference manual) Reset Flags
        // seem to be set at actual POR - so test for that FIRST!!!
        else if ( ( RCC->CSR & RCC_CSR_PORRSTF ) != 0 )
        {
            LastReset = ResetType::Normal;
        }
        else if ( ( RCC->CSR & RCC_CSR_PADRSTF ) != 0 )
        {
            LastReset = ResetType::ResetPin;
        }
        // PENDING:(WLF:) Should we support OBRST???
        else
        {
            // Can't determine - Unknown
            LastReset = ResetType::Unknown;
        }
    }
    // Clear the reset flags
    RCC->CSR = RCC_CSR_RMVF;
    // Vector 1 = Normal reset handler
    CortexMResetVectorId = 1;

    // Also turn on different exception types so we get them instead of
    // generic "hard fault" (usage fault, bus fault, memory manager fault).
    SCB->SHCSR = SCB_SHCSR_USGFAULTENA_Msk |
                 SCB_SHCSR_BUSFAULTENA_Msk |
                 SCB_SHCSR_MEMFAULTENA_Msk;

    // Enable the Window Watchdog
    RCC->APB1RSTR = RCC_APB1RSTR_WWDGRST;
    RCC->APB1RSTR = 0;
    RCC->APB1ENR |= RCC_APB1ENR_WWDGEN;
    // Maximum Period with Early-Warning Interrupt ENABLED
    // For a 36 MHz PCLK1, this gives a period of approx 910 us, and a WWDG Timeout of approx 175 ms.
    // Period = (0xFF - 0x3F) / (PCLK1 / 4096 / 8)
    // Enable and Feed the Dog...
    WWDG->CFR = WWDG_CFR_EWI + ( 3 << BIT_POSN( WWDG_CFR_WDGTB ) ) + ( WWDGDowncounterMaximum << BIT_POSN( WWDG_CFR_W ) );
    NVIC_SetPriority( WWDG_IRQn, NVIC_EncodePriority( STM32F4xxuPDriver::NVICPriorityGrouping, 0, 0 ) );
    NVIC_EnableIRQ( WWDG_IRQn );
    // Feed the Dog...
    WWDG->CR = WWDG_CR_WDGA + ( WWDGDowncounterMaximum << BIT_POSN( WWDG_CR_T ) );

    ConfigureTimer( port );

    // Enable & Reset the SYSCFG so that we can use EXTI
    // (currently used by I2C & Ethernet)
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    RCC->APB2RSTR = RCC_APB2RSTR_SYSCFGRST;
    RCC->APB2RSTR = 0;

    // Reduce the 96 bits down to 32 bits - hopefully this will be unique enough
    //
    // Bits 31:0 are the wafer X & Y Coordinates, assume these are two 16 bit values
    // Bits 63:32 are the Lot Number[23:0]  (63:40   Lot[2], Lot[1], & Lot[0]) and Wafer number (39:32)
    // Bits 95:64 are the Lot Number[55:24] (Lot[6], Lot[5], Lot[4], & Lot[3])
    CRC32STM crc( (uint8_t*)UNIQUE_ID_REGISTER, 12 );
    _deviceGUID = crc.Hash();

    // Count how many bytes of boot instructions from last boot.
    _bootInstructionsLength = BootInstructionHelper::CountBootInstructionsLength( &__boot_scratch_start__, &__boot_scratch_end__ );
}


void STM32F4xxuPDriver::Reset( ResetType type )
{
    // These provide means of testing _TRACE_ASSERT_() and Assert()
    _TRACE_ASSERT_( type != ResetType::Unknown );
    _DEBUG_ASSERT_( type != ResetType::Normal );

    if ( type == ResetType::HardFault )
    {
        // Call a 'NULL' function pointer - this seems to generate 'UsageFault'
        // rather than HardFault - but this is close enuff for now...
        void ( *func )( ) = nullptr;
        func();
    }
    else if ( type == ResetType::UsageFault )
    {
        // Undefined Instruction
        asm( ".word 0xDEDE" );
    }
    else if ( type == ResetType::BusFault )
    {
        // PENDING:(WLF:) Could separate this into Data vs Instruction Errors
        // See Cortex-M4 Reference Manual - BUSERR / IBUSERR / PRECISERR
        // Bus error - Can either do with Data...
        uint32_t dummy = *( (volatile uint32_t*)0x00880003 );
        // ... or Instruction
        asm( "ldr r0, =0x00880003" );
        asm( "bx r0" );
    }
    else if ( type == ResetType::MemManageFault )
    {
        // Access Violation error
        // All STM32F2 have MPU, but we don't use it - so this is unsupported
    }
    else if ( type == ResetType::SoftwareInterrupt )
    {
        asm( "svc #0" );
    }
    else if ( type == ResetType::ProgramAbort )
    {
        // ResetProgramAbort is 32 in the ResetType enum
        asm( "svc %0" :: "i" ( ResetType::ProgramAbort ) );
    }
    else if ( type == ResetType::SoftwareReset )
    {
        // Use the CortexM4 "Application Interrupt and Reset Control Register"
        // to execute a system reset (Yes, that's really what it's called).
        // See the "Cortex M4 - Reference Manual" for more information. This can be found under:
        // "\\hamtech\Controls\Datasheets, Downloads & Updates\SEMICONDUCTORS\ARM"
        // For SYSRESETREQ bit - The Cortex-M core and on-chip peripherals are reset.
        // For VECTRESET bit - Only the Cortex-M core is reset. The on-chip peripherals
        // are not affected. For some Cortex-M devices, VECTRESET is the only way to
        // reset the core. VECTRESET is not supported on Cortex-M0 and Cortex-M1 cores.
        NVIC_SystemReset();
    }
    else if ( type == ResetType::Watchdog )
    {
        // Let the watchdog do it
        for ( ;;)
        {
        }
    }
    else if ( type == ResetType::ToBoot )
    {
        SetResetBootDelay( BootResetDelayMultiplier );
        // Vector 1 = Normal reset handler - add in 'Reset to Boot'
        CortexMResetVectorId = ( (uint16_t)ResetType::ToBoot << 8 ) + 1;
        // Execute a system reset
        NVIC_SystemReset();
    }
    else
    {
        // Unsupported type - DO NOT RESET!!!
    }
}

void STM32F4xxuPDriver::SetResetBootDelay( uint16_t delayMultiplier )
{
    BootReset[0] = BootResetMagicNumber;
    BootReset[1] = delayMultiplier;
}

void STM32F4xxuPDriver::FeedWatchdog()
{
    IWDG->KR = IWDG_RELOAD;
    WWDG->CR = WWDG_CR_WDGA + ( WWDGDowncounterMaximum << BIT_POSN( WWDG_CR_T ) );
    wwdgReloadCounter = WWDGReloadsAllowed;
}

void STM32F4xxuPDriver::Delay( uint16_t usec )
{
    // Whatever the width of the timer, treat it as 16 bit.
    // This will result in the same 16-bit wrapping whether the timer is 16 or 32-bit.
    uint16_t timeout = static_cast<uint16_t>( _timBase.CNT );
    static_assert( TickFrequency == 1'000'000, "This code assumes that 1 tick == 1 us" );
    // Note that this may wrap at UINT16_MAX for certain values of usec and CNT.
    // But that's OK, because the timer will also wrap at the same point.
    timeout += HamJet::RTE::Math::Min( usec, MaximumDelay );

    // This method provides very simple wrap-around handling, BUT limits the
    // range to half of the available bits (due to the cast from unsigned to signed).
    while ( static_cast<int16_t>( timeout - static_cast<uint16_t>( _timBase.CNT ) ) >= 0 )
    { }
}

uint16_t STM32F4xxuPDriver::GetTickCount()
{
    // This cast will result in the same 16-bit wrapping whether the timer is 16 or 32-bit
    return static_cast<uint16_t>( _timBase.CNT );
}

uint32_t STM32F4xxuPDriver::GetFullTickCount()
{
    if ( _TimerWidth == TimerWidth::Full )
    {
        return _timBase.CNT;
    }
    else
    {
        // Not supported!
        return 0;
    }
}

void STM32F4xxuPDriver::LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state )
{
    // Check our limitations align - Subtract 1 from the Maximum as we use a 0-based Index
    static_assert( ( STM32F4xxGPIODriver::MaxPorts - 1 ) <= 0x0F, "STM32F4xxGPIODriver::MaxPorts is too big for 'Write Pin' Boot Instruction" );
    static_assert( ( STM32F4xxGPIODriver::MaxPinsPerPort - 1 ) <= 0x0F, "STM32F4xxGPIODriver::MaxPinsPerPort is too big for 'Write Pin' Boot Instruction" );

    // Make sure the arguments are valid
    if ( ( portIndex >= STM32F4xxGPIODriver::MaxPorts ) || ( pinIndex >= STM32F4xxGPIODriver::MaxPinsPerPort ) )
    {
        // Illegal Port/Pin
        _DEBUG_ASSERT_( false );
        return;
    }
    LeaveBootInstruction( BootInstructionCode::WritePin, ( portIndex << 4 ) + ( pinIndex & 0x0F ), state ? 0x01 : 0x00 );
}

bool STM32F4xxuPDriver::ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state )
{
    // Make sure the arguments are valid
    if ( ( portIndex >= STM32F4xxGPIODriver::MaxPorts ) || ( pinIndex >= STM32F4xxGPIODriver::MaxPinsPerPort ) )
    {
        // Illegal Port/Pin
        _DEBUG_ASSERT_( false );
        return false;
    }
    uint8_t data;
    bool found = ReadBootInstruction( BootInstructionCode::WritePin, ( portIndex << 4 ) + ( pinIndex & 0x0F ), data );
    if ( found )
    {
        state = ( data == 0x1 ) ? true : false;
    }
    return found;
}

TemperatureBipolar STM32F4xxuPDriver::CalibrateTemperature( int32_t adcReading )
{
    // see http://www.st.com/st-web-ui/static/active/en/resource/technical/document/application_note/DM00035957.pdf
    // section 2.2.1 (page 9) for reference
    int32_t temperature = ( ( _TemperatureHigh - _TemperatureLow ) /
        ( *_pHighCalibration - *_pLowCalibration ) * ( adcReading - *_pLowCalibration ) + _TemperatureLow );

    return Convert::FractionTo<TemperatureBipolar>( temperature, 10 );
}

void STM32F4xxuPDriver::ConfigureTimer( enum Port port )
{
    uPClockDriver* rcc = STM32F4xxuPClockDriver::GetInstance();
    bool apb2;
    uint32_t apbMask;
    uint32_t apbPrescaler;
    uint32_t pclk;

    switch ( port )
    {
    case Port::TIM1:
        apbMask = RCC_APB2ENR_TIM1EN;
        apb2 = true;
        break;
    case Port::TIM2:
        apbMask = RCC_APB1ENR_TIM2EN;
        apb2 = false;
        break;
    case Port::TIM3:
        apbMask = RCC_APB1ENR_TIM3EN;
        apb2 = false;
        break;
    case Port::TIM4:
        apbMask = RCC_APB1ENR_TIM4EN;
        apb2 = false;
        break;
    case Port::TIM5:
        apbMask = RCC_APB1ENR_TIM5EN;
        apb2 = false;
        break;
    case Port::TIM6:
        apbMask = RCC_APB1ENR_TIM6EN;
        apb2 = false;
        break;
    case Port::TIM7:
        apbMask = RCC_APB1ENR_TIM7EN;
        apb2 = false;
        break;
    case Port::TIM8:
        apbMask = RCC_APB2ENR_TIM8EN;
        apb2 = true;
        break;
    case Port::TIM9:
        apbMask = RCC_APB2ENR_TIM9EN;
        apb2 = true;
        break;
    case Port::TIM10:
        apbMask = RCC_APB2ENR_TIM10EN;
        apb2 = true;
        break;
    case Port::TIM11:
        apbMask = RCC_APB2ENR_TIM11EN;
        apb2 = true;
        break;
    case Port::TIM12:
        apbMask = RCC_APB1ENR_TIM12EN;
        apb2 = false;
        break;
    case Port::TIM13:
        apbMask = RCC_APB1ENR_TIM13EN;
        apb2 = false;
        break;
    case Port::TIM14:
        apbMask = RCC_APB1ENR_TIM14EN;
        apb2 = false;
        break;
    default:
        // Invalid TIM register base
        _DEBUG_ASSERT_( false );
        break;
    }

    if ( apb2 )
    {
        RCC->APB2ENR |= apbMask;
        RCC->APB2RSTR = apbMask;
        RCC->APB2RSTR = 0;
        apbPrescaler = ( RCC->CFGR & RCC_CFGR_PPRE2 ) >> BIT_POSN( RCC_CFGR_PPRE2 );
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ( ( apbPrescaler >> 2 ) == 0 )
        {
            pclk = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK2 );
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            pclk = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK2 ) * 2;
        }
    }
    else
    {
        RCC->APB1ENR |= apbMask;
        RCC->APB1RSTR = apbMask;
        RCC->APB1RSTR = 0;
        apbPrescaler = ( RCC->CFGR & RCC_CFGR_PPRE1 ) >> BIT_POSN( RCC_CFGR_PPRE1 );
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ( ( apbPrescaler >> 2 ) == 0 )
        {
            pclk = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 );
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            pclk = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 ) * 2;
        }
    }

    // Clock Division = 0
    // Auto-Reload Preload = NOT buffered
    // Edge-Aligned mode
    // Direction = Upcounter
    // One Pulse Mode = Off
    // Update Request can be anything
    // Update Event = Enabled
    // Counter Disabled (for now)
    _timBase.CR1 = 0;

    _timBase.PSC = ( pclk / TickFrequency ) - 1;

    // The reset value of ARR is 0xFFFFFFFF. Wouldn't hurt to explicitly set ARR
    _timBase.ARR = 0xFFFFFFFF;

    // Force an update to load our ARR and Pre-Scalar shadow registers
    _timBase.EGR = TIM_EGR_UG;

    _timBase.CR1 |= TIM_CR1_CEN;
}


/// Write an instruction to the Boot-Loader (4-bit Data ONLY)
///
void STM32F4xxuPDriver::LeaveBootInstruction( BootInstructionCode code, uint8_t qualifier, uint8_t data )
{
    // If this is the first time leaving boot instruction since boot,
    // clear all boot instructions from last boot if there is any.
    static bool firstTimeSinceBoot = true;
    if ( firstTimeSinceBoot && ( _bootInstructionsLength > 0 ) )
    {
        // Fill with invalid data.
        memset( &__boot_scratch_start__, 0xFF, _bootInstructionsLength );

        _bootInstructionsLength = 0;
        firstTimeSinceBoot = false;
    }

    // Now leave the boot instruction for next boot.
    uint8_t* pbootInstruction = nullptr;

    // First - look to see if this Code + Qualifier pair is already in the list of Instructions
    BootInstructionHelper::FindBootInstruction( (uint8_t)code, qualifier, pbootInstruction,
                                                &__boot_scratch_start__, &( ( &__boot_scratch_start__ )[_bootInstructionsLength] ) );

    // Now 'pbootInstruction' points to where we should write this Instruction

    // NOTE: This MUST match HJBootloader Boot.cpp as it will be reading this...
    // Boot Instruction format is:
    //  bootInstruction[0] = Instruction Code + Check as [IIII ~(IIII)]
    //  bootInstruction[1] = Instruction Qualifier
    //  bootInstruction[2] = Optional 4-bits of Data + Extra Data Length as [dddd LLLL]
    //      ... optional Extra Data bytes ...
    //  bootInstruction[3 + Extra Data Length] = ~(bootInstruction[2])

    // Do we have room to write this?
    if ( ( pbootInstruction != nullptr ) &&
         ( pbootInstruction < ( &__boot_scratch_end__ - BootInstructionHelper::MinimumBootInstructionLength ) ) )
    {
        // YES! Bung it in...
        pbootInstruction[0] = (uint8_t)code;
        pbootInstruction[1] = qualifier;
        // NOTE: Data Length = 0, so just the Data here thanks...
        pbootInstruction[2] = data << 4;
        pbootInstruction[3] = ~( pbootInstruction[2] );

        if ( pbootInstruction == &( ( &__boot_scratch_start__ )[_bootInstructionsLength] ) )
        {
            // This was a new Instruction tacked on to the end (not an over-write)
            _bootInstructionsLength += BootInstructionHelper::MinimumBootInstructionLength;
        }
    }
}

/// Read an instruction left for the Boot-Loader
/// Returns 'true' if the instruction exists
///
bool STM32F4xxuPDriver::ReadBootInstruction( BootInstructionCode code, uint8_t qualifier, uint8_t& data )
{
    uint8_t* plocation = nullptr;
    bool found = BootInstructionHelper::FindBootInstruction( (uint8_t)code, qualifier, plocation,
                                                             &__boot_scratch_start__, &( ( &__boot_scratch_start__ )[_bootInstructionsLength] ) );
    if ( found && ( plocation != nullptr ) )
    {
        data = plocation[2] >> 4;
    }
    // else leave data as it is
    return found;
}

/// Write an instruction to the Boot-Loader (variable Data length)
/// PENDING: NOT IMPLEMENTED YET!
void STM32F4xxuPDriver::LeaveBootInstruction( BootInstructionCode code, uint8_t qualifier, uint8_t* data, uint8_t dataLength )
{
    _DEBUG_ASSERT_( false );
}
