/// Mapping for LCU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class LCULocalControlIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicatorMapping SteeringLeftTrackbarMap() { return _steeringLeftTrackbarMap; }
        static PWMIndicatorMapping SteeringRightTrackbarMap() { return _steeringRightTrackbarMap; }
        static PWMIndicatorMapping BucketTopTrackbarMap() { return _bucketTopTrackbarMap; }
        static PWMIndicatorMapping BucketBottomTrackbarMap() { return _bucketBottomTrackbarMap; }
        static PWMIndicatorMapping TrackbarCentreMap() { return _trackbarCentreMap; }

        static PWMIndicatorMapping GearboxDriveMap() { return _gearboxDriveMap; }
        static PWMIndicatorMapping GearboxNeutralMap() { return _gearboxNeutralMap; }
        static PWMIndicatorMapping GearboxBackflushMap() { return _gearboxBackflushMap; }

        static PWMIndicatorMapping LocalActiveMap() { return _localActiveMap; }
        static PWMIndicatorMapping AlarmMap() { return _alarmMap; }

        static MultiplePWMIndicatorMapping LCDBacklightMap() { return _lcdBacklightMap; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        LCULocalControlIndicatorMap() = delete;

        static PWMIndicatorMapping _steeringLeftTrackbarMap;
        static PWMIndicatorMapping _steeringRightTrackbarMap;
        static PWMIndicatorMapping _bucketTopTrackbarMap;
        static PWMIndicatorMapping _bucketBottomTrackbarMap;
        static PWMIndicatorMapping _trackbarCentreMap;

        static PWMIndicatorMapping _gearboxDriveMap;
        static PWMIndicatorMapping _gearboxNeutralMap;
        static PWMIndicatorMapping _gearboxBackflushMap;

        static PWMIndicatorMapping _alarmMap;
        static PWMIndicatorMapping _localActiveMap;

        static MultiplePWMIndicatorMapping _lcdBacklightMap;
    };

}
// namespace AVX3
