/// STM32F4xx implementation of base uP Driver.
/// NOTE that this is a 'Highlander' class.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/uPDriver.h"


// Types

namespace HamJet::Drivers
{
    /// Interface to the base uP implementation.
    ///
    class STM32F4xxuPDriver : public uPDriver
    {
    public:
        enum class Port : uint32_t
        {
            TIM1 = 0x40010000,
            TIM2 = 0x40000000,
            TIM3 = 0x40000400,
            TIM4 = 0x40000800,
            TIM5 = 0x40000C00,
            TIM6 = 0x40001000,
            TIM7 = 0x40001400,
            TIM8 = 0x40010400,
            TIM9 = 0x40014000,
            TIM10 = 0x40014400,
            TIM11 = 0x40014800,
            TIM12 = 0x40001800,
            TIM13 = 0x40001C00,
            TIM14 = 0x40002000
        };

        /// STM32F4xxuPDriver Constructor
        ///
        /// @param  port            Specifies which Timer to use as a Performance Counter
        /// @param  enableDebug     Enables stopping some things on debug breaks (such as Watchdog)
        /// @param  internalADCVref  The Reference Voltage for the internal ADCs
        ///
        STM32F4xxuPDriver( enum Port port, bool enableDebug,
                           HamJet::Types::HJTypes::Voltage internalADCVref = HamJet::Types::HJTypes::Voltage::FromConstant( 3.3 ) );

        void Reset( HamJet::Types::HJTypes::ResetType type ) override;
        void SetResetBootDelay( uint16_t delayMultiplier ) override;
        void FeedWatchdog() override;
        TimerWidth GetTimerWidth() const override { return _TimerWidth; }
        void Delay( uint16_t usec ) override;
        uint16_t GetTickCount() override;
        uint32_t GetFullTickCount() override;
        uint32_t GetDeviceGUID() override { return _deviceGUID; }
        void LeaveWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool state ) override;
        bool ReadWritePinBootInstruction( uint16_t portIndex, uint16_t pinIndex, bool& state ) override;
        HamJet::Types::HJTypes::TemperatureBipolar CalibrateTemperature( int32_t adcReading ) override;
        void SetInternalADCReference( HamJet::Types::HJTypes::Voltage referenceV ) override
        { _internalADCVref = referenceV; }
        HamJet::Types::HJTypes::Voltage InternalADCReference() override
        { return _internalADCVref; }

        // Interrupt Priority Grouping for NVIC AIRCR - See:
        // "Cortex M3 - Reference Manual"
        //      - Section 8.2.2 NVIC register descriptions
        //          - Table 8-16 (Page 8-22) Application Interrupt and Reset
        //              Control Register bit assignments
        //      - Section 5.3 Exception Priority
        //          - Especially the paragraph on Page 5-8:
        //              "An interrupt can pre-empt another interrupt in progress
        //              only if its pre-emption priority is higher than that of
        //              the interrupt in progress."
        //
        // Manual can be found at:
        // "\\hamtech\Controls\Datasheets, Downloads & Updates\SEMICONDUCTORS\ARM"
        //
        // We use :
        //  - 0 bits for pre-emption priority
        //  - 8 bits for sub-priority
        // However the STM32 only uses 4 interrupt priority bits of the
        // available 8. So we actually have:
        //  - 0 bits for pre-emption priority
        //  - 4 bits for sub-priority (values 0 - 15)
        //
        // This means that there IS NO pre-emption - i.e. NO NESTED INTERRUPTS!!!
        // This is a conscious decision. Currently our system works fine without
        // Nested Interrupts, and we will only enable them IF required.
        //
        // This means that we can disable the CTL Tasking Priority Check in
        // ctl_enter_isr(), as this is intended to stop any non-CTL ISR being
        // pre-empted by a CTL-using ISR, and would otherwise restrict us to
        // half our available Interrupt priorities.
        //
        // If we do ever change the NVIC Priority Grouping to enable Nested
        // Interrupts, then the CTL_TASKING_NO_ISR_PRIORITY_CHECK definition
        // in the RACTL OSAL implementation should be removed, the check
        // re-enabled, and all Interrupt Priorities re-allocated.
        //
        // See the CrossWorks Tasking Library Package "Tasking Library User
        // Guide" (available through CrossStudio Help) section on "Cortex-M
        // Implementation Details" for more information.
        //
        static const uint32_t NVICPriorityGrouping = 7;

    private:
        /// Configure the timer to be used as a performance counter
        void ConfigureTimer( enum Port port );

        static constexpr TimerWidth CalculateTimerWidth( Port port )
        {
            // TIM2 and TIM5 are the only 32-bit timer on an F4. All the rest are 16 bit.
            return ( ( port == Port::TIM2 ) || ( port == Port::TIM5 ) ) ? TimerWidth::Full
                                                                        : TimerWidth::Half;
        }

        struct TIMRegisters& _timBase;

        // Temperature calibration variables:
        static const uint16_t* const _pLowCalibration;
        static const uint16_t* const _pHighCalibration;
        // Multiply by 10 to use 0.1 degC / bit
        static constexpr int32_t _TemperatureHigh = ( 110 * 10 );
        static constexpr int32_t _TemperatureLow = ( 30 * 10 );

        /// Unique and consistent GUID for this device
        uint32_t _deviceGUID = 0xBADC0DE;


        /// Write an instruction to the Boot-Loader (4-bit Data ONLY)
        /// NOTE: this clears the instructions from last warm reset.
        void LeaveBootInstruction( HamJet::Types::HJTypes::BootInstructionCode code, uint8_t qualifier, uint8_t data );
        /// Write an instruction to the Boot-Loader (variable Data length)
        /// NOTE: this clears the instructions from last warm reset.
        /// NOT IMPLEMENTED YET!
        void LeaveBootInstruction( HamJet::Types::HJTypes::BootInstructionCode code, uint8_t qualifier, uint8_t* data, uint8_t dataLength );
        /// Read an instruction left for the Boot-Loader
        /// Returns 'false' if the instruction does not exist
        bool ReadBootInstruction( HamJet::Types::HJTypes::BootInstructionCode code, uint8_t qualifier, uint8_t& data );

        uint8_t _bootInstructionsLength;
        const TimerWidth _TimerWidth;

        HamJet::Types::HJTypes::Voltage _internalADCVref;
    };

}
// namespace HamJet::Drivers
