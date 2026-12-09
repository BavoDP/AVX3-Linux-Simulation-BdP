/// An implementation of an angular axis provided by orthogonal pair measurement using ADCs.
/// Provides the angle as the Axis `SignalBipolar`, and also as an Angle in Degrees and as a Field Value - such as for use with an RateOfChangeAxis for example.
///

#pragma once

// Includes
#include "Axis.h"
#include "HJTypes/Types.h"
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HJHAL/HAL.h"


// Types
class TestAngularOrthogonalADCAxis;

namespace AVX3
{
    class AngularOrthogonalADCAxis : public Axis
    {
    public:

        /// Construct an orthogonal pair angular axis from two ADC channels.
        ///
        AngularOrthogonalADCAxis( HamJet::Drivers::HWMap::ADCChannel xADC, HamJet::Drivers::HWMap::ADCChannel yADC,
                                  uint16_t filterSampleCount ) :
            _xADC( xADC ),
            _yADC( yADC ),
            _fieldXFilter( filterSampleCount ),
            _fieldYFilter( filterSampleCount )
        { }

        /// Construct an orthogonal pair angular axis from two ADC channels, with Calibration.
        ///
        AngularOrthogonalADCAxis( HamJet::Drivers::HWMap::ADCChannel xADC, HamJet::Drivers::HWMap::ADCChannel yADC,
                                  uint16_t filterSampleCount,
                                  const AxisCalibration& calibrationX, const AxisCalibration& calibrationY );

        /// No default constructor - this must be constructed with ADC channels.
        AngularOrthogonalADCAxis() = delete;


        /// @see Axis::Read
        ///
        void Read() override;

        /// @see Axis::Update
        ///
        void Update() override;

        /// Public for diagnostics.
        ///
        HamJet::Types::HJTypes::AngleDegreesBipolar Angle = HamJet::Types::HJTypes::AngleDegreesBipolar::NotFitted;

    private:
        // 1% of real unit range (i.e. 1% of the total Span of 360°) counts as "Changed"
        static constexpr int32_t _ChangedThreshold =
            (int32_t)HamJet::Types::HJTypes::AngleDegreesBipolar::FromConstant( 0.01f * ( HamJet::Types::HJTypes::AngleDegreesBipolar::Span /
                                                                                          HamJet::Types::HJTypes::AngleDegreesBipolar::Scale ) );

        const HamJet::Drivers::HWMap::ADCChannel _xADC = (HamJet::Drivers::HWMap::ADCChannel)HamJet::Drivers::HWMap::ChannelNone;
        const HamJet::Drivers::HWMap::ADCChannel _yADC = (HamJet::Drivers::HWMap::ADCChannel)HamJet::Drivers::HWMap::ChannelNone;

        HamJet::Types::HJTypes::FieldValue _fieldX = HamJet::Types::HJTypes::FieldValue::NotFitted;
        HamJet::Types::HJTypes::FieldValue _fieldY = HamJet::Types::HJTypes::FieldValue::NotFitted;
        HamJet::RTE::Utilities::MovingAverageFilter _fieldXFilter;
        HamJet::RTE::Utilities::MovingAverageFilter _fieldYFilter;

        // We don't store the WHOLE Calibration Table - just the bits we actually need.
        // This saves both RAM space AND execution time!
        const HamJet::Types::HJTypes::FieldValue _calibrationXLow = HamJet::Types::HJTypes::FieldValue::NotFitted;
        const HamJet::Types::HJTypes::FieldValue _calibrationXHigh = HamJet::Types::HJTypes::FieldValue::NotFitted;
        const HamJet::Types::HJTypes::FieldValue _calibrationYLow = HamJet::Types::HJTypes::FieldValue::NotFitted;
        const HamJet::Types::HJTypes::FieldValue _calibrationYHigh = HamJet::Types::HJTypes::FieldValue::NotFitted;
        const HamJet::Types::HJTypes::Discrete _calibrationStatus = HamJet::Types::HJTypes::Discrete::NotFitted;
        const bool _isInverted = false;
        // PENDING: FiFi: WLF: I'm not yet sure if this is required or not...
        const bool _yIsInverted = false;

        friend class ::TestAngularOrthogonalADCAxis;

    };

}
// namespace AVX3
