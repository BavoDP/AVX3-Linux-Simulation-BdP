/// xJUConsoleIndicatorMap for an xJU that maps functional indicators to hardware and calibration
///

// Includes
#include "xJUCommon/xJUConsoleIndicatorMap.h"

#include "AVX3Calibration/xJUmainCalibration.h"
#include "AVX3Population/xJUmainPopulation.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJHAL/HAL.h"

#include "xJUCommon/Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Drivers;


// Local data
namespace
{
    PWMIndicator _dummyIndicator;
}

PWMIndicator* xJUConsoleIndicatorMap::_pinControlIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_plockedIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_ptakeControlAvailableIndicator;

PWMIndicator* xJUConsoleIndicatorMap::_pvaAvailableIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_pskAvailableIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_pvaActiveIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_pskActiveIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_pvesselIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_ptextIndicator = &_dummyIndicator;
PWMIndicator* xJUConsoleIndicatorMap::_palarmIndicator;

ErrorNo xJUConsoleIndicatorMap::Status = ErrorNotInitialised;


void xJUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_( (xJUmainCalibration::Status != ErrorNotInitialised) && (xJUmainPopulation::Status != ErrorNotInitialised) );

    // Take Control Available
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_BTN_TC
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t)xJUmainCalibration::BTNTCBalancedIlluminationMax,
                                    (uint16_t)xJUmainCalibration::BTNTCBalancedIlluminationMin };
        static PWMIndicator takeControlAvailableIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                           map.CalibratedLevelMax, map.CalibratedLevelMin };
        _ptakeControlAvailableIndicator = &takeControlAvailableIndicator;
    }
    // In Control
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_IN_CTRL,
        };
        PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                    (uint16_t)xJUmainCalibration::CTRLBalancedIlluminationMax,
                                    (uint16_t)xJUmainCalibration::CTRLBalancedIlluminationMin };
        static PWMIndicator inControlIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                map.CalibratedLevelMax, map.CalibratedLevelMin };
        _pinControlIndicator = &inControlIndicator;
    }
    // Locked
    {
        HWMap::PWMChannel channels[] =
        {
            HWMap::PWMChannel::PWMLED_LOCK1,
            HWMap::PWMChannel::PWMLED_LOCK2
        };
        uint16_t maxLevels[] =
        {
            (uint16_t)xJUmainCalibration::LOCK1BalancedIlluminationMax,
            (uint16_t)xJUmainCalibration::LOCK2BalancedIlluminationMax,
        };
        uint16_t minLevels[] =
        {
            (uint16_t)xJUmainCalibration::LOCK1BalancedIlluminationMin,
            (uint16_t)xJUmainCalibration::LOCK2BalancedIlluminationMin,
        };

        MultiplePWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                            maxLevels, minLevels };
        static PWMIndicator lockedIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                             map.pCalibratedLevelsMax, map.pCalibratedLevelsMin };
        _plockedIndicator = &lockedIndicator;
    }

    // Advanced Controls Lamp Indicators
    // Only initialise the Advanced Controls Lamps if there are any Advanced Controls Inputs fitted.
    // This means that even on a vessel with Advanced Controls, an SJU without any JETanchor buttons fitted will never illuminate the lamp!
    // This requirement is brought to you by a casual mention during a conversation with Mike Van Ee...
    if ( xJUmainPopulation::BTNSKFitted || xJUmainPopulation::BTNVAFitted )
    {
        // NOTE that if EITHER the SK OR the VA Button is fitted, we make ALL of the Indicators 'cos that's what AdvancedControlsLamp expects...

        // Virtual Anchor Available
        {
            HWMap::PWMChannel channels[] =
            {
                HWMap::PWMChannel::PWMLED_BTN_VA,
            };
            PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                        (uint16_t)xJUmainCalibration::BTNVABalancedIlluminationMax,
                                        (uint16_t)xJUmainCalibration::BTNVABalancedIlluminationMin };
            static PWMIndicator vaAvailableIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                      map.CalibratedLevelMax, map.CalibratedLevelMin };
            _pvaAvailableIndicator = &vaAvailableIndicator;
        }
        // Virtual Anchor Active
        {
            HWMap::PWMChannel channels[] =
            {
                HWMap::PWMChannel::PWMLED_VA
            };
            PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                        (uint16_t)xJUmainCalibration::VABalancedIlluminationMax,
                                        (uint16_t)xJUmainCalibration::VABalancedIlluminationMin };
            static PWMIndicator vaActiveIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                   map.CalibratedLevelMax, map.CalibratedLevelMin };
            _pvaActiveIndicator = &vaActiveIndicator;
        }
        // Station Keeping Available
        {
            HWMap::PWMChannel channels[] =
            {
                HWMap::PWMChannel::PWMLED_BTN_SK
            };
            PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                        (uint16_t)xJUmainCalibration::BTNSKBalancedIlluminationMax,
                                        (uint16_t)xJUmainCalibration::BTNSKBalancedIlluminationMin };
            static PWMIndicator skAvailableIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                      map.CalibratedLevelMax, map.CalibratedLevelMin };
            _pskAvailableIndicator = &skAvailableIndicator;
        }
        // Station Keeping Active
        {
            HWMap::PWMChannel channels[] =
            {
                HWMap::PWMChannel::PWMLED_SK
            };
            PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                        (uint16_t)xJUmainCalibration::SKBalancedIlluminationMax,
                                        (uint16_t)xJUmainCalibration::SKBalancedIlluminationMin };
            static PWMIndicator skActiveIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                   map.CalibratedLevelMax, map.CalibratedLevelMin };
            _pskActiveIndicator = &skActiveIndicator;
        }
        // Vessel
        {
            HWMap::PWMChannel channels[] =
            {
                HWMap::PWMChannel::PWMLED_BOAT
            };
            PWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                        (uint16_t)xJUmainCalibration::JETanchorBalancedIlluminationMax,
                                        (uint16_t)xJUmainCalibration::JETanchorBalancedIlluminationMin };
            static PWMIndicator vesselIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                                 map.CalibratedLevelMax, map.CalibratedLevelMin };
            _pvesselIndicator = &vesselIndicator;
        }
        // Text
        {
            HWMap::PWMChannel channels[] =
            {
                // 'TEXT1' is the little picture of a book
                HWMap::PWMChannel::PWMLED_TEXT1,
                // 'TEXT2' is the "Do Not Leave Unattended" words
                HWMap::PWMChannel::PWMLED_TEXT2
            };
            uint16_t maxLevels[] =
            {
                (uint16_t)xJUmainCalibration::Indication1BalancedIlluminationMax,
                (uint16_t)xJUmainCalibration::Indication2BalancedIlluminationMax,
            };
            uint16_t minLevels[] =
            {
                (uint16_t)xJUmainCalibration::Indication1BalancedIlluminationMin,
                (uint16_t)xJUmainCalibration::Indication2BalancedIlluminationMin,
            };
            MultiplePWMIndicatorMapping map = { channels, NUM_ELEMS( channels ),
                                                maxLevels, minLevels };
            static PWMIndicator textIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                               map.pCalibratedLevelsMax, map.pCalibratedLevelsMin };
            _ptextIndicator = &textIndicator;
        }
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
        static PWMIndicator alarmIndicator{ map.pPWMChannels, map.PWMChannelCount,
                                            map.CalibratedLevelMax, map.CalibratedLevelMin };
        _palarmIndicator = &alarmIndicator;
    }

    Status = ErrorOK;
}
