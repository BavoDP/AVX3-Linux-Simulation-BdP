/// A class for tracking persistent counters related to the Electrical System.
///

#include <iterator>

#include "HJDataUtilities/BaseTypes.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Utilities.h"
#include "HJNetworkComms/NetworkService.h"

#include "ChargeControllerDirector.h"
#include "CommonCommandHandler.h"
#include "ElectricalSystemCounters.h"
#include "ElectricalSystemDirector.h"
#include "EthernetMuxManager.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"

using namespace AVX3;

using namespace HamJet::Types;
using namespace HamJet::DataAccess;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;

using HamJet::DataAccess::FileSystemManager;

namespace
{
    // PENDING - Putting it in PersistentVariables means it will be erased as part of unit replacement etc,
    // which is what we want I think. Is there any argument for defining a new "Counters" directory?
    constexpr auto _NVDirectoryID = (File::DirectoryID)AVX3Types::DirectoryID::PersistentVariables;

}

void ElectricalSystemCounters::HandleNewNodeRecordLoaded()
{
    // We know a node record has just been loaded - the ElectricalSystemDirector may or may not have been
    // initialised by now. We don't really care - it's sufficient just to reset _counters back to default.
    // We'll set the Scope, and either load from NV or set the counters to zero on the first
    // Tick where we can see that shore charging is fitted.

    // PENDING - We could call SaveCounters here before we reset them, but currently we save every time
    //           anything changes, so there's no need.
    // Defaults to Unknown scope and NotFitted counts, which is what we want until we know otherwise.
    _counters = {};
}

void ElectricalSystemCounters::Tick()
{
    // Currently, this class only sends shore charging cycle count
    // If there is no ChargeControllerManager, we don't need to do anything!
    // And if there is no ElectricalSystemDirector, we don't know our scope, so we can't do anything useful either!
    if ( !ChargeControllerDirector::Exists() || !ElectricalSystemDirector::Exists() ||
         !IsValid( ElectricalSystemDirector::Scope() ) )
    {
        return;
    }

    const auto scope = ElectricalSystemDirector::Scope();
    if ( _counters.Scope == HJTypes::ElectricalSystemScope::Unknown )
    {
        // We haven't loaded or created counters yet - do so now
        _counters.Scope = scope;
        FileSystemManager::LoadParameterGroup( _NVDirectoryID, _counters, _counters.Scope );
        // If the load failed, we will now have a valid Scope but the counts will be at their default (NotFitted) values.
        // Initialise to zero now so that we don't send NotFitted on the wire when we know we have shore charging fitted.
        // This also handles the case where the NV file is an older format that doesn't support as many inlets as we currently do.
        static_assert( AVX3Protocol::ElectricalSystemCounters::ShoreChargingPlugLockCountCapacity == 1,
                       "Need to properly handle setting appropriate fields to 0 or NotFitted depending on how many inlets are fitted" );
        for ( uint32_t i = 0; i < AVX3Protocol::ElectricalSystemCounters::ShoreChargingPlugLockCountCapacity; ++i )
        {
            if ( !IsInRange( _counters.ShoreChargingPlugLockCount[i] ) )
            {
                _counters.ShoreChargingPlugLockCount[i] = HamJet::Data::Utilities::Zero<HJTypes::ValidatedUInt16>;
            }
        }
    }

    static_assert( ChargeControllerManager::MaximumInletsPerChargeController == AVX3Protocol::ElectricalSystemCounters::ShoreChargingPlugLockCountCapacity,
                   "The capacity of the ShoreChargingPlugLockCount field must match the maximum number of inlets per Charge Controller" );

    const auto& chargeController = ChargeControllerDirector::Instance();

    bool changed = false;

    for ( uint32_t i = 0; i < ChargeControllerManager::MaximumInletsPerChargeController; ++i )
    {
        // PENDING - Checking this on a 1s tick means we could miss locks if they last for less than a second.
        //           This seems unlikely in practice, but to avoid it we could add Locked/Unlocked triggers
        //           to the ChargeControllerManager
        bool isLocked = ( chargeController.InletStatus( i ).Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugLocked ) );
        switch ( _lockState[i] )
        {
        case LockCycleState::Unlocked:
            if ( isLocked )
            {
                _lockState[i] = LockCycleState::Locked;
            }
            break;
        case LockCycleState::Locked:
            if ( !isLocked )
            {
                changed = true;
                auto& lockCount = _counters.ShoreChargingPlugLockCount[i];
                lockCount = HamJet::Data::Utilities::AddWithWrap(
                    Utilities::InRangeValueOrFallback( lockCount, HamJet::Data::Utilities::Zero<HJTypes::ValidatedUInt16> ),
                    HamJet::Types::HJTypes::ValidatedUInt16( 1 ) );
                _lockState[i] = LockCycleState::Unlocked;
            }
            break;
        case LockCycleState::LockedAndCounted:
            if ( !isLocked )
            {
                _lockState[i] = LockCycleState::Unlocked;
            }
            break;
        }
        auto highestPeerCount = EthernetMuxManager::HighestPeerShoreChargingPlugLockCount( i );
        // Sync to our peer's count if it is higher than ours.
        // There is a risk that we could hear about the lock from our leader before seeing it ourselves, which would lead to double counting.
        // To avoid that, we track lock-cycles rather than just the lock-unlock transition.
        // There is a small risk that we'll miss a cycle as a one-off if we sync to a leader that was missing,
        // had a higher count than us, and comes visible mid way through a cycle, but that is quite unlikely,
        // and being off by one in a corner case like that is deemed acceptable.
        // Note that we sync even if we're the leader - if any peer is reporting a valid higher number, we trust it!
        if ( IsInRange( highestPeerCount ) &&
             ( ( highestPeerCount > _counters.ShoreChargingPlugLockCount[i] ) ||
               ( !IsInRange( _counters.ShoreChargingPlugLockCount[i] ) ) ) )
        {
            _counters.ShoreChargingPlugLockCount[i] = highestPeerCount;
            changed = true;
            if ( _lockState[i] == LockCycleState::Locked )
            {
                // We've just synced to a higher count, which means we've effectively already counted the current lock cycle.
                // To avoid double counting, move to LockedAndCounted state so we don't count again until we see it unlocked and locked again.
                _lockState[i] = LockCycleState::LockedAndCounted;
            }
        }
    }

    if ( changed )
    {
        FileSystemManager::StoreParameterGroup( _NVDirectoryID, _counters, _counters.Scope );
    }

    if ( OperatingConditionManager::IsOperational() )
    {
        // Send whether we have the Mux or not.
        // This is in line with sending messages like ElectricalSystemStatus and EnergyStorageSystemStatus
        // and avoids issues with source expiry.
        NetworkService::Send( &_counters );
    }
}

