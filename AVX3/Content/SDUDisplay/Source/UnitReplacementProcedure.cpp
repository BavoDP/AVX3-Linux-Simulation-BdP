/// The Procedure for Replacing a Single Unit.
///

// Includes
#include "UnitReplacementProcedure.h"

#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Trace.h"
using namespace HamJet::RTE::Diagnostics;

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;


// Class Implementation

void UnitReplacementProcedure::Start()
{
    StartOperation( SupportOperation::OverrideSystem );
}

void UnitReplacementProcedure::Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync )
{
    SupportOperation operation = Operation();
    if ( feedbackSync.Operation != operation )
    {
        // The Support Node hasn't followed up yet.
        // Do nothing, let it time out if it has to.
    }
    else if ( feedbackSync.Progress == PercentageShort::Error )
    {
        StartOperation( SupportOperation::ReportFailure );
    }
    else
    {
        switch ( operation )
        {
        case SupportOperation::OverrideSystem:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::StopSystem );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::StopSystem:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::ReformatNVFileSystem );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::ReformatNVFileSystem:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::CheckAndCorrectVesselIdentifier );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::CheckAndCorrectVesselIdentifier:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::ReplaceUnit );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::ReplaceUnit:
            // PENGING: check for unit GUID if supporting multi-unit replacement!
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::WaitForSystemCredentialSynchronisation );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::WaitForSystemCredentialSynchronisation:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                // We should have the latest NVs and MMs because we have just replaced a unit.
                // We may not have the correct Vessel Identifier in backup store. Retrieve if required.
                StartOperation( SupportOperation::RetrieveVesselIdentifier );
            }
            else
            {
                // If the Progress has changed, we re-kick the Timer so we effectively have a Timeout that is the maximum allowable Time
                // between Nodes picking up their Node Records and changing their System Key.
                // This takes the guesswork out of trying to pick a time that's long enough for the largest Systems, but not so long that we sit
                // still for too long on small Systems...
                if ( feedbackSync.Progress != _progress )
                {
                    _timer.Start( _WaitForSystemCredentialSynchronisationPerNodeTimeout );
                }
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::RetrieveVesselIdentifier:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::WaitForBackupAndRestoreCompletion );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::WaitForBackupAndRestoreCompletion:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::ReportSuccess );
            }
            else
            {
                _progress = feedbackSync.Progress;
            }
            break;
        case SupportOperation::ReportSuccess:
        case SupportOperation::ReportFailure:
            _progress = feedbackSync.Progress;
            // Stay exactly where we are until we're started again or destructed
            break;
        case SupportOperation::None:
        case SupportOperation::Error:
        default:
            break;
        }
    }
}

PercentageShort UnitReplacementProcedure::Progress() const
{
    static constexpr auto Zero = Convert::ConstantTo<PercentageShort>( 0 );
    static constexpr auto OverrideSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 10 );
    static constexpr auto StopSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 10 );
    static constexpr auto WaitForReformatNVFileSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );
    static constexpr auto CheckAndCorrectVesselIdentifierOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );
    static constexpr auto ReplaceUnitOverallPercentage = Convert::ConstantTo<PercentageShort>( 30 );
    static constexpr auto WaitForSystemCredentialSynchronisationOverallPercentage = Convert::ConstantTo<PercentageShort>( 30 );
    static constexpr auto BackupVesselIdentifierOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );
    static constexpr auto WaitForBackupAndRestoreCompletionOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );

    SupportOperation operation = Operation();
    PercentageShort progress = (_progress == PercentageShort::OK) ? PercentageShort::NominalMaximum : (uint8_t)_progress;
    switch ( operation )
    {
    case SupportOperation::OverrideSystem:
        return Convert::ScaleToReducedRange( progress, Zero, OverrideSystemOverallPercentage );
    case SupportOperation::StopSystem:
        return OverrideSystemOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, StopSystemOverallPercentage );
    case SupportOperation::ReformatNVFileSystem:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, WaitForReformatNVFileSystemOverallPercentage );
    case SupportOperation::CheckAndCorrectVesselIdentifier:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForReformatNVFileSystemOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, CheckAndCorrectVesselIdentifierOverallPercentage );
    case SupportOperation::ReplaceUnit:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForReformatNVFileSystemOverallPercentage +
               CheckAndCorrectVesselIdentifierOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, ReplaceUnitOverallPercentage );
    case SupportOperation::WaitForSystemCredentialSynchronisation:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForReformatNVFileSystemOverallPercentage +
               CheckAndCorrectVesselIdentifierOverallPercentage +
               ReplaceUnitOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, WaitForSystemCredentialSynchronisationOverallPercentage );
    case SupportOperation::RetrieveVesselIdentifier:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForReformatNVFileSystemOverallPercentage +
               CheckAndCorrectVesselIdentifierOverallPercentage +
               ReplaceUnitOverallPercentage +
               WaitForSystemCredentialSynchronisationOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, BackupVesselIdentifierOverallPercentage );
    case SupportOperation::WaitForBackupAndRestoreCompletion:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForReformatNVFileSystemOverallPercentage +
               CheckAndCorrectVesselIdentifierOverallPercentage +
               ReplaceUnitOverallPercentage +
               WaitForSystemCredentialSynchronisationOverallPercentage +
               BackupVesselIdentifierOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, WaitForBackupAndRestoreCompletionOverallPercentage );
    case SupportOperation::ReportSuccess:
    case SupportOperation::ReportFailure:
        return _progress;
    default:
        return Zero;
    }
}
