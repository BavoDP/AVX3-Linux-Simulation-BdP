/// Shared Gearbox Input.
/// Owns a Source for a Shared Gearbox Input (shared between Remote & Backup); and is
/// bound to a Propulsion Control Unit (even tho' it's linked to a Control Station).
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
    class ControlStation;


    /// Shared Gearbox Input.
    /// Owns a Source for a Shared Gearbox Input (shared between Remote & Backup); and is
    /// bound to a Propulsion Control Unit (even tho' it's linked to a Control Station).
    ///
    class SharedGearboxInput : public SystemFunction
    {
    public:
        SharedGearboxInput();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // This Source is MANDATORY - no need to Add it (if you don't want it, why have this SourceOwner???)
        Source<HamJet::Types::HJTypes::ButtonState>& GearboxInput() { return _gearboxInput; }

        // Model
        void SetParentControlStation( ControlStation& parent );

        ControlStation* ParentControlStation() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update SharedGearboxInput Sources by processing RemoteButtonInput messages
        /// (expected from PCUBackupControl Nodes)
        static void UpdateSharedGearboxInput( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the SharedGearboxInput source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(SharedGearboxInputUpdated, Function)
        ///
        static void SharedGearboxInputUpdated( SharedGearboxInput& sharedGearboxInput, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        // This Source is MANDATORY - no need to Add it (if you don't want it, why have this SourceOwner???)
        AutoSource<HamJet::Types::HJTypes::ButtonState> _gearboxInput;

        // Model
        ControlStation* _pparent;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
