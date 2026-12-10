/// SDUConsoleIndicatorMap for a SDU that maps functional indicators to hardware and calibration
///

// Includes
#include "SDUConsoleIndicatorMap.h"

#include "AVX3Calibration/SDUmainCalibration.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;


// Local data
PWMIndicatorMapping SDUConsoleIndicatorMap::_navUpAvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_navSelectAvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_navDownAvailableMap = { nullptr, 0, 0, 0 };

PWMIndicatorMapping SDUConsoleIndicatorMap::_softkey1AvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_softkey2AvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_softkey3AvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_softkey4AvailableMap = { nullptr, 0, 0, 0 };
PWMIndicatorMapping SDUConsoleIndicatorMap::_softkey5AvailableMap = { nullptr, 0, 0, 0 };

PWMIndicatorMapping SDUConsoleIndicatorMap::_alarmMap = { nullptr, 0, 0, 0 };

PWMIndicatorMapping SDUConsoleIndicatorMap::_ackInputAvailableMap = { nullptr, 0, 0, 0 };

ErrorNo SDUConsoleIndicatorMap::Status = ErrorNotInitialised;


void SDUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_(SDUmainCalibration::Status != ErrorNotInitialised);

    // Nav up available map
    static const HWMap::PWMChannel navUpAvailableChannels[]  =
    {
        HWMap::PWMChannel::PWMLED_BTN9
    };

    _navUpAvailableMap = { navUpAvailableChannels,
                           NUM_ELEMS(navUpAvailableChannels),
                           (uint16_t)SDUmainCalibration::BTN9BalancedIlluminationMax, 
                           (uint16_t)SDUmainCalibration::BTN9BalancedIlluminationMin };

    // Nav select available map
    static const HWMap::PWMChannel navSelectAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN8
    };

    _navSelectAvailableMap = { navSelectAvailableChannels,
                               NUM_ELEMS(navSelectAvailableChannels),
                               (uint16_t)SDUmainCalibration::BTN8BalancedIlluminationMax,
                               (uint16_t)SDUmainCalibration::BTN8BalancedIlluminationMin };

    // Nav down available map
    static const HWMap::PWMChannel navDownAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN7
    };

    _navDownAvailableMap = { navDownAvailableChannels,
                             NUM_ELEMS(navDownAvailableChannels),
                             (uint16_t)SDUmainCalibration::BTN7BalancedIlluminationMax,
                             (uint16_t)SDUmainCalibration::BTN7BalancedIlluminationMin };

    // Softkey 1 available map
    static const HWMap::PWMChannel softkey1AvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN1
    };

    _softkey1AvailableMap = { softkey1AvailableChannels,
                              NUM_ELEMS(softkey1AvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN1BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN1BalancedIlluminationMin };

    // Softkey 2 available map
    static const HWMap::PWMChannel softkey2AvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN2
    };

    _softkey2AvailableMap = { softkey2AvailableChannels,
                              NUM_ELEMS(softkey2AvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN2BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN2BalancedIlluminationMin };

    // Softkey 3 available map
    static const HWMap::PWMChannel softkey3AvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN3
    };

    _softkey3AvailableMap = { softkey3AvailableChannels,
                              NUM_ELEMS(softkey3AvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN3BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN3BalancedIlluminationMin };

    // Softkey 4 available map
    static const HWMap::PWMChannel softkey4AvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN4
    };

    _softkey4AvailableMap = { softkey4AvailableChannels,
                              NUM_ELEMS(softkey4AvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN4BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN4BalancedIlluminationMin };

    // Softkey 5 available map
    static const HWMap::PWMChannel softkey5AvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN5
    };

    _softkey5AvailableMap = { softkey5AvailableChannels,
                              NUM_ELEMS(softkey5AvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN5BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN5BalancedIlluminationMin };

    // Alarm map
    static const HWMap::PWMChannel alarmChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN10
    };

    _alarmMap = { alarmChannels,
                  NUM_ELEMS(alarmChannels),
                  (uint16_t)SDUmainCalibration::BTN10BalancedIlluminationMax,
                  (uint16_t)SDUmainCalibration::BTN10BalancedIlluminationMin };

    // Ack input available map
    static const HWMap::PWMChannel ackInputAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN6
    };

    _ackInputAvailableMap = { ackInputAvailableChannels,
                              NUM_ELEMS(ackInputAvailableChannels),
                              (uint16_t)SDUmainCalibration::BTN6BalancedIlluminationMax,
                              (uint16_t)SDUmainCalibration::BTN6BalancedIlluminationMin };

    Status = ErrorOK;
}
