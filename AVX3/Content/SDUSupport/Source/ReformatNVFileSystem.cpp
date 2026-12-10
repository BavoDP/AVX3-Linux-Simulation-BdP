/// The Support Operation to reformat NV File System from the replaced unit
///

// Includes
#include "ReformatNVFileSystem.h"
#include "SDUSupport.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "CommandAndRequestOperations.h"


using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// Class Implementation
ReformatNVFileSystem::ReformatNVFileSystem( ManualMembership* pmembership, const AVX3Protocol::SupportOperationsSync& operationData ) :
                                    _pmembership( pmembership ),
                                    _preplacementUnit( NodeTracker::FindUnit( operationData.ReplacementUnitGUID ) ),
                                    _currentNodeNumber( _Error ),
                                    _operationSucceeded( this, &ReformatNVFileSystem::OperationSucceeded ),
                                    _operationFailed( this, &ReformatNVFileSystem::OperationFailed )
{
    Trace::WriteLine( "%s: (%u)", __FUNCTION__, operationData.ReplacementUnitGUID.BaseValue() );

    // Keep Overridden and Stopped
    // If any of these steps fail we will report an error on the next Poll call
    if( nullptr != _pmembership )
    {
        // Find the first node of the replacement unit
        if ( nullptr != _preplacementUnit &&
             nullptr != _preplacementUnit->NodeByNumber( 0 ) )
        {
            const NodeNetworkInfo* pnetworkInfo = _preplacementUnit->NodeByNumber( 0 )->FirstPresentNetworkInfo();
            if ( nullptr != pnetworkInfo )
            {
                // Keep Overridden and Stopped
                _pmembership->Override();
                _pmembership->Stop();

                CommandAndRequestOperations::SendReformatNVFileSystemRequest( pnetworkInfo->NetworkID, pnetworkInfo->Address,
                                                                              &_operationSucceeded, &_operationFailed );
                _currentNodeNumber = 0;
            }
        }
    }
}

ReformatNVFileSystem::~ReformatNVFileSystem()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
}

PercentageShort ReformatNVFileSystem::Poll()
{
    if ( ( nullptr == _pmembership ) || !_pmembership->IsStopped() )
    {
        return PercentageShort::Error;
    }
    // Keep Overridden and Stopped
    _pmembership->Override();
    _pmembership->Stop();

    // We don't know how many Nodes we have to do - so just return `PercentageShort::Minimum` until we're done...
    return ( ( _currentNodeNumber == _Error ) ? PercentageShort::Error
                                              : ( ( _currentNodeNumber == _Finished ) ? PercentageShort::OK
                                                                                      : PercentageShort::Minimum ) );
}

void ReformatNVFileSystem::OperationSucceeded( )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    if ( ( nullptr == _pmembership ) || !_pmembership->IsStopped() ||
         ( nullptr == _preplacementUnit ) )
    {
        // Cannot proceed
        _currentNodeNumber = _Error;
    }
    else
    {
        _currentNodeNumber++;
        if (  auto* pnode = _preplacementUnit->NodeByNumber( _currentNodeNumber );
              pnode != nullptr )
        {
            if ( pnode->Type() == AVX3Types::AppType::RemoteSupportNode )
            {
                // SDUSupport node - we can't do this since it is not visible for most of the time.
                // Pretend we've done it.
                _operationSucceeded();
            }
            else if ( auto* pnetworkInfo = pnode->FirstPresentNetworkInfo();
                      pnetworkInfo != nullptr )
            {
                CommandAndRequestOperations::SendReformatNVFileSystemRequest( pnetworkInfo->NetworkID, pnetworkInfo->Address,
                                                                                  &_operationSucceeded, &_operationFailed );
            }
            else
            {
                _currentNodeNumber = _Error;
            }
        }
        else
        {
            // There are no more nodes for this unit
            _currentNodeNumber = _Finished;
        }
    }
}

void ReformatNVFileSystem::OperationFailed( )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    // Format File System request failed, simply move on.
    _currentNodeNumber = _Error;
}