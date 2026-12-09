/// The Support Operation to Read ALL of the Member Maps & Node Records from
/// our own storage if replacing the single CCU, OTHERWISE
/// the current Vessel Leader Node,
/// and replace a Unit in the System Binding as we go.
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"

#include "AVX3NodeDataStore/NodeDataManager.h"


// Types
namespace AVX3
{
class ReplaceUnit : public SupportOperation
{
public:
    ReplaceUnit( ManualMembership* pmembership, const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& operationData );

    ~ReplaceUnit() override;

    HamJet::Types::HJTypes::PercentageShort Poll() override;

private:
    // Trace the Progress of the Operation - setting to 'false' just Traces summary information
    static const bool _Trace = false;

    ManualMembership* _pmembership;
    HamJet::Types::HJTypes::GUID28 _boundGUID;
    HamJet::Types::HJTypes::GUID28 _replacementGUID;
    HamJet::Types::HJTypes::Key32 _newBindingKey;
    HamJet::Types::HJTypes::Key32 _newDigest;
    bool _isSwap;
    bool _isSingleVesselLeaderReplacement;

    void ReplaceSingleVesselLeader();

    void OperationSucceeded();
    void OperationFailed();
    void GotNodeRecord( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                        HamJet::Repositories::System::AVX3Node::NodeRecord::NodeRecordHeader& header, uint32_t length );
    void GotMemberMap( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                        HamJet::Repositories::System::AVX3Node::MemberMap::MemberMapData& data, uint32_t length );

    static HamJet::Types::HJTypes::Key32 GenerateUnitGUIDDigest( const HamJet::Repositories::System::AVX3Node::MemberMap::MemberMapData& data );

    static uint32_t FindNextLowestUnitGUID( const HamJet::Repositories::System::AVX3Node::MemberMap::MemberMapData& data, uint32_t previousLowest );

    HamJet::RTE::Patterns::Functor<ReplaceUnit, void> _operationSucceeded;
    HamJet::RTE::Patterns::Functor<ReplaceUnit, void> _operationFailed;
    HamJet::Repositories::System::AVX3Node::NodeDataManager::GotNodeRecordFunctor<ReplaceUnit> _gotNodeRecord;
    HamJet::Repositories::System::AVX3Node::NodeDataManager::GotMemberMapFunctor<ReplaceUnit> _gotMemberMap;

};

}
// namespace AVX3
