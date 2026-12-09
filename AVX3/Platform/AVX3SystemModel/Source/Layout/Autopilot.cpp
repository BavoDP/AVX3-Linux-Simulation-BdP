/// Autopilot.
/// Owns Sources for Autopilot interface, and is bound to a SDU.
///

// Includes
#include "AVX3SystemModel/Layout/Autopilot.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Autopilot::Autopilot() :
        _autopilotActivated( DiagnosticCode::AutopilotActivated ),
        _autopilotSteeringInput( DiagnosticCode::AutopilotSteeringInput ),
        _pparentSystem( nullptr )
    { }

    void Autopilot::Tick()
    {
        // Tick Autopilot sources
        SourceEvents eventFlags;

        _autopilotActivated.Tick( eventFlags );
        _autopilotSteeringInput.Tick( eventFlags );

        PullUpdatedTriggerIfRelevant<Autopilot>( AutopilotInputsUpdated, *this, eventFlags );
    }

    bool Autopilot::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit Autopilot sources
        return visitor.Visit( _autopilotActivated ) &&
               visitor.Visit( _autopilotSteeringInput );
    }

    void Autopilot::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.Autopilots().Add( *this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void Autopilot::UpdateAutopilotInputs( const AutopilotInput& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().Autopilot()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            bool state = message.State == HJTypes::Discrete::On ? true : false;
            psourceOwner->_autopilotActivated.Update( state, sourceNetwork, eventFlags );
            psourceOwner->_autopilotSteeringInput.Update( message.Position, sourceNetwork, eventFlags );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<Autopilot>( AutopilotInputsUpdated, *psourceOwner, eventFlags );
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
