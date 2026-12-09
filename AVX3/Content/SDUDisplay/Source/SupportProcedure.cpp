/// A common base class for Procedures that step through Support Operations
///

// Includes
#include "SupportProcedure.h"

using AVX3::SupportProcedure;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;

// Class Implementation

SupportProcedure::SupportProcedure() :
    _operation( SupportOperation::None )
{
}

void SupportProcedure::Tick()
{
    if ( _timer.IsExpired() )
    {
        _operation = SupportOperation::ReportFailure;
    }
}

SupportOperation SupportProcedure::Operation() const
{
    return _operation;
}

void SupportProcedure::StartOperation( SupportOperation operation )
{
    _operation = operation;
    // Reset progress when starting an operation.
    _progress = PercentageShort::Minimum;

    switch ( _operation )
    {
    case SupportOperation::OverrideSystem:
        _timer.Start( _OverrideSystemTimeout );
        break;
    case SupportOperation::StopSystem:
        _timer.Start( _StopSystemTimeout );
        break;
    case SupportOperation::ReformatNVFileSystem:
        _timer.Start( _ReformatNVFileSystemTimeout );
        break;
    case SupportOperation::CheckAndCorrectVesselIdentifier:
        _timer.Start( _CheckAndCorrectVesselIdentifierTimeout );
        break;
    case SupportOperation::ReplaceUnit:
        _timer.Start( _ReplaceUnitTimeout );
        break;
    case SupportOperation::WaitForSystemCredentialSynchronisation:
        _timer.Start( _WaitForSystemCredentialSynchronisationTimeout );
        break;
    case SupportOperation::ScanProgramImages:
        _timer.Start( _ScanProgramImagesTimeout );
        break;
    case SupportOperation::DoResetOnNetwork0:
    case SupportOperation::DoResetOnNetwork1:
    case SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode:
    case SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode:
        _timer.Start( _DoResetTimeout );
        break;
    case SupportOperation::IdentifyAndProgramNodeOnNetwork0:
    case SupportOperation::IdentifyAndProgramNodeOnNetwork1:
        _timer.Start( _IdentifyAndProgramNodeTimeout );
        break;
    case SupportOperation::WaitForNetworkExitBoot:
        _timer.Start( _WaitForNetwork0OperationalTimeout );
        break;
    case SupportOperation::RetrieveNodeRecordsAndMemberMap:
        _timer.Start( _RetrieveNodeRecordsAndMemberMapTimeout );
        break;
    case SupportOperation::RetrieveVesselIdentifier:
        _timer.Start( _RetrieveVesselIdentifierTimeout );
        break;
    case SupportOperation::WaitForBackupAndRestoreCompletion:
        // We can skip retrieving NRs and MM before reaching here.
        // Let other SDUs have enough time to do the step.
        _timer.Start( _RetrieveNodeRecordsAndMemberMapTimeout );
        break;
    case SupportOperation::None:
    case SupportOperation::ReportSuccess:
    case SupportOperation::ReportFailure:
    case SupportOperation::Error:
    default:
        // Never timeout
        _timer.Stop();
        break;
    }

}
