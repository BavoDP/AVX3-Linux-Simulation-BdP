/// ThrottleManager
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJHAL/HAL.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/ErrorNo.h"

#include "JetMechanics.h"
#include "ThrottleActuatorBuilder.h"

// Defines & Macros

// Types

namespace AVX3
{
    struct ThrottleParameterData
    {
        ThrottleParameterData() = default;

        // Create this homogeneous structure by repacking Node Record Parameter Sections.
        // The PropulsionControlCommon ThrottleManager can't depend on a single Node Record structure, which is why we need to repack,
        // however we do know that the Node Record sections concerned across all use cases are structurally and semantically identical.
        // So we can use a template to avoid requiring the duplication of this boilerplate.
        template <typename T>
        explicit ThrottleParameterData( const T& throttleSection )
        {
            // At this point all values are their Type Defaults, which in the case of all types concerned here will be Error.
            // If a value is not set by the code below, it means that the field is not needed for the throttle type.
            // Therefore it should never be used, and Error should trigger a failed check should there be a mismatch between the
            // throttle type and the provided Parameters (due to an error in the Node App or the Node Record Generator).

            if ( throttleSection.VoltageIsFitted )
            {
                const auto& voltage = throttleSection.Voltage;
                VoltageMinimum = voltage.Minimum;
                VoltageMaximum = voltage.Maximum;
            }

            if ( throttleSection.CurrentIsFitted )
            {
                const auto& current = throttleSection.Current;
                CurrentMinimum = current.Minimum;
                CurrentMaximum = current.Maximum;
            }

            if ( throttleSection.PWMIsFitted )
            {
                const auto& pwm = throttleSection.PWM;
                PWMMinimum = pwm.Minimum;
                PWMMaximum = pwm.Maximum;
                PWMVoltage = pwm.Voltage;
                PWMFrequency = pwm.Frequency;
            }

            if ( throttleSection.FrequencyIsFitted )
            {
                const auto frequency = throttleSection.Frequency;
                FrequencyMinimum = frequency.Minimum;
                FrequencyMaximum = frequency.Maximum;
                FrequencyVoltage = frequency.Voltage;
            }
        }

        HamJet::Types::HJTypes::Voltage VoltageMinimum;
        HamJet::Types::HJTypes::Voltage VoltageMaximum;
        HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
        HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
        HamJet::Types::HJTypes::Voltage PWMVoltage;
        HamJet::Types::HJTypes::Frequency PWMFrequency;
        HamJet::Types::HJTypes::PercentageUnipolar PWMMinimum;
        HamJet::Types::HJTypes::PercentageUnipolar PWMMaximum;
        HamJet::Types::HJTypes::Frequency FrequencyMinimum;
        HamJet::Types::HJTypes::Frequency FrequencyMaximum;
        HamJet::Types::HJTypes::Voltage FrequencyVoltage;
        HamJet::Types::HJTypes::ResistanceVeryLow ShuntResistance;
    };

    struct ThrottleManagerParameterData
    {
        ThrottleParameterData PrimaryThrottle;
        ThrottleParameterData SecondaryThrottle;
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputMinimum;
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputMaximum;
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputIdleSwitchThreshold;
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputHighThrottleThreshold;
    };

    struct ThrottleManagerConfigurationData
    {
        bool UseInternalThrottleSwitching;
        bool SecondaryThrottleOutputIsFitted;
        bool PrimaryAndSecondaryThrottlesAreSimultaneous;
        bool ThrottleSelectIsWiredToIncrementDecrement;
        HamJet::Types::HJTypes::ThrottleType PrimaryThrottleOutputType;
        HamJet::Types::HJTypes::ThrottleType SecondaryThrottleOutputType;
    };

    class ThrottleManager
    {
    public:

