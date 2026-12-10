/// Feedback Manager Class
///

#pragma once


// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/DelayFilter.h"

#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"

#include "RateLimitedSender.h"
#include "JetMechanics.h"

// Defines & Macros

namespace AVX3
{
    // Types

    /// These ChangeDetectors are used for sending Indication Feedback
    using IncDecChangeDetector = HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::IncDec>;
    using SteeringChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageBipolarShortish>;
    using ReverseChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageBipolarShortish>;
    using ShaftSpeedChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::RPM>;
    using ElectricThrottleChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageShort>;

    class FeedbackManager
    {
    public:
        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        /// @attribute Handler(ControlMethodUpdated, Function)
        ///
        static void HandleControlMethodUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetControlSteeringFeedbackUpdated, Function)
        ///
        static void HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetControlReverseFeedbackUpdated, Function)
        ///
        static void HandleJetControlReverseFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetIndicationSteeringFeedbackUpdated, Function)
        ///
        static void HandleJetIndicationSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                                const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetIndicationReverseFeedbackUpdated, Function)
        ///
        static void HandleJetIndicationReverseFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
        ///
        static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Sends the control feedback:
        ///     - immediately on receipt of JetFeedback from in control JCU, or
        ///     - drops back to 100ms rate should JCU go missing
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendControlFeedback( bool sendImmediately = false );

        /// Sends the indication feedback every second or (rate limited) on change
        /// Note that the ChangeDetector tolerances defined above are currently zero to 0, so 'on change' is 'always'
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendIndicationFeedback();

        /// Get the current Steering Feedback from the Jet as a 'Polarised' value.
        /// -100% = Full Port / 0% = Dead-Ahead / +100% = Full Starboard.
        static HamJet::Types::HJTypes::PercentageBipolar ControlSteeringFeedback();
        /// Get the current Reverse Feedback from the Jet as a 'Polarised' value.
        /// -100% = Full Astern / 0% = Zero-Speed / +100% = Full Ahead (at or above 'Cut' position OR Soft End-stop if Reverse Duct clearing is not
        /// enabled).
        static HamJet::Types::HJTypes::PercentageBipolar ControlReverseFeedback();
        // Get the current Shaft Speed Feedback.
        static HamJet::Types::HJTypes::RPM ControlJetShaftSpeedFeedback();

        static JetShaftRPM IndicationJetShaftSpeed() { return JetShaftRPM{ _indicationFeedbackMessage.JetShaftSpeed }; }

        // Indicates Backup must use "Open-Loop" control ONLY and is set if:
        //  - configured for it (by Adjustments); or
        //  - Jet indicates Closed-Loop is not available ('cos Jet Feedback is in error or the Jet Controller is indicating a proper-stuck Jet)
        static bool ForceSteeringOpenLoopControlInBackup();
        static bool ForceReverseOpenLoopControlInBackup();

        /// Return whether the Jet Shaft RPM has been below the threshold for long enough to count it as stopped.
        /// It is only unexpected when the Gearbox is not engaged.
        ///
        static bool JetShaftIsUnexpectedlyStopped();

        /// Returns the maximum throttle that can be safely applied according to the current Reverse Feedback.
        /// If the maximum cannot be calculated or does not need applying, will return Percentage::Maximum.
        /// Requires the idle throttle so that any increases to the idle throttle are maintained when the Reverse Duct Throttle Inhibit forces idle.
        /// See ticket #7980. If reverse duct or cavitation protection on the other hand require a lower throttle than idle, they will get it.
        /// This should only happen when the idle is adjusted to be *very* high.
        ///
        static LinearThrottle MaximumSafeThrottle( bool withCavitationPrevention,
                                                   LinearThrottle idleThrottle );

        /// Returns the maximum jet shaft RPM that can be safely applied according to the current Reverse Feedback.
        /// If the maximum cannot be calculated or does not need applying, will return RPM::Maximum.
        /// Requires the idleRPM so that behaviour is consistent whether using MaximumSafeRPM or MaximumSafeThrottle,
        /// as PercentageUnipolar::Minimum may map differently in Electric and Diesel modes.
        ///
        static JetShaftRPM MaximumSafeRPM( bool withCavitationPrevention, JetShaftRPM idleRPM );

        /// Get the Jet Shaft RPM we expect to have based on the raw throttle feedback, when in a Diesel
        /// (DieselOnly/Generation/Boost) Power Mode.
        /// At 100% Throttle the RPM may only actually be achievable with Boost.
        ///
        static JetShaftRPM ExpectedDieselJetShaftRPM();

        /// Return whether or not the bucket is in stream. This is based on the value from `PropulsionOutputController::ReverseCutPosition()`.
        /// If it cannot be determined due to loss of Source or invalid Parameters, returns the default value given.
        ///
        static bool ReverseIsInStream( bool defaultValue );

        ///
        /// @attribute Handler(HeadingAndVelocityFeedbackUpdated, Function)
        ///
        static void HandleHeadingAndVelocityFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        static bool IsAtZeroSpeed( HamJet::Types::HJTypes::PercentageBipolar tolerance );

        static bool IsAtDeadAhead( HamJet::Types::HJTypes::PercentageBipolar tolerance );

        static HamJet::Types::HJTypes::GearboxState ShaftEngagement() { return _controlFeedbackMessage.ShaftEngagement; }

        static bool GearShiftInhibited() { return _controlFeedbackMessage.GearShiftInhibited; }

        static JetShaftRPM JetShaftSpeed() { return JetShaftRPM{ _indicationFeedbackMessage.JetShaftSpeed }; }

        /// Return whether Jet shaft is freewheeling
        ///
        static bool IsJetFreewheeling();

        /// JetShaft freewheeling will be checked every 100ms
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void CheckForFreewheeling();

    private:
        /// How many times to report that we saw a shift inhibit or un-commanded gear shift?
        static const uint32_t _GearboxFlagSendCount = 5;


        // Magic number: Keep consistent with the reverse duct throttle inhibit.
        //               Used for a margin on the reverse duct cut position to ensure the duct is out of
        //               the stream and a margin on the reverse duct fully-up position to ensure a duct
        //               that doesn't exactly reach the end position doesn't limit the throttle.
        static constexpr auto _ReverseCutTolerance = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Signal>( 6 );

        /// Helper method for UpdateFeedback - populates the common items in the PropulsionControlFeedback
        /// and PropulsionVectorControlFeedback messages. Also updates the various shift inhibit and
        /// un-commanded shift counters
        ///
        static void PopulateCommonFeedback( HamJet::Types::HJTypes::GearboxState& shaftEngagement,
                                            HamJet::Types::HJTypes::GearboxState& physicalGearbox,
                                            bool& forcedNeutral, bool& gearShiftInhibited, bool& uncommandedGearChange,
                                            HamJet::Types::HJTypes::Signal& throttle,
                                            HamJet::Types::HJTypes::Discrete& auxiliaryClutch,
                                            bool& gearboxHighRatioIsEngaged );

        /// Updates the control feedback
        ///
        static void UpdateControlFeedback();

        static HamJet::Types::HJTypes::PercentageBipolar ConvertLinearToPolarised( HamJet::Types::HJTypes::Signal linearValue, bool isSteering );

        /// Converts a Linear Signal into a Polarised Signal where:
        ///     -100% = the low 'soft' end-stop
        ///        0% = the mid-point
        ///     +100% = the high 'soft' end-stop
        ///
        /// @param linearValue      linear (0 - 100%) value to convert
        /// @param lowEnd           linear value that will correlate to -100% ("Soft" end-stop)
        /// @param mid              linear value that will correlate to 0%
        /// @param highEnd          linear value that will correlate to +100% ("Soft" end-stop)
        ///
        /// @return     the input "polarised" to a value between -100% and +100%
        ///
        static HamJet::Types::HJTypes::PercentageBipolar ConvertLinearToPolarised( HamJet::Types::HJTypes::Signal linearValue,
                                                                                   HamJet::Types::HJTypes::PercentageUnipolar lowEnd,
                                                                                   HamJet::Types::HJTypes::PercentageUnipolar mid,
                                                                                   HamJet::Types::HJTypes::PercentageUnipolar highEnd );

        static bool AllFeedbackSourcesUpdated();

        /// Get whether the Reverse Duct Throttle Inhibit is Active.
        /// Reverse Duct Throttle Inhibit reduces the throttle while the reverse duct is on the opposite side
        /// of zero speed to the demand. When the reverse duct reacts slower than the throttle this prevents excessive
        /// thrust being created in the opposite direction to what is intended. Once the reverse duct is on the same
        /// side of zero speed as the demand then the inhibit is removed.
        ///
        static bool ReverseDuctThrottleInhibitIsActive();

        /// Reverse Duct Protection limits the throttle while the reverse duct is close to entering or
        /// already within the jet stream.
        /// This can be used for two purposes, to either:
        /// * protect against metal fatigue from applying too much thrust to the reverse duct - or,
        /// * allow jets with relatively weak hydraulics to still move the bucket while subjected to the jet stream
        ///
        /// Note that this will return PercentageUnipolar::Maximum for no limit, and the return value will always be InRange.
        ///
        static LinearThrottle ReverseDuctProtectionThrottleLimit();

        static HamJet::Types::HJTypes::ControlMethod _controlMethod;
        static float _vesselSpeed;

        static HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback _controlFeedbackMessage;
        static HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback _vectorControlFeedbackMessage;
        static HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback _indicationFeedbackMessage;

        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::GearboxState> _shaftEngagementStateChangeDetector;
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::GearboxState> _physicalGearboxStateChangeDetector;
        static HamJet::RTE::Utilities::DelayFilter _jetFreewheelingDetectionFilter;

        static SteeringChangeDetector _steeringChangeDetector;
        static ReverseChangeDetector _reverseChangeDetector;
        static ShaftSpeedChangeDetector _jetShaftSpeedChangeDetector;
        static ShaftSpeedChangeDetector _engineSpeedChangeDetector;
        static IncDecChangeDetector _openLoopSteeringChangeDetector;
        static IncDecChangeDetector _openLoopReverseChangeDetector;
        static ElectricThrottleChangeDetector _electricThrottleContributionChangeDetector;

        // These "updated" flags are for fields of the Control Feedback message - which is Fast-Rate and triggered by
        //  the 'Feedback' Control Sync. The idea is that we don't want to send with NEW Steering Feedback and OLD Reverse Feedback (for example).
        //  So these flags are set-up so that we wait to see if we can get BOTH of them before we send the Control Feedback message.
        static bool _steeringUpdated;
        static bool _reverseUpdated;
        static bool _electricMachineUpdated;

        static RateLimitedSender _controlFeedbackSender;
        static RateLimitedSender _indicationFeedbackSender;

        static HamJet::Models::SystemModels::AVX3::JetSteering* _pjetSteering;
        static HamJet::Models::SystemModels::AVX3::JetReverse* _pjetReverse;

        static uint32_t _shiftInhibitCount;
        static uint32_t _auxiliaryShiftInhibitCount;
        static uint32_t _shiftInhibitCountout;
        static uint32_t _electricShiftInhibitCount;

        // NOTE: "Jet Shaft Stopped" detection uses the "Engine Running" Parameters.
        // Later we may need separate Parameters (but we hope not)...
        static HamJet::RTE::Timing::ExpiryTimer _stoppedTimer;

        // PENDING: Could tune these with Parameters if required
        static constexpr auto _ZeroSpeedOrDeadAheadTolerance = HamJet::Data::Utilities::Convert::ConstantTo
            <HamJet::Types::HJTypes::SignalBipolar>( 2 );
    };

}
// namespace AVX3
