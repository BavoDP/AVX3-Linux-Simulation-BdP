#include "SystemModelBase/SourceStatus.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::Types::HJTypes::FailureCode;

FailureCode HamJet::Models::System::ToFailureCode( SourceStatus status )
{
    FailureCode failure = FailureCode::NotAvailable;

    switch ( status )
    {
    case SourceStatus::LostFunctionality:
        return FailureCode::LostFunctionalityFailure;
    case SourceStatus::LostRedundancy:
        return FailureCode::LostRedundancyFailure;
    case SourceStatus::NeverFunctional:
        return FailureCode::NeverFunctionalFailure;
    case SourceStatus::NeverRedundant:
        return FailureCode::NeverRedundantFailure;
    case SourceStatus::Error:
        return FailureCode::Failure;
    case SourceStatus::OK:
        return FailureCode::NoFailure;
    case SourceStatus::Disabled:
        return FailureCode::NotAvailable;
    default:
        // Should never happen
        _DEBUG_ASSERT_( false );
        break;
    }

    return failure;
}

