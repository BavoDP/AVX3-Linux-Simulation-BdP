/// LCU Local Control Indicator Map for a LCU that maps functional indicators to hardware and calibration
///

// Includes
#include "LCULocalControlIndicatorMap.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/LCUmainCalibration.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJHAL/HAL.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;


PWMIndicatorMapping LCULocalControlIndicatorMap::_steeringLeftTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_steeringRightTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_bucketTopTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_bucketBottomTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_trackbarCentreMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_gearboxDriveMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_gearboxNeutralMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_gearboxBackflushMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_alarmMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping LCULocalControlIndicatorMap::_localActiveMap = { nullptr, 0, 0, 0 };
MultiplePWMIndicatorMapping LCULocalControlIndicatorMap::_lcdBacklightMap = { nullptr, 0, nullptr, nullptr };

ErrorNo LCULocalControlIndicatorMap::Status = ErrorNotInitialised;


void LCULocalControlIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_( LCUmainCalibration::Status != ErrorNotInitialised );

    // Steering left trackbar map
    {
        static const HWMap::PWMChannel SteeringLeftTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED5,
            HWMap::PWMChannel::PWMLED6,
            HWMap::PWMChannel::PWMLED7,
            HWMap::PWMChannel::PWMLED19
        };

        _steeringLeftTrackbarMap = { SteeringLeftTrackbarChannels,
                                     NUM_ELEMS( SteeringLeftTrackbarChannels ),
                                     LCUmainCalibration::LED5to7and19BalancedIlluminationMax,
                                     LCUmainCalibration::LED5to7and19BalancedIlluminationMin };
    }

    // Steering right trackbar map
    {
        static const HWMap::PWMChannel SteeringRightTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED13,
            HWMap::PWMChannel::PWMLED12,
            HWMap::PWMChannel::PWMLED11,
            HWMap::PWMChannel::PWMLED20
        };

        _steeringRightTrackbarMap = { SteeringRightTrackbarChannels,
                                      NUM_ELEMS( SteeringRightTrackbarChannels ),
                                      LCUmainCalibration::LED11to13and20BalancedIlluminationMax,
                                      LCUmainCalibration::LED11to13and20BalancedIlluminationMin };
    }

    // Bucket top trackbar map
    {
        static const HWMap::PWMChannel BucketTopTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED3,
            HWMap::PWMChannel::PWMLED2,
            HWMap::PWMChannel::PWMLED1
        };

        _bucketTopTrackbarMap = { BucketTopTrackbarChannels,
                                  NUM_ELEMS( BucketTopTrackbarChannels ),
                                  LCUmainCalibration::LED1to3BalancedIlluminationMax,
                                  LCUmainCalibration::LED1to3BalancedIlluminationMin };
    }

    // Bucket bottom trackbar map
    {
        static const HWMap::PWMChannel BucketBottomTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED8,
            HWMap::PWMChannel::PWMLED9,
            HWMap::PWMChannel::PWMLED10
        };

        _bucketBottomTrackbarMap = { BucketBottomTrackbarChannels,
                                     NUM_ELEMS( BucketBottomTrackbarChannels ),
                                     LCUmainCalibration::LED8to10BalancedIlluminationMax,
                                     LCUmainCalibration::LED8to10BalancedIlluminationMin };
    }

    // Trackbar center map
    {
        static const HWMap::PWMChannel TrackbarCentreChannels[] =
        {
            HWMap::PWMChannel::PWMLED4
        };

        _trackbarCentreMap = { TrackbarCentreChannels,
                               NUM_ELEMS( TrackbarCentreChannels ),
                               LCUmainCalibration::LED4BalancedIlluminationMax,
                               LCUmainCalibration::LED4BalancedIlluminationMin };
    }


    // Gearbox drive map
    {
        static const HWMap::PWMChannel GearboxDriveChannels[] =
        {
            HWMap::PWMChannel::PWMLED17
        };

        _gearboxDriveMap = { GearboxDriveChannels,
                             NUM_ELEMS( GearboxDriveChannels ),
                             LCUmainCalibration::LED17BalancedIlluminationMax,
                             LCUmainCalibration::LED17BalancedIlluminationMin };
    }

    // Gearbox neutral map
    {
        static const HWMap::PWMChannel GearboxNeutralChannels[] =
        {
            HWMap::PWMChannel::PWMLED16
        };

        _gearboxNeutralMap = { GearboxNeutralChannels,
                               NUM_ELEMS( GearboxNeutralChannels ),
                               LCUmainCalibration::LED16BalancedIlluminationMax,
                               LCUmainCalibration::LED16BalancedIlluminationMin };
    }

    // Gearbox backflush map
    {
        static const HWMap::PWMChannel GearboxBackflushChannels[] =
        {
            HWMap::PWMChannel::PWMLED15
        };

        _gearboxBackflushMap = { GearboxBackflushChannels,
                                 NUM_ELEMS( GearboxBackflushChannels ),
                                 LCUmainCalibration::LED15BalancedIlluminationMax,
                                 LCUmainCalibration::LED15BalancedIlluminationMin };
    }

    // Fault map
    {
        static const HWMap::PWMChannel alarmChannels[] =
        {
            HWMap::PWMChannel::PWMLED18
        };

        _alarmMap = { alarmChannels,
                      NUM_ELEMS( alarmChannels ),
                      LCUmainCalibration::LED18BalancedIlluminationMax,
                      LCUmainCalibration::LED18BalancedIlluminationMin };
    }

    // Local Active map
    {
        static const HWMap::PWMChannel localActiveChannels[] =
        {
            HWMap::PWMChannel::PWMLED14
        };

        _localActiveMap = { localActiveChannels,
                            NUM_ELEMS( localActiveChannels ),
                            LCUmainCalibration::LED14BalancedIlluminationMax,
                            LCUmainCalibration::LED14BalancedIlluminationMin };
    }

    // LCD Backlight Map
    {
        static const HWMap::PWMChannel LCDBacklightChannels[] =
        {
            HWMap::PWMChannel::PWMLCD_K1,
            HWMap::PWMChannel::PWMLCD_K2
        };

        constexpr uint32_t LCDBacklightChannelCount = NUM_ELEMS( LCDBacklightChannels );

        static uint16_t levelsMax[LCDBacklightChannelCount] =
        {
            (uint16_t)LCUmainCalibration::LCDK1BalancedIlluminationMax,
            (uint16_t)LCUmainCalibration::LCDK2BalancedIlluminationMax
        };

        static uint16_t levelsMin[LCDBacklightChannelCount] =
        {
            (uint16_t)LCUmainCalibration::LCDK1BalancedIlluminationMin,
            (uint16_t)LCUmainCalibration::LCDK2BalancedIlluminationMin,
        };

        _lcdBacklightMap = { LCDBacklightChannels, LCDBacklightChannelCount,
                             levelsMax, levelsMin };
    }

    Status = ErrorOK;
}