bool ElectricalSystemCounters::HandleElectricalSystemCountersCommand( const AVX3Protocol::ElectricalSystemCountersParameterPairs& fields,
                                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    HandleSaveParameterGroupCommand( fields, ack,
                       // Validate:
                       []( const AVX3Protocol::ElectricalSystemCounters& newCounters )
                       {
                           const auto& counters = newCounters.ShoreChargingPlugLockCount;
                           return ( IsValid( newCounters.Scope ) ) &&
                                  std::all_of( std::begin( counters ), std::end( counters ),
                                               [] ( auto& counter ) { return counter.IsInRange(); } );
                       },
                       // Save:
                       []( const AVX3Protocol::ElectricalSystemCounters& newCounters )
                       {
                           // Update our working copy if the commanded Scope matches our current Scope.
                           // We allow commanding to any Scope to provide a means of invalidating stale data, but
                           // should only update the working copy if the scope matches.
                           if ( newCounters.Scope == _counters.Scope )
                           {
                                _counters = newCounters;
                           }
                           return FileSystemManager::StoreParameterGroup( _NVDirectoryID, newCounters, newCounters.Scope );
                       } );

    // We always send an Ack for a command
    return true;
}

HJTypes::ValidatedUInt16 ElectricalSystemCounters::ShoreChargingPlugLockCount( uint32_t inlet )
{
    if ( inlet < ChargeControllerManager::MaximumInletsPerChargeController )
    {
        return _counters.ShoreChargingPlugLockCount[inlet];
    }
    return HJTypes::ValidatedUInt16::NotFitted;
}

