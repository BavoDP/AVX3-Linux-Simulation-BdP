/// Autopilot Controller.
/// Owns Sources for Autopilot Control; and is bound to a VCU via
/// a link to a RemoteController.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class RemoteController;


    /// Autopilot Controller.
    /// Owns Sources for Autopilot Control; and is bound to a VCU via
    /// a link to a RemoteController.
    ///
    class AutopilotController : public ChildSystemFunction<RemoteController>
    {
    public:
        AutopilotController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        Source<HamJet::Types::HJTypes::AutopilotState>& AutopilotState() { return _autopilotState; }
        Source<HamJet::Types::HJTypes::SignalBipolar>& AutopilotSteeringFeedback() { return _autopilotSteeringFeedback; }
        Source<HamJet::Types::HJTypes::SignalBipolar>& RemoteSteeringInput() { return _remoteSteeringInput; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update AutopilotFeedback-related Sources by processing AutopilotFeedback messages
        /// (expected from VCUControl Nodes)
        static void UpdateAutopilotFeedbackSources( const HamJet::Protocols::AVX3Protocol::AutopilotFeedback& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Autopilot State source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(AutopilotStateUpdated, Function)
        ///
        static void AutopilotStateUpdated( AutopilotController& autopilotController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Autopilot Feedback source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(AutopilotFeedbackUpdated, Function)
        ///
        static void AutopilotFeedbackUpdated( AutopilotController& autopilotController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _autopilotFeedbackGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::AutopilotState> _autopilotState;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _autopilotSteeringFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _remoteSteeringInput;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
