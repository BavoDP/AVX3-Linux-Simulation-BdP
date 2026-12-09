/// SDUDisplay Status Reporter
///

#pragma once

#include "RateLimitedSender.h"
#include "DisplayButtonManager.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

namespace AVX3
{
class SDUDisplayStatusReporter
{
public:

    /// Send an SDUDisplay Status and Indicated Notification Messages at the SlowUpdateRate
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Handle ButtonAvailabilityChanged
    ///
    /// @attribute Handler(ButtonAvailabilityChanged, Function)
    ///
    static void HandleButtonAvailabilityChanged();

    /// Handle IndicatedNotificationChanged
    ///
    /// @attribute Handler(IndicatedNotificationChanged, Function)
    ///
    static void HandleIndicatedNotificationChanged();

    /// Handle MainAreaScreenChanged
    ///
    /// @attribute Handler(MainAreaScreenChanged, Function)
    ///
    static void HandleMainAreaScreenChanged();


private:
    /// Private constructor as this is a static class
    ///
    SDUDisplayStatusReporter();

    /// Send the status message every 1 second or on change
    ///
    static void SendStatus( bool changed );

    /// Send the status message every 1 second or on change
    ///
    static void SendIndicatedNotification( bool changed );

    static RateLimitedSender _statusSender;
    static RateLimitedSender _indicatedNotificationSender;
    static uint_fast8_t _notificationSequenceNumber;
    static constexpr uint_fast8_t _MaxNotificationSequenceNumber = HamJet::Protocols::AVX3Protocol::IndicatedNotification::MaxSequenceNumber;
};

}