/// The Support Operation to Override the System
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"

// Types
namespace AVX3
{
    class OverrideSystem : public SupportOperation
    {
    public:
        OverrideSystem( ManualMembership* pmembership );

        ~OverrideSystem() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:
        // Trace the Progress of the Operation - setting to 'false' just Traces summary information
        static const bool _Trace = false;

        ManualMembership* _pmembership;
        bool _skip;
    };
}