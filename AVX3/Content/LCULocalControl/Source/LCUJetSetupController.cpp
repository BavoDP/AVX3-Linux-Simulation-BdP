/// Controls the operator jet setup measurement process
///

#include "LCUJetSetupController.h"
#include "JetSetupController.h"
#include "LocalAvailabilityManager.h"
#include "MembershipManager.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HamRTime/Patterns/Functor.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "LCULocalControlModelManager.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3Types/Types.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::AVX3Types;

HamJet::RTE::Timing::ExpiryTimer LCUJetSetupController::_entryTimer;
bool LCUJetSetupController::_inLocal = false;

HamJet::Models::SystemModels::AVX3::PropulsionLine* JetSetupController::GetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    return LCULocalControlModelManager::Instance().SystemModel().FindPropulsionLine( location );
}


void LCUJetSetupController::Tick()
{
    JetSetupController::Tick();

    switch ( JetSetupController::State() )
    {
        case JetSetupController::JetSetupStageState::EnteringSetup:
            if ( _entryTimer.IsExpired() )
            {
                Trace::WriteLineIf( _Trace, "LCUJetSetupController: Enter Setup Timeout" );

                // We've failed to enter setup, so we'll bug out
                JetSetupController::Abort();
            }
            else
            {
                if ( LocalAvailabilityManager::RequestingLocal() && _inLocal)
                {
                    // Set our state to overridden and stopped ...
                    MembershipManager::ForceOverridden( true );
                    MembershipManager::ForceStopped( true );

                    // Check that ALL nodes have followed along (as in, we can't Find a Node that hasn't)
                    const auto* pnonStoppedNode = NodeTracker::Find(
                        []( const Node& node ) -> bool
                        {
                            return ( ( node.FirstPresentNetworkInfo() != nullptr ) && !node.IsOverridden() && !node.IsStopped() );
                        } );

                    if ( pnonStoppedNode == nullptr )
                    {
                        // We're go! ... the PCU and JCU(s) are now stopped
                        JetSetupController::SetStateReady();
                    }
                }
            }
            break;

        default:
            // Other states are ticked by events.
            break;
    }
}

void LCUJetSetupController::EnterSetup()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    JetSetupController::SetStateEnteringSetup();
    _entryTimer.Start( _SetupEntryTimeout );
}

void LCUJetSetupController::Exit()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    MembershipManager::ForceOverridden( false );
    MembershipManager::ForceStopped( false );
}

void LCUJetSetupController::HandleRequestingLocalChanged()
{
    if ( !LocalAvailabilityManager::RequestingLocal() )
    {
        if ( JetSetupController::State() != JetSetupController::JetSetupStageState::EnteringSetup )
        {
            // JetSetupAxis screens require local to operate - exiting local will abort any procedure in progress
            LCUJetSetupController::Exit();
        }
    }
}

void LCUJetSetupController::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // Warning: Mode may go non-functional during the transition to Overriden/Stopped, even though the PCU remains in Local,
    // So don't go out of Local if we're not functional, just stay where we are.
    if ( const auto mode = propulsionLine.Mode().Latched();
         mode.has_value() )
    {
        _inLocal = ( mode == PropulsionLineMode::Local );
    }

    Trace::WriteLineIf( _Trace, "%s: inLocal=%d, functional=%d, mode=%s",
                        __FUNCTION__,
                        _inLocal,
                        propulsionLine.Mode().Latched().has_value(),
                        ToString( propulsionLine.Mode().Value( PropulsionLineMode::Unknown ) ) );

    if ( !_inLocal && ( JetSetupController::State() != JetSetupController::JetSetupStageState::EnteringSetup ) )
    {
        // JetSetupAxis screens require local to operate - exiting local will abort any procedure in progress
        LCUJetSetupController::Exit();
    }
}