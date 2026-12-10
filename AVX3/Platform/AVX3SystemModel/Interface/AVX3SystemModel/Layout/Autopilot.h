/// Autopilot.
/// Owns Sources for Autopilot interface; and is bound to a SDU.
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
    class SystemModel;


    /// Autopilot.
    /// Owns Sources for Autopilot interface, and is bound to a SDU.
    ///
    class Autopilot : public SystemFunction
    {
    public:
        Autopilot();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them (if you don't want them, why have this SourceOwner???)
        Source<bool>& AutopilotActivated() { return _autopilotActivated; }
        Source<HamJet::Types::HJTypes::SignalBipolar>& AutopilotSteeringInput() { return _autopilotSteeringInput; }

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update AutopilotInputs Sources by processing AutopilotInput messages
        /// (expected from SDUAPI Nodes)
        static void UpdateAutopilotInputs( const HamJet::Protocols::AVX3Protocol::AutopilotInput& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Autopilot sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(AutopilotInputsUpdated, Function)
        ///
        static void AutopilotInputsUpdated( Autopilot& autopilot, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them (if you don't want them, why have this SourceOwner???)
        AutoSource<bool> _autopilotActivated;
        AutoSource<HamJet::Types::HJTypes::SignalBipolar> _autopilotSteeringInput;

        // Model
        SystemModel* _pparentSystem;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
