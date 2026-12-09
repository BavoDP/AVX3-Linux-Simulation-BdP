/// The Procedurefor System Recovery
///

// Includes
#include "SystemRecoveryProcedure.h"

#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;

// Class Implementation

void SystemRecoveryProcedure::Start()
{
    StartOperation( SupportOperation::OverrideSystem );
}

void SystemRecoveryProcedure::Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync )
{
    SupportOperation operation = Operation();
    if ( feedbackSync.Operation != operation )
    {
        // The Support Node hasn't followed up yet.
        // Do nothing, let it time out if it has to.
        _progress = PercentageShort::Minimum;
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
                // We don't know what's been recovered. It could be us.
                // Be safe just to refresh our URD backup - if required.
                StartOperation( SupportOperation::RetrieveNodeRecordsAndMemberMap );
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
        case SupportOperation::RetrieveNodeRecordsAndMemberMap:
            if ( feedbackSync.Progress == PercentageShort::OK )
            {
                StartOperation( SupportOperation::RetrieveVesselIdentifier );
            }
            else
            {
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

PercentageShort SystemRecoveryProcedure::Progress() const
{
    static constexpr auto Zero = Convert::ConstantTo<PercentageShort>( 0 );
    static constexpr auto OverrideSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 20 );
    static constexpr auto StopSystemOverallPercentage = Convert::ConstantTo<PercentageShort>( 15 );
    static constexpr auto WaitForSystemCredentialSynchronisationOverallPercentage = Convert::ConstantTo<PercentageShort>( 50 );
    static constexpr auto BackupNodeRecordsAndMemberMapOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );
    static constexpr auto BackupVesselIdentifierOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );
    static constexpr auto WaitforURDBackupCompletionOverallPercentage = Convert::ConstantTo<PercentageShort>( 5 );

    SupportOperation operation = Operation();
    PercentageShort progress = (_progress == PercentageShort::OK) ? PercentageShort::NominalMaximum : (uint8_t)_progress;
    switch ( operation )
    {
    case SupportOperation::OverrideSystem:
        return Convert::ScaleToReducedRange( progress, Zero, OverrideSystemOverallPercentage );
    case SupportOperation::StopSystem:
        return OverrideSystemOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, StopSystemOverallPercentage );
    case SupportOperation::WaitForSystemCredentialSynchronisation:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, WaitForSystemCredentialSynchronisationOverallPercentage );
    case SupportOperation::RetrieveNodeRecordsAndMemberMap:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForSystemCredentialSynchronisationOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, BackupNodeRecordsAndMemberMapOverallPercentage );
    case SupportOperation::RetrieveVesselIdentifier:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForSystemCredentialSynchronisationOverallPercentage +
               BackupNodeRecordsAndMemberMapOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, BackupVesselIdentifierOverallPercentage );
    case SupportOperation::WaitForBackupAndRestoreCompletion:
        return OverrideSystemOverallPercentage +
               StopSystemOverallPercentage +
               WaitForSystemCredentialSynchronisationOverallPercentage +
               BackupNodeRecordsAndMemberMapOverallPercentage +
               BackupVesselIdentifierOverallPercentage +
               Convert::ScaleToReducedRange( progress, Zero, WaitforURDBackupCompletionOverallPercentage );
    case SupportOperation::ReportSuccess:
    case SupportOperation::ReportFailure:
        return _progress;
    default:
        return Zero;
    }
}
