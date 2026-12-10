/// ControlSync Manager for the Propulsion Controller.
///
/// Sends PropulsionControlSync messages to synchronise transmission of all relevant Inputs, Demands, Outputs and Feedbacks
/// required for Propulsion Control.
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

        /// Send the next PropulsionControlSync *IF* we are Operational AND Leading.
        ///
        /// We will only synchronise to the Vessel Controller's Demand/Output Sync, and we only send the
        /// PropulsionControlSync every 100 ms. Anything that needs the Input/Feedback Sync will still
        /// be triggered by the ControlSyncClient at the 50 ms period after the Demand Sync.
        ///
        /// @attribute Handler(SyncDemandAndOutput, Function)
        ///
        static void SendControlSyncMessage();

    private:
        // Private, deleted constructor and destructor as this is a static class
        ControlSyncManager() = delete;
        ~ControlSyncManager() = delete;

    };

}
// namespace AVX3
