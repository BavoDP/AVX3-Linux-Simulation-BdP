/// ControlSyncManager
///
/// Sends ControlSync messages to request an instant transmission of all
/// relevant Inputs, Demands, Outputs and Feedbacks required for vessel
/// control. When this is active it forces these messages to be sent at a
/// higher rate, decreasing control
/// latency.
///

#pragma once

// Includes
#include <stdint.h>


// Types

namespace AVX3
{
class ControlSyncManager
{
public:
    /// Tick the ControlSyncManager - NOTE: On the MAIN TICK!
    ///
    /// @attribute Handler(MainTick, 50)
    static void Tick();

private:
    /// Private constructor as this is a static class
    ControlSyncManager();

    static void SendControlSyncMessage();

};

}
// namespace AVX3
