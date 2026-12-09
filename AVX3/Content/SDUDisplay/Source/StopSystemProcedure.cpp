/// The Procedure for Stop System
///

// Includes
#include "StopSystemProcedure.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using HamJet::Types::AVX3Types::SupportOperation;
using HamJet::Types::HJTypes::PercentageShort;

// Class Implementation

void StopSystemProcedure::Start()
{
    StartOperation( SupportOperation::OverrideSystem );
}

void StopSystemProcedure::Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync )
{
    HamJet::Types::AVX3Types::SupportOperation operation = Operation();
    if ( feedbackSync.Operation != operation )
    {
        // The Support Node hasn't followed up yet.
        // Do nothing, let it time out if it has to.
    }
    else if ( feedbackSync.Progress == HamJet::Types::HJTypes::PercentageShort::Error )
    {
        StartOperation( HamJet::Types::AVX3Types::SupportOperation::ReportFailure );
    }
    else
    {
        switch ( operation )
        {
        case HamJet::Types::AVX3Types::SupportOperation::OverrideSystem:
            if ( feedbackSync.Progress == HamJet::Types::HJTypes::PercentageShort::OK )
            {
                StartOperation( HamJet::Types::AVX3Types::SupportOperation::StopSystem );
            }
            break;
        case HamJet::Types::AVX3Types::SupportOperation::StopSystem:
            if ( feedbackSync.Progress == HamJet::Types::HJTypes::PercentageShort::OK )
            {
                StartOperation( HamJet::Types::AVX3Types::SupportOperation::ReportSuccess );
            }
            break;
        case HamJet::Types::AVX3Types::SupportOperation::WaitForSystemCredentialSynchronisation:
        case HamJet::Types::AVX3Types::SupportOperation::None:
        case HamJet::Types::AVX3Types::SupportOperation::ReportSuccess:
        case HamJet::Types::AVX3Types::SupportOperation::ReportFailure:
        case HamJet::Types::AVX3Types::SupportOperation::Error:
        default:
            // Stay exactly where we are until we're started again or destructed
            break;
        }
    }
}
