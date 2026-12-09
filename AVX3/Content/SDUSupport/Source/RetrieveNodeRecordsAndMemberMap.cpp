/// The Support Operation to Read ALL of the Member Maps & Node Records from the current Vessel Leader Node
///

// Includes
#include "RetrieveNodeRecordsAndMemberMap.h"

#include "MembershipManager.h"
#include "HJFileSystem/FileSystemManager.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "VesselControllerReplacementMonitor.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::DataAccess;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;


// Class Implementation
RetrieveNodeRecordsAndMemberMap::RetrieveNodeRecordsAndMemberMap( ManualMembership* pmembership ) :
    _pmembership( pmembership ),
    _attemptCount( 0 ),
    _operationSucceeded( this, &RetrieveNodeRecordsAndMemberMap::OperationSucceeded ),
    _operationFailed( this, &RetrieveNodeRecordsAndMemberMap::OperationFailed )
{
    if ( VesselControllerReplacementMonitor::UnitReplacementDataIsOK() != Discrete::NotFitted )
    {
        // Clear our NV to remove any existing data
        FileSystemManager::ReformatNVFileSystem();
    }

    if ( ( _pmembership != nullptr ) && MembershipManager::MembershipActivitiesAreEnabled() )
    {
        // Keep Overridden and Stopped - If required.
        _pmembership->Override();
        _pmembership->Stop();
    }
}

RetrieveNodeRecordsAndMemberMap::~RetrieveNodeRecordsAndMemberMap()
{
    Trace::WriteLine( __FUNCTION__ );

    if ( !MembershipManager::MembershipActivitiesAreEnabled() )
    {
        // If we are doing this in the background. Remember to relinquish now to lock the NV file system.
        _pmembership->Relinquish();
    }
}

PercentageShort RetrieveNodeRecordsAndMemberMap::Poll()
{
    if ( ( _pmembership != nullptr ) && MembershipManager::MembershipActivitiesAreEnabled() )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();
    }

    PercentageShort progress = PercentageShort::Error;
    if ( VesselControllerReplacementMonitor::UnitReplacementDataIsOK() == Discrete::NotFitted )
    {
        // No need to do anything.
        progress = PercentageShort::OK;
    }
    else if ( ( _pmembership == nullptr ) ||
              ( _pmembership->LeaderNode() == nullptr ) ||
              ( _pmembership->LeaderNode()->FirstPresentNetworkInfo() == nullptr ) )
    {
        // Lost leader! Do nothing. Default to Error.
    }
    else if ( _attemptCount > _MaximumAttempts )
    {
        // Failed too many times. Abort! Default to Error.
    }
    else
    {
        if ( _attemptCount == 0 )
        {
            if ( !MembershipManager::MembershipActivitiesAreEnabled() )
            {
                // We are not visible to the outside world so we are the only one that is
                // Overridden and Stopped - this means we have write access to local NV file system.
                _pmembership->Override();
                _pmembership->Stop();
            }

            TryFetch();
        }

        progress = NodeDataManager::FetchProgress();
    }

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}


void RetrieveNodeRecordsAndMemberMap::OperationSucceeded()
{

}

void RetrieveNodeRecordsAndMemberMap::OperationFailed()
{
    // Try again.
    TryFetch();
}

void RetrieveNodeRecordsAndMemberMap::TryFetch()
{
    if ( _attemptCount <= _MaximumAttempts )
    {
        if ( ( _pmembership != nullptr ) &&
             ( _pmembership->LeaderNode() != nullptr ) &&
             ( _pmembership->LeaderNode()->FirstPresentNetworkInfo() != nullptr ) )
        {
            // Only works for CCUControl!
            if ( _pmembership->LeaderNode()->Type() == AVX3Types::AppType::CCUControlNode )
            {
                // Set our key to match the active system so we can fetch data off it.
                _pmembership->MimicActiveSystemKey();

                // Unlike VCU, CCU has identical nodes.
                // Node record is stored as node number 0 in both nodes.
                constexpr NodeNumber nodeNumber( 0 );
                NodeDataManager::FetchAll( _pmembership->LeaderNode()->BaseUnit().UnitGUID(), nodeNumber,
                                           _pmembership->LeaderNode(), _pmembership->SystemKey(),
                                           &_operationSucceeded, &_operationFailed );
            }
            else
            {
                // We shouldn't be doing this at all!
                _DEBUG_ASSERT_( false );
            }
        }
    }

    _attemptCount++;
}