/// Autopilot Controller.
/// Owns Sources for Autopilot Control, and is bound to a VCU via
/// a link to a RemoteController.
///

// Includes
#include "AVX3SystemModel/Layout/AutopilotController.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    AutopilotController::AutopilotController() :
        _autopilotFeedbackGroupData( SystemConstraints::FastRateExpiryTime ),
        _autopilotState( DiagnosticCode::AutopilotState, _autopilotFeedbackGroupData ),
        _autopilotSteeringFeedback( DiagnosticCode::AutopilotSteeringFeedback, _autopilotFeedbackGroupData ),
        _remoteSteeringInput( DiagnosticCode::RemoteSteeringInput, _autopilotFeedbackGroupData )
    { }

    void AutopilotController::Tick()
    {
        // Tick AutopilotController sources
        {
            SourceEvents eventFlags;
            _autopilotState.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<AutopilotController>( AutopilotStateUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _autopilotSteeringFeedback.Tick( eventFlags );
            _remoteSteeringInput.Tick( eventFlags );
            // NOTE: There was no 'Updated' call for this in the previous implementation...
            PullUpdatedTriggerIfRelevant<AutopilotController>( AutopilotFeedbackUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _autopilotFeedbackGroupData.Tick();
    }

    bool AutopilotController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit AutopilotController sources
        return
            visitor.Visit( _autopilotState ) &&
            visitor.Visit( _autopilotSteeringFeedback ) &&
            visitor.Visit( _remoteSteeringInput );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void AutopilotController::UpdateAutopilotFeedbackSources( const AutopilotFeedback& message,
                                                              AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                           : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->AutopilotController();
            if ( psourceOwner != nullptr )
            {
                // Update Source (using the message Network Reference as Source 'Identifier')
                {
                    SourceEvents eventFlags;
                    psourceOwner->_autopilotState.Update( message.State, sourceNetwork, eventFlags );
                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<AutopilotController>( AutopilotStateUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
                {
                    SourceEvents eventFlags;
                    psourceOwner->_autopilotSteeringFeedback.Update( message.Position, sourceNetwork, eventFlags );
                    psourceOwner->_remoteSteeringInput.Update( message.SteeringInput, sourceNetwork, eventFlags );
                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<AutopilotController>( AutopilotFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
