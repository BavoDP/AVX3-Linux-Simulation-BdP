/// FFCUConsoleIndicatorMap for a FFCU that maps functional indicators to hardware and calibration
///

// Includes
#include "FFCUConsoleIndicatorMap.h"

#include "AVX3Calibration/xJUmainCalibration.h"
#include "AVX3Population/xJUmainPopulation.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJHAL/HAL.h"

#include "xJUCommon/Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Drivers;


PWMIndicator* FFCUConsoleIndicatorMap::_ppumpStationActiveIndicator;
PWMIndicator* FFCUConsoleIndicatorMap::_pjetfighterModeIndicator;

PWMIndicator* FFCUConsoleIndicatorMap::_pjetfighterAvailableIndicator;
PWMIndicator* FFCUConsoleIndicatorMap::_pthrottleIdleAvailableIndicator;

PWMIndicator* FFCUConsoleIndicatorMap::_palarmIndicator;

ErrorNo FFCUConsoleIndicatorMap::Status = ErrorNotInitialised;

void FFCUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_( (xJUmainCalibration::Status != ErrorNotInitialised) && (xJUmainPopulation::Status != ErrorNotInitialised) );

    // Pump Station Active
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_LOCK1,
            HWMap::PWMChannel::PWMLED_LOCK2
        };
        uint16_t maxLevels[] =
        {
            (uint16_t) xJUmainCalibration::LOCK1BalancedIlluminationMax,
            (uint16_t) xJUmainCalibration::LOCK2BalancedIlluminationMax,
        };
        uint16_t minLevels[] =
        {
            (uint16_t) xJUmainCalibration::LOCK1BalancedIlluminationMin,
            (uint16_t) xJUmainCalibration::LOCK2BalancedIlluminationMin,
        };

        MultiplePWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                            maxLevels, minLevels };
        static PWMIndicator indicator{ map.pPWMChannels, map.PWMChannelCount,
                                       map.pCalibratedLevelsMax, map.pCalibratedLevelsMin };
        _ppumpStationActiveIndicator = &indicator;
    }
    // JETfighter Mode
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_IN_CTRL,
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t)xJUmainCalibration::CTRLBalancedIlluminationMax,
                                    (uint16_t)xJUmainCalibration::CTRLBalancedIlluminationMin };
        static PWMIndicator indicator{ map.pPWMChannels, map.PWMChannelCount,
                                       map.CalibratedLevelMax, map.CalibratedLevelMin };
        _pjetfighterModeIndicator = &indicator;
    }

    // JETfighter Available
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN_TC
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t) xJUmainCalibration::BTNTCBalancedIlluminationMax,
                                    (uint16_t) xJUmainCalibration::BTNTCBalancedIlluminationMin };
        static PWMIndicator indicator{ map.pPWMChannels, map.PWMChannelCount,
                                       map.CalibratedLevelMax, map.CalibratedLevelMin };
        _pjetfighterAvailableIndicator = &indicator;
    }
    // Throttle Idle Available
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN_VA
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t)xJUmainCalibration::BTNVABalancedIlluminationMax,
                                    (uint16_t)xJUmainCalibration::BTNVABalancedIlluminationMin };
        static PWMIndicator indicator{ map.pPWMChannels, map.PWMChannelCount,
                                       map.CalibratedLevelMax, map.CalibratedLevelMin };
        _pthrottleIdleAvailableIndicator = &indicator;
    }

    // Alarm
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_AL
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t)xJUmainCalibration::WarningBalancedIlluminationMax,
                                    (uint16_t)xJUmainCalibration::WarningBalancedIlluminationMin };
        static PWMIndicator indicator{ map.pPWMChannels, map.PWMChannelCount,
                                       map.CalibratedLevelMax, map.CalibratedLevelMin };
        _palarmIndicator = &indicator;
    }

    Status = ErrorOK;
}
