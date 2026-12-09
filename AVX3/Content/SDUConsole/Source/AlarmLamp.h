/// Manages the Alarm Indicators: The actual Alarm indicator and the "Alarm Ack Or Silence" button availability
///
/// Consists of two adjustable indicators.
///

#pragma once

// Includes
#include "Indicator.h"


namespace AVX3
{
// Types
class AlarmLamp
{
public:
    /// Initialise the Alarm Lamp with the indicators for the Alarm and for the availability of the "Alarm Ack Or Silence" button
    ///
    static void Init( AdjustableIndicator& alarmIndicator,
                      AdjustableIndicator& ackAvailabilityIndicator );

    /// Set whether the AlarmAckOrSilence button is available
    ///
    static void SetAlarmAckOrSilenceAvailable( bool available ) { _alarmAckOrSilenceIsAvailable = available; }

    /// Set whether the alarm lamp is active
    ///
    static void SetAlarmActive( bool active ) { _alarmIsActive = active; }

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

private:
    // private constructor as this is a static class
    AlarmLamp();

    static Indicator* _palarmIndicator;
    static Indicator* _palarmAckOrSilenceAvailabilityIndicator;

    static bool _alarmIsActive;
    static bool _alarmAckOrSilenceIsAvailable;

    /// Handle Active and Inactive Indicator states
    static void TickBinary();
};

}
// namespace AVX3
