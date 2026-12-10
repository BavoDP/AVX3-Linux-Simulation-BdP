/// Vessel IO Expander.
/// Owns Sources for Vessel IO Expander Inputs; and is currently bound to a SDU,
/// but in future may instead be bound to a VCXU (TBD).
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

    class VesselIOExpander : public SystemFunction
    {
    public:
        VesselIOExpander();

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
        Source<HamJet::Types::HJTypes::Discrete>& DigitalInputIsActive() { return _digitalInputIsActive; }
        const Source<HamJet::Types::HJTypes::Discrete>& DigitalInputIsActive() const { return _digitalInputIsActive; }

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Digital Input Sources by processing Vessel Extended Digital Input messages
        /// (expected from SDUAPI Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::VesselExtendedDigitalInput& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Digital Input sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(VesselDigitalInputsUpdated, Function)
        ///
        static void VesselDigitalInputsUpdated( VesselIOExpander& vesselIOExpander, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them (if you don't want them, why have this SourceOwner???)
        AutoSource<HamJet::Types::HJTypes::Discrete> _digitalInputIsActive;

        // Model
        SystemModel* _pparentSystem;

    };

}
