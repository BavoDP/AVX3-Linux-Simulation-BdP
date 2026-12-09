/// The Procedure for backing up Unit Replacement Data
///

// Includes
#include "UnitReplacementDataBackupProcedure.h"
#include "Utilities.h"
#include "SupportOperationsController.h"

#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;

// Class Implementation

void UnitReplacementDataBackupProcedure::Start()
{
    StartOperation( SupportOperation::RetrieveNodeRecordsAndMemberMap );
}

PercentageShort UnitReplacementDataBackupProcedure::Progress() const
{
    static constexpr auto Zero = Convert::ConstantTo<PercentageShort>( 0 );
    static constexpr auto BackupNodeRecordsAndMemberMapOverallPercentage = Convert::ConstantTo<PercentageShort>( 80 );
    static constexpr auto BackupVesselIdentifierOverallPercentage = Convert::ConstantTo<PercentageShort>( 20 );

    SupportOperation operation = Operation();
    PercentageShort progress = ( _progress == PercentageShort::OK ) ? PercentageShort::NominalMaximum : (uint8_t) _progress;
    switch ( operation )
    {
        case SupportOperation::OverrideSystem:
            return Convert::ScaleToReducedRange( progress, Zero, BackupNodeRecordsAndMemberMapOverallPercentage );
        case SupportOperation::StopSystem:
            return BackupNodeRecordsAndMemberMapOverallPercentage +
                   Convert::ScaleToReducedRange( progress, Zero, BackupVesselIdentifierOverallPercentage );
        case SupportOperation::ReportSuccess:
        case SupportOperation::ReportFailure:
            return _progress;
        default:
            return Zero;
    }
}

void UnitReplacementDataBackupProcedure::Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync )
{
    SupportOperation operation = Operation();
    if ( feedbackSync.Operation != operation )
    {
        // The Support Node hasn't followed up yet.
        // Do nothing, let it time out if it has to.
    }
    else if ( feedbackSync.Progress == PercentageShort::Error )
    {
        // A fault is raised if we don't have the expected data out of this procedure.
        SupportOperationsController::Finish();
    }
    else
    {
        switch ( operation )
        {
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
                    SupportOperationsController::Finish();
                }
                else
                {
                    _progress = feedbackSync.Progress;
                }
                break;
            case SupportOperation::ReportSuccess:
            case SupportOperation::ReportFailure:
                _progress = feedbackSync.Progress;
                _DEBUG_ASSERT_INFO_( false, "This Procedure should end itself automatically on Success/Failure." );
                break;
            case SupportOperation::None:
            case SupportOperation::Error:
            default:
                break;
        }
    }
}
