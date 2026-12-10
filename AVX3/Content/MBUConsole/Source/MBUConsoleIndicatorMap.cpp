/// MBUConsoleIndicatorMap for a MBU that maps functional indicators to hardware and calibration
///

// Includes
#include "MBUConsoleIndicatorMap.h"

#include "AVX3Calibration/MBUmainCalibration.h"

#include "HJDataUtilities/DataHelpers.h"

#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;


// Local data
PWMIndicatorMapping MBUConsoleIndicatorMap::_takeControlAvailableMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_inControlMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_lockedMap;

PWMIndicatorMapping MBUConsoleIndicatorMap::_virtualAnchorAvailableMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_stationKeepingAvailableMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_gainMinusAvailableMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_gainPlusAvailableMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_virtualAnchorActiveMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_stationKeepingActiveMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_vesselMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_holdActiveMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_alarmMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_warningMap;
PWMIndicatorMapping MBUConsoleIndicatorMap::_textMap;

ErrorNo MBUConsoleIndicatorMap::Status = ErrorNotInitialised;

void MBUConsoleIndicatorMap::Init()
{
    // Indicator mapping will work with defaulted values but the Calibration service SHOULD at least be initialised by now.
    _DEBUG_ASSERT_(MBUmainCalibration::Status != ErrorNotInitialised);

    // Take control available map
    static const HWMap::PWMChannel takeControlAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN_TC1,
        HWMap::PWMChannel::PWMLED_BTN_TC2
    };

    _takeControlAvailableMap = { takeControlAvailableChannels,
                                 NUM_ELEMS(takeControlAvailableChannels),
                                 (uint16_t)MBUmainCalibration::BTNTCBalancedIlluminationMax,
                                 (uint16_t)MBUmainCalibration::BTNTCBalancedIlluminationMin };

    // In control map
    static const HWMap::PWMChannel inControlChannels[] =
    {
        HWMap::PWMChannel::PWMLED_CTRL1,
        HWMap::PWMChannel::PWMLED_CTRL2
    };

    _inControlMap = { inControlChannels,
                      NUM_ELEMS(inControlChannels),
                      (uint16_t)MBUmainCalibration::CTRLBalancedIlluminationMax,
                      (uint16_t)MBUmainCalibration::CTRLBalancedIlluminationMin };

    // Locked map
    static const HWMap::PWMChannel lockedChannels[] =
    {
        HWMap::PWMChannel::PWMLED_LOCK1,
        HWMap::PWMChannel::PWMLED_LOCK2,
        HWMap::PWMChannel::PWMLED_LOCK3
    };

    _lockedMap = { lockedChannels,
                   NUM_ELEMS(lockedChannels),
                   (uint16_t)MBUmainCalibration::LOCKBalancedIlluminationMax,
                   (uint16_t)MBUmainCalibration::LOCKBalancedIlluminationMin };

    // Jet Anchor Available map
    static const HWMap::PWMChannel virtualAnchorAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN_VA1,
        HWMap::PWMChannel::PWMLED_BTN_VA2
    };

    _virtualAnchorAvailableMap = { virtualAnchorAvailableChannels,
        NUM_ELEMS( virtualAnchorAvailableChannels ),
        (uint16_t)MBUmainCalibration::BTNVABalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::BTNVABalancedIlluminationMin };

    // Station Keeping Available map
    static const HWMap::PWMChannel stationKeepingAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BTN_SK1,
        HWMap::PWMChannel::PWMLED_BTN_SK2
    };

    _stationKeepingAvailableMap = { stationKeepingAvailableChannels,
        NUM_ELEMS( stationKeepingAvailableChannels ),
        (uint16_t)MBUmainCalibration::BTNSKBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::BTNSKBalancedIlluminationMin };

    // Gain Minus Available map
    static const HWMap::PWMChannel gainMinusAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_STATUS_MINUS
    };

    _gainMinusAvailableMap = { gainMinusAvailableChannels,
        NUM_ELEMS( gainMinusAvailableChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Gain Plus Available map
    static const HWMap::PWMChannel gainPlusAvailableChannels[] =
    {
        HWMap::PWMChannel::PWMLED_STATUS_PLUS
    };

    _gainPlusAvailableMap = { gainPlusAvailableChannels,
        NUM_ELEMS( gainPlusAvailableChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Station Keeping Active map
    static const HWMap::PWMChannel stationKeepingActiveChannels[] =
    {
        HWMap::PWMChannel::PWMLED_ARROW
    };

    _stationKeepingActiveMap = { stationKeepingActiveChannels,
        NUM_ELEMS( stationKeepingActiveChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Virtual Anchor Active map
    static const HWMap::PWMChannel virtualAnchorActiveChannels[] =
    {
        HWMap::PWMChannel::PWMLED_ANCHOR1,
        HWMap::PWMChannel::PWMLED_ANCHOR2
    };

    _virtualAnchorActiveMap = { virtualAnchorActiveChannels,
        NUM_ELEMS( virtualAnchorActiveChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Vessel map
    static const HWMap::PWMChannel vesselChannels[] =
    {
        HWMap::PWMChannel::PWMLED_BOAT
    };

    _vesselMap = { vesselChannels,
        NUM_ELEMS( vesselChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Hold Active map
    static const HWMap::PWMChannel holdActiveChannels[] =
    {
        HWMap::PWMChannel::PWMLED_STATUS_HOLD
    };

    _holdActiveMap = { holdActiveChannels,
        NUM_ELEMS( holdActiveChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    // Alarm map: PENDING: Green indicator is unused
    static const HWMap::PWMChannel alarmChannels[] =
    {
        HWMap::PWMChannel::PWMLED_SKIM_FAULT_RED
    };

    _alarmMap = { alarmChannels,
        NUM_ELEMS( alarmChannels ),
        (uint16_t)MBUmainCalibration::HDLWarningBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLWarningBalancedIlluminationMin };

    // Warning map
    static const HWMap::PWMChannel warningChannels[] =
    {
        HWMap::PWMChannel::PWMLED_SKIM_FAULT_YELLOW
    };

    _warningMap = { warningChannels,
        NUM_ELEMS( warningChannels ),
        ( uint16_t )MBUmainCalibration::HDLWarningBalancedIlluminationMax,
        ( uint16_t )MBUmainCalibration::HDLWarningBalancedIlluminationMin };

    // Text map
    static const HWMap::PWMChannel textChannels[] =
    {
        HWMap::PWMChannel::PWMLED_WARNING_1,
        HWMap::PWMChannel::PWMLED_WARNING_2,
        HWMap::PWMChannel::PWMLED_WARNING_3,
        HWMap::PWMChannel::PWMLED_WARNING_4,
        HWMap::PWMChannel::PWMLED_WARNING_MANUAL
    };

    _textMap = { textChannels,
        NUM_ELEMS( textChannels ),
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMax,
        (uint16_t)MBUmainCalibration::HDLIndicationBalancedIlluminationMin };

    Status = ErrorOK;
}
