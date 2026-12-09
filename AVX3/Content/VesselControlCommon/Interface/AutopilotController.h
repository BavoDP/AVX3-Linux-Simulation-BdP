/// Autopilot Controller
///

#pragma once

// Includes
#include <stdint.h>
#include <optional>

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Timing/Timer.h"

#include "AVX3SystemModel/Layout/AutopilotController.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "RateLimitedSender.h"

#include "ControlModeSTM.h"


// Defines & Macros

// Types

namespace AVX3
{
    using WarnEngagedChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::SignalBipolar>;
    using SteeringInputCollection = HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::HJTypes::SignalBipolar>;
    using WarnEngagedChangeDetectorCollection = HamJet::Models::System::PropulsionLineSpecific<WarnEngagedChangeDetector>;

    class AutopilotController
    {
    public:

        // Initialise
        static void Init();

        static bool IsEngaged() { return _state == HamJet::Types::HJTypes::AutopilotState::Engaged; }

        /// Check if the Peer AutopilotController is Synchronised with us
        /// when it comes to our local class variable
        ///
        static bool IsSynchronised();

        /// Sends Autopilot Feedback immediately when Autopilot is engaged
        ///
        /// @attribute Handler(FeedbackSync, Function)
        ///
        static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );


        /// @attribute Handler(AutopilotInputsUpdated, Function)
        ///
        static void HandleAutopilotInputsUpdated( HamJet::Models::SystemModels::AVX3::Autopilot& autopilot,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(StandardControlSteeringInputUpdated, Function)
        ///
        static void HandleStandardControlSteeringInputUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(TargetedControlInputsUpdated, Function)
        ///
        static void HandleTargetedInputsUpdated( HamJet::Models::SystemModels::AVX3::TargetedControlSet& controlSet,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(AutopilotFeedbackUpdated, Function)
        ///
        static void HandleAutopilotFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AutopilotController& autopilotController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(CommandTick, 50)
        ///
        static void MonitorSteeringAvailable();

        /// Sends Autopilot Feedback every second or on change on the tick,
        /// and immediately when called directly.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendAutopilotFeedback( bool immediately = false );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void PollAutopilotFaults();

        /// @attribute Handler(ControlTransferredOrReasserted, Function)
        ///
        static void HandleControlTransferredOrReasserted();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();


        /// @attribute Handler(ControlModeSTMStateChanged, Function)
        ///
        static void HandleControlModeSTMStateChanged( AVX3::ControlModeSTM::State current );


        static bool AutopilotControllerErrorIsPresent() { return ( _state == HamJet::Types::HJTypes::AutopilotState::Error ); };

        static std::optional<HamJet::Types::HJTypes::SignalBipolar> SteeringInput();

    private:
        /// Private constructor as this is a static class
        AutopilotController() = delete;

        static const bool _Trace = true;

        /// How often to tell the RemoteActionMonitor that we're still disengaged
        static const uint32_t _StillDisengagedInterval = 60000;

        // The AutopilotController will warn the user if the autopilot is engaged and the steering is moved
        // _WarnEngagedChangeLimit while outside of the _WarnEngagedLimit,
        // if the Autopilot EngageLimit parameter is set to NotFitted or 100%
        static constexpr auto _WarnEngagedLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 18 );
        static constexpr auto _WarnEngagedChangeLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 5 );

        /// Returns whether steering is available or not by looking to see if
        /// at least one propulsion line is in remote.
        ///
        static bool SteeringAvailable();

        static bool UpdateFeedback();

        static bool CheckAutopilotFaults( HamJet::Models::SystemModels::AVX3::Autopilot& autopilot );

        static void StillDisengaged();

        static void EnterError();
        static void EnterDisengaged();
        static void EnterEngaged();
        static void EnterNoRequest();

        static void UpdateSteeringDependentEngagement();

        static bool _wasActivated;
        static HamJet::Types::HJTypes::AutopilotState _state;
        static HamJet::Types::HJTypes::SignalBipolar _engageLimit;
        static HamJet::Types::HJTypes::SignalBipolar _rudderPosition;

        static HamJet::RTE::Timing::Timer _stillDisengagedTimer;
        static HamJet::RTE::Patterns::Function<void> _stillDisengagedFunctor;

        static HamJet::Models::SystemModels::AVX3::Autopilot* _pautopilot;

        static RateLimitedSender _autopilotFeedbackSender;

        static SteeringInputCollection _steeringInputs;
        static WarnEngagedChangeDetectorCollection _warnEngagedChangeDetectors;
    };

}
// namespace AVX3

// Global data

// Functions
