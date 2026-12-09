/// An AxisMapping struct that maps an ADCChannel attached to a buttons to a function
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "ADCAxis.h"

// Defines

// Types
namespace AVX3
{
    struct AxisMapping
    {
    public:
        AxisMapping() = default;

        AxisMapping( HamJet::Drivers::HWMap::ADCChannel channel,
                     HamJet::Types::HJTypes::AngleDegrees rangeLow,
                     HamJet::Types::HJTypes::AngleDegrees rangeHigh,
                     AxisCalibration calibration,
                     bool isRatiometric ) :
            Channel( channel ),
            RangeLow( rangeLow ),
            RangeHigh( rangeHigh ),
            Calibration( calibration ),
            IsRatiometric( isRatiometric )
        {}

        // PENDING: NCF: this assumes that an axis will always use one ADC input
        // But for the current implementation, this is the case
        // The channel of the ADC to use (according to HWMap)
        HamJet::Drivers::HWMap::ADCChannel Channel = HamJet::Drivers::HWMap::ADCChannel( HamJet::Drivers::HWMap::ChannelNone );

        // Axis ranges
        HamJet::Types::HJTypes::AngleDegrees RangeLow = HamJet::Types::HJTypes::AngleDegrees::NotFitted;
        HamJet::Types::HJTypes::AngleDegrees RangeHigh = HamJet::Types::HJTypes::AngleDegrees::NotFitted;

        // Axis calibration
        AxisCalibration Calibration;
        bool IsRatiometric = false;
    };


}
