/// Mapping for FFCU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"
#include "PWMIndicator.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class FFCUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicator& PumpStationActiveIndicator() { return *_ppumpStationActiveIndicator; }
        static PWMIndicator& JETfighterModeIndicator() { return *_pjetfighterModeIndicator; }

        static PWMIndicator& JETfighterAvailableIndicator() { return *_pjetfighterAvailableIndicator; }
        static PWMIndicator& ThrottleIdleAvailableIndicator() { return *_pthrottleIdleAvailableIndicator; }

        static PWMIndicator& AlarmIndicator() { return *_palarmIndicator; }

        static ErrorNo Status;

    private:
        // Private / Deleted constructor as this is a static class
        FFCUConsoleIndicatorMap() = delete;
        virtual ~FFCUConsoleIndicatorMap() = delete;

        static PWMIndicator* _ppumpStationActiveIndicator;
        static PWMIndicator* _pjetfighterModeIndicator;

        static PWMIndicator* _pjetfighterAvailableIndicator;
        static PWMIndicator* _pthrottleIdleAvailableIndicator;

        static PWMIndicator* _palarmIndicator;

    };

}
// namespace AVX3
