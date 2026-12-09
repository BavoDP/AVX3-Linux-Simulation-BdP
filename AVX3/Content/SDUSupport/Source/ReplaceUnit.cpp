/// The Support Operation to Read ALL of the Member Maps & Node Records from
/// our own storage if replacing the single CCU, OTHERWISE
/// the current Vessel Leader Node,
/// and replace a Unit in the System Binding as we go.
///

// Includes
#include "ReplaceUnit.h"
#include "VesselControllerReplacementMonitor.h"

#include "MembershipManager.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "AVX3NodeDataStore/NodeRecord.h"
#include "AVX3NodeDataStore/MemberMap.h"

#include "HJTypes/Convert.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;


// Class Implementation
ReplaceUnit::ReplaceUnit( ManualMembership* pmembership, const AVX3Protocol::SupportOperationsSync& operationData ) :
    _pmembership( pmembership ),
    _boundGUID( operationData.BoundUnitGUID ),
    _replacementGUID( operationData.ReplacementUnitGUID ),
    _newBindingKey( Key32::None ),
    _isSwap( false ),
    _isSingleVesselLeaderReplacement( VesselControllerReplacementMonitor::OurBoundSingleCCULeaderGUID() ==  operationData.BoundUnitGUID ),
    _operationSucceeded( this, &ReplaceUnit::OperationSucceeded ),
    _operationFailed( this, &ReplaceUnit::OperationFailed ),
    _gotNodeRecord( this, &ReplaceUnit::GotNodeRecord ),
    _gotMemberMap( this, &ReplaceUnit::GotMemberMap )
{
    Trace::WriteLine( "%s: (%u => %u)", __FUNCTION__, _boundGUID.BaseValue(), _replacementGUID.BaseValue() );
    // Keep Overridden and Stopped
    if ( (_pmembership != nullptr) &&
         (_pmembership->LeaderNode() != nullptr) &&
         (_pmembership->LeaderNode()->FirstPresentNetworkInfo() != nullptr) )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();

        if ( _isSingleVesselLeaderReplacement )
        {
            ReplaceSingleVesselLeader();
        }
        else
        {
            // Replacing other units. Read from the leader.
            NodeNumber nodeNumber = _pmembership->LeaderNode()->NodeNumber();
            if ( _pmembership->LeaderNode()->Type() == AVX3Types::AppType::CCUControlNode )
            {
                // Unlike VCU, CCU has identical nodes.
                // Node record is stored as node number 0 in both nodes.
                nodeNumber = NodeNumber( 0 );
            }

            NodeDataManager::FetchAll( _pmembership->LeaderNode()->BaseUnit().UnitGUID(), nodeNumber,
                                       _pmembership->LeaderNode(), _pmembership->SystemKey(),
                                       &_operationSucceeded, &_operationFailed,
                                       &_gotNodeRecord, &_gotMemberMap );
        }

    }
}

ReplaceUnit::~ReplaceUnit()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort ReplaceUnit::Poll()
{
    if ( (_pmembership == nullptr) || !_pmembership->IsStopped() ||
        ( _pmembership->LeaderNode() == nullptr ) || ( _pmembership->LeaderNode()->FirstPresentNetworkInfo() == nullptr ) )
    {
        return PercentageShort::Error;
    }
    // Keep Overridden and Stopped
    _pmembership->Override();
    _pmembership->Stop();

    PercentageShort progress = NodeDataManager::FetchProgress();

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}


