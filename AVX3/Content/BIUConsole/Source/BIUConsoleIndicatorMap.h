/// Mapping for BIU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"

#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class BIUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static MultiplePWMIndicatorMapping OnOffAvailableMap() { return _onOffAvailableMap; }
        static MultiplePWMIndicatorMapping RPMPlusAvailableMap() { return _rpmPlusAvailableMap; }
        static MultiplePWMIndicatorMapping RPMMinusAvailableMap() { return _rpmMinusAvailableMap; }
        static MultiplePWMIndicatorMapping SteeringLeftAvailableMap() { return _steeringLeftAvailableMap; }
        static MultiplePWMIndicatorMapping SteeringRightAvailableMap() { return _steeringRightAvailableMap; }
        static MultiplePWMIndicatorMapping BucketTopAvailableMap() { return _bucketTopAvailableMap; }
        static MultiplePWMIndicatorMapping BucketBottomAvailableMap() { return _bucketBottomAvailableMap; }
        static MultiplePWMIndicatorMapping GearboxInputAvailableMap() { return _gearboxInputAvailableMap; }
        static PWMIndicatorMapping SteeringLeftTrackbarMap() { return _steeringLeftTrackbarMap; }
        static PWMIndicatorMapping SteeringRightTrackbarMap() { return _steeringRightTrackbarMap; }
        static PWMIndicatorMapping BucketTopTrackbarMap() { return _bucketTopTrackbarMap; }
        static PWMIndicatorMapping BucketBottomTrackbarMap() { return _bucketBottomTrackbarMap; }
        static MultiplePWMIndicatorMapping RequestingBackupMap() { return _requestingBackupMap; }
        static PWMIndicatorMapping TrackbarCenterMap() { return _trackbarCenterMap; }
        static MultiplePWMIndicatorMapping FaultMap() { return _faultMap; }
        static MultiplePWMIndicatorMapping InLocalMap() { return _inLocalMap; }
        static PWMIndicatorMapping GearboxDriveMap() { return _gearboxDriveMap; }
        static PWMIndicatorMapping GearboxNeutralMap() { return _gearboxNeutralMap; }
        static PWMIndicatorMapping GearboxBackflushMap() { return _gearboxBackflushMap; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        BIUConsoleIndicatorMap() = delete;

        static MultiplePWMIndicatorMapping _onOffAvailableMap;
        static MultiplePWMIndicatorMapping _rpmPlusAvailableMap;
        static MultiplePWMIndicatorMapping _rpmMinusAvailableMap;
        static MultiplePWMIndicatorMapping _steeringLeftAvailableMap;
        static MultiplePWMIndicatorMapping _steeringRightAvailableMap;
        static MultiplePWMIndicatorMapping _bucketTopAvailableMap;
        static MultiplePWMIndicatorMapping _bucketBottomAvailableMap;
        static MultiplePWMIndicatorMapping _gearboxInputAvailableMap;
        static PWMIndicatorMapping _steeringLeftTrackbarMap;
        static PWMIndicatorMapping _steeringRightTrackbarMap;
        static PWMIndicatorMapping _bucketTopTrackbarMap;
        static PWMIndicatorMapping _bucketBottomTrackbarMap;
        static MultiplePWMIndicatorMapping _requestingBackupMap;
        static PWMIndicatorMapping _trackbarCenterMap;
        static MultiplePWMIndicatorMapping _faultMap;
        static MultiplePWMIndicatorMapping _inLocalMap;
        static PWMIndicatorMapping _gearboxDriveMap;
        static PWMIndicatorMapping _gearboxNeutralMap;
        static PWMIndicatorMapping _gearboxBackflushMap;

    };

}
// namespace AVX3
