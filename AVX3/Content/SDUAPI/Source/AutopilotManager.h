/// Autopilot Manager
///
/// @file   AutopilotManager.h
/// @date   21/12/2016
///

#pragma once

// Includes
#include "AutopilotTransducerBuilder.h"
#include "AVX3NodeRecords/SDUAPINodeRecord.h"

#include "RateLimitedSender.h"

#include "HJTypes/Types.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/AutopilotController.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotManager
    {
    public:
        /// Initialise
        ///
        static void Init();

        /// Handle FeedbackSync
        /// Sends Autopilot Inputs, when Autopilot is engaged
        ///
        /// @attribute Handler(FeedbackSync, Function)
        ///
        static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

        /// Handle AutopilotFeedback sources being updated
        ///
        /// @attribute Handler(AutopilotFeedbackUpdated, Function)
        ///
        static void HandleAutopilotFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AutopilotController& autopilotController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Send autopilot input every second
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void SendAutopilotInput();

        /// @attribute Handler(MainTick, 10)
        ///
        static void Poll();

        /// Handle when new Parameters are loaded. Sets Feedback to the mid-point.
        ///
        /// @attribute Handler(NewParametersLoaded, Function )
        ///
        static void HandleNewParametersLoaded();

        /// Returns nullptr if the Parameters are supported, otherwise a description of the error.
        ///
        static const char* AutopilotParametersAreSupported( SDUAPINodeRecord::ParametersSection& parameters,
                                                            SDUAPINodeRecord::ConfigurationSection& configuration );

        /// Returns the state of the autopilot on/off switch.
        ///
        static bool Activated() { return _activated; }

        /// Returns whether the autopilot is engaged or not
        ///
        static bool Engaged() { return _engaged; }

        /// Handle Autopilot Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotInput)
        ///
        static void HandleAutopilotInputMessage( const HamJet::Protocols::AVX3Protocol::AutopilotInput& message,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Returns whether we have seen another SDUAPI on the network sending AutopilotInputs recently
        static bool MultipleAutopilotsDetected();

        /// Fault Monitoring
        static bool AutopilotFeedbackMonitorHasFault() { return _feedbackFaultBucket.IsFaulty() || Status != ErrorOK; }

        /// Diagnostic - Actual Feedback Output Voltage (as monitored)
        static HamJet::Types::HJTypes::VoltageBipolar RudderOutput();

        /// Diagnostic - Actual Autopilot Input Voltage (as measured)
        static HamJet::Types::HJTypes::VoltageBipolar RudderInput();

        static ErrorNo Status;

    private:
        /// This needs to match the Poll handler
        static constexpr uint32_t _InputUpdateTime = 10;
        static constexpr uint32_t _OutputMonitorUpdateTime = 100;
        // Feedback Fault Leaky Bucket Parameters:
        // These are (or should be) documented in AVX3_R1_MISC_051_AVX Faults.xlsx
        // Fault after 10 consecutive failures:
        static constexpr uint32_t _FeedbackFaultIncrement = 26;
        // Heal after 5 consecutive successes:
        static constexpr uint32_t _FeedbackFaultDecrement = 51;


        /// Private constructor as this is a static class
        AutopilotManager() = delete;

        /// Set the feedback to an output value.
        ///
        static void SetFeedback( HamJet::Types::HJTypes::PercentageBipolar output );

        static HamJet::Types::HJTypes::PercentageBipolar SignalToPercentage(
            HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::SignalBipolar>& source );

        static bool _activated;
        static bool _engaged;

        static RateLimitedSender _autopilotInputSender;
        // AutopilotInput message to send
        static HamJet::Protocols::AVX3Protocol::AutopilotInput _autopilotInput;

        // Feedback Fault Monitoring
        static HamJet::RTE::Utilities::SimpleLeakyBucket _feedbackFaultBucket;

        // Transducer Management
        static AutopilotTransducerBuilder* _ptransducerBuilder;

        // Timer for detecting Multiple Autopilots
        static HamJet::RTE::Timing::ExpiryTimer _multipleAutopilotsTimer;
        static const uint32_t _ExpiryTimeout = 3000;

    };

}
// namespace AVX3