        /// Initialise the Throttle Manager
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin primaryEnablePower,
                          HamJet::Drivers::HWMap::OutputPin secondaryEnablePower,
                          HamJet::Drivers::HWMap::OutputPin primaryEnableOutput,
                          HamJet::Drivers::HWMap::OutputPin secondaryEnableOutput,
                          HamJet::Drivers::HWMap::OutputPin primaryEnableAlternate,
                          HamJet::Drivers::HWMap::OutputPin secondaryEnableAlternate,
                          ThrottleActuatorBuilder& primaryThrottleBuilder,
                          ThrottleActuatorBuilder& secondaryThrottleBuilder,
                          HamJet::Types::HJTypes::ResistanceVeryLow shuntResistance );

        static PhysicalThrottle ThrottleOutput();

        static HamJet::Types::HJTypes::Signal ThrottleFeedback();

        /// Handle a new NodeRecord loaded.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handle a Throttle Output change
        ///
        /// @attribute Handler(PropulsionOutputUpdated, Function)
        ///
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Monitor the output expiries every 100ms via the main SystemTick loop so that
        /// the throttle error values can be set.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void MonitorExpiries();

        static constexpr uint32_t ThrottleManagerMonitorThrottlesPollIntervalInMs = 100;
        /// Monitor the throttle output return and switch the throttles if required.
        /// Required to update ThrottleFeedback.
        ///
        /// Done on CommandTick to avoid multiple concurrent accessing of the shared I2C Driver
        /// providing all GPIOTH pins.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void MonitorThrottles();

