/// Some of the Notifications in the RemoteNotificationControllerData require a per-Electrical System Scope, per-Alarm Expiry Timer.
/// Doing this using the normal approach of maps of ExpiryTimers works, but does not allow much in the way of RAM optimisation.
/// Centralising these timers here allows us to reduce the RAM requirements without impacting functionality, primary due to alignment
/// and being able to choose a more RAM efficient Map structure.
///

#include "RemoteNotificationDelayTimers.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using AVX3::RemoteNotificationDelayTimers;
using HamJet::RTE::Timing::ExpiryTimer;
using HamJet::Types::HJTypes::ElectricalSystemScope;
using HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup;

RemoteNotificationDelayTimers::TimerMap RemoteNotificationDelayTimers::_timers;

void RemoteNotificationDelayTimers::HandleSystemModelUpdated()
{
    _timers.Clear();
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        _timers.InsertOrAssign( scope, {} );
    }
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmBatteryControllerCommsDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmBatteryControllerCommsDelay : nullptr;
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmElectricalControlSystemCommsDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmElectricalControlSystemCommsDelay : nullptr;
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmLostElectricalSystemInterfaceDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmLostElectricalSystemInterfaceDelay : nullptr;
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmLostElectricalSystemInterfaceRedundancyDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmLostElectricalSystemInterfaceRedundancyDelay : nullptr;
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmBatteryControllerRedundancyDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmBatteryControllerRedundancyDelay : nullptr;
}

ExpiryTimer* RemoteNotificationDelayTimers::AlarmElectricalControlSystemRedundancyDelay( ElectricalSystemScope scope )
{
    auto* ptimers = _timers.At( scope );
    return ptimers != nullptr ? &ptimers->AlarmElectricalControlSystemRedundancyDelay : nullptr;
}
