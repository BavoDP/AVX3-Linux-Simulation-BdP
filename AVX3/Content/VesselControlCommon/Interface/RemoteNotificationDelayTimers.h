/// Some of the Notifications in the RemoteNotificationControllerData require a per-Electrical System Scope, per-Alarm Expiry Timer.
/// Doing this using the normal approach of static maps of ExpiryTimers works, but does not allow much in the way of RAM optimisation.
/// Centralising these timers here allows us to reduce the RAM requirements without impacting functionality, primary due to alignment
/// and being able to choose a more RAM efficient Map structure.
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "AVX3SystemModel/SystemConstraints.h"

namespace AVX3
{
    class RemoteNotificationDelayTimers
    {
    public:
        /// To correctly populate the fitted scopes, we need to handle each time the SystemModel is updated.
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        // Timer accessors, one per Alarm:
        static HamJet::RTE::Timing::ExpiryTimer* AlarmBatteryControllerCommsDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        static HamJet::RTE::Timing::ExpiryTimer* AlarmElectricalControlSystemCommsDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        static HamJet::RTE::Timing::ExpiryTimer* AlarmLostElectricalSystemInterfaceDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        static HamJet::RTE::Timing::ExpiryTimer* AlarmLostElectricalSystemInterfaceRedundancyDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        static HamJet::RTE::Timing::ExpiryTimer* AlarmBatteryControllerRedundancyDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        static HamJet::RTE::Timing::ExpiryTimer* AlarmElectricalControlSystemRedundancyDelay( HamJet::Types::HJTypes::ElectricalSystemScope scope );

    private:
        struct Timers
        {
            HamJet::RTE::Timing::ExpiryTimer AlarmBatteryControllerCommsDelay;
            HamJet::RTE::Timing::ExpiryTimer AlarmElectricalControlSystemCommsDelay;
            HamJet::RTE::Timing::ExpiryTimer AlarmLostElectricalSystemInterfaceDelay;
            HamJet::RTE::Timing::ExpiryTimer AlarmLostElectricalSystemInterfaceRedundancyDelay;
            HamJet::RTE::Timing::ExpiryTimer AlarmBatteryControllerRedundancyDelay;
            HamJet::RTE::Timing::ExpiryTimer AlarmElectricalControlSystemRedundancyDelay;
        };

        // If we used an EnumMap we wouldn't need to pre-populate with the fitted scopes, so we could simply have a static function scope Map per Alarm.
        // That would be simpler, and is the approach that other Alarm definitions take, but we would need to allocate for a Count of 10,
        // to provide a unique location for each possible scope.
        // That solution, due to both the larger count and the inability to consolidate alignment, costs 44 bytes per Alarm, or 264 bytes total.
        // This solution, which only provides enough storage for the actual possible number of fitted scopes and reduces alignment losses by arranging
        // the timers in a single struct, only costs 60 bytes TOTAL (with 2 Electrical Systems).
        // If more timers, or more Electrical Systems are added, this trade-off may change, but for now it definitely seems worth it.
        using TimerMap = HamJet::RTE::Collections::UnorderedFlatMap<
            HamJet::Types::HJTypes::ElectricalSystemScope,
            Timers,
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems
        >;
        static TimerMap _timers;

    };
}
