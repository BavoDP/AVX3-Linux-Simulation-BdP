/// Controls the mode and RPM or Power or Torque of a single electric machine.
/// Actioning outputs and obtaining feedback is deferred to an ElectricMachineInterface class,
/// the concrete type of which will depend what type of system we're talking to.
/// Also monitors for various types of control fault.
///

#pragma once

#include <stdint.h>

#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/LeakyBucket.h"

#include "OperatingConditionSTM.h"
#include "ElectricalSystemManager.h"
#include "XCPElectricMachineInterface.h"
#include "RateLimitedSender.h"

namespace AVX3
{
    class ElectricMachineController
    {
    public:
        using AvailableElectricMachineModesFunctor = HamJet::RTE::Patterns::IFunctor1<HamJet::Types::HJTypes::ElectricMachineModeFlags,
            HamJet::Types::HJTypes::PropulsionLineLocation>;

        ElectricMachineController( ElectricMachineInterface& emInterface, AvailableElectricMachineModesFunctor& availableElectricMachineModes );

        /// Tick the controller
        /// This should be called every 100 ms by the owner of the controller
        ///
        static constexpr uint32_t ExpectedTickPeriodMs = 100;
        void Tick();

        /// Send feedback
        ///
        void SendFeedback( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Set the Electric Machine output
        ///
        void SetOutput( HamJet::Types::HJTypes::ElectricMachineMode mode,
                        HamJet::Types::HJTypes::RPMBipolar rpm,
                        HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                        HamJet::Types::HJTypes::TorqueBipolar torque );

        /// Clear any active output commands and set the Electric Machine Output to Off
        ///
        void ClearActiveOutput();

        // Fault Detection:

        bool RPMChangedUnexpectedly() const { return _unexpectedlyChangedRPM.IsFaulty(); }
        bool RPMNotFollowingUp() const;
        bool RPMUnknown() const;

        bool PowerChangedUnexpectedly() const;
        bool PowerNotFollowingUp() const;
        bool PowerUnknown() const;

        bool TorqueChangedUnexpectedly() const;
        bool TorqueNotFollowingUp() const;
        bool TorqueUnknown() const;

        bool ModeUnknown() const;

        /// Did the electric machine unexpectedly change mode?
        /// If present, these get cleared when the mode feedback matches the command
        /// again, or the electric machine unexpectedly changed mode again
        ///
        bool EnteredModeUnexpectedly( HamJet::Types::HJTypes::ElectricMachineMode mode ) const;

        /// Did the electric machine fail to follow up on a mode change within a reasonable time?
        /// If present, these get cleared when the mode command changes again, or the electric machine follows up
        ///
        bool FailedToEnterMode( HamJet::Types::HJTypes::ElectricMachineMode mode ) const;

        /// Is the electric machine signalling any kind of power limit being active,
        /// and if so, has that resulted in a failure to achieve or maintain RPM?
        /// If a Power Limit is active but the RPM isn't actually being limited, this returns false.
        /// If not in RPM control, this returns false.
        ///
        /// Note: This does not mask the RPMChangedUnexpectedly() and RPMNotFollowingUp functions here.
        /// A Power Limit that causes a reduction in RPM that is detected as an unexpected change or a
        /// failure to follow up will cause both conditions to be reported independently.
        /// Any required Error masks are to be applied at the Error Controller level.
        ///
        bool PowerLimitIsReducingRPM() const;

        // Configuration constants:
        // These are exposed to make Unit Testing easier

        /// This is the source expiry time, plus a bit of grace
        /// It is in effect the same as the PropulsionOutputController::_ThrottleDemandExpiryPeriod
        /// (which claims to be 1s, but is actually the source time-out + 1s)
        ///
        static constexpr uint32_t OutputExpiryTime = HamJet::Models::SystemModels::AVX3::SystemConstraints::FastRateExpiryTime +
            HamJet::Models::SystemModels::AVX3::SystemConstraints::FastRateOvertime +
            1000u;

        /// How long the controller will report RPMChangedUnexpectedly and ModeChangedUnexpectedly
        /// after the underlying issue has healed
        ///
        static constexpr uint32_t UnexpectedChangeHealTimeMs = 3200;

        /// Threshold for considering the RPM feedback as matching the output when checking
        /// for follow-up and unexpected changes, when the RPM feedback is higher than the output.
        /// http://hamctl/trac/ticket/10555: Electric Machine Control Fault alarms during high-speed turns
        /// Increased from 50 to 120 RPM so that we don't consider an increase due to aeration or cavitation a control fault.
        /// This value comes from observing the capability of the Danfoss Inverters as currently tuned to avoid increasing by
        /// more than ~80 RPM in this specific failure mode.
        ///
        /// PENDING: Parameterise, this likely won't be appropriate for all vessels, all jets, or all electric machine control loops
        ///
        static constexpr auto RPMTooHighThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::RPMBipolar>( 120 );

        /// Threshold for considering the RPM feedback as matching the output when checking
        /// for follow-up and unexpected changes, when the RPM feedback is lower than the output.
        ///
        /// http://hamctl/trac/ticket/10557: Undesirable UI when Electric Machine does not achieve desired RPM due to a power limit
        /// Also used to detect PowerLimitIsReducingRPM, if the failure to match RPM co-incides with a Propulsion Power Limit.
        ///
        /// PENDING: Parameterise
        ///
        static constexpr auto RPMTooLowThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::RPMBipolar>( 50 );

        /// Threshold for considering the RPM feedback as changed the output when checking
        /// for follow-up and unexpected changes
        ///
        static constexpr auto RPMFeedbackChangeThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::RPMBipolar>( 10 );

        /// Threshold for considering the RPM output as changed the output when checking
        /// for follow-up and unexpected changes
        ///
        static constexpr auto RPMOutputChangeThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::RPMBipolar>( 10 );

    private:
        /// Check for mode control related faults
        ///
        void CheckForCorrectMode();

        /// Check for RPM control related faults
        ///
        void CheckRPM();

        /// Set the output on the electric machine interface
        ///
        bool Set( HamJet::Types::HJTypes::ElectricMachineMode mode,
                  HamJet::Types::HJTypes::RPMBipolar rpm,
                  HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                  HamJet::Types::HJTypes::TorqueBipolar torque );

        static constexpr bool _Trace = false;


        // Dependencies:
        ElectricMachineInterface& _emInterface;
        AvailableElectricMachineModesFunctor& _availableElectricMachineModes;

        // Output tracking:
        // This is wrapped up in its own class to keep the logic together
        class ModeOutputTracker
        {
        public:
            void UpdateOutput( HamJet::Types::HJTypes::ElectricMachineMode mode );
            void UpdateFeedback( HamJet::Types::HJTypes::ElectricMachineMode mode, bool inLocal );

            bool HasOutputRecentlyChangedTo( HamJet::Types::HJTypes::ElectricMachineMode mode ) const;
            bool HasOutputRecentlyChanged() const;
            bool FailedToEnterMode() const { return _modeFollowUpTimer.IsExpired(); }

            HamJet::Types::HJTypes::ElectricMachineMode LastModeOutput() const;

        private:
            void StartFollowUpTimer( HamJet::Types::HJTypes::ElectricMachineMode output );
            const HamJet::RTE::Timing::ExpiryTimer* TimerFor( HamJet::Types::HJTypes::ElectricMachineMode mode ) const;
            HamJet::RTE::Timing::ExpiryTimer* TimerFor( HamJet::Types::HJTypes::ElectricMachineMode mode );

            // There are only 4 modes that we set the output to - but the enum contains extra values (Unknown, NotFitted)
            // Annoyingly the `Unknown` entry which we don't track is entry 0 so
            // when indexing we need to subtract one from the enum value to index the array,
            // hence not using EnumMapfor  _modeOutputRecentlyChangedToTimers and the existence of `TimerFor` to aid lookup.
            static constexpr uint32_t _OutputModes = 4;

            // The Mode Recently Change timers are stopped only after expiry, and are used to mask
            // "Entered Mode Unexpectedly" faults if we recently requested a change to that mode, to
            // protect against incorrectly triggering alarms when the ECS responds to a previous change in
            // mode output. We also mask "RPM Changed Unexpectedly" faults if the mode output has changed recently.
            // See http://hamctl/trac/ticket/8189 and http://hamctl-reviewboard/reviews/r/8063/
            // Don't use directly, use `TimerFor( mode )` to get a timer pointer!
            HamJet::RTE::Timing::ExpiryTimer _modeOutputRecentlyChangedToTimers[_OutputModes]{};

            // The Mode Follow Up timer is stopped when the mode follows up and is used for detecting "failed to enter mode" faults.
            HamJet::RTE::Timing::ExpiryTimer _modeFollowUpTimer{};

            HamJet::Types::HJTypes::ElectricMachineMode _lastModeOutput{ HamJet::Types::HJTypes::ElectricMachineMode::Unknown };
            bool _wasInLocal{ false };
        };
        ModeOutputTracker _outputTracker;

        // Timers:
        HamJet::RTE::Timing::ExpiryTimer _outputControllerExpiry{};
        HamJet::RTE::Timing::ExpiryTimer _rpmFollowUpTimer{};
        HamJet::RTE::Timing::ExpiryTimer _rpmChangeTimer{};
        HamJet::RTE::Timing::ExpiryTimer _rpmOutputStableTimer{};
        HamJet::RTE::Timing::ExpiryTimer _modeFollowUpTimer{};
        HamJet::RTE::Timing::ExpiryTimer _modeRecentlyChangedTimer{};

        // Leaky Buckets:
        // Fault immediately, heal after 32 ticks (3.2 seconds... a nice round number)
        static constexpr uint_fast8_t _ImmediatelyFaultingLeakyBucketIncrement = 255;
        static constexpr uint_fast8_t _ImmediatelyFaultingLeakyBucketDecrement = 8;
        static_assert( _ImmediatelyFaultingLeakyBucketIncrement == UINT8_MAX &&
            UINT8_MAX / _ImmediatelyFaultingLeakyBucketDecrement == ( UnexpectedChangeHealTimeMs - 1 ) / ExpectedTickPeriodMs,
            "Leaky Bucket parameters do not achieve advertised heal time" );
        HamJet::RTE::Utilities::SimpleLeakyBucket _unexpectedlyChangedRPM{ _ImmediatelyFaultingLeakyBucketIncrement, _ImmediatelyFaultingLeakyBucketDecrement };
        HamJet::RTE::Utilities::SimpleLeakyBucket _unexpectedlyChangedMode{ _ImmediatelyFaultingLeakyBucketIncrement, _ImmediatelyFaultingLeakyBucketDecrement };
        HamJet::RTE::Utilities::SimpleLeakyBucket _powerLimitIsReducingRPM{ _ImmediatelyFaultingLeakyBucketIncrement, _ImmediatelyFaultingLeakyBucketDecrement };

        // State trackers:
        HamJet::Types::HJTypes::ElectricMachineMode _modeUnexpectedlyEntered{ HamJet::Types::HJTypes::ElectricMachineMode::NotFitted };
        HamJet::Types::HJTypes::ElectricMachineMode _lastModeCommand{ HamJet::Types::HJTypes::ElectricMachineMode::Unknown };
        HamJet::Types::HJTypes::ElectricMachineMode _lastModeFeedback{ HamJet::Types::HJTypes::ElectricMachineMode::Unknown };
        HamJet::Types::HJTypes::RPMBipolar _lastRPMOutput{ HamJet::Types::HJTypes::RPMBipolar::NotFitted };
        // The last RPM Output/Feedback that was different from the present value (as defined by _RPMOutputChangedThreshold)
        HamJet::Types::HJTypes::RPMBipolar _lastDifferentRPMOutput{ HamJet::Types::HJTypes::RPMBipolar::NotFitted };
        HamJet::Types::HJTypes::RPMBipolar _lastDifferentRPMFeedback{ HamJet::Types::HJTypes::RPMBipolar::NotFitted };

        // PGs:
        HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback _feedback{};
    };
}
