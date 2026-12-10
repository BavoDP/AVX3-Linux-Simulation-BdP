/// A collection of Common Utility functions for AVX3 Node Apps
///

#pragma once

// Includes
#include <type_traits>

#include "HamRTime/Math/Math.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"


namespace AVX3::Utilities
{
    // Types

    // Global Data

    /// Dead-band to apply to detented Reverse Levers as a SignalBipolar
    /// Specification AVX3_R1_MISC_007 Page 1 states:
    ///     "102% = 65.0 degrees from the vertical."
    ///     "Dead-band around the detent is +/- 5degrees."
    /// Therefore Dead-band in %age = 5.0 deg * 102% / 65.0 deg = 7.846%
    /// ***** NOTE: This is correct ONLY for the total angular spans by CIU
    ///     type as specified in AVX3_R1_MISC_007 (i.e. the Build Standard). *****
    static constexpr auto ReverseLeverDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 7.846f );

    /// Dead-band to apply to Throttle Levers as a SignalBipolar
    /// Specification AVX3_R1_MISC_007 specifies no dead-band for throttles;
    static constexpr auto ThrottleLeverDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 0 );

    /// Dead-band and Saturation to apply to Combined Lever Inputs to determine the Reverse Demand
    /// Specification AVX3_R2_MISC_116: CHART Combined Levers
    /// Must be kept aligned with TransferRules and the Combined Lever image in the SDUQTGUI.
    static constexpr auto CombinedReverseDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 5 );
    static constexpr auto CombinedReverseSaturation = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 33 );

    /// Dead-band and Saturation to apply to Combined Lever Inputs to determine the Throttle Demand
    /// Specification AVX3_R2_MISC_116: CHART Combined Levers
    /// Must be kept aligned with TransferRules and the Combined Lever image in the SDUQTGUI.
    static constexpr auto CombinedThrottleDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 33 );
    static constexpr auto CombinedThrottleSaturation = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 100 );

    /// Dead-band to apply to Helms as a SignalBipolar
    /// Specification AVX3_R1_MISC_007 Page 2 states:
    ///     "102% = 150.0 degrees from the detent (ahead)."
    ///     "Dead-band around the detent is +/- 2degrees."
    /// Therefore Dead-band in %age = 2.0 deg * 102% / 150.0 deg = 1.360%
    /// ***** NOTE: This is correct ONLY for the total angular spans by CIU
    ///     type as specified in AVX3_R1_MISC_007 (i.e. the Build Standard). *****
    static constexpr auto HelmDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 1.360 );

    /// Dead-band to apply to Joystick as a SignalBipolar
    /// Specification AVX3_R1_MISC_007 Page 3 states:
    ///     "102% = 30.0 degrees from the centre (ahead)."
    ///     "Dead-band around the detent is +/- 3degrees."
    /// Therefore Dead-band in %age = 3.0 deg * 102% / 30.0 deg = 10.200%
    /// ***** NOTE: This is correct ONLY for the total angular spans by CIU
    ///     type as specified in AVX3_R1_MISC_007 (i.e. the Build Standard). *****
    static constexpr auto JoystickDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 10.200 );

    /// Dead-band to apply to Tiller as a SignalBipolar
    /// HTU Drawing "CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3" specifies a 50 degree span
    ///     "Dead-band around the detent is +/- 2degrees."
    /// Therefore Dead-band in %age = 2.0 deg * 102% / 50.0 deg = 4.08%
    /// ***** NOTE: This is correct ONLY for the total angular spans by CIU
    ///     type as specified in AVX3_R1_MISC_007 (i.e. the Build Standard). *****
    static constexpr auto TillerDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 4.08 );

    /// Dead-band to apply to Joystick as a SignalBipolar
    /// Mike Van Ee told me there is a +/-25 degree span (50 degrees total)
    /// Best guess is as per all the others: "Dead-band around the detent is +/- 2degrees."
    /// Therefore Dead-band in %age = 2.0 deg * 102% / 25.0 deg = 8.16%
    /// ***** NOTE: This is just a best guess *****
    /// PENDING: Get some documentation to back this up
    static constexpr auto SteeringJoystickDeadband = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 8.16 );


    // Functions

    /// Apply the helm curve function to an input.
    ///
    /// PENDING - Is there an AVX3 reference to use here??
    /// Helm Curve is specified in bA2-0022 Sect 6.1.
    /// NOTE however that the spec calls for individual curves per device - but
    /// the implementation is of a single curve for all steerer's of that type on
    /// the vessel. This may be more in line with what is actually intended from
    /// the System Spec (bA2-0002).
    ///
    /// Helm Curve is:
    /// f(x) = (c / 6.4)x^3 + (1 - c / 6.4)x
    ///
    /// Where c = Curve level (0 - 6)
    ///
    /// PENDING: The ApplyHelmCurve method gives rounding errors of up to 2 (0.01%)
    /// Is this acceptable?
    ///
    HamJet::Types::HJTypes::PercentageBipolar ApplyHelmCurve( const HamJet::Types::HJTypes::PercentageBipolar& input, uint_fast8_t curve );

    /// Apply a Dead-band and a Saturation curve to a Bipolar Signal Input to get a Bipolar Percentage Reverse Demand.
    /// Invalid inputs result in Error, while Not-In-Range inputs result in NotFitted.
    ///
    HamJet::Types::HJTypes::PercentageBipolar ApplyCombinedLeverReverseCurve( HamJet::Types::HJTypes::SignalBipolar input,
                                                                              HamJet::Types::HJTypes::SignalBipolar deadband,
                                                                              HamJet::Types::HJTypes::SignalBipolar saturation );

    /// Apply a Dead-band and a Saturation curve to a Bipolar Signal Input to get a Percentage Throttle Demand.
    /// Invalid inputs result in Error, while Not-In-Range inputs result in NotFitted.
    ///
    HamJet::Types::HJTypes::PercentageUnipolar ApplyCombinedLeverThrottleCurve( HamJet::Types::HJTypes::SignalBipolar input,
                                                                                HamJet::Types::HJTypes::SignalBipolar deadband,
                                                                                HamJet::Types::HJTypes::SignalBipolar saturation,
                                                                                HamJet::Types::HJTypes::PercentageUnipolar asternMaximum );

    /// Apply Engine Sync to two throttles when they are within the syncThreshold.
    /// Invalid inputs result in no change to either throttle values.
    ///
    bool ApplyEngineSync( HamJet::Types::HJTypes::PercentageUnipolar& throttle1,
                          HamJet::Types::HJTypes::PercentageUnipolar& throttle2,
                          const HamJet::Types::HJTypes::PercentageUnipolar syncThreshold );

    /// Adjust a Bipolar Demand according to the supplied Adjustment.
    /// NOTE that the extremities are ALWAYS +/-100%, and it's just the Zero point that gets adjusted
    /// one way or another. So effectively one 'side' (+ve or -ve) gets a reduced range - i.e the
    /// resolution of one side gets 'squashed' while the other gets 'stretched'.
    /// I.E.:     |            |            |            |             |
    /// Normal: -100..........-50.......... 0 ..........+50..........+100
    /// -5 % :  -100.........-52.5.........-5. 0 ......+47.5.........+100
    /// +5 % :  -100.........-47.5..... 0 .+5..........+52.5.........+100
    ///           |            |            |            |             |
    HamJet::Types::HJTypes::PercentageBipolar AdjustBipolarDemand( HamJet::Types::HJTypes::PercentageBipolar demand,
                                                                   HamJet::Types::HJTypes::PercentageBipolar adjustment );

    /// Scale the floating point thrust value into a PercentageBipolar, relative to the
    /// maximum thrust given.
    /// Invalid values (NAN) will result in PercentageBipolar::Error
    /// If the value of thrust exceeds that of maximumThrust, or is less than -1 * maximumThrust,
    /// the value will be set to maximumThrust (or -1 * maximumThrust) by this function
    /// This is why it takes a reference.
    /// Invalid values (NAN) will result in thrust being set to NAN.
    ///
    HamJet::Types::HJTypes::PercentageBipolar ScaleThrustTremendouslyHighLongerToPercentage( float& thrust,
                                                                                              HamJet::Types::HJTypes::ThrustTremendouslyHighLonger maximumThrust );

    /// Scale the floating point torque value into a PercentageBipolar, relative to the
    /// maximum torque given.
    /// Invalid values (NAN) will result in PercentageBipolar::Error
    /// If the value of torque exceeds that of maximumTorque, or is less than -1 * maximumTorque,
    /// the value will be set to maximumTorque (or -1 * maximumTorque) by this function
    /// This is why it takes a reference.
    /// Invalid values (NAN) will result in torque being set to NAN.
    ///
    HamJet::Types::HJTypes::PercentageBipolar ScaleTorqueTremendouslyHighLongerToPercentage( float& torque,
                                                                                              HamJet::Types::HJTypes::TorqueTremendouslyHighLonger maximumTorque );


    /// Apply Ohms Law to convert a measured Voltage (V) to a Current (I), given a shunt Resistor (R) value.
    /// *ALL* Types must be HJ Types.
    ///
    ///  - 'Not Fitted' for any input will result in 'Not Fitted' output.
    ///  - Out-Of-Range input (or a 0 Ohm shunt value) will result in 'Error' output.
    ///  - If the calculation results in a value that is Out-Of-Range for the Current type, 'Error' will be output.
    ///  - If the Current type is unsigned but the Voltage type is signed, the absolute Current will be returned
    ///     (i.e. polarity of the reading will be ignored).
    ///
    template<typename ToCurrentT, typename VoltsT, typename ResT>
    ToCurrentT VoltageTo( VoltsT voltage, ResT shuntR )
    {
        static_assert( ( ToCurrentT::Offset == 0 ) && ( VoltsT::Offset == 0 ) && ( ResT::Offset == 0 ),
                       "ERROR: Utilities::VoltageTo<ToCurrentT>() requires ALL types to have '0' Offset!" );
        if ( ( voltage == VoltsT::NotFitted ) || ( shuntR == ResT::NotFitted ) )
        {
            return ToCurrentT::NotFitted;
        }
        if ( !HamJet::Types::IsInRange( voltage ) || !HamJet::Types::IsInRange( shuntR ) ||
             // Divide<>() protects itself from this and will safely return '0', but it makes no sense so flag an error
             ( shuntR == ResT::FromConstant( 0 ) ) )
        {
            return ToCurrentT::Error;
        }
        constexpr int64_t ScaleMul = (int64_t)VoltsT::ScaleDiv * ToCurrentT::ScaleMul * ResT::ScaleMul;
        constexpr int64_t ScaleDiv = (int64_t)VoltsT::ScaleMul * ToCurrentT::ScaleDiv * ResT::ScaleDiv;
        int32_t result = (int32_t)HamJet::RTE::Math::Divide<int64_t>( voltage * ScaleMul, shuntR * ScaleDiv );
        if constexpr ( std::is_signed_v<typename VoltsT::BaseT> && std::is_unsigned_v<typename ToCurrentT::BaseT> )
        {
            result = HamJet::RTE::Math::Abs( result );
        }
        if ( ( result < ToCurrentT::Minimum ) || ( ToCurrentT::Maximum < result ) )
        {
            // OOR result = Error
            return ToCurrentT::Error;
        }
        return ToCurrentT{ static_cast<typename ToCurrentT::BaseT>( result ) };
    }


    /// Converts an ADC Reading (normalised to `VoltageBipolarLong`) to a unipolar Voltage,
    /// taking into account a voltage divider (if fitted) and optionally some input impedance.
    ///  - Supplying 'Not Fitted' for both 'high' and 'low' means there is no resistor divider (and therefore
    ///     input impedance is also irrelevant).
    ///  - If there is a resistor divider AND input impedance is specified it will be considered to be in parallel
    ///     with the 'low' resistance.
    ///  - Any negative reading will return as Voltage::Minimum (0 V).
    ///
    /// This is effectively just a wrapper around `CorrectForVoltageDividerAndGain()`.
    ///
    HamJet::Types::HJTypes::Voltage ScaleToVoltage( HamJet::Types::HJTypes::VoltageBipolarLong reading,
                                                    HamJet::Types::HJTypes::ResistanceHigh high = HamJet::Types::HJTypes::ResistanceHigh::NotFitted,
                                                    HamJet::Types::HJTypes::ResistanceHigh low = HamJet::Types::HJTypes::ResistanceHigh::NotFitted,
                                                    HamJet::Types::HJTypes::ResistanceHigh inputImpedance = HamJet::Types::HJTypes::ResistanceHigh::NotFitted );

    /// Correct a voltage measured at an input pin (e.g. of an ADC) for the effect of a voltage divider and optional gain.
    /// NOTE that the Resistor values are uint32_t so that you can use ANY resistance range your heart desires :-), as long as
    /// the scale is the same on both.
    ///
    ///  - The Resistor values are NOT checked in any way and assumed to be IN-RANGE.
    ///  - Will return Voltage::Error if the resulting Voltage is greater than Voltage::Maximum (65.5 V).
    ///  - Will return Voltage::Minimum (0 V) for any negative input voltage (see Ticket #7571).
    ///
    HamJet::Types::HJTypes::Voltage CorrectForVoltageDividerAndGain( HamJet::Types::HJTypes::VoltageBipolarLong pinVoltage,
                                                                     uint32_t high,
                                                                     uint32_t low,
                                                                     HamJet::Types::HJTypes::Gain gain = HamJet::Types::HJTypes::Gain::NotFitted );


    /// Interpret an ADC Reading (normalised to ADCDriver::BaseFSD) as a temperature.
    /// The reading is assumed to in 0.1 degC / count.
    ///
    HamJet::Types::HJTypes::TemperatureBipolarShortish InterpretADCReadingAsTemperature( int32_t reading );


    /// Convert a Signal to a percentage value between 0 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns UINT8_MAX when the value is out of range.
    ///
    uint8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::Signal value );

    /// Convert a SignalBipolar to a percentage value between -100 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::SignalBipolar value );

    /// Convert a PercentageShort to a percentage value between 0 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns UINT8_MAX when the value is out of range.
    ///
    uint8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShort value );

    /// Convert a PercentageShortBipolar to a percentage value between -100 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShortBipolar value );

    /// Convert a PercentageBipolar to a percentage value between -100 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Convert a PercentageShorter to a percentage value between 0 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShorter value );


    /// Apply a dead-band and clamp to the NominalMaximum.
    /// The dead-band is symmetric about 0: -dead-band < signal < +dead-band.
    /// Negative dead-bands will be treated as positive.
    /// Out of Range dead-bands will be treated as zero.
    ///
    template <typename T>
    T ApplyDeadband( T signal, T deadband )
    {
        if ( !HamJet::Types::IsInRange( signal ) )
        {
            // Return the same Out of Range value as was input
            return signal;
        }

        T percent = T::Error;
        // Only use an InRange, absolute value for dead-band
        T absDeadband = HamJet::Types::IsInRange( deadband ) ? HamJet::RTE::Math::Abs( deadband ) :
                                                               HamJet::Data::Utilities::Convert::IntegerTo<T>( 0 );
        // Clamp first
        if ( signal >= T::NominalMaximum )
        {
            signal = T::NominalMaximum;
        }
        else if ( signal <= T::NominalMinimum )
        {
            signal = T::NominalMinimum;
        }
        else
        {
            // Leave alone
        }
        // Now apply the Dead-band
        if ( signal >= 0 )
        {
            // Positive signal handling
            if ( signal < absDeadband )
            {
                percent = HamJet::Data::Utilities::Convert::IntegerTo<T>( 0 );
            }
            else
            {
                percent = ( ( signal - absDeadband ) * T::NominalMaximum ) / ( T::NominalMaximum - absDeadband );
            }
        }
        else
        {
            // Negative signal handling: Should never get here for unipolar types
            if ( signal > ( -1 * absDeadband ) )
            {
                percent = HamJet::Data::Utilities::Convert::IntegerTo<T>( 0 );
            }
            else
            {
                percent = ( ( signal + absDeadband ) * T::NominalMinimum ) / ( T::NominalMinimum + absDeadband );
            }
        }
        return percent;
    }

    /// Apply a Dead-band and a Saturation to a value of HamJet::Types T.
    /// Dead-band should be lower in magnitude than Saturation.
    /// Negative Dead-band and Saturation will be treated as positive.
    /// Out of Range Dead-band will be treated as zero (no Dead-band).
    /// Out of Range Saturation will be treated as T::NominalMaximum (no saturation).
    /// Values less in magnitude than dead-band go to Zero.
    /// Values greater in magnitude than saturation go to T::NominalMinimum if negative, or T::NominalMaximum if positive.
    /// If makeAbsolute is set, the result will always be from 0-100% (negative values will be made absolute).
    /// Invalid or Out of Range inputs are returned as is.
    ///
    template <typename T>
    T ApplyDeadbandAndSaturation( const T& input, T deadband, T saturation, bool makeAbsolute = false )
    {
        constexpr auto zero = HamJet::Data::Utilities::Convert::ConstantTo<T>( 0 );

        // Treat Out of Range Dead-band as Zero, and negative as positive
        deadband = HamJet::Types::IsInRange( deadband ) ?  HamJet::RTE::Math::Abs( deadband )
                                                        : zero;
        // Treat Out of Range Saturation as Maximum, and negative as positive
        saturation = HamJet::Types::IsInRange( saturation ) ? HamJet::RTE::Math::Abs( saturation )
                                                            : static_cast<T>( T::NominalMaximum );

        // ALL paths set a value for `output`
        T output;
        if ( ( !HamJet::Types::IsValid( input ) ) ||
             ( !HamJet::Types::IsInRange( input ) ) )
        {
            output = input;
        }
        else if ( input <= ( -1 * saturation ) )
        {
            output = ( makeAbsolute ) ? T::NominalMaximum
                                      : T::NominalMinimum;
        }
        else if ( input >= saturation )
        {
            output = T::NominalMaximum;
        }
        else if ( ( input >= ( -1 * deadband ) ) && ( input <= deadband ) )
        {
            output = zero;
        }
        else
        {
            // The offset is the dead-band with the same sign as the input
            T offset = deadband;
            if ( input < zero )
            {
                offset = deadband * -1;
            }

            output = HamJet::RTE::Math::Divide<int32_t>( static_cast<int32_t>( input - offset ) *
                                                         T::NominalMaximum,
                                                         ( saturation - deadband ) );
            if ( makeAbsolute )
            {
                output = HamJet::RTE::Math::Abs( output );
            }
        }
        return output;
    }


    /// Transforms a bipolar type into a unipolar type with a different scale either side
    /// of zero, scaling such that FromT 0 corresponds to 'zeroValue'
    /// The return value is scaled such that FromT::NominalMinimum maps to the
    /// 'minimum' parameter, and FromT::NominalMaximum maps to 'maximum'.
    /// Can optionally apply a deadband around FromT 0.
    ///
    template <typename ToT, typename FromT>
    ToT DepolariseAsymmetric( FromT value, ToT zeroValue, ToT minimum = ToT::NominalMinimum,
                    ToT maximum = ToT::NominalMaximum, FromT deadband = FromT( 0 ) )
    {
        ToT returnValue = ToT::Error;

        if ( HamJet::Types::IsInRange( value ) && HamJet::Types::IsInRange( minimum ) &&
             HamJet::Types::IsInRange( maximum ) && HamJet::Types::IsInRange( deadband ) )
        {
            if ( value >= FromT::NominalMaximum )
            {
                returnValue = maximum;
            }
            else if ( value <= FromT::NominalMinimum )
            {
                returnValue = minimum;
            }
            else
            {
                value = ApplyDeadband( value, deadband );

                if ( value > HamJet::Data::Utilities::Convert::ConstantTo<FromT>( 0 ) )
                {
                    returnValue = HamJet::Data::Utilities::Convert::ScaleTo<ToT, FromT>( value, 0, FromT::NominalMaximum, zeroValue, maximum );

                }
                else
                {
                    returnValue = HamJet::Data::Utilities::Convert::ScaleTo<ToT, FromT>( value, FromT::NominalMinimum, 0, minimum, zeroValue );
                }
            }
        }
        return returnValue;
    }

    /// Adjusts a given HJType by an amount of PercentageShortBipolar, clamping to the HJType range
    /// out of range values are propagated, although an 'adjustment' value of 'NotFitted' is treated as 0
    /// Adjustments of Percentage types not PercentageShortBipolar should be converted before being passed to this function
    /// Example usage: AdjustWithClamp<TimeInterval>( (TimeInterval)50, (PercentageShortBipolar)-20 )
    ///                Should return a TimeInterval of 40.
    ///
    template <typename T>
    T AdjustWithClamp( T adjustee, HamJet::Types::HJTypes::PercentageShortBipolar adjustment )
    {
        typename T::BaseT returnValue = T::Error;

        if ( HamJet::Types::IsInRange( adjustee ) )
        {
            if ( HamJet::Types::IsInRange( adjustment ) )
            {
               // Use int64_t as a precaution to avoid overflow
               int64_t adjustmentValue = ( ( (int64_t)HamJet::RTE::Math::Abs( adjustee ) * (int64_t)adjustment ) /
                            (int64_t)HamJet::Types::HJTypes::PercentageShortBipolar::NominalMaximum );

               int64_t value = adjustee + adjustmentValue;

                // Perform clamping, as required
                if ( value < T::Minimum )
                {
                    returnValue = T::Minimum;
                }
                else if ( value > T::Maximum )
                {
                    returnValue = T::Maximum;
                }
                else
                {
                    returnValue = (typename T::BaseT)value;
                }
            }
            else if ( adjustment == HamJet::Types::HJTypes::PercentageShortBipolar::NotFitted )
            {
                // Supplied adjustment is not fitted, just return the unadjusted value
                returnValue = adjustee;
            }
            else
            {
                // Supplied adjustment is Error or Unknown ... Leave as T::Error
            }
        }
        else
        {
            // Unadjusted is out of range... just return whatever that is
            returnValue = adjustee;
        }
        return returnValue;
    }

    /// Adds a PercentageBipolar to a PercentageUnipolar, clamping to the provided range
    /// out of range values are propagated, although a 'right' value of 'NotFitted' is treated as 0
    ///
    HamJet::Types::HJTypes::PercentageUnipolar AddWithClamp( HamJet::Types::HJTypes::PercentageUnipolar left,
                                                             HamJet::Types::HJTypes::PercentageBipolar right,
                                                             HamJet::Types::HJTypes::PercentageUnipolar minimum=HamJet::Types::HJTypes::PercentageUnipolar::Minimum,
                                                             HamJet::Types::HJTypes::PercentageUnipolar maximum=HamJet::Types::HJTypes::PercentageUnipolar::Maximum );


    // Maps a %age value to an AxisFeedback value, with the range of mapped values divided into +/- four sections and centre
    // |    -4    |     -3    |    -2    |    -1    |    0    |    1    |    2    |    3    |    4    |
    // |-100..-70 | -70..-50  | -50..-30 |-30..-10  |-10..+10 |  10..30 | 30..50  | 50..70  | 70..100 |
    HamJet::Types::AVX3Types::TrackbarAxisFeedback MapToFourSectionTrackbarAxisFeedback( HamJet::Types::HJTypes::PercentageBipolarShortish value );

    // Maps a %age value to an AxisFeedback value, with the range of mapped values divided into +/- three sections and centre
    // |    -3    |     -2   |    -1    |    0    |    1    |    2    |    3    |
    // |-100..-70 | -70..-40 | -40..-10 |-10..+10 |  10..40 | 40..70  | 70..100 |
    HamJet::Types::AVX3Types::TrackbarAxisFeedback MapToThreeSectionTrackbarAxisFeedback( HamJet::Types::HJTypes::PercentageBipolarShortish value );


    HamJet::Types::AVX3Types::NetworkContext ConvertToNetworkContext( HamJet::Types::HJTypes::PropulsionLineLocation location );

    HamJet::Types::AVX3Types::SystemContext ConvertToSystemContext( HamJet::Types::HJTypes::PropulsionLineLocation location );

    HamJet::Types::AVX3Types::SystemContext ConvertGlobalControlStationIndexToSystemContext( uint32_t globalControlStationIndex );

    bool IsControlStationBased( HamJet::Types::AVX3Types::SystemContext systemContext );

    // Note that Engineering Stations may have an Engineering Station Context, which will return true here,
    // or a Propulsion-Line Context, which will return false. So take care that Propulsion Line Based System Contexts
    // may refer to Propulsion-Lines OR Engineering Stations.
    bool IsRemoteEngineeringStationBased( HamJet::Types::AVX3Types::SystemContext systemContext );

    bool IsPropulsionLineBased( HamJet::Types::AVX3Types::SystemContext systemContext );

    bool IsPropulsionLineBased( HamJet::Types::AVX3Types::NetworkContext networkContext );

    bool IsGearboxOutputFunction( HamJet::Types::HJTypes::OutputFunction function );

    bool IsGearboxInputFunction( HamJet::Types::HJTypes::InputFunction function );

    bool IsEngineOnlyOutputFunction( HamJet::Types::HJTypes::OutputFunction function );

    bool IsAuxiliaryClutchOutputFunction( HamJet::Types::HJTypes::OutputFunction function );

    // PENDING: Some of these PropulsionType checks are simply interpretations of the enum value, totally independent of the
    // AVX system implementation (for example, an Electric vessel is Electric-Only... and can't ever be anything else).
    // These ones could be promoted to HJTypes Utilities if needed somewhere more common.
    constexpr bool VesselIsElectricOnly( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::Electric );
    }

    constexpr bool PropulsionIsElectricOnly( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::Electric ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::SeriesHybrid ) );
    }

    constexpr bool PhysicalThrottleRequiresLinearisation( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        // Electric-Only Propulsion has no Physical Throttle to Linearise.
        // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), the Throttle gets passed straight through - Just like
        // a Non-Hybrid...
        return ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid );
    }

    constexpr bool VesselPowerModeControlIsFitted( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::SeriesHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ExternalHybrid ) );
    }

    constexpr bool PropulsionPowerModeControlIsFitted( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ExternalHybrid ) );
    }

    constexpr bool ElectricMachineIsFitted( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::Electric ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::SeriesHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ExternalHybrid ) );
    }

    constexpr bool ElectricMachineOutputIsFitted( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::SeriesHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::Electric ) );
                 // `ExternalHybrid` controls the Electric Machine externally to our system
    }

    constexpr bool ElectricalSystemControlIsFitted( HamJet::Types::HJTypes::VesselPropulsionType propulsionType )
    {
        return ( ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::SeriesHybrid ) ||
                 ( propulsionType == HamJet::Types::HJTypes::VesselPropulsionType::Electric ) );
                 // For `ExternalHybrid` we don't have direct control of the Electrical System
    }

    // Translate a Unit GUID to a friendly string for display that can be related to a Unit Serial Number printed on a label.
    // NOTE that this uses a local buffer which will get overwritten by the next call - it is expected to be used IMMEDIATELY!
    //  - DO NOT store the resulting char* for later use - it will probably have changed...
    //  - DO NOT use this more than once in the same call to StringHelper::Format() (or similar) - you will only see the second result...
    const char* ToFriendlySerialNumberString( HamJet::Types::HJTypes::GUID28 unitGUID, uint_fast8_t maxSignificantDigits = 1 );

    template <typename T>
    T InRangeValueOrFallback( T value, T fallback ) { return HamJet::Types::IsInRange( value ) ? value : fallback; }

    template <typename T>
    T ValidValueOrFallback( T value, T fallback ) { return HamJet::Types::IsValid( value ) ? value : fallback; }

    /// A Unary Predicate that compares equal to some provided value.
    /// Unary Predicates are useful for interacting with algorithms like any_of, find_if, count_if and friends.
    /// The usual way to make a Unary Predicate is via a lambda, however this can be a bit too verbose for simple predicates.
    /// This Function Object Template implements one such simple predicate, reserving the lambda syntax for more complex predicates.
    ///
    /// Where x is some value of type T:
    ///
    /// IsEqual( x )
    ///
    /// is an equivalent replacement in algorithms that take a UnaryPredicate for:
    ///
    /// [x]( T value ) { return value == x; }
    ///
    /// Takes a copy of the given value, so should only be used for trivial types
    ///
    template<typename T>
    struct IsEqual
    {
        constexpr explicit IsEqual( T value ) : _value( value ) {}

        constexpr bool operator()( T value ) const
        {
            return ( value == _value );
        }

    private:
        T _value;
    };

    /// A Unary Predicate that compares not equal to some provided value.
    /// Unary Predicates are useful for interacting with algorithms like any_of, find_if, count_if and friends.
    /// The usual way to make a Unary Predicate is via a lambda, however this can be a bit too verbose for simple predicates.
    /// This Function Object Template implements one such simple predicate, reserving the lambda syntax for more complex predicates.
    ///
    /// Where x is some value of type T:
    ///
    /// IsNotEqual( x )
    ///
    /// is an equivalent replacement in algorithms that take a UnaryPredicate for:
    ///
    /// [x]( T value ) { return value != x; }
    /// Takes a copy of the given value, so should only be used for trivial types
    ///
    template<typename T>
    struct IsNotEqual
    {
        constexpr explicit IsNotEqual( T value ) : _value( value ) {}

        constexpr bool operator()( T value ) const
        {
            return ( value != _value );
        }

    private:
        T _value;
    };
}
// namespace AVX3::Utilities