        /// Manually control the PCUPropulsionLine Throttle output.
        /// Only obeyed by the PCUPropulsionLine when 'Stopped'.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupThrottleOutput)
        ///
        static bool HandlePropulsionLineSetupThrottleOutputCommand(
                                                    const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupThrottleOutputParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Returns whether there is a fault with the Primary Throttle Actuator or not
        ///
        static bool PrimaryThrottleActuatorHasFault();

        /// Returns whether there is a fault with the Secondary Throttle Actuator or not
        ///
        static bool SecondaryThrottleActuatorHasFault();

        /// Returns whether the throttle manager has lost control over the throttle.
        ///
        /// This will only be the case when the selected throttle actuator
        /// has a fault, and it cannot be healed by switching to the other
        /// actuator (either because it is also faulty, or because automatic
        /// throttle actuator switching is disabled by Manual Throttle Selection),
        /// and the leaky bucket has filled up.
        ///
        static bool ThrottleControlFaultIsPresent();

        /// For use with Node::PerformNodeRecordContentCheck
        /// Returns nullptr if there are no problems with the Throttle Parameters and Configuration.
        /// If there is a problem, returns a diagnostic string.
        ///
        static const char* ThrottleParametersAreSupported( const ThrottleManagerParameterData& parameters,
                                                           const ThrottleManagerConfigurationData& configuration );

        // Diagnostics:
        static HamJet::Types::HJTypes::ThrottleSurface SelectedThrottleSurface();

        static const ThrottleActuatorDiagnostics& PrimaryThrottleActuatorDiagnostics();

        static const ThrottleActuatorDiagnostics& SecondaryThrottleActuatorDiagnostics();

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        ThrottleManager();

        /// Debug output conditional
        static const bool _Debug = false;
        // SID-3-23260: Shut the throttle down if the throttle driver circuit does not receive
        // a valid throttle demand for greater than 1 second on both sides.
        static const uint32_t _OutputExpiryTime = 1000;
        // Don't allow anyone to command the throttle with an expiry greater than 3 s.
        // As specified in SID ("AVX3_R1_MISC_007_AVX System Implementation Document"): 6.3 - SID-6-1310 (see Table 74)
        static const uint32_t _ThrottleCommandMaxExpiryTime = 3000;

        static bool InitialiseThrottleActuators();

        /// Calculates the Throttle Output to be applied to the physical Actuator hardware based on:
        ///  - the specified Output;
        ///  - the Min/Max limits of the Engine Interface Throttle Output (from Parameters);
        ///  - and the Per-Propulsion-Line Min/Max Throttle Adjustments.
        ///
        static HamJet::Types::HJTypes::PercentageUnipolar AdjustThrottleOutput( HamJet::Types::HJTypes::PercentageUnipolar throttleOutput );

        /// Determine the preferred throttle surface given the current state of the actuators.
        /// This will be switched to when the Throttle Selection is being automatically controlled.
        /// PENDING: Not implemented:
        /// Inc-Dec throttles
        ///
        static HamJet::Types::HJTypes::ThrottleSurface PreferredThrottleSurface( bool primaryIsOK, bool secondaryIsOK );

        /// Set the selected throttle to the given throttle surface.
        /// Setting the throttle surface to a non-existent actuator,
        /// the Increment Decrement Surface, or if selection fails,
        /// will result in _pselectedThrottle being nullptr.
        /// Attempting to set an Invalid selected throttle surface will return false
        /// but will have no effect otherwise.
        ///
        static bool SetSelectedThrottle( HamJet::Types::HJTypes::ThrottleSurface selected );

        /// Set the Throttle Select Switch to Primary or Secondary (or Inc/Dec depending on wiring)
        ///
        static bool SetThrottleSelectSwitch( bool primary );

        /// Set the appropriate throttle actuators
        /// The Primary/Secondary Throttles will be set to the output value.
        /// The Increment/Decrement Throttle will be set according to increment and decrement.
        ///
        static void SetThrottleActuators( HamJet::Types::HJTypes::PercentageUnipolar output,
                                          bool increment, bool decrement );

        /// Update the given Primary or Secondary Throttle Actuator's Feedback and check whether the Actuator is OK.
        /// Returns true if it is present and OK, false if it is not present or not OK.
        /// This will latch the fault in the selected Actuator if required to avoid flip-flopping.
        /// Safely handles nullptr.
        ///
        static bool UpdateAndCheckThrottleActuator( ThrottleActuator* pactuator, bool latchSelectedThrottleFault );

        /// Check whether the selected throttle actuator can provide control over the throttle.
        /// Care should be taken when reporting the result of this check to other classes
        /// that we don't report that we have no throttle control before we've tried to switch throttles.
        ///
        static bool SelectedThrottleCanProvideControl();

        /// Check whether Internal Throttle Switching (as opposed to using the External Throttle Select Switch) is supported.
        ///
        static bool InternalThrottleSwitchingIsSupported( bool secondaryThrottleIsFitted, bool simultaneousThrottles, bool wiredToIncDec );

        // The Throttle Select may be wired to the Primary and Secondary Throttle Actuators,
        // or the Primary and Increment/Decrement Throttle Actuators.
        // If the Secondary Throttle is configured as Increment/Decrement,
        // the only change from having no Secondary throttle at all is that the
        // throttle select switch is re-used to select Increment/ Decrement
        // when in Local or Backup. (This sentence approved by Adam 18/01/2019)
        static bool _throttleSelectIsWiredToIncrementDecrement;
        static bool _useInternalThrottleSwitching;
        static HamJet::RTE::Utilities::InstantlyHealingLeakyBucket _throttleControl;

        static ThrottleActuatorBuilder* _pprimaryThrottleBuilder;
        static ThrottleActuator* _pprimaryThrottle;
        static HamJet::Drivers::HWMap::OutputPin _primaryEnableOutput;
        static HamJet::Drivers::HWMap::OutputPin _primaryEnableAlternate;

        static ThrottleActuatorBuilder* _psecondaryThrottleBuilder;
        static ThrottleActuator* _psecondaryThrottle;
        static HamJet::Drivers::HWMap::OutputPin _secondaryEnableOutput;
        static HamJet::Drivers::HWMap::OutputPin _secondaryEnableAlternate;

        static ThrottleActuator* _pselectedThrottle;

        // Not used for internal logic, only to report Diagnostics:
        static HamJet::Types::HJTypes::ThrottleSurface _selectedThrottleSurface;

        static HamJet::Types::HJTypes::PercentageUnipolar _lastThrottleOutput;

        static HamJet::RTE::Timing::ExpiryTimer _outputControllerExpiry;

        static HamJet::Types::HJTypes::ResistanceVeryLow _shuntResistance;
    };

}
// namespace AVX3

// Global data

// Functions
