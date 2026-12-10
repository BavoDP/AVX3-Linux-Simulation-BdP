/// Vessel IO Expander.
/// Owns Sources for Vessel IO Expander Inputs; and is currently bound to a SDU,
/// but in future may instead be bound to a VCXU (TBD).
///

// Includes
#include "AVX3SystemModel/Layout/VesselIOExpander.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    VesselIOExpander::VesselIOExpander() :
        _digitalInputIsActive( DiagnosticCode::VesselExtendedDigitalInputState ),
        _pparentSystem( nullptr )
    {}

    void VesselIOExpander::Tick()
    {
        // Tick Autopilot sources
        SourceEvents eventFlags;

        _digitalInputIsActive.Tick( eventFlags );

        PullUpdatedTriggerIfRelevant<VesselIOExpander>( VesselDigitalInputsUpdated, *this, eventFlags );
    }

    bool VesselIOExpander::Host( IVisitor<IModelItem&>& visitor )
    {
        return visitor.Visit( _digitalInputIsActive );
    }

    void VesselIOExpander::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.VesselIOExpanders().Add( *this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void VesselIOExpander::Update( const VesselExtendedDigitalInput& message,
                                   AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().VesselIOExpander()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_digitalInputIsActive.Update( message.InputIsActive, sourceNetwork, eventFlags );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<VesselIOExpander>( VesselDigitalInputsUpdated, *psourceOwner, eventFlags );
        }
    }
}
