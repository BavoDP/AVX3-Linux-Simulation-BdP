/// Class to manage the System Recovery Screen in the MainScreen area
///

// Includes
#include "SystemRecoveryScreen.h"
#include "SupportOperationsController.h"
#include "Utilities.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

// Class Implementation

SystemRecoveryScreen::SystemRecoveryScreen( ExitHandler* pconfirmOrExit ) :
    _confirmOrExit( *pconfirmOrExit ),
    _viewModel( "system_recovery" )
{}

void SystemRecoveryScreen::Refresh()
{
    using ProcedureState = SupportProcedureViewModel::SupportProcedureState;
    ProcedureState state = ProcedureState::Failed;
    SupportOperation operation = SupportOperationsController::Operation();
    PercentageShort progress = SupportOperationsController::Progress();
    switch ( operation )
    {
    case SupportOperation::OverrideSystem:
    case SupportOperation::StopSystem:
        state = ProcedureState::Starting;
        break;
    case SupportOperation::WaitForSystemCredentialSynchronisation:
    case SupportOperation::RetrieveNodeRecordsAndMemberMap:
    case SupportOperation::RetrieveVesselIdentifier:
    case SupportOperation::WaitForBackupAndRestoreCompletion:
        state = ProcedureState::InProgress;
        break;
    case SupportOperation::ReportSuccess:
        state = ProcedureState::Succeeded;
        break;
    case SupportOperation::ReportFailure:
        state = (progress == PercentageShort::OK) ? ProcedureState::SucceededWithErrors : ProcedureState::Failed;
        break;
    case SupportOperation::None:
    case SupportOperation::Error:
    default:
        state = ProcedureState::Failed;
        break;
    }
    _viewModel.SetState( state );
    _viewModel.SetProgress( Utilities::ConvertToPercentageInteger( progress ) );
    _viewModel.Refresh();
}

void SystemRecoveryScreen::EnterFromTop()
{
    SupportOperationsController::StartSystemRecovery();
}

void SystemRecoveryScreen::HandleNavSelect()
{
    SupportOperationsController::Finish();
    _confirmOrExit();
}