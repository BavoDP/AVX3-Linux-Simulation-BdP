/// Mapping for CIU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"

#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class CIUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicatorMapping TakeControlAvailableMap() { return _takeControlAvailableMap; }
        static PWMIndicatorMapping InControlMap() { return _inControlMap; }
        static PWMIndicatorMapping LockedMap() { return _lockedMap; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        CIUConsoleIndicatorMap() = delete;

        static PWMIndicatorMapping _takeControlAvailableMap;
        static PWMIndicatorMapping _inControlMap;
        static PWMIndicatorMapping _lockedMap;

    };

}
// namespace AVX3
