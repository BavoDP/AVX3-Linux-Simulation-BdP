/// Mapping for SDU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"

#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class SDUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicatorMapping NavUpAvailableMap() { return _navUpAvailableMap; }
        static PWMIndicatorMapping NavSelectAvailableMap() { return _navSelectAvailableMap; }
        static PWMIndicatorMapping NavDownAvailableMap() { return _navDownAvailableMap; }

        static PWMIndicatorMapping Softkey1AvailableMap() { return _softkey1AvailableMap; }
        static PWMIndicatorMapping Softkey2AvailableMap() { return _softkey2AvailableMap; }
        static PWMIndicatorMapping Softkey3AvailableMap() { return _softkey3AvailableMap; }
        static PWMIndicatorMapping Softkey4AvailableMap() { return _softkey4AvailableMap; }
        static PWMIndicatorMapping Softkey5AvailableMap() { return _softkey5AvailableMap; }

        static PWMIndicatorMapping AlarmMap() { return _alarmMap; }

        static PWMIndicatorMapping AckInputAvailableMap() { return _ackInputAvailableMap; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        SDUConsoleIndicatorMap() = delete;

        static PWMIndicatorMapping _navUpAvailableMap;
        static PWMIndicatorMapping _navSelectAvailableMap;
        static PWMIndicatorMapping _navDownAvailableMap;

        static PWMIndicatorMapping _softkey1AvailableMap;
        static PWMIndicatorMapping _softkey2AvailableMap;
        static PWMIndicatorMapping _softkey3AvailableMap;
        static PWMIndicatorMapping _softkey4AvailableMap;
        static PWMIndicatorMapping _softkey5AvailableMap;

        static PWMIndicatorMapping _alarmMap;

        static PWMIndicatorMapping _ackInputAvailableMap;

    };

}
// namespace AVX3
