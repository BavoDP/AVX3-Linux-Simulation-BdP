/// Class to manage the Unit Replacement Progress Screen in the MainScreen area
///

// Includes
#include "ReplacementConfirmationProgressScreen.h"
#include "SupportOperationsController.h"
#include "Utilities.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

// Class Implementation

ReplacementConfirmationProgressScreen::ReplacementConfirmationProgressScreen( ExitHandler* pconfirmOrExit ) :
    _confirmOrExit( *pconfirmOrExit ),
    _boundUnitGUID( GUID28::None ),
    _replacementUnitGUID( GUID28::None ),
    _viewModel( "replacement_progress" )
{}

void ReplacementConfirmationProgressScreen::Configure( GUID28 boundUnitGUID, GUID28 replacementUnitGUID )
{
    _boundUnitGUID = boundUnitGUID;
    _replacementUnitGUID = replacementUnitGUID;
}

void ReplacementConfirmationProgressScreen::Refresh()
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
    case SupportOperation::ReformatNVFileSystem:
    case SupportOperation::CheckAndCorrectVesselIdentifier:
    case SupportOperation::ReplaceUnit:
    case SupportOperation::WaitForSystemCredentialSynchronisation:
    case SupportOperation::RetrieveVesselIdentifier:
    case SupportOperation::WaitForBackupAndRestoreCompletion:
        state = ProcedureState::InProgress;
        break;
    case SupportOperation::ReportSuccess:
        state = ProcedureState::Succeeded;
        break;
    case SupportOperation::ReportFailure:
        state = ( progress == PercentageShort::OK ) ? ProcedureState::SucceededWithErrors : ProcedureState::Failed;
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

void ReplacementConfirmationProgressScreen::EnterFromTop()
{
    SupportOperationsController::StartUnitReplacement( _boundUnitGUID, _replacementUnitGUID );
}

void ReplacementConfirmationProgressScreen::HandleNavSelect()
{
    SupportOperationsController::Finish();
    _confirmOrExit();
}
