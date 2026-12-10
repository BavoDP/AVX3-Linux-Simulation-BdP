/// ThrottleActuator
///
/// Drives a throttle actuator given limits of both the throttle control (dictated
/// by the connected ECU) and limits of the output driver (dictated by the hardware).
///
/// The actual Setting of the Throttle and Reading of Feedback is done by derived classes.
///
///

#pragma once

// Includes
#include "ThrottleActuatorDiagnostics.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/ErrorNo.h"

// Defines & Macros

// Types

namespace AVX3
{
    /// The Hardware common to all Throttle Actuators.
    /// Derived classes may require extra Hardware.
    struct ThrottleOutputHardware
    {
    public:
        /// Using a constructor rather than an initialiser list enforces that
        /// all values are specified.
        ///
        ThrottleOutputHardware( HamJet::Drivers::HWMap::DACChannel throttle1,
                                HamJet::Drivers::HWMap::DACChannel throttle2,
                                HamJet::Drivers::HWMap::AACChannel throttleOutput,
                                HamJet::Drivers::HWMap::PWMChannel throttleSwitch,
                                HamJet::Drivers::HWMap::PWMChannel throttleOpenDrain ) :
            Throttle1( throttle1 ),
            Throttle2( throttle2 ),
            AACThrottleOutput ( throttleOutput ),
            PotThrottleOutput ( (HamJet::Drivers::HWMap::PotentiometerChannel)HamJet::Drivers::HWMap::ChannelNone ),
            ThrottleSwitch( throttleSwitch ),
            ThrottleOpenDrain( throttleOpenDrain ),
            ThrottleBiasOn( (HamJet::Drivers::HWMap::OutputPin) HamJet::Drivers::HWMap::ChannelNone ),
            OutputIsAAC( true ),
            VoltageModePotValue( 0u ),
            CurrentModePotValue( 0u ),
            VoltageModeMax( HamJet::Types::HJTypes::Voltage::Values::NotFitted ),
            CurrentModeMin( HamJet::Types::HJTypes::CurrentUltraLow::Values::NotFitted ),
            CurrentModeMax( HamJet::Types::HJTypes::CurrentUltraLow::Values::NotFitted )
        { }

        ThrottleOutputHardware ( HamJet::Drivers::HWMap::DACChannel throttle1,
                                 HamJet::Drivers::HWMap::DACChannel throttle2,
                                 HamJet::Drivers::HWMap::PotentiometerChannel throttleOutput,
                                 HamJet::Drivers::HWMap::PWMChannel throttleSwitch,
                                 HamJet::Drivers::HWMap::OutputPin throttleBiasOn,
                                 uint16_t voltageModePotValue, uint16_t currentModePotValue,
                                 HamJet::Types::HJTypes::Voltage::BaseT voltageModeMax,
                                 HamJet::Types::HJTypes::CurrentUltraLow::BaseT currentModeMin,
                                 HamJet::Types::HJTypes::CurrentUltraLow::BaseT currentModeMax ):
            Throttle1 ( throttle1 ),
            Throttle2 ( throttle2 ),
            AACThrottleOutput ( (HamJet::Drivers::HWMap::AACChannel)HamJet::Drivers::HWMap::ChannelNone ),
            PotThrottleOutput ( throttleOutput ),
            ThrottleSwitch ( throttleSwitch ),
            ThrottleOpenDrain ( ( HamJet::Drivers::HWMap::PWMChannel )HamJet::Drivers::HWMap::ChannelNone ),
            ThrottleBiasOn ( throttleBiasOn ),
            OutputIsAAC( false ),
            VoltageModePotValue( voltageModePotValue ),
            CurrentModePotValue( currentModePotValue ),
            VoltageModeMax( voltageModeMax ),
            CurrentModeMin( currentModeMin ),
            CurrentModeMax( currentModeMax )
        { }

        bool IsValid() const
        {
            if ( OutputIsAAC )
            {
                return ( ( Throttle1 != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( Throttle2 != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( Throttle1 != Throttle2 ) &&
                         ( AACThrottleOutput != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleSwitch != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleOpenDrain != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleSwitch != ThrottleOpenDrain ) );
            }
            else
            {

                return ( ( Throttle1 != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( Throttle2 != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( Throttle1 != Throttle2 ) &&
                         ( PotThrottleOutput != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleSwitch != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleOpenDrain == HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( ThrottleSwitch != ThrottleOpenDrain ) &&
                         ( ThrottleBiasOn != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( VoltageModePotValue != CurrentModePotValue) &&
                         HamJet::Types::IsInRange( VoltageModeMax ) &&
                         HamJet::Types::IsInRange( CurrentModeMin ) &&
                         HamJet::Types::IsInRange( CurrentModeMax ) );
            }
        }

        // DAC channel for throttle1
        const HamJet::Drivers::HWMap::DACChannel Throttle1;
        // DAC channel for throttle2
        const HamJet::Drivers::HWMap::DACChannel Throttle2;
        // AAC channel for throttle output
        const HamJet::Drivers::HWMap::AACChannel AACThrottleOutput;

        const HamJet::Drivers::HWMap::PotentiometerChannel PotThrottleOutput;
        // PWM channel to switch between throttle1 and throttle2 DAC channels
        const HamJet::Drivers::HWMap::PWMChannel ThrottleSwitch;
        // PWM channel to control the open/drain of the throttle connection
        const HamJet::Drivers::HWMap::PWMChannel ThrottleOpenDrain;

        // Controls a switch which, when gets turned ON, disconnects throttle DAC channels
        // and connects the bias voltage to the output driver.
        const HamJet::Drivers::HWMap::OutputPin ThrottleBiasOn;

        const bool OutputIsAAC;

        /// Potentiometer values for selecting the output driver mode when using a hardware-configured AAC.
        /// These are hardware-specific values based on the actual schematic
        /// Zero - Wiper is at point B : Max - Wiper is at point A
        const uint16_t VoltageModePotValue;
        const uint16_t CurrentModePotValue;
        // Voltage Modes are all assumed to be '0' Minimum
        const HamJet::Types::HJTypes::Voltage VoltageModeMax;
        const HamJet::Types::HJTypes::CurrentUltraLow CurrentModeMin;
        const HamJet::Types::HJTypes::CurrentUltraLow CurrentModeMax;

    };

    /// The Hardware common for monitoring feedback on all Throttle Actuators.
    /// Derived classes may require extra Hardware.
    struct ThrottleMonitorHardware
    {
    public:
        /// Using a constructor rather than an initialiser list enforces that
        /// all values are specified.
        ///
        ThrottleMonitorHardware( HamJet::Drivers::HWMap::ADCChannel voltageOutputMonitor,
                                 HamJet::Drivers::HWMap::ADCChannel voltageReferenceMonitor,
                                 HamJet::Types::HJTypes::ResistanceHigh voltageOutputMonitorRHigh,
                                 HamJet::Types::HJTypes::ResistanceHigh voltageOutputMonitorRLow,
                                 HamJet::Types::HJTypes::ResistanceHigh voltageReferenceMonitorRHigh,
                                 HamJet::Types::HJTypes::ResistanceHigh voltageReferenceMonitorRLow,
                                 HamJet::Drivers::HWMap::PulseInChannel pulseInMonitor ) :
            VoltageOutputMonitor( voltageOutputMonitor ),
            VoltageReferenceMonitor( voltageReferenceMonitor ),
            VoltageOutputMonitorRHigh( voltageOutputMonitorRHigh ),
            VoltageOutputMonitorRLow( voltageOutputMonitorRLow ),
            VoltageReferenceMonitorRHigh( voltageReferenceMonitorRHigh ),
            VoltageReferenceMonitorRLow( voltageReferenceMonitorRLow ),
            PulseInMonitor( pulseInMonitor )
        {}

        bool IsValid( HamJet::Types::HJTypes::ThrottleType type ) const
        {
            // Check if we have the correct hardware for monitoring different types of throttle.
            switch ( type )
            {
            case HamJet::Types::HJTypes::ThrottleType::Voltage:
                return ( ( VoltageOutputMonitor != HamJet::Drivers::HWMap::ChannelNone ) &&
                         HamJet::Types::IsInRange( VoltageOutputMonitorRHigh ) &&
                         HamJet::Types::IsInRange( VoltageOutputMonitorRLow ) );
            case HamJet::Types::HJTypes::ThrottleType::Current:
                return ( ( VoltageOutputMonitor != HamJet::Drivers::HWMap::ChannelNone ) &&
                         ( VoltageReferenceMonitor != HamJet::Drivers::HWMap::ChannelNone ) &&
                         HamJet::Types::IsInRange( VoltageOutputMonitorRHigh ) &&
                         HamJet::Types::IsInRange( VoltageOutputMonitorRLow ) &&
                         HamJet::Types::IsInRange( VoltageReferenceMonitorRHigh ) &&
                         HamJet::Types::IsInRange( VoltageReferenceMonitorRLow ) );
            case HamJet::Types::HJTypes::ThrottleType::Frequency:
            case HamJet::Types::HJTypes::ThrottleType::PWM:
                return ( PulseInMonitor != HamJet::Drivers::HWMap::ChannelNone );
            case HamJet::Types::HJTypes::ThrottleType::Invalid:
            case HamJet::Types::HJTypes::ThrottleType::Unset:
            case HamJet::Types::HJTypes::ThrottleType::NotFitted:
            default:
                return false;
            }
        }

        // ADC channel to monitor the return of the throttle voltage output
        const HamJet::Drivers::HWMap::ADCChannel VoltageOutputMonitor;
        // ADC channel to monitor the return of the throttle voltage reference
        const HamJet::Drivers::HWMap::ADCChannel VoltageReferenceMonitor;
        // Resistance of the High resistor on the throttle output monitor voltage divider
        const HamJet::Types::HJTypes::ResistanceHigh VoltageOutputMonitorRHigh;
        // Resistance of the Low resistor on the throttle output monitor voltage divider
        const HamJet::Types::HJTypes::ResistanceHigh VoltageOutputMonitorRLow;
        // Resistance of the High resistor on the throttle reference monitor voltage divider
        const HamJet::Types::HJTypes::ResistanceHigh VoltageReferenceMonitorRHigh;
        // Resistance of the Low resistor on the throttle reference monitor voltage divider
        const HamJet::Types::HJTypes::ResistanceHigh VoltageReferenceMonitorRLow;
        // Pulse In channel to monitor the return of the throttle pulse in signal
        const HamJet::Drivers::HWMap::PulseInChannel PulseInMonitor;
    };

    class ThrottleActuator
    {
    public:
        ThrottleActuator( HamJet::Types::HJTypes::ThrottleType type,
                          bool ignoreStartupFaults,
                          const ThrottleOutputHardware& outputHardware,
                          const ThrottleMonitorHardware& monitorHardware );

        /// The ThrottleActuatorBuilder needs to be able to destroy Throttle Actuators once it's done with them.
        /// Make this one virtual so that the destructors of other Throttle Actuators will be called automatically.
        ///
        virtual ~ThrottleActuator() = default;

        /// Accessor to the type of throttle actuator
        ///
        /// @return         The type of throttle actuator
        ///
        HamJet::Types::HJTypes::ThrottleType TypeOfThrottle() const { return _Type; }

        /// Accessor to the last set throttle demand. Will not be the actual value
        /// when its in error.
        ///
        /// @return         The last set throttle, can be error
        ///
        HamJet::Types::HJTypes::PercentageUnipolar Throttle() const { return _output; }

        /// Accessor to the last read throttle feedback.
        ///
        /// @return         The last read throttle, can be error
        ///
        HamJet::Types::HJTypes::Signal Feedback() const { return _feedback; }

        /// Set the throttle actuator to the specified demand.
        /// When this value is an error, the throttle is set to minimum.
        ///
        /// @param demand   The demand (in %) to set the throttle to
        ///
        virtual void SetThrottle(HamJet::Types::HJTypes::PercentageUnipolar demand) = 0;

        /// Read the throttle feedback. Designed to be called at a fixed rate of 100ms.
        /// If this changes, the feedback fault bucket parameters need to be updated.
        /// Will fill up the feedback fault bucket if the feedback doesn't match what is expected.
        ///
        virtual void UpdateFeedback( bool latchFaultIfPresent, bool selected ) = 0;

        /// Clear the latched feedback fault (if any)
        /// and empty the fault bucket.
        ///
        void ResetFault();

        /// Clear the latched feedback fault (if any)
        ///
        void ClearLatchedFault();

        /// Force the Throttle Actuator to start paying attention to Faults, even if it was constructed
        /// with the option to ignore faults until the first good reading.
        /// This allows persistent faults present on startup to still be eventually detected, based on some
        /// other criteria.
        ///
        void StopIgnoringStartupFaults() { _ignoreStartupFaults = false; }

        /// A Throttle Actuator has a fault if the Status is not currently OK, or if a call to Update Feedback has shown a fault.
        /// This excludes any latched faults.
        ///
        bool HasFaultNow() const;

        /// Check whether there is a Fault now, or whether there is a latched historic fault.
        ///
        bool HasFault() const;

        /// Clear the diagnostic values.
        ///
        void ClearDiagnostics();

        /// Access the Diagnostics for this Actuator
        ///
        const ThrottleActuatorDiagnostics& Diagnostics() const;

    protected:

        /// Derived classes should call this after checking the Feedback.
        /// Updates the feedback fault bucket with the result of the check.
        ///
        void UpdateFeedbackFault( bool outputIsInRange, bool isWithinTolerance, bool latchFaultIfPresent );

        ErrorNo Status;

        const ThrottleOutputHardware& _OutputHardware;
        const ThrottleMonitorHardware& _MonitorHardware;
        const HamJet::Types::HJTypes::ThrottleType _Type;

        HamJet::Types::HJTypes::PercentageUnipolar _output;
        HamJet::Types::HJTypes::Signal _feedback;

        ThrottleActuatorDiagnostics _diagnostics;

    private:
        // Feedback Fault Leaky Bucket Parameters:
        // These are (or should be) documented in AVX3_R1_MISC_051_AVX Faults.xlsx
        // Fault after 10 consecutive failures:
        static constexpr uint32_t _FeedbackFaultIncrement = 26;
        // Heal after 5 consecutive successes:
        static constexpr uint32_t _FeedbackFaultDecrement = 51;

        bool _ignoreStartupFaults;
        bool _hasLatchedFault;
        HamJet::RTE::Utilities::SimpleLeakyBucket _feedbackFaultBucket;
    };
}
