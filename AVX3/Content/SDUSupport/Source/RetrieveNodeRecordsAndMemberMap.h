/// The Support Operation to Read ALL of the Member Maps & Node Records from the current Vessel Leader Node
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"

// Types
namespace AVX3
{
class RetrieveNodeRecordsAndMemberMap : public SupportOperation
{
public:
    RetrieveNodeRecordsAndMemberMap( ManualMembership* pmembership );

    ~RetrieveNodeRecordsAndMemberMap() override;

    HamJet::Types::HJTypes::PercentageShort Poll() override;

private:
    // Trace the Progress of the Operation - setting to 'false' just Traces summary information
    static const bool _Trace = true;

    ManualMembership* _pmembership;

    static constexpr uint32_t _MaximumAttempts = 3;
    uint32_t _attemptCount;

    void OperationSucceeded();
    void OperationFailed();

    void TryFetch();

    HamJet::RTE::Patterns::Functor<RetrieveNodeRecordsAndMemberMap, void> _operationSucceeded;
    HamJet::RTE::Patterns::Functor<RetrieveNodeRecordsAndMemberMap, void> _operationFailed;

};

}
// namespace AVX3
