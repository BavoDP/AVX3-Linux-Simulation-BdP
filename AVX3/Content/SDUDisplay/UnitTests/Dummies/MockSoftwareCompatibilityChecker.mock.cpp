/// Mock the SoftwareCompatibilityChecker for unit testing

#include "SoftwareCompatibilityChecker.h"
#include "Generated/NetworkMap.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Network;

uint32_t SoftwareCompatibilityChecker::_softwareUpdateFailureNodeCount( 0 );

// Same as in SoftwareCompatibilityChecker.cpp
SoftwareCompatibilityChecker::DiscoveredNode* SoftwareCompatibilityChecker::GetNextSoftwareUpdateNode( bool onNetwork0 )
{
    NetworkPortReference networkReference = NetworkStack::NetworkReference( onNetwork0
                                                                            ? NetworkPortID::SystemNetwork0
                                                                            : NetworkPortID::SystemNetwork1 );
    return _nodeTable.Find( MatchingNetwork, networkReference );
}

// Same as in SoftwareCompatibilityChecker.cpp
void SoftwareCompatibilityChecker::RemoveNextSoftwareUpdateNode( bool onNetwork0 )
{
    DiscoveredNode* pnode = GetNextSoftwareUpdateNode( onNetwork0 );
    if ( pnode != nullptr )
    {
        _nodeTable.Remove( *pnode );
    }
}

// Same as in SoftwareCompatibilityChecker.cpp
uint32_t SoftwareCompatibilityChecker::IncompatibleNodeCount()
{
    return _nodeTable.Count();
}

// Same as in SoftwareCompatibilityChecker.cpp
uint32_t SoftwareCompatibilityChecker::IncompatibleNodeCount( bool onNetwork0 )
{
    uint32_t nodeCount = 0;
    NetworkPortReference networkReference = NetworkStack::NetworkReference( onNetwork0
                                                                            ? NetworkPortID::SystemNetwork0
                                                                            : NetworkPortID::SystemNetwork1 );
    for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
    {
        if ( networkReference == _nodeTable.Item( i )->FirstSeenNetwork )
        {
            nodeCount++;
        }
    }
    return nodeCount;
}

// Same as in SoftwareCompatibilityChecker.cpp
void SoftwareCompatibilityChecker::RecordSoftwareUpdateFailed()
{
    _softwareUpdateFailureNodeCount++;
}

// Same as in SoftwareCompatibilityChecker.cpp
bool SoftwareCompatibilityChecker::MatchingNetwork( const DiscoveredNode & node, const NetworkPortReference & matchingNetwork )
{
    return ( node.FirstSeenNetwork == matchingNetwork );
}