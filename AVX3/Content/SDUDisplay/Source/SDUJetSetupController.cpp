/// Controls the operator jet setup measurement process
///

#include "SDUJetSetupController.h"
#include "JetSetupController.h"
#include "SDUDisplay.h"
#include "SupportOperationsController.h"
#include "HamRTime/Diagnostics/Trace.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

void SDUJetSetupController::Tick()
{
    JetSetupController::Tick();

    switch ( JetSetupController::State() )
    {
        case JetSetupController::JetSetupStageState::EnteringSetup:
            if ( SupportOperationsController::Operation() == SupportOperation::ReportSuccess )
            {
                JetSetupController::SetStateReady();
            }
            else if ( ( SupportOperationsController::Operation() == SupportOperation::ReportFailure ) ||
                      ( SupportOperationsController::Operation() == SupportOperation::Error ) )
            {
                JetSetupController::Abort();
            }
            else
            {
                // Not handled. Operation is in progress.
            }
            break;
        default:
            // Other states are ticked by events.
            break;
    }
}

void SDUJetSetupController::EnterSetup()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );

    JetSetupController::SetStateEnteringSetup();
    SupportOperationsController::StartStopSystem();
}

void SDUJetSetupController::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                     OperatingConditionSTM::State previous,
                                                                     OperatingConditionSTM::State current )
{
    if ( ( JetSetupController::State() != JetSetupController::JetSetupStageState::EnteringSetup) && ( current != OperatingConditionSTM::State::Stopped ) )
    {
        // Dropped out of stopped.
        JetSetupController::Abort();
    }
}

HamJet::Models::SystemModels::AVX3::PropulsionLine* JetSetupController::GetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    return DisplayModelManager::Instance().SystemModel().FindPropulsionLine( location );
}
