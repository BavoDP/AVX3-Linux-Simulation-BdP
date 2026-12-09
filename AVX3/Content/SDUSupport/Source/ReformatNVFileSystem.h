/// The Support Operation to reformat NV File System from the replaced unit
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"
#include "HJNetworkComms/NetworkPort.h"

// Types
namespace AVX3
{
    class ReformatNVFileSystem : public SupportOperation
    {
    public:

        ReformatNVFileSystem( ManualMembership* pmembership, const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& operationData );
        ~ReformatNVFileSystem() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:
        // Trace the Progress of the Operation - setting to 'false' just Traces summary information
        static const bool _Trace = true;
        static constexpr int8_t _Error = INT8_MIN;
        static constexpr int8_t _Finished = INT8_MAX;

        void OperationSucceeded();
        void OperationFailed();

        ManualMembership* _pmembership;
        HamJet::Models::SystemModels::AVX3::Unit* _preplacementUnit;
        int8_t _currentNodeNumber;
        HamJet::RTE::Patterns::Functor<ReformatNVFileSystem, void> _operationSucceeded;
        HamJet::RTE::Patterns::Functor<ReformatNVFileSystem, void> _operationFailed;

    };
}
// namespace AVX3