/// The Support Operation to wait for URD backup completion on all SDUs
///


#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"


// Types
namespace AVX3
{
class WaitForURDBackupCompletion : public SupportOperation
{
public:
    WaitForURDBackupCompletion( ManualMembership* pmembership );

    ~WaitForURDBackupCompletion() override;

    HamJet::Types::HJTypes::PercentageShort Poll() override;

private:
    // Trace the Progress of the Operation - setting to 'false' just Traces summary information
    static const bool _Trace = false;

    ManualMembership* _pmembership;

};

}
// namespace AVX3
