/// ShaftBrakeManager.
///
/// Static class for controlling the ShaftBrakeSTM.
/// This class exists as we can not make the ShaftBrakeSTM and BaseShaftBrakeSTM
/// classes static due to virtual functions.
/// This class creates an instance of a ShaftBrakeSTM and provides static
/// functions to control the ShaftBrake.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "ShaftBrakeSTM.h"



// Defines & Macros

// Types

namespace AVX3
{
    class ShaftBrakeManager
    {
    public:

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handler for changes to the operating condition to reset state on Stopped
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged(const OperatingConditionSTM* psignallingSTM,
            OperatingConditionSTM::State previous, OperatingConditionSTM::State current);

        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        ///     Check all conditions for shaft brake activation
        ///
        static HamJet::Types::HJTypes::Discrete CheckShaftBrakeActivation(HamJet::Types::HJTypes::ShaftBrakeConfiguration controlMode);

        /// @return     True if shaft brake activation criteria is met, false if not.
        ///
        static bool ActivationCriteriaIsMet();

        /// @return     True if shaft brake deactivation criteria is met, false if not.
        ///
        static bool DeactivationCriteriaIsMet();

        /// The raw state of the Shaft Brake Engaged input. Does not include any detection delays.
        ///
        /// @return     True if shaft brake is engaged, false if not.
        ///
        static bool IsShaftBrakeEngaged();

        /// The raw state of the Shaft Brake Failed input. Does not include any detection delays.
        ///
        /// @return     True if shaft brake system has failed, false if working properly.
        ///
        static bool IsShaftBrakeFailed();

        /// The raw state of the Shaft Brake Inhibited input. Does not include any detection delays.
        ///
        /// @return     True if shaft brake engagement is inhibited, false if not.
        ///
        static bool IsShaftBrakeInhibited();

        /// The computed state of the Shaft Brake, based on the raw inputs as well as any delays and the Shaft Brake STM logic.
        /// For a Manual Shaft Brake, this is set after we have detected the Shaft Brake Engaged input.
        /// For an Automatic Shaft Brake, this is set while we are actively driving the Shaft Brake Drive output.
        ///
        /// @return     True if shaft brake is either engaged, or about to engage soon, false if not.
        ///
        static bool IsShaftBrakeActive();

        /// @return     True if manual shaft brake is active, false if not.
        ///
        static bool GearShiftInhibit();

        /// @return     True if shaft brake is in a state that requires forcing the propulsion-line
        ///  to Neutral (which happens when in the Manual Shaft Brake Active Disengage Gearbox state),
        ///  false if not.
        ///
        static bool IsForcingNeutral();

        static bool IsRequestingThrottleShutdown();

        /// @return      True if the current state of Shaft brake mandates that the
        ///  Shaft engagement output remains in Neutral until shaft brake disengaged.
        ///  false for all other conditions.
        ///
        static bool DelayShaftEngagement();

        // Methods for use by ShaftBrakeSTM

        /// Check if the E-Disenage Signal is Active and the Jet Shaft is not being driven.
        ///
        static bool EmergencyDisengageIsActive();

        /// Check if Throttle need to be at idle
        ///
        static LinearThrottle MaximumSafeThrottle();

        /// Returns the maximum shaft RPM based on current Shaft brake State
        ///
        static JetShaftRPM MaximumSafeRPM();

        /// Is the shaft brake Engaged fault present right now?
        /// The fault will set whenever the STM is in "Shaft Brake Engaged Fault" state
        /// (i.e. ReduceThrottle/DisengageGearbox)
        /// It will clear as soon as the STM changes to an other state
        ///
        static bool ShaftBrakeEngagedFaultIsPresent();

        /// Check if the Shaftbrake STM is in "ShaftBrakeActiveMonitor" State
        /// and the Shaft Brake engaged signal is Inactive for too long
        ///
        static bool ShaftBrakeFollowupFaultIsPresent();

        /// The fault will be set if the Shaft Brake indicates a failure via the ShaftBrakeFailed input (if fitted),
        /// or if the Jet Shaft is seen to be rotating despite the Shaft Brake being engaged.
        /// Faults triggered by the ShaftBrakeFailed input will be cleared when the input becomes inactive.
        /// Faults triggered by detecting Jet Shaft rotation will be cleared when the shaft is seen to be rotating below the threhshold
        /// and we attempt to engage the Shaft Brake is  again
        ///
        static bool ShaftBrakeFailureFaultIsPresent();

        /// @return     True if shaft brake is in "ShaftBrakeInhibited" state, false if not.
        ///
        static bool InShaftBrakeInhibitedState();

        static HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration() { return _shaftBrakeConfiguration;  }
        static HamJet::Types::HJTypes::ShaftBrakeStatus ShaftBrakeStatus();

        /// Get whether the ShaftBrake Output has a Fault
        ///
        static bool ShaftBrakeOutputHasFault();

        /// Disable Freewheeling if ShaftBrake is in "SHAFT BRAKE ACTIVE" or "SHAFT BRAKE FAILED"state
        ///
        static bool DisableFreewheelingDetection();

    private:
        static constexpr bool _Trace = false;
        /// see Document: TECH-02-0075_a AVX Shaft Brake Functional Description for InputBrakeEngaged signal
        static constexpr uint32_t _SignalDetectionTime = 1000;
        /// see Document: TECH-02-0075_a AVX Shaft Brake Functional Description for Shaft Brake Followup Fault
        static constexpr uint32_t _ShaftBrakeEngagedInactiveDetectionTime = 2000;
        /// see Document: TECH-02-0075_a AVX Shaft Brake Functional Description for Shaft Brake Failure (2)
        static constexpr uint32_t _ShaftBrakeFailureExtraTolerancePercent = 5;
        /// see Document: TECH-02-0075_a AVX Shaft Brake Functional Description
        static constexpr uint32_t _ShaftBrakeActivationCriteriaMetDelay = 2000;

        /// Private constructor as this is a static class
        ShaftBrakeManager() = delete;
        ~ShaftBrakeManager() = delete;

        static void UpdateOutputs();
        static void UpdateInputs();
        static bool ShaftSpeedIsWithinThreshold();
        // Hardware interface

        static bool _isShaftBrakeEngaged;
        static bool _isShaftBrakeFailed;
        static bool _isShaftBrakeInhibited;
        static bool _hasShaftBrakeFollowupFault;
        static bool _shaftSpeedAboveThresholdDetected;
        static ShaftBrakeSTM _shaftBrake;
        static inline HamJet::RTE::Timing::ExpiryTimer _brakeEngagedTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _brakeDisengagedTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _brakeNotFailedTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _brakeNotInhibitedTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _shaftBrakeFollowupTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _shaftBrakeFailureTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _activationCriteriaTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _deactivationCriteriaTimer;
        static inline HamJet::Types::HJTypes::ShaftBrakeConfiguration  _shaftBrakeConfiguration = HamJet::Types::HJTypes::ShaftBrakeConfiguration::NotFitted;

    };

}
