/// CIUConsoleIndicatorMap for a CIU that maps functional indicators to hardware and calibration
///

// Includes
#include "CIUConsoleIndicatorMap.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/CIUmainCalibration.h"

#include "HJDataUtilities/DataHelpers.h"


using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;


// Local data
PWMIndicatorMapping CIUConsoleIndicatorMap::_takeControlAvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping CIUConsoleIndicatorMap::_inControlMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping CIUConsoleIndicatorMap::_lockedMap = { nullptr, 0, 0, 0 };

ErrorNo CIUConsoleIndicatorMap::Status = ErrorNotInitialised;


void CIUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_(CIUmainCalibration::Status != ErrorNotInitialised);

    // Take control available map
    static const HWMap::PWMChannel takeControlAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN1,
        HWMap::PWMChannel::PWMLED_BTN2
    };

    _takeControlAvailableMap = { takeControlAvailableChannels,
                                 NUM_ELEMS(takeControlAvailableChannels),
                                 (uint16_t)CIUmainCalibration::BTNBalancedIlluminationMax,
                                 (uint16_t)CIUmainCalibration::BTNBalancedIlluminationMin };

    // In control map
    static const HWMap::PWMChannel inControlChannels[] =
    {
        HWMap::PWMChannel::PWMLED_CTRL3,
        HWMap::PWMChannel::PWMLED_CTRL4
    };

    _inControlMap = { inControlChannels,
                      NUM_ELEMS(inControlChannels),
                      (uint16_t)CIUmainCalibration::CTRLBalancedIlluminationMax,
                      (uint16_t)CIUmainCalibration::CTRLBalancedIlluminationMin };

    // Locked map
    static const HWMap::PWMChannel lockedChannels[] =
    {
        HWMap::PWMChannel::PWMLED_LOCK1,
        HWMap::PWMChannel::PWMLED_LOCK2,
        HWMap::PWMChannel::PWMLED_LOCK3
    };

    _lockedMap = { lockedChannels,
                   NUM_ELEMS(lockedChannels),
                   (uint16_t)CIUmainCalibration::LOCKBalancedIlluminationMax,
                   (uint16_t)CIUmainCalibration::LOCKBalancedIlluminationMin };

    Status = ErrorOK;
}
