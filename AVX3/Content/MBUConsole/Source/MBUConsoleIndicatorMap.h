/// Mapping for MBU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"

#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class MBUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicatorMapping TakeControlAvailableMap() { return _takeControlAvailableMap; }
        static PWMIndicatorMapping InControlMap() { return _inControlMap; }
        static PWMIndicatorMapping LockedMap() { return _lockedMap; }

        static PWMIndicatorMapping VirtualAnchorAvailableMap() { return _virtualAnchorAvailableMap; }
        static PWMIndicatorMapping StationKeepingAvailableMap() { return _stationKeepingAvailableMap; }
        static PWMIndicatorMapping GainMinusAvailableMap() { return _gainMinusAvailableMap; }
        static PWMIndicatorMapping GainPlusAvailableMap() { return _gainPlusAvailableMap; }
        static PWMIndicatorMapping VirtualAnchorActiveMap() { return _virtualAnchorActiveMap; }
        static PWMIndicatorMapping StationKeepingActiveMap() { return _stationKeepingActiveMap; }
        static PWMIndicatorMapping VesselMap() { return _vesselMap; }
        static PWMIndicatorMapping HoldActiveMap() { return _holdActiveMap; }
        static PWMIndicatorMapping AlarmMap() { return _alarmMap; }
        static PWMIndicatorMapping WarningMap() { return _warningMap; }
        static PWMIndicatorMapping TextMap() { return _textMap; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        MBUConsoleIndicatorMap() = delete;

        static PWMIndicatorMapping _takeControlAvailableMap;
        static PWMIndicatorMapping _inControlMap;
        static PWMIndicatorMapping _lockedMap;

        static PWMIndicatorMapping _virtualAnchorAvailableMap;
        static PWMIndicatorMapping _stationKeepingAvailableMap;
        static PWMIndicatorMapping _virtualAnchorActiveMap;
        static PWMIndicatorMapping _gainMinusAvailableMap;
        static PWMIndicatorMapping _gainPlusAvailableMap;
        static PWMIndicatorMapping _stationKeepingActiveMap;
        static PWMIndicatorMapping _vesselMap;
        static PWMIndicatorMapping _holdActiveMap;
        static PWMIndicatorMapping _alarmMap;
        static PWMIndicatorMapping _warningMap;
        static PWMIndicatorMapping _textMap;

    };

}
// namespace AVX3
