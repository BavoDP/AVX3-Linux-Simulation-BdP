/// PENDING: CAP
/// Throw away this when CAP comes in. It will get replaced by the real deal in Common.
///
/// Class for reporting the status of the Parameters Backup Store
///

// Includes
#include "ParametersBackupStore.h"

#include "LeadershipManager.h"

#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::Comms::Network;

using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

    bool ParametersBackupStore::_enabled( false );
    GenericStatus ParametersBackupStore::_status( GenericStatus::Invalid );
    RateLimitedSender ParametersBackupStore::_statusSender;


    void ParametersBackupStore::Enable( bool enable )
    {
        _enabled = enable;

        if ( !enable )
        {
            // Invalidate immediately if disabled
            _status = GenericStatus::Invalid;
        }
    }

    void ParametersBackupStore::SendStatus( bool changed )
    {
        if ( !_enabled )
        {
            return;
        }

        ParametersBackupStatus status( NodeDataManager::BindingKey(),
                                       _status,
                                       true );
        _statusSender.Send( &status, changed );
    }

    void ParametersBackupStore::Poll()
    {
        SendStatus( false );
    }

    void ParametersBackupStore::HandleNewVesselKeyDetected()
    {
        // We are now in a new vessel.
        // Invalidate our status immediately.
        _status = GenericStatus::Invalid;
        SendStatus( true );
    }

    void ParametersBackupStore::HandleLeadershipStateChanged()
    {
        if ( auto leadershipState = LeadershipManager::State();
             leadershipState == LeadershipState::Active )
        {
            _status = GenericStatus::Online;
        }
        else if ( leadershipState == LeadershipState::StandDown )
        {
            _status = GenericStatus::PendingOnline;
        }
        else
        {
            _status = GenericStatus::Offline;
        }
        SendStatus( true );
    }

}
