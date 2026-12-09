/// Class to manage the Automatic/Full System Software Update Progress Screen in the MainScreen area
///

// Includes
#include "SoftwareUpdateProgressScreen.h"
#include "Utilities.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

// Class Implementation

SoftwareUpdateProgressScreen::SoftwareUpdateProgressScreen( ExitHandler* confirmForUnitReplacement,
                                                            ExitHandler* confirmForSystemUpgrade ) :
    _confirmForUnitReplacement( *confirmForUnitReplacement ),
    _confirmForSystemUpgrade( *confirmForSystemUpgrade ),
    _forSystemSoftwareUpgrade( false ),
    _viewModel( "auto_update_progress" )
{}

void SoftwareUpdateProgressScreen::Refresh()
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
    case SupportOperation::ScanProgramImages:
    case SupportOperation::DoResetOnNetwork0:
    case SupportOperation::DoResetOnNetwork1:
    case SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
    case SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
    case SupportOperation::WaitForNetworkExitBoot:
    case SupportOperation::IdentifyAndProgramNodeOnNetwork0:
    case SupportOperation::IdentifyAndProgramNodeOnNetwork1:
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

void SoftwareUpdateProgressScreen::EnterFromTop()
{
    SupportOperationsController::StartSoftwareUpdate();
}

void SoftwareUpdateProgressScreen::HandleNavSelect()
{
    // Response to select only when we are not doing anything.
    SupportOperation operation = SupportOperationsController::Operation();
    if ( ( operation == SupportOperation::ReportSuccess ) ||
         ( operation == SupportOperation::ReportFailure ) ||
         ( operation == SupportOperation::None ) ||
         ( operation == SupportOperation::Error ) )
    {
        if ( _forSystemSoftwareUpgrade )
        {
            _confirmForSystemUpgrade();
        }
        else
        {
            _confirmForUnitReplacement();
        }
    }
}