void ReplaceUnit::ReplaceSingleVesselLeader()
{
    Trace::WriteLineIf( _Trace, "%s: Replacing the single CCU...", __FUNCTION__ );
    bool allGood = false;

    // 'Off' means we have everything but the active leader has a different System Key.
    // Our active leader should be the replacement.
    if ( VesselControllerReplacementMonitor::UnitReplacementDataIsOK() == Discrete::Off )
    {
        GUID28 leaderGUID;
        NodeNumber leaderNodeNumber;
        MemberMap memberMap;
        uint32_t memberMapLength;
        if ( NodeDataStorage::RetrieveNextMemberMap( GUID28::None, NodeNumber::Invalid,
                                                     leaderGUID, leaderNodeNumber, MemberMap::MaxMemberMapLength,
                                                     (uint8_t*) &memberMap, &memberMapLength ) == ErrorNo::ErrorOK )
        {
            // Modify node records first
            bool allNodeRecordsOK = true;
            for ( uint8_t i = 0; allNodeRecordsOK && ( i < memberMap.Count() ); i++ )
            {
                GUID28 nodeGUID = memberMap.GetUnitGUID( i );
                NodeNumber nodeNumber = memberMap.GetNodeNumber( i );
                // Ignore version. If UnitReplacementDataIsOK, that means the software we are running is compatible with
                // all the node records we stored. There is very little gain to check this.
                NodeRecord nodeRecord;
                nodeRecord.Load( nodeGUID, nodeNumber, 0, true );

                if ( nodeRecord.Header() != nullptr )
                {
                    // Kick our usual handler to do the required modification
                    GotNodeRecord( nodeGUID, nodeNumber, *nodeRecord.Header(), nodeRecord.Length() );
                    // Save this
                    NodeDataStorage::StoreNodeRecord( nodeGUID, nodeNumber, nodeRecord.Length(), (uint8_t*) nodeRecord.Header() );
                }
                else
                {
                    _DEBUG_ASSERT_INFO_( false, "Cannot get Node Record header. Probably corrupted data." );
                    allNodeRecordsOK = false;
                }
            }

            if ( allNodeRecordsOK )
            {
                // Kick our usual handler to do the required modification
                GotMemberMap( leaderGUID, leaderNodeNumber, memberMap.Data(), memberMapLength );
                // Save this
                NodeDataStorage::StoreMemberMap( leaderGUID, leaderNodeNumber, memberMapLength, (uint8_t*) &memberMap.Data() );

                if ( NodeDataStorage::CommitPending() == ErrorNo::ErrorOK )
                {
                    Trace::WriteLineIf( _Trace, "DONE replacing the single CCU!" );
                    allGood = true;
                }
            }
        }
    }

    if ( allGood )
    {
        OperationSucceeded();
    }
    else
    {
        OperationFailed();
    }
}

void ReplaceUnit::OperationSucceeded()
{
    ErrorNo error = ErrorNo::ErrorOK;
    if ( !_isSwap )
    {
        // Add the Bound/Replacement GUIDs to NV for requesting to the VCUControl Nodes
        // NOTE that this callback is made just after the Pending is committed to the Active, so we merge into the ACTIVE
        Trace::WriteLineIf( _Trace, "%s: Merging RUD %u => %u", __FUNCTION__, _boundGUID.BaseValue(), _replacementGUID.BaseValue() );
        error = NodeDataStorage::MergeRegistrationUpdateData( _boundGUID, _replacementGUID );
        if ( error == ErrorNo::ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s: Saving NEW Unit GUID Digest = %u", __FUNCTION__, _newDigest.BaseValue() );
            // NOTE that this callback is made just after the Pending is committed to the Active, so we save into the ACTIVE
            error = NodeDataStorage::StoreCurrentRegistrationData( _newDigest, true );
        }
    }
    if ( error == ErrorNo::ErrorOK )
    {
        // Change the System Key to the new one
        // This will trigger the Vessel Leaders to fetch all their stuff from us...
        MembershipManager::UpdateSystemKey( _newBindingKey );
    }
    else
    {
        OperationFailed();
    }
}

void ReplaceUnit::OperationFailed()
{

}

void ReplaceUnit::GotNodeRecord( GUID28& ownerGUID, NodeNumber ownerNodeNumber, NodeRecord::NodeRecordHeader& header, uint32_t length )
{
    // If this is the FIRST we've seen, determine the new Binding Key
    if ( !IsInRange( _newBindingKey ) )
    {
        // Lazily seeded Random as we will usually only run this once per power cycle at an unpredictable time, but we don't mind about
        // being predictable after that point.
        static Random rng( Random::SystemTickSeed );
        do
        {
            // Use the Lazy Random as we will usually run this only once per Power Cycle, and we want this to be unpredictable each time.
            _newBindingKey = header.BindingKey ^ rng.Next();
        } while ( !IsInRange( _newBindingKey ) || (_newBindingKey == header.BindingKey) );
        Trace::WriteLineIf( _Trace, "%s: NEW Binding Key %u => %u", __FUNCTION__, header.BindingKey, _newBindingKey.BaseValue() );
    }

    // Change the 'ownerGUID' if it's the one we're replacing...
    if ( ownerGUID == _boundGUID )
    {
        Trace::WriteLineIf( _Trace, "%s: Rename %u => %u", __FUNCTION__, _boundGUID.BaseValue(), _replacementGUID.BaseValue() );
        ownerGUID = _replacementGUID;
    }
    else if ( ownerGUID == _replacementGUID )
    {
        // This is here so that "Swaps" are handled transparently as simple replacements.
        // If we're actually replacing with a wholly new Unit, this won't get executed.
        Trace::WriteLineIf( _Trace, "%s: Rename %u => %u", __FUNCTION__, _replacementGUID.BaseValue(), _boundGUID.BaseValue() );
        ownerGUID = _boundGUID;
        _isSwap = true;
    }
    else
    {
    }

    // Change the Binding Key for the new one and re-do the CRC...
    header.BindingKey = _newBindingKey;
    CRC32STM crc( &header, length, sizeof( header.CRC32 ) );
    header.CRC32 = crc.Hash();
}

void ReplaceUnit::GotMemberMap( GUID28& ownerGUID, NodeNumber ownerNodeNumber, MemberMap::MemberMapData& data, uint32_t length )
{
    // Walk the Member Map and change GUIDs as appropriate, and re-do the CRC if necessary...
    bool changed = false;
    for ( uint_fast8_t i = 0; i < data.MemberCount; i++ )
    {
        if ( Convert::ToUnitGUID( data.MemberGUIDs[i] ) == _boundGUID )
        {
            Trace::WriteLineIf( _Trace, "%s: Replace %u => %u", __FUNCTION__, _boundGUID.BaseValue(), _replacementGUID.BaseValue() );
            data.MemberGUIDs[i] = Convert::ToNodeGUID( _replacementGUID, Convert::ToNodeNumber( data.MemberGUIDs[i] ) );
            changed = true;
        }
        else if ( Convert::ToUnitGUID( data.MemberGUIDs[i] ) == _replacementGUID )
        {
            // This is here so that "Swaps" are handled transparently as simple replacements.
            // If we're actually replacing with a wholly new Unit, this won't get executed.
            Trace::WriteLineIf( _Trace, "%s: Swap %u => %u", __FUNCTION__, _replacementGUID.BaseValue(), _boundGUID.BaseValue() );
            data.MemberGUIDs[i] = Convert::ToNodeGUID( _boundGUID, Convert::ToNodeNumber( data.MemberGUIDs[i] ) );
            changed = true;
        }
        else
        {
        }
    }
    if ( changed )
    {
        CRC32STM crc( &data, length, sizeof( data.CRC32 ) );
        data.CRC32 = crc.Hash();
    }

    // Re-generate the Registration UnitGUIDDigest if this is the Leader Vessel Controller Member Map
    // We can't save it yet as it will just get overwritten by the Registration Data we retrieve from the Leader node
    // We check node number only when the leader node type is VCUControl. For CCUControl, we always
    // request node number 0 no matter which node we request from. This is because the data is stored
    // as node 0 in both nodes.
    if ( _isSingleVesselLeaderReplacement || ( ownerGUID == _pmembership->LeaderNode()->BaseUnit().UnitGUID() &&
                                               ( _pmembership->LeaderNode()->Type() == AVX3Types::AppType::CCUControlNode ||
                                                 ownerNodeNumber == _pmembership->LeaderNode()->NodeNumber() ) ) )
    {
        _newDigest = GenerateUnitGUIDDigest( data );
    }

    // Change the 'ownerGUID' if it's the one we're replacing...
    if ( ownerGUID == _boundGUID )
    {
        ownerGUID = _replacementGUID;
    }
    else if ( ownerGUID == _replacementGUID )
    {
        ownerGUID = _boundGUID;
    }
    else
    {
    }
}


Key32 ReplaceUnit::GenerateUnitGUIDDigest( const MemberMap::MemberMapData& data )
{
    CRC32STM unitGUIDDigest;
    // NOTE: We are relying on 'None' being the LOWEST here...
    uint32_t previousLowest = GUID28::None;
    uint32_t nextLowest = FindNextLowestUnitGUID( data, previousLowest );
    while ( IsInRange( (GUID28)nextLowest ) )
    {
        unitGUIDDigest.Add( nextLowest );
        previousLowest = nextLowest;
        nextLowest = FindNextLowestUnitGUID( data, previousLowest );
    }
    return unitGUIDDigest.Hash();
}

uint32_t ReplaceUnit::FindNextLowestUnitGUID( const MemberMap::MemberMapData& data, uint32_t previousLowest )
{
    // Start from the ceiling...
    // NOTE: We are relying on 'Invalid' being the HIGHEST here...
    uint32_t result = GUID28::Invalid;
    // Iterate over ALL members of the Map
    for ( uint32_t i = 0; i < data.MemberCount; i++ )
    {
        // Translate from Node GUID to Unit GUID
        uint32_t guid = Convert::ToUnitGUID( data.MemberGUIDs[i] );
        // See if this is above our floor and lower than anything else
        // NOTE that if there are multiple Nodes from the same Unit, this will only report them ONCE due to the use of the floor...
        if ( (previousLowest < guid) && (guid < result) )
        {
            result = guid;
        }
    }
    return result;
}
