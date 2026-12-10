/// A IndicatorMapping structs that maps indicator parameters together
///

#pragma once

// Includes
#include "HJHAL/HAL.h"

// Defines

// Types
namespace AVX3
{
    // NOTE that this is no longer used - we've gone for a simpler approach as we currently do not need to re-map
    // Green and Red LEDs between hardware revisions. This is left here in case we ever do need to do that in the future...
    struct GreenRedIndicatorMapping
    {
        GreenRedIndicatorMapping() = default;

        GreenRedIndicatorMapping( HamJet::Drivers::HWMap::OutputPin greenPin,
                                  HamJet::Drivers::HWMap::OutputPin redPin ) :
            GreenPin( greenPin ),
            RedPin( redPin )
        {}

        HamJet::Drivers::HWMap::OutputPin GreenPin = HamJet::Drivers::HWMap::OutputPin( HamJet::Drivers::HWMap::ChannelNone );
        HamJet::Drivers::HWMap::OutputPin RedPin = HamJet::Drivers::HWMap::OutputPin( HamJet::Drivers::HWMap::ChannelNone );
    };

    struct PWMIndicatorMapping
    {
        PWMIndicatorMapping() = default;

        PWMIndicatorMapping( const HamJet::Drivers::HWMap::PWMChannel* ppwmChannels,
                             uint8_t pwmChannelCount, uint16_t calibratedLevelMax,
                             uint16_t calibratedLevelMin ) :
            pPWMChannels( ppwmChannels ),
            PWMChannelCount( pwmChannelCount ),
            CalibratedLevelMax( calibratedLevelMax ),
            CalibratedLevelMin( calibratedLevelMin )
        {}

        const HamJet::Drivers::HWMap::PWMChannel* pPWMChannels = nullptr;
        uint8_t PWMChannelCount = 0;
        uint16_t CalibratedLevelMax = 0;
        uint16_t CalibratedLevelMin = 0;
    };

    struct MultiplePWMIndicatorMapping
    {
        const HamJet::Drivers::HWMap::PWMChannel* pPWMChannels;
        uint8_t PWMChannelCount;
        uint16_t* pCalibratedLevelsMax;
        uint16_t* pCalibratedLevelsMin;
    };

}
