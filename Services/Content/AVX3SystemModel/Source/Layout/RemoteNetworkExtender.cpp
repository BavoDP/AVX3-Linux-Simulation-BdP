/// RemoteNetworkExtender.
/// Owns Sources for the RemoteNetworkExtender, and is bound to an NTU.
///

//Includes
#include "AVX3SystemModel/Layout/RemoteNetworkExtender.h"
#include "AVX3SystemModel/Layout/CrossBusUnitMonitor.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    RemoteNetworkExtender::RemoteNetworkExtender() :
        _pparentSystem( nullptr ),
        _pcrossBusUnitMonitor( nullptr )
    {}

    void RemoteNetworkExtender::Tick()
    {
        // Tick all Linked Source Owners
        if ( _pcrossBusUnitMonitor != nullptr )
        {
            _pcrossBusUnitMonitor->Tick();
        }
    }

    bool RemoteNetworkExtender::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit all Linked Source Owners
        bool keepHosting = true;
        if ( keepHosting && _pcrossBusUnitMonitor != nullptr )
        {
            keepHosting = _pcrossBusUnitMonitor->Host( visitor );
        }

        return keepHosting;
    }

    void RemoteNetworkExtender::SetParentSystem( SystemModel& parentSystem, Context context )
    {
        _pparentSystem = &( parentSystem );
        switch ( context )
        {
        case Context::Local:
            parentSystem.LocalRemoteNetworkExtenders().Add( *this );
            break;
        case Context::Peer:
            parentSystem.PeerRemoteNetworkExtenders().Add( *this );
            break;
        default:
            _DEBUG_ASSERT_( false );
            break;
        }
    }

    void RemoteNetworkExtender::LinkSourceOwner( AVX3::CrossBusUnitMonitor& crossBusUnitMonitor )
    {
        _pcrossBusUnitMonitor = &( crossBusUnitMonitor );
        crossBusUnitMonitor.SetParent( *this );
    }
}
