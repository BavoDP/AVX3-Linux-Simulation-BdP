/// Static class to watch for Expiry of Display sources.
/// Must be Initialised AFTER the SystemModel
///
/// Used to Reset the node app if buttons dissapear.
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3SystemModel/Layout/DisplayController.h"

// Defines

// Types

namespace AVX3
{
class DisplayExpiryWatcher
{
public:
    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Count down the grace period
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();

    /// Handle DisplayButtonInputsUpdated function
    ///
    /// @attribute Handler(DisplayButtonInputsUpdated, Function)
    ///
    static void HandleDisplayButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::DisplayController& displayController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Inform the DisplayExpiryWatcher if we believe that the SDU consoles is rebooting and that we
    /// should not expect to see messages from the Display buttons
    ///
    static void RebootingForProgramming( bool rebootings );

private:
    // Private constructor as this is a static class
    DisplayExpiryWatcher();
    ~DisplayExpiryWatcher();

    /// Reset due to expiry. If the reason is serious enough, it can reset to service mode directly
    /// otherwise it will just reset and allow the monitor to decide whether to restart it.
    /// Will have no effect if the Wifi is on (or turning on).
    ///
    static void ResetIfWifiIsOff( bool toServiceMode );

    /// Check that the System-Model has a Local Display Controller and the watched button
    /// sources created
    ///
    static bool WatchedSourcesExist();

    /// The number of Ticks the DisplayExpiryWatcher will allow after Init is called
    /// before it will reset when not seeing DisplayController button inputs being updated
    /// This is set to 5 seconds under normal conditions or 20 if we think the SDU consoles
    /// are being rebooted for external programming
    /// The 20 seconds is set to match the timeout used by the SDUDisplay
    ///
    static const uint32_t _GracePeriod = 5;
    static const uint32_t _ProgrammingRebootGracePeriod = 20;
    static bool _rebootingForProgramming;

    /// The amount of grace period remaining. As soon as the first DisplayController
    /// update happens this will be set to zero.
    static uint32_t _initialGraceRemaining;

};
}
// namespace AVX3

// Global data

// Macros

// Functions
