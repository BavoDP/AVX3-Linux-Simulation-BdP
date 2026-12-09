/// The Support Operation to copy the Vessel Identifier -
/// from one Vessel Controller to another (if necessary), if replacing one of the Vessel Controller
/// from the local backup store to both CCUControl nodes, if replacing the single jet CCU
///

// Includes
#include "CheckAndCorrectVesselIdentifier.h"
#include "CommandAndRequestOperations.h"
#include "VesselControllerReplacementMonitor.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::SystemAccess::AVX3;

using namespace HamJet::RTE::Diagnostics;

// Class Implementation

CheckAndCorrectVesselIdentifier::CheckAndCorrectVesselIdentifier( ManualMembership* pmembership,
                                                                  const SupportOperationsSync& operationData ) :
    _pmembership( pmembership ),
    _receivedVesselGUID(),
    _steps( 0 ),
    _commandNonLeaderNode( this, &CheckAndCorrectVesselIdentifier::CommandNonLeaderNode ),
    _operationFailed( this, &CheckAndCorrectVesselIdentifier::OperationFailed )
{
    Trace::WriteLine( __FUNCTION__ );

    // Keep Overridden and Stopped
    if ( ( nullptr != _pmembership ) &&
         ( nullptr != _pmembership->LeaderNode() ) &&
         ( nullptr != _pmembership->LeaderNode()->FirstPresentNetworkInfo() ) )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();

        // Get all non leader nodes from the replacement unit.
        _nonLeaderNodeList = _pmembership->NonLeaderNodes( operationData.ReplacementUnitGUID );

        if ( _nonLeaderNodeList.IsEmpty() )
        {
            // Either we can't do it or not required
            Trace::WriteLine( "%s: EXITING - No Non-Leader Node in the replacement unit", __FUNCTION__ );
            _progress = PercentageShort::OK;
        }
        else if ( operationData.BoundUnitGUID == VesselControllerReplacementMonitor::OurBoundSingleCCULeaderGUID() )
        {
            Trace::WriteLine( "%s: Replacing Single Jet CCU", __FUNCTION__ );
            // Get the VesselIdentifier from our local store and
            // command that to both nodes of the new unit!
            VesselIdentityManager::VesselIdentifier( _receivedVesselGUID );
            CommandLeaderNode();
        }
        else
        {
            CommandAndRequestOperations::SendVesselIdentityRequest( _pmembership->LeaderNode()->FirstPresentNetworkInfo()->NetworkID,
                                                                    _pmembership->LeaderNode()->FirstPresentNetworkInfo()->Address,
                                                                    _receivedVesselGUID,
                                                                    &_commandNonLeaderNode, &_operationFailed );
            _progress = PercentageShort::Minimum;
        }

        // One operation on the leader node (either read or write) + one operation per non leader nodes
        _steps = 1 + _nonLeaderNodeList.Count();
    }
    else
    {
        // Something went wrong :(
        // We will report this on the next poll call
        _progress = PercentageShort::Error;
    }
}

CheckAndCorrectVesselIdentifier::~CheckAndCorrectVesselIdentifier()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort CheckAndCorrectVesselIdentifier::Poll()
{
    if ( ( nullptr == _pmembership ) || !_pmembership->IsStopped() ||
         ( nullptr == _pmembership->LeaderNode() ) || ( nullptr == _pmembership->LeaderNode()->FirstPresentNetworkInfo() ) )
    {
        Trace::WriteLine( "%s: ABORTING - No Leader Unit", __FUNCTION__ );
        return PercentageShort::Error;
    }
    // Keep Overridden and Stopped
    _pmembership->Override();
    _pmembership->Stop();

    return _progress;
}

void CheckAndCorrectVesselIdentifier::CommandLeaderNode()
{
    CommandAndRequestOperations::SendVesselIdentityCommand( _pmembership->LeaderNode()->FirstPresentNetworkInfo()->NetworkID,
                                                            _pmembership->LeaderNode()->FirstPresentNetworkInfo()->Address,
                                                            _receivedVesselGUID, &_commandNonLeaderNode, &_operationFailed );
    _progress = PercentageShort::Minimum;
}

void CheckAndCorrectVesselIdentifier::CommandNonLeaderNode()
{
    if ( _nonLeaderNodeList.IsEmpty() )
    {
        // No more to do
        OperationSucceeded();
    }
    else
    {
        GUID32* pnonLeaderNode = _nonLeaderNodeList.Item( _nonLeaderNodeList.Count() - 1 );
        auto* pNode = ( pnonLeaderNode == nullptr ) ? nullptr : NodeTracker::FindNode( *pnonLeaderNode );
        auto* pnetworkInfo = ( pNode == nullptr ) ? nullptr : pNode->FirstPresentNetworkInfo();
        if ( pnetworkInfo != nullptr )
        {
            _progress = ( PercentageShort::Maximum / _steps ) * ( _steps - _nonLeaderNodeList.Count() );
            _nonLeaderNodeList.RemoveAt( _nonLeaderNodeList.Count() - 1 );

            Trace::WriteLine( "%s: Commanding non leader node @ %u.%u", __FUNCTION__, pnetworkInfo->NetworkID, pnetworkInfo->Address );
            CommandAndRequestOperations::SendVesselIdentityCommand( pnetworkInfo->NetworkID,
                                                                    pnetworkInfo->Address,
                                                                    _receivedVesselGUID, &_commandNonLeaderNode, &_operationFailed );
        }
        else
        {
            // Can't communicate with this non leader!
            OperationFailed();
        }
    }
}

void CheckAndCorrectVesselIdentifier::OperationSucceeded()
{
    // Awl Dun!
    _progress = PercentageShort::OK;
}

void CheckAndCorrectVesselIdentifier::OperationFailed()
{
    // Something went wrong :(
    _progress = PercentageShort::Error;
}

