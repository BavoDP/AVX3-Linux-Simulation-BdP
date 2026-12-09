/// The Support Operation to hold the System in "Stopped" and wait for the System Credentials to match
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"

// Types
namespace AVX3
{
    class WaitForSystemCredentialSynchronisation : public SupportOperation
    {
    public:
        WaitForSystemCredentialSynchronisation( ManualMembership* pmembership,
                                                const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& operationData );

        ~WaitForSystemCredentialSynchronisation() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

        // Override the "Report Failure" so we can indicate "This Unit worked, but others are still bung"
        HamJet::Types::HJTypes::PercentageShort ReportFailure() override;

    private:
        // Trace the Progress of the Operation - setting to 'false' just Traces summary information
        static const bool _Trace = false;

        ManualMembership* _pmembership;
        HamJet::Types::HJTypes::GUID28 _boundGUID;
        HamJet::Types::HJTypes::GUID28 _replacementGUID;
    };
}
