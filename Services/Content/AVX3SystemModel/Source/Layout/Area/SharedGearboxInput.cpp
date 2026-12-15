/// Shared Gearbox Input.
/// Owns a Source for a Shared Gearbox Input (shared between Remote & Backup); and is
/// bound to a Propulsion Control Unit (even tho' it's linked to a Control Station).
///

// Includes
#include "AVX3SystemModel/Layout/Area/SharedGearboxInput.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    SharedGearboxInput::SharedGearboxInput() :
        // This Source is mandatory - no need to Add it (if you don't want it, why have this SourceOwner???)
        _gearboxInput( AVX3Types::DiagnosticCode::ControlStationSharedGearboxInput ),
        _pparent( nullptr )
    { }


    void SharedGearboxInput::Tick()
    {
        // Tick SharedGearboxInput sources
        SourceEvents eventFlags;

        _gearboxInput.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<SharedGearboxInput>( SharedGearboxInputUpdated, *this, eventFlags );
    }

    bool SharedGearboxInput::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit SharedGearboxInput sources
        return visitor.Visit( _gearboxInput );
    }

    void SharedGearboxInput::SetParentControlStation( ControlStation& parent )
    {
        _pparent = &( parent );
        parent.SharedGearboxInputs().Add( *this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void SharedGearboxInput::UpdateSharedGearboxInput( const RemoteButtonInput& message,
                                                       AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().SharedGearboxInput( message.Area, message.ControlStation )
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;
            HJTypes::ButtonState state = message.FixedButton[static_cast<uint_fast8_t>(AVX3Types::PCUBackupButtonIndex::SharedGearbox)];

            psourceOwner->_gearboxInput.Update( state, sourceNetwork, eventFlags );

            PullUpdatedTriggerIfRelevant<SharedGearboxInput>( SharedGearboxInputUpdated, *psourceOwner, eventFlags );
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
