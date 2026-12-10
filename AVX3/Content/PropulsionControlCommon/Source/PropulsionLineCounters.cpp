/// A class for tracking persistent counters related to the Propulsion Line.
///
#include "PropulsionLineCounters.h"

#include "HydraulicPowerManager.h"
#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "CommonCommandHandler.h"
#include "PropulsionControlParameters.h"
#include "Utilities.h"

#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::DataAccess;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;

using HamJet::DataAccess::FileSystemManager;
using HamJet::Data::Utilities::AddWithWrap;


namespace
{
    // PENDING - Putting it in PersistentVariables means it will be erased as part of unit replacement etc.,
    // which is what we want I think. Is there any argument for defining a new "Counters" directory?
    constexpr auto _NVDirectoryID = (File::DirectoryID)AVX3Types::DirectoryID::PersistentVariables;
}

void PropulsionLineCounters::HandleNewParametersLoaded()
{
    if ( Utilities::ElectricMachineIsFitted( PropulsionControlParameters::PropulsionType() ) )
    {
        // Configured to enable propulsion-line counters
        // Initialise ourself if we haven't already done so
        if ( !_counters.has_value() )
        {
            // Initialise to zero. This will be overwritten on load if we have saved counters already in NV
            // - otherwise zero is the place we want to start from
            _counters.emplace( AVX3Protocol::PropulsionLineCounters{ HamJet::Data::Utilities::Zero<HJTypes::TimeIntervalTremendouslyHighLong> } );
            FileSystemManager::LoadParameterGroup( _NVDirectoryID, _counters.value() );
        }
    }
    else
    {
        // Not configured to enable propulsion-line counters
        // De-initialise ourself
        _counters = {};
    }
}

void PropulsionLineCounters::Tick()
{
    if ( !_counters.has_value() )
    {
        // Feature not configured
        return;
    }

    // Using Hydraulic PowerIsPresent as a proxy for the jet being operational.
    // This works better than shaft engagement, as that only works if a gearbox is fitted (or for hybrid).
    // An alternative would be to use JetShaftRPM directly here
    // Note that HydraulicPowerIsPresent returns false when not operational, so we won't account for runtime
    // during jet setup, but that should be negligible.
    const bool jetIsOperational = HydraulicPowerManager::HydraulicPowerIsPresent();
    auto& counters = _counters.value();

    if ( jetIsOperational )
    {
        // Increment the operating time by 1s, as we assume that is the tick period!
        static_assert( TickPeriod == 1000 );
        counters.JetOperatingTime = AddWithWrap( counters.JetOperatingTime, HJTypes::TimeIntervalTremendouslyHighLong::FromConstant( 1 ) );

        if ( ( counters.JetOperatingTime % _FlushTimeSeconds ) == 0 )
        {
            FileSystemManager::StoreParameterGroup( _NVDirectoryID, counters );
        }
    }
    else if ( _wasEngaged )
    {
        // We just disengaged - save the counters so we don't lose the runtime if we lose power while disengaged.
        FileSystemManager::StoreParameterGroup( _NVDirectoryID, counters );
    }
    else
    {
        // No action needed
    }

    if ( OperatingConditionManager::IsOperational() && LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
    {
        NetworkService::Send( &counters );
        // We also need to loop-back, because we track this source for synchronisation,
        // and if we don't loop-back we get source functionality faults
        static_assert( NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionLineCounters, AVX3Protocol::PropulsionLineCounters::MaxEncodedSize),
                       "Loop-back not supported for PropulsionCounters!" );
        (void)NetworkService::Loopback( counters );
    }

    _wasEngaged = jetIsOperational;
}


bool PropulsionLineCounters::HandlePropulsionLineCountersCommand( const AVX3Protocol::PropulsionLineCountersParameterPairs& fields,
                                                                   NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // We allow commanding even if not configured to enable counters - this
    // is so we can always clear a counters record if the unit is moved.
    HandleSaveParameterGroupCommand( fields, ack,
                       // Validate:
                       []( const AVX3Protocol::PropulsionLineCounters& newCounters )
                       {
                           return newCounters.JetOperatingTime.IsInRange();
                       },
                       // Save:
                       []( const AVX3Protocol::PropulsionLineCounters& newCounters )
                       {
                           // Update our working copy - if it was set up
                           if ( _counters.has_value() )
                           {
                                _counters = newCounters;
                           }
                           return FileSystemManager::StoreParameterGroup( _NVDirectoryID, newCounters );
                       } );
    // This is a command - we always send an Ack!
    return true;
}

void PropulsionLineCounters::HandleJetOperatingTimeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( !_counters.has_value() || !eventFlags.LatchedSourceUpdated || LeadershipManager::IsLeadingMainOrLocalGroup() )
    {
        // Only care about updates, and don't do anything if we're leading -
        // in that case any update is from ourselves.
        return;
    }
    const auto peerValue = propulsionLine.JetOperatingTime().Value( HJTypes::TimeIntervalTremendouslyHighLong::Error );

    auto& counters = _counters.value();
    if ( IsInRange( peerValue ) && peerValue > counters.JetOperatingTime )
    {
        counters.JetOperatingTime = peerValue;
        FileSystemManager::StoreParameterGroup( _NVDirectoryID, counters );
    }
}

