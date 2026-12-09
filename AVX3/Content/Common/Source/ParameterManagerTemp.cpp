/// PENDING: CAP
/// Throw away this when CAP comes in. It will then get replaced by the real deal.
/// This is just here so that Jet-Bus Nodes can find their Measurements Backup...
///

// Includes
#include "ParameterManagerTemp.h"

#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Repositories::System::AVX3Node;

using AVX3::ParameterManager;


SystemModels::AVX3::NodeNetworkInfo ParameterManager::_backupStoreAddress;
GenericStatus ParameterManager::_backupStoreStatus( GenericStatus::Offline );

// ExpiryTimers are created initially off (and therefore NOT expired)
ExpiryTimer ParameterManager::_backupStoreExpiryTimer;


// Class Implementation
void ParameterManager::Init()
{
    // Deliberately expire the Timer
    _backupStoreExpiryTimer.Start( 0 );
}

void ParameterManager::Tick()
{
    // Check expiry first - only when we have a good backup store
    if ( ( _backupStoreStatus != GenericStatus::Offline ) && _backupStoreExpiryTimer.IsExpired() )
    {
        // We have a tracked address for the store, but it has expired.
        // Reset it now.
        _backupStoreAddress = SystemModels::AVX3::NodeNetworkInfo();
        _backupStoreStatus = GenericStatus::Offline;
        Trace::WriteLineIf( _Trace, "%s: The tracked Parameters Backup Store has gone missing! Dropping.", __FUNCTION__ );
    }
}

void ParameterManager::HandleParametersBackupStatus( const AVX3Protocol::ParametersBackupStatus& message,
                                                     Network::NetworkPortReference sourceNetwork,
                                                     ISO11783Protocol::Address sourceAddress )
{

    // Are we part of the same bound system?
    if ( message.SystemKey != NodeDataManager::BindingKey() )
    {
        return;
    }

    // Tracks ONE Parameters Backup Store so we know where to restore data from.
    bool weDontHaveOneAndThisIsGood = ( ( _backupStoreStatus == GenericStatus::Offline ) &&
                                        ( ( message.Status == GenericStatus::Online ) || ( message.Status == GenericStatus::PendingOnline ) ) );
    bool weHaveOneButThisIsBetter = ( ( _backupStoreStatus == GenericStatus::PendingOnline ) &&
                                      ( message.Status == GenericStatus::Online ) );
    if ( weDontHaveOneAndThisIsGood || weHaveOneButThisIsBetter )
    {
        // Track this!
        _backupStoreAddress.NetworkID = sourceNetwork;
        _backupStoreAddress.Address = sourceAddress;
        _backupStoreStatus = message.Status;
        _backupStoreExpiryTimer.Start( _BackupStoreExpiryTime );

        Trace::WriteLineIf( _Trace, "%s: Track NEW Backup Store %u.%u", __FUNCTION__, sourceNetwork, sourceAddress );
    }
    else if ( ( _backupStoreAddress.NetworkID == sourceNetwork ) &&
              ( _backupStoreAddress.Address == sourceAddress ) )
    {
        // Update from our tracked backup store.
        // Check the status.
        if ( ( message.Status == GenericStatus::Online ) || ( message.Status == GenericStatus::PendingOnline ) )
        {
            // Still OK. Update expiry timer
            _backupStoreExpiryTimer.Start( _BackupStoreExpiryTime );

            // Status may have changed so we'd better update this
            _backupStoreStatus = message.Status;
        }
        else
        {
            // Not OK. Drop it! Set to default.
            _backupStoreAddress = SystemModels::AVX3::NodeNetworkInfo();
            _backupStoreStatus = GenericStatus::Offline;
            Trace::WriteLineIf( _Trace, "%s: Dropping Backup Store %u.%u", __FUNCTION__, sourceNetwork, sourceAddress );
        }
    }
    else
    {
        // Do nothing. Not ready to act yet.
    }
}



void ParameterManager::HandleNewVesselKeyDetected()
{
    // Re-Init!
    ParameterManager::Init();
}

void ParameterManager::HandleFileSystemReformatted()
{
    // Re-Init!
    ParameterManager::Init();
}

SystemModels::AVX3::NodeNetworkInfo* ParameterManager::BackupStoreNetworkInfo()
{
    if ( _backupStoreAddress.Assigned() )
    {
        return &_backupStoreAddress;
    }
    else
    {
        return nullptr;
    }
}
