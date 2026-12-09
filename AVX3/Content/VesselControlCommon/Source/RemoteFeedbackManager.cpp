/// Remote Feedback Manager Class
///

// Includes
#include "RemoteFeedbackManager.h"
#include "AdvancedControlProcessor.h"
#include "ControlModeManager.h"

#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "SystemModelManager.h"
#include "ExtendedBehaviourRules.h"

using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models;


namespace AVX3
{

// Local Data
RateLimitedSender RemoteFeedbackManager::_feedbackSender;


// Class Implementation
void RemoteFeedbackManager::HandleFeedbackSync( SystemModels::AVX3::RemoteController& remoteController )
{
    if ( !SystemModelManager::Exists() )
    {
        // Missing Model Manager ...
        return;
    }
    if ( LeadershipManager::IsLeading( Group::Vessel ) &&
         ( &remoteController == SystemModelManager::Instance().LocalRemoteController() ) )
    {
        if ( ExtendedBehaviourRules::ExtendedFeedbackMessagesShouldBeSent( MembershipManager::IsOverridden(), ControlModeManager::ControlMode() ) )
        {
            SendFeedback( true );
        }
    }
}

void RemoteFeedbackManager::SendFeedback( bool immediately )
{
    // Don't send or update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    // Only update and send feedback if we are using the Thrust Vector Control Method
    if ( ControlModeManager::ControlMethod() == ControlMethod::ThrustVector )
    {
        AVX3Protocol::VesselVectorFeedback feedbackMsg{ SignalBipolarLongish::NotFitted, SignalBipolarLongish::NotFitted, SignalBipolarLongish::NotFitted };
        SystemModels::AVX3::SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        AdvancedControlProcessor::UpdateVectorFeedbackMessage( feedbackMsg, systemModel.PropulsionLines() );

        // Only send if we are Leading the Vessel
        if ( LeadershipManager::IsLeading( Group::Vessel ) )
        {
            _feedbackSender.SendAsRequired( &feedbackMsg, immediately, false );
        }
    }
}

}
// namespace AVX3
