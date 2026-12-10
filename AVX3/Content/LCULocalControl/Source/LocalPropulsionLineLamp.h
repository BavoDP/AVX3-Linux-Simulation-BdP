/// Manages the Propulsion-Line Lamps corresponding to the state of the Propulsion-Line.
/// NOTE that for the LCULocalControl the state is all read from local classes - no external comms update these Lamps directly.
///
/// Indicators include:
///    Fault indicator
///    RequestingLocal indicator
///

#pragma once

// Includes
#include "Indicator.h"


// Types

namespace AVX3
{
    class LocalPropulsionLineLamp
    {
    public:
        /// Initialise the LocalPropulsionLineLamp with the Indicators that it will use
        ///
        static void Init( AdjustableIndicator& faultIndicator,
                          AdjustableIndicator& requestingLocalIndicator );

        /// Tick at the `_TickPeriod`
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

    private:
        // Private constructor as this is a static class
        LocalPropulsionLineLamp() = delete;

        // Keep this aligned with the Tick period on the Handler.
        // This is not actually used in this Lamp control but is included for consistency with the others...
        static constexpr uint32_t _TickPeriod = 100;

        static Indicator* _palarm;
        static Indicator* _prequestingLocal;

        static bool _alarmState;
        static bool _requestingLocalState;

        /// Handle Active and Inactive Indicator states
        static void TickBinary();

    };

}
