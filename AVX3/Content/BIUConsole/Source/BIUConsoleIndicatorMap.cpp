/// BIUConsoleIndicatorMap for a BIU that maps functional indicators to hardware and calibration
///

// Includes
#include "BIUConsoleIndicatorMap.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/BIUmainCalibration.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJHAL/HAL.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;


// Local data
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_onOffAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_rpmPlusAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_rpmMinusAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_steeringLeftAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_steeringRightAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_bucketTopAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_bucketBottomAvailableMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_gearboxInputAvailableMap = { nullptr, 0, nullptr, nullptr };
PWMIndicatorMapping BIUConsoleIndicatorMap::_steeringLeftTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping BIUConsoleIndicatorMap::_steeringRightTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping BIUConsoleIndicatorMap::_bucketTopTrackbarMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping BIUConsoleIndicatorMap::_bucketBottomTrackbarMap = { nullptr, 0, 0, 0 };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_requestingBackupMap = { nullptr, 0, nullptr, nullptr };
PWMIndicatorMapping BIUConsoleIndicatorMap::_trackbarCenterMap = { nullptr, 0, 0, 0 };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_faultMap = { nullptr, 0, nullptr, nullptr };
MultiplePWMIndicatorMapping BIUConsoleIndicatorMap::_inLocalMap = { nullptr, 0, nullptr, nullptr };
PWMIndicatorMapping BIUConsoleIndicatorMap::_gearboxDriveMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping BIUConsoleIndicatorMap::_gearboxNeutralMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping BIUConsoleIndicatorMap::_gearboxBackflushMap = { nullptr, 0, 0, 0 };

ErrorNo BIUConsoleIndicatorMap::Status = ErrorNotInitialised;


void BIUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_(BIUmainCalibration::Status != ErrorNotInitialised);

    // On Off available map
    {
        static const HWMap::PWMChannel OnOffAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN1_A,
            HWMap::PWMChannel::PWMLED_BTN1_B
        };

        constexpr uint32_t OnOffAvailableChannelCount = NUM_ELEMS( OnOffAvailableChannels );

        static uint16_t onOffLevelsMax[OnOffAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN1ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN1BBalancedIlluminationMax,
        };

        static uint16_t onOffLevelsMin[OnOffAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN1ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN1BBalancedIlluminationMin,
        };

        _onOffAvailableMap = { OnOffAvailableChannels,
                               OnOffAvailableChannelCount,
                               onOffLevelsMax,
                               onOffLevelsMin };
    }

    // RPM plus available map
    {
        static const HWMap::PWMChannel RPMPlusAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN2_A,
            HWMap::PWMChannel::PWMLED_BTN2_B
        };

        constexpr uint32_t RPMPlusAvailableChannelCount = NUM_ELEMS( RPMPlusAvailableChannels );

        static uint16_t rpmPlusLevelsMax[RPMPlusAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN2ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN2BBalancedIlluminationMax,
        };

        static uint16_t rpmPlusLevelsMin[RPMPlusAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN2ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN2BBalancedIlluminationMin,
        };

        _rpmPlusAvailableMap = { RPMPlusAvailableChannels,
                                 RPMPlusAvailableChannelCount,
                                 rpmPlusLevelsMax,
                                 rpmPlusLevelsMin };
    }

    // RPM minus available map
    {
        static const HWMap::PWMChannel RPMMinusAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN3_A,
            HWMap::PWMChannel::PWMLED_BTN3_B
        };

        constexpr uint32_t RPMMinusAvailableChannelCount = NUM_ELEMS( RPMMinusAvailableChannels );

        static uint16_t rpmMinusLevelsMax[RPMMinusAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN3ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN3BBalancedIlluminationMax,
        };

        static uint16_t rpmMinusLevelsMin[RPMMinusAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN3ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN3BBalancedIlluminationMin,
        };

        _rpmMinusAvailableMap = { RPMMinusAvailableChannels,
                                  RPMMinusAvailableChannelCount,
                                  rpmMinusLevelsMax,
                                  rpmMinusLevelsMin };
    }

    // Steering left available map
    {
        static const HWMap::PWMChannel SteeringLeftAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN4_A,
            HWMap::PWMChannel::PWMLED_BTN4_B
        };

        constexpr uint32_t SteeringLeftAvailableChannelCount = NUM_ELEMS( SteeringLeftAvailableChannels );

        static uint16_t steeringLeftAvailableLevelsMax[SteeringLeftAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN4ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN4BBalancedIlluminationMax,
        };

        static uint16_t steeringLeftAvailableLevelsMin[SteeringLeftAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN4ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN4BBalancedIlluminationMin,
        };

        _steeringLeftAvailableMap = { SteeringLeftAvailableChannels,
                                      SteeringLeftAvailableChannelCount,
                                      steeringLeftAvailableLevelsMax,
                                      steeringLeftAvailableLevelsMin };
    }

    // Steering right available map
    {
        static const HWMap::PWMChannel SteeringRightAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN5_A,
            HWMap::PWMChannel::PWMLED_BTN5_B
        };

        constexpr uint32_t SteeringRightAvailableChannelCount = NUM_ELEMS( SteeringRightAvailableChannels );

        static uint16_t steeringRightAvailableLevelsMax[SteeringRightAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN5ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN5BBalancedIlluminationMax,
        };

        static uint16_t steeringRightAvailableLevelsMin[SteeringRightAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN5ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN5BBalancedIlluminationMin,
        };

        _steeringRightAvailableMap = { SteeringRightAvailableChannels,
                                       SteeringRightAvailableChannelCount,
                                       steeringRightAvailableLevelsMax,
                                       steeringRightAvailableLevelsMin };
    }

    // Bucket top available map
    {
        static const HWMap::PWMChannel BucketTopAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN6_A,
            HWMap::PWMChannel::PWMLED_BTN6_B
        };

        constexpr uint32_t BucketTopAvailableChannelCount = NUM_ELEMS( BucketTopAvailableChannels );

        static uint16_t bucketTopLevelsMax[BucketTopAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN6ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN6BBalancedIlluminationMax,
        };

        static uint16_t bucketTopLevelsMin[BucketTopAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN6ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN6BBalancedIlluminationMin,
        };

        _bucketTopAvailableMap = { BucketTopAvailableChannels,
                                   BucketTopAvailableChannelCount,
                                   bucketTopLevelsMax,
                                   bucketTopLevelsMin };
    }

    // Bucket bottom available map
    {
        static const HWMap::PWMChannel BucketBottomAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN7_A,
            HWMap::PWMChannel::PWMLED_BTN7_B
        };

        constexpr uint32_t BucketBottomAvailableChannelCount = NUM_ELEMS( BucketBottomAvailableChannels );

        static uint16_t bucketBottomLevelsMax[BucketBottomAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN7ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN7BBalancedIlluminationMax,
        };

        static uint16_t bucketBottomLevelsMin[BucketBottomAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN7ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN7BBalancedIlluminationMin,
        };

        _bucketBottomAvailableMap = { BucketBottomAvailableChannels,
                                      BucketBottomAvailableChannelCount,
                                      bucketBottomLevelsMax,
                                      bucketBottomLevelsMin };
    }

    // Gearbox input available map
    {
        static const HWMap::PWMChannel GearboxInputAvailableChannels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN8_A,
            HWMap::PWMChannel::PWMLED_BTN8_B
        };

        constexpr uint32_t GearboxInputAvailableChannelCount = NUM_ELEMS( GearboxInputAvailableChannels );

        static uint16_t gearboxInputLevelsMax[GearboxInputAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN8ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::BTN8BBalancedIlluminationMax,
        };

        static uint16_t gearboxInputLevelsMin[GearboxInputAvailableChannelCount] =
        {
            (uint16_t)BIUmainCalibration::BTN8ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::BTN8BBalancedIlluminationMin,
        };

        _gearboxInputAvailableMap = { GearboxInputAvailableChannels,
                                      GearboxInputAvailableChannelCount,
                                      gearboxInputLevelsMax,
                                      gearboxInputLevelsMin };
    }

    // Steering left trackbar map
    {
        static const HWMap::PWMChannel SteeringLeftTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED_TRACKBAR1_1,
            HWMap::PWMChannel::PWMLED_TRACKBAR1_2,
            HWMap::PWMChannel::PWMLED_TRACKBAR1_3,
            HWMap::PWMChannel::PWMLED_TRACKBAR1_4
        };

        _steeringLeftTrackbarMap = { SteeringLeftTrackbarChannels,
                                     NUM_ELEMS(SteeringLeftTrackbarChannels),
                                     (uint16_t)BIUmainCalibration::TRACKBAR1BalancedIlluminationMax,
                                     (uint16_t)BIUmainCalibration::TRACKBAR1BalancedIlluminationMin };
    }

    // Steering right trackbar map
    {
        static const HWMap::PWMChannel SteeringRightTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED_TRACKBAR2_1,
            HWMap::PWMChannel::PWMLED_TRACKBAR2_2,
            HWMap::PWMChannel::PWMLED_TRACKBAR2_3,
            HWMap::PWMChannel::PWMLED_TRACKBAR2_4
        };

        _steeringRightTrackbarMap = { SteeringRightTrackbarChannels,
                                      NUM_ELEMS(SteeringRightTrackbarChannels),
                                      (uint16_t)BIUmainCalibration::TRACKBAR2BalancedIlluminationMax,
                                      (uint16_t)BIUmainCalibration::TRACKBAR2BalancedIlluminationMin };
    }

    // Bucket top trackbar map
    {
        static const HWMap::PWMChannel BucketTopTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED_TRACKBAR3_1,
            HWMap::PWMChannel::PWMLED_TRACKBAR3_2,
            HWMap::PWMChannel::PWMLED_TRACKBAR3_3
        };

        _bucketTopTrackbarMap = { BucketTopTrackbarChannels,
                                  NUM_ELEMS(BucketTopTrackbarChannels),
                                  (uint16_t)BIUmainCalibration::TRACKBAR3BalancedIlluminationMax,
                                  (uint16_t)BIUmainCalibration::TRACKBAR3BalancedIlluminationMin };
    }

        // Bucket bottom trackbar map
    {
        static const HWMap::PWMChannel BucketBottomTrackbarChannels[] =
        {
            HWMap::PWMChannel::PWMLED_TRACKBAR4_1,
            HWMap::PWMChannel::PWMLED_TRACKBAR4_2,
            HWMap::PWMChannel::PWMLED_TRACKBAR4_3
        };

        _bucketBottomTrackbarMap = { BucketBottomTrackbarChannels,
                                     NUM_ELEMS(BucketBottomTrackbarChannels),
                                     (uint16_t)BIUmainCalibration::TRACKBAR4BalancedIlluminationMax,
                                     (uint16_t)BIUmainCalibration::TRACKBAR4BalancedIlluminationMin };
    }

    // Requesting backup map
    {
        static const HWMap::PWMChannel RequestingBackupChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP1_A,
            HWMap::PWMChannel::PWMLED_LAMP1_B
        };

        constexpr uint32_t RequestingBackupChannelCount = NUM_ELEMS( RequestingBackupChannels );

        static uint16_t requestingBackupLevelsMax[RequestingBackupChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP1ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::LAMP1BBalancedIlluminationMax,
        };

        static uint16_t requestingBackupLevelsMin[RequestingBackupChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP1ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::LAMP1BBalancedIlluminationMin,
        };

        _requestingBackupMap = { RequestingBackupChannels,
                                 RequestingBackupChannelCount,
                                 requestingBackupLevelsMax,
                                 requestingBackupLevelsMin };
    }

    // Trackbar center map
    {
        static const HWMap::PWMChannel TrackbarCenterChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP2
        };

        _trackbarCenterMap = { TrackbarCenterChannels,
                               NUM_ELEMS(TrackbarCenterChannels),
                               (uint16_t)BIUmainCalibration::LAMP2BalancedIlluminationMax,
                               (uint16_t)BIUmainCalibration::LAMP2BalancedIlluminationMin };
    }

    // Fault map
    {
        static const HWMap::PWMChannel FaultChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP3_A,
            HWMap::PWMChannel::PWMLED_LAMP3_B
        };

        constexpr uint32_t FaultChannelCount = NUM_ELEMS( FaultChannels );

        static uint16_t faultLevelsMax[FaultChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP3ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::LAMP3BBalancedIlluminationMax,
        };

        static uint16_t faultLevelsMin[FaultChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP3ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::LAMP3BBalancedIlluminationMin,
        };

        _faultMap = { FaultChannels,
                      FaultChannelCount,
                      faultLevelsMax,
                      faultLevelsMin };
    }

    // In local map
    {
        static const HWMap::PWMChannel InLocalChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP4_A,
            HWMap::PWMChannel::PWMLED_LAMP4_B
        };

        constexpr uint32_t InLocalChannelCount = NUM_ELEMS( InLocalChannels );

        static uint16_t inLocalLevelsMax[InLocalChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP4ABalancedIlluminationMax,
            (uint16_t)BIUmainCalibration::LAMP4BBalancedIlluminationMax,
        };

        static uint16_t inLocalLevelsMin[InLocalChannelCount] =
        {
            (uint16_t)BIUmainCalibration::LAMP4ABalancedIlluminationMin,
            (uint16_t)BIUmainCalibration::LAMP4BBalancedIlluminationMin,
        };

        _inLocalMap = { InLocalChannels,
                        NUM_ELEMS(InLocalChannels),
                        inLocalLevelsMax,
                        inLocalLevelsMin };
    }

    // Gearbox drive map
    {
        static const HWMap::PWMChannel GearboxDriveChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP5
        };

        _gearboxDriveMap = { GearboxDriveChannels,
                             NUM_ELEMS(GearboxDriveChannels),
                             (uint16_t)BIUmainCalibration::LAMP5BalancedIlluminationMax,
                             (uint16_t)BIUmainCalibration::LAMP5BalancedIlluminationMin };
    }

    // Gearbox neutral map
    {
        static const HWMap::PWMChannel GearboxNeutralChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP6
        };

        _gearboxNeutralMap = { GearboxNeutralChannels,
                               NUM_ELEMS(GearboxNeutralChannels),
                               (uint16_t)BIUmainCalibration::LAMP6BalancedIlluminationMax,
                               (uint16_t)BIUmainCalibration::LAMP6BalancedIlluminationMin };
    }

    // Gearbox baackflush map
    {
        static const HWMap::PWMChannel GearboxBackflushChannels[] =
        {
            HWMap::PWMChannel::PWMLED_LAMP7
        };

        _gearboxBackflushMap = { GearboxBackflushChannels,
                                 NUM_ELEMS(GearboxBackflushChannels),
                                 (uint16_t)BIUmainCalibration::LAMP7BalancedIlluminationMax,
                                 (uint16_t)BIUmainCalibration::LAMP7BalancedIlluminationMin };
    }

    Status = ErrorOK;
}
