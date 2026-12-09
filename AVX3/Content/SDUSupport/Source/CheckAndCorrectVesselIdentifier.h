/// The Support Operation to copy the Vessel Identifier -
/// from one Vessel Controller to another (if necessary), if replacing one of the Vessel Controller
/// from the local backup store to both CCUControl nodes, if replacing the single jet CCU
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"
#include "VesselIdentityManager.h"


// Types
namespace AVX3
{
class CheckAndCorrectVesselIdentifier : public SupportOperation
{
public:
    CheckAndCorrectVesselIdentifier( ManualMembership* pmembership, const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& operationData );

    ~CheckAndCorrectVesselIdentifier() override;

    HamJet::Types::HJTypes::PercentageShort Poll() override;


private:
    // Trace the Progress of the Operation - setting to 'false' just Traces summary information
    static const bool _Trace = false;

    void CommandNonLeaderNode();
    void CommandLeaderNode();

    void OperationSucceeded();
    void OperationFailed();

    ManualMembership* _pmembership;
    VesselIdentityManager::VesselGUID _receivedVesselGUID;
    HamJet::Types::HJTypes::PercentageShort _progress;
    ElectionMonitor::CandidateLeaderNodesList _nonLeaderNodeList;
    uint32_t _steps;

    HamJet::RTE::Patterns::Functor<CheckAndCorrectVesselIdentifier, void> _commandNonLeaderNode;
    HamJet::RTE::Patterns::Functor<CheckAndCorrectVesselIdentifier, void> _operationFailed;

};

}
// namespace AVX3
