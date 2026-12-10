/// Manages Alarm and/or Warning notification indicators
///

#pragma once

// Includes
#include "Indicator.h"
#include "OperatingConditionSTM.h"
#include "NotificationData.h"

#include "HamRTime/Collections/StaticMap.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"



// Types

namespace AVX3
{
class NotificationLamp
{
public:
    // The map is defined in the node app which needs Notification Lamp
    static const HamJet::RTE::Collections::StaticMap<HamJet::Types::AVX3Types::NotificationID, NotificationData::NotificationLevel> NotificationMap[];
    static const uint_fast8_t NotificationMapCount;

    /// Initialise the NotificationLamp with the Indicators that it will use for separate alarm and warning indicators
    ///
    static void Init( AdjustableIndicator& alarmIndicator,
                      AdjustableIndicator& warningIndicator );

    /// Initialise the NotificationLamp with the Indicators that it will use for units with a alarm indicator
    ///
    static void Init( AdjustableIndicator& alarmIndicator );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    /// Handle when an item in the RemoteNotificationList is updated
    ///
    /// @attribute Handler(RemoteNotificationListUpdated, Function)
    ///
    static void HandleRemoteNotificationListUpdated( HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    // Delete constructor and destructor as this is a static class
    NotificationLamp() = delete;
    ~NotificationLamp() = delete;

    static Indicator* _palarm;
    static Indicator* _pwarning;

    static bool _alarmState;
    static bool _warningState;

    /// Set the states of the fault notification lamp.
    ///
    static void SetFaultNotificationLamp( NotificationData::NotificationLevel level );

    /// Handle Active and Inactive Indicator states
    static void TickBinary();

};

}
// namespace AVX3