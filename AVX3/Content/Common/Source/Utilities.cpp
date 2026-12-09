/// A collection of Common Utility functions for AVX3 Node Apps
///

// Includes
#include "Utilities.h"
#include "HJHAL/ADCDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Types;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;


namespace AVX3::Utilities
{
    // Functions

    HJTypes::PercentageBipolar ApplyHelmCurve( const HJTypes::PercentageBipolar& input, uint_fast8_t curve )
    {
        // Helm curves may only be from 0-6
        if ( curve > 6 )
        {
            return HJTypes::PercentageBipolar::Error;
        }
        // input is a uint16_t from -20000 to 20000
        int64_t c_over6p4_timesInput = ( (int64_t)input ) * curve * 10 / 64;
        // Not re-using the previous line here to avoid loosing precision
        // Need to divide by Square( PercentageBipolar::Maximum ) here
        // because the formula assumes -1 < x < 1
        int64_t c_over6p4_timesInputCubed = ( (int64_t)input ) * input * input * curve * 10
            / ( (int64_t)64 * Square( (int64_t)HJTypes::PercentageBipolar::Maximum ) );
        HJTypes::PercentageBipolar curved = (int16_t)( c_over6p4_timesInputCubed + input - c_over6p4_timesInput );
        return curved;
    }

    HJTypes::PercentageBipolar ApplyCombinedLeverReverseCurve( HJTypes::SignalBipolar input,
                                                               HJTypes::SignalBipolar deadband,
                                                               HJTypes::SignalBipolar saturation )
    {
        auto demand = ApplyDeadbandAndSaturation( input, deadband, saturation, false );
        // We need to convert to PercentageBipolar but Convert::TypeTo won't do
        // the NotFitted value conversion we want so use this instead.
        return Convert::TypeToWithSpecialValues<HJTypes::PercentageBipolar>( demand );
    }

    HJTypes::PercentageUnipolar ApplyCombinedLeverThrottleCurve( HJTypes::SignalBipolar input,
                                                                 HJTypes::SignalBipolar deadband,
                                                                 HJTypes::SignalBipolar saturation,
                                                                 HJTypes::PercentageUnipolar asternMaximum )
    {
        auto throttle = ApplyDeadbandAndSaturation( input, deadband, saturation, true );
        // We need to convert to Percentage but Convert::TypeTo won't do
        // the NotFitted value conversion we want so use this instead.
        auto demand = Convert::TypeToWithSpecialValues<HJTypes::PercentageUnipolar>( throttle );

        if ( IsInRange( input ) &&
             ( input < Convert::ConstantTo<HJTypes::SignalBipolar>( 0 ) ) &&
             IsInRange( asternMaximum ) )
        {
            demand = Convert::ScaleToReducedRange( demand, Convert::ConstantTo<HJTypes::PercentageUnipolar>( 0 ), asternMaximum );
        }

        return demand;
    }


    bool ApplyEngineSync( HJTypes::PercentageUnipolar& throttle1,
                          HJTypes::PercentageUnipolar& throttle2,
                          const HJTypes::PercentageUnipolar syncThreshold )
    {
        if ( !IsInRange( throttle1 ) ||
             !IsInRange( throttle2 ) ||
             !IsInRange( syncThreshold ) )
        {
            return false;
        }

        HJTypes::PercentageUnipolar throttleDifference = Max( throttle1, throttle2 ) - Min( throttle1, throttle2 );
        auto throttleAverage = HJTypes::PercentageUnipolar( ( throttle1 + throttle2 ) / 2 );

        if ( throttleDifference < syncThreshold )
        {
            throttle1 = throttleAverage;
            throttle2 = throttleAverage;
        }

        return true;
    }

    HJTypes::PercentageBipolar AdjustBipolarDemand( HJTypes::PercentageBipolar demand, HJTypes::PercentageBipolar adjustment )
    {
        // Adjust a Steering/Reverse Demand
        // NOTE that the extremities are ALWAYS +/-100%, and it's just the Zero point that gets adjusted
        // one way or another. So effectively one 'side' (+ve or -ve) gets a reduced range - i.e the
        // resolution of one side gets 'squashed' while the other gets 'stretched'.
        // I.E.:     |            |            |            |             |
        // Normal: -100..........-50.......... 0 ..........+50..........+100
        // -5 % :  -100.........-52.5.........-5. 0 ......+47.5.........+100
        // +5 % :  -100.........-47.5..... 0 .+5..........+52.5.........+100
        //           |            |            |            |             |
        //
        // I worked out this equation in a spreadsheet so feel free to put it back into one for checking.
        // It's also documented in the TestUtilities Unit Tests.
        //
        // It could also be done as:
        //  sign = (demand == 0) ? 1 : demand / Math::Abs(demand)
        //  demand = (demand * (100 - (adjustment * sign)) / 100) + adjustment
        //
        // I chose to do the if/else as I thought that was easier to read and understand, and didn't
        // need a special case for demand == 0.
        //

        // If either value is Out-Of-Range, return the Demand unadjusted
        if ( !IsInRange( demand ) || !IsInRange( adjustment ) )
        {
            return demand;
        }

        if ( demand >= 0 )
        {
            // Demand is +ve - so subtract adjustment
            demand = (demand * (HJTypes::PercentageBipolar::Maximum - adjustment) / HJTypes::PercentageBipolar::Maximum) + adjustment;
        }
        else
        {
            // Demand is -ve - so add adjustment
            demand = (demand * (HJTypes::PercentageBipolar::Maximum + adjustment) / HJTypes::PercentageBipolar::Maximum) + adjustment;
        }
        return demand;
    }


    HJTypes::PercentageBipolar ScaleThrustTremendouslyHighLongerToPercentage( float& thrust, HJTypes::ThrustTremendouslyHighLonger maximumThrust )
    {
        if ( ( IsInRange( maximumThrust ) == false ) ||
             ( IsFinite( thrust ) == false ) )
        {
            thrust = NAN;
            return HJTypes::PercentageBipolar::Error;
        }

        // Normalise the thrust to the given maximum
        // Important note: we take thrust by reference, so this is modifying
        // the variable for the caller too!
        float limit = Convert::ToFloat( maximumThrust );
        thrust = LimitBipolar( thrust, limit );

        // Should be between -100.0f and +100.0f due to the limiting above, however it could be 100.000008...
        float percentage = thrust / limit * 100.0f;
        // So use FloatTo with clampToRange to limit to the Minimum and Maximum of the Type
        return Convert::FloatTo<HJTypes::PercentageBipolar>( percentage, true );
    }

    HJTypes::PercentageBipolar ScaleTorqueTremendouslyHighLongerToPercentage( float& torque, HJTypes::TorqueTremendouslyHighLonger maximumTorque )
    {
        if ( ( IsInRange( maximumTorque ) == false ) ||
             ( IsFinite( torque ) == false ) )
        {
            torque = NAN;
            return HJTypes::PercentageBipolar::Error;
        }

        // Normalise the torque to the given maximum
        // Important note: we take torque by reference, so this is modifying
        // the variable for the caller too!
        float limit = Convert::ToFloat( maximumTorque );
        torque = LimitBipolar( torque, limit);

        // Should be between -100.0f and +100.0f due to the limiting above, however it could be 100.000008...
        float percentage = torque / limit * 100.0f;
        // So use FloatTo with clampToRange to limit to the Minimum and Maximum of the Type
        return Convert::FloatTo<HJTypes::PercentageBipolar>( percentage, true );
    }


    HJTypes::Voltage CorrectForVoltageDividerAndGain( HJTypes::VoltageBipolarLong pinVoltage,
                                                      uint32_t high, uint32_t low,
                                                      HJTypes::Gain gain/*=Gain::NotFitted*/ )
    {
        if ( !IsValid( gain ) || !IsInRange( pinVoltage ) )
        {
            // Gain is invalid ("Not Fitted" is valid), OR reading is bad
            return HJTypes::Voltage::Error;
        }
        if ( pinVoltage <= HJTypes::VoltageBipolarLong::FromConstant( 0 ) )
        {
            // Bear in mind that the reading may be negative, BUT Voltage is unipolar so we "clamp to range".
            // See Ticket #7571
            return HJTypes::Voltage::FromConstant( 0 );
            }

        // NOTE that Divide<>() will protect itself and return '0' for a 'low' value of '0'.
        int64_t result = Divide<int64_t>( (int64_t)pinVoltage.BaseValue() * ( (int64_t)high + low ), (int64_t)low );
            if ( gain != HJTypes::Gain::NotFitted )
            {
                // A gain has been specified - correct the voltage for this.
                static_assert( HJTypes::Gain::ScaleMul == HJTypes::Gain::Scale, "Incorrect assumption made about HJTypes::Gain::Scale" );
                static_assert( HJTypes::Gain::Offset == 0, "Incorrect assumption made about HJTypes::Gain::Offset" );
            result = Divide<int64_t>( (int64_t)result * HJTypes::Gain::Scale, (int64_t)gain.BaseValue() );
            }
        // Don't clamp-to-range - we return 'Error' for anything too big for Voltage type
        return Convert::TypeTo<HJTypes::Voltage>( HJTypes::VoltageBipolarLong{ (HJTypes::VoltageBipolarLong::BaseT)result }, false );
        }

    HJTypes::Voltage ScaleToVoltage( HJTypes::VoltageBipolarLong reading,
                                     HJTypes::ResistanceHigh high /*= HJTypes::ResistanceHigh::NotFitted*/,
                                     HJTypes::ResistanceHigh low /*= HJTypes::ResistanceHigh::NotFitted*/,
                                     HJTypes::ResistanceHigh inputImpedance /*= HJTypes::ResistanceHigh::NotFitted*/ )
    {
        // IMHO it would be better if this didn't need to check the validity of *ANYTHING* except for the reading.
        // We should be able to assume you have already checked all that before going to the trouble of reading the ADC (as that
        // is the most expensive operation by far). But that's not the case is reality...

        if ( !IsValid( high ) || !IsValid( low ) || !IsValid( inputImpedance ) || !IsValid( reading ) )
        {
            // Something is wrong :(
            return HJTypes::Voltage::Error;
        }
        if ( reading == HJTypes::VoltageBipolarLong::NotFitted )
        {
            return HJTypes::Voltage::NotFitted;
        }

        // If *BOTH* high and low are NotFitted, treat this as no resistor divider.
        // Set dummy values then handle as normal below.
        if ( ( high == HJTypes::ResistanceHigh::NotFitted ) && ( low == HJTypes::ResistanceHigh::NotFitted ) )
        {
            // Dummy values to give a resistor divider of 1
            high = HJTypes::ResistanceHigh::FromConstant( 0 );
            low = HJTypes::ResistanceHigh::Maximum;
            // NOTE that this also means that input impedance is irrelevant...
            inputImpedance = HJTypes::ResistanceHigh::NotFitted;
        }
        // This one preserves existing behaviour, but I find it quite weird as it depends on only having ONE of these
        // as 'NotFitted'...
        else if ( ( high == HJTypes::ResistanceHigh::NotFitted ) || ( low == HJTypes::ResistanceHigh::NotFitted ) )
        {
            return HJTypes::Voltage::NotFitted;
        }
        else
        {
            // ALL resistors are 'Fitted' (or at least, NOT Not-Fitted)
        }

        if ( inputImpedance != HJTypes::ResistanceHigh::NotFitted )
    {
            // An input impedance has been specified - Need to add this in parallel with 'low'
            low = HJTypes::ResistanceHigh{ (HJTypes::ResistanceHigh::BaseT)( (uint32_t)low * inputImpedance /
                                                                             ( (uint32_t)low + inputImpedance ) ) };
    }
        // NOTE that a 'low' R value of '0' will return 0 V - `CorrectForVoltageDividerAndGain()` protects itself from a divide-by-zero
        return CorrectForVoltageDividerAndGain( reading, (uint32_t)high, (uint32_t)low );
            }


    HJTypes::TemperatureBipolarShortish InterpretADCReadingAsTemperature( int32_t reading )
    {
        /// Scale used to convert 0.1 deg C to deg C.
        static const int32_t temperatureReadingToDegreesDivider = 10;
        HJTypes::TemperatureBipolarShortish temperatureInDegrees;

        temperatureInDegrees = Convert::IntegerTo<HJTypes::TemperatureBipolarShortish>( Divide( reading, temperatureReadingToDegreesDivider ) );

        if ( !IsInRange( temperatureInDegrees ) )
        {
            temperatureInDegrees = HJTypes::TemperatureBipolarShortish::Error;
        }

        return temperatureInDegrees;
    }


    namespace
    {
        /// Convert a value of a percentage-like HamJet::Types type to Integer.
        /// If the value is not In-Range, returns the Error Value.
        ///
        template <typename IntT, typename T>
        IntT PercentageTo( T value, IntT errorValue )
        {
            IntT returnValue = errorValue;
            if ( HamJet::Types::IsInRange( value ) )
            {
                value = HamJet::Data::Utilities::ClampToNominalLimits( value );
                returnValue = HamJet::Data::Utilities::Convert::ToInteger<IntT>( value );
            }
            return returnValue;
        }
    }

    /// Convert a Signal to a percentage value between 0 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns UINT8_MAX when the value is out of range.
    ///
    uint8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::Signal value )
    {
        return PercentageTo<uint8_t>( value, UINT8_MAX );
    }

    /// Convert a SignalBipolar to a percentage value between -100 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::SignalBipolar value )
    {
        return PercentageTo<int8_t>( value, INT8_MAX );
    }

    /// Convert a PercentageShort to a percentage value between 0 and 100.
    /// Clamps to Nominal Maximum/Minimum values.
    /// Returns UINT8_MAX when the value is out of range.
    ///
    uint8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShort value )
    {
        return PercentageTo<uint8_t>( value, UINT8_MAX );
    }

    /// Convert a PercentageShortBipolar to a percentage value between -100 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShortBipolar value )
    {
        return PercentageTo<int8_t>( value, INT8_MAX );
    }

    /// Convert a PercentageBipolar to a percentage value between -100 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageBipolar value )
    {
        return PercentageTo<int8_t>( value, INT8_MAX );
    }

    /// Convert a PercentageShorter to a percentage value between 0 and 100.
    /// Returns INT8_MAX when the value is out of range.
    ///
    int8_t ConvertToPercentageInteger( HamJet::Types::HJTypes::PercentageShorter value )
    {
        return PercentageTo<int8_t>( value, INT8_MAX );
    }

    HJTypes::PercentageUnipolar AddWithClamp( HJTypes::PercentageUnipolar left, HJTypes::PercentageBipolar right,
                                              HJTypes::PercentageUnipolar minimum/*=HamJet::Types::HJTypes::PercentageUnipolar::Minimum*/,
                                              HJTypes::PercentageUnipolar maximum/*=HamJet::Types::HJTypes::PercentageUnipolar::Maximum*/)
    {
        HJTypes::PercentageUnipolar returnValue = HJTypes::PercentageUnipolar::Error;

        if ( IsInRange( left ) )
        {
            if ( IsInRange( right ) )
            {
                // signed addition is important here
                static_assert( HJTypes::PercentageUnipolar::Scale == HJTypes::PercentageBipolar::Scale,
                               "PercentageUnipolar and PercentageBipolar scales are not compatible for addition" );
                int16_t value = left + right;

                // Perform clamping, as required
                if ( value < minimum )
                {
                    returnValue = minimum;
                }
                else if ( value > maximum )
                {
                    returnValue = maximum;
                }
                else
                {
                    returnValue = HJTypes::PercentageUnipolar( value );
                }
            }
            else if ( right == HJTypes::PercentageBipolar::NotFitted )
            {
                // out 'offset' is not fitted, just return the left value
                returnValue = left;
            }
            else
            {
                // right operand is Error or Unknown ... so return 'Error'
            }
        }
        else
        {
            // left operand is out of range ... just return whatever that is
            returnValue = left;
        }
        return returnValue;
    }

    AVX3Types::TrackbarAxisFeedback MapToFourSectionTrackbarAxisFeedback( HJTypes::PercentageBipolarShortish value )
    {
        static const int32_t tenPercentMin = ( HJTypes::PercentageBipolarShortish::Minimum / 10 );
        static const int32_t tenPercentMax = ( HJTypes::PercentageBipolarShortish::Maximum / 10 );

        // NOTE: 'Not Fitted' returns 0 and everything invalid is 'Error'
        AVX3Types::TrackbarAxisFeedback feedback = (HJTypes::PercentageBipolarShortish::NotFitted == value) ? AVX3Types::TrackbarAxisFeedback::FromConstant( 0 )
                                                                                                            : AVX3Types::TrackbarAxisFeedback::Error;
        if ( IsInRange( value ) )
        {
            if ( ( value ) <= 7 * tenPercentMin )
            {
                feedback = -4;
            }
            else if ( value <= 5 * tenPercentMin )
            {
                feedback = -3;
            }
            else if ( value <= 3 * tenPercentMin )
            {
                feedback = -2;
            }
            else if ( value <= tenPercentMin )
            {
                feedback = -1;
            }
            else if ( value >= 7 * tenPercentMax )
            {
                feedback = 4;
            }
            else if ( value >= 5 * tenPercentMax )
            {
                feedback = 3;
            }
            else if ( value >= 3 * tenPercentMax )
            {
                feedback = 2;
            }
            else if ( value >= tenPercentMax )
            {
                feedback = 1;
            }
            else
            {
                feedback = 0;
            }
        }
        return feedback;
    }

    AVX3Types::TrackbarAxisFeedback MapToThreeSectionTrackbarAxisFeedback( HJTypes::PercentageBipolarShortish value )
    {
        static const int32_t tenPercentMin = ( HJTypes::PercentageBipolarShortish::Minimum / 10 );
        static const int32_t tenPercentMax = ( HJTypes::PercentageBipolarShortish::Maximum / 10 );

        // NOTE: 'Not Fitted' returns 0 and everything invalid is 'Error'
        AVX3Types::TrackbarAxisFeedback feedback = (HJTypes::PercentageBipolarShortish::NotFitted == value) ? AVX3Types::TrackbarAxisFeedback::FromConstant( 0 )
                                                                                                            : AVX3Types::TrackbarAxisFeedback::Error;
        if ( IsInRange( value ) )
        {
            if ( value <= 7 * tenPercentMin )
            {
                feedback = -3;
            }
            else if ( value <= 4 * tenPercentMin )
            {
                feedback = -2;
            }
            else if ( value <= tenPercentMin )
            {
                feedback = -1;
            }
            else if ( value >= 7 * tenPercentMax )
            {
                feedback = 3;
            }
            else if ( value >= 4 * tenPercentMax )
            {
                feedback = 2;
            }
            else if ( value >= tenPercentMax )
            {
                feedback = 1;
            }
            else
            {
                feedback = 0;
            }
        }
        return feedback;
    }

    AVX3Types::NetworkContext ConvertToNetworkContext( HJTypes::PropulsionLineLocation location )
    {
        switch ( location )
        {
        case HJTypes::PropulsionLineLocation::PortOuter:
            return AVX3Types::NetworkContext::PortOuter;
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            return AVX3Types::NetworkContext::StarboardOuter;
        case HJTypes::PropulsionLineLocation::PortInner:
            return AVX3Types::NetworkContext::PortInner;
        case HJTypes::PropulsionLineLocation::StarboardInner:
            return AVX3Types::NetworkContext::StarboardInner;
        case HJTypes::PropulsionLineLocation::Centre:
            return AVX3Types::NetworkContext::Centre;
        case HJTypes::PropulsionLineLocation::CentrePort:
            return AVX3Types::NetworkContext::CentrePort;
        case HJTypes::PropulsionLineLocation::CentreStarboard:
            return AVX3Types::NetworkContext::CentreStarboard;
        case HJTypes::PropulsionLineLocation::Unknown:
            // Don't ASSERT here - the CCU may legitimately not know it's Location...
            return AVX3Types::NetworkContext::Unknown;
        default:
            _DEBUG_ASSERT_INFO_( false, "Unknown PropulsionLineLocation - Code extension required!" );
            return AVX3Types::NetworkContext::Error;
        }
    }

    AVX3Types::SystemContext ConvertToSystemContext( HJTypes::PropulsionLineLocation location )
    {
        switch ( location )
        {
        case HJTypes::PropulsionLineLocation::PortOuter:
            return AVX3Types::SystemContext::PortOuter;
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            return AVX3Types::SystemContext::StarboardOuter;
        case HJTypes::PropulsionLineLocation::PortInner:
            return AVX3Types::SystemContext::PortInner;
        case HJTypes::PropulsionLineLocation::StarboardInner:
            return AVX3Types::SystemContext::StarboardInner;
        case HJTypes::PropulsionLineLocation::Centre:
            return AVX3Types::SystemContext::Centre;
        case HJTypes::PropulsionLineLocation::CentrePort:
            return AVX3Types::SystemContext::CentrePort;
        case HJTypes::PropulsionLineLocation::CentreStarboard:
            return AVX3Types::SystemContext::CentreStarboard;
        case HJTypes::PropulsionLineLocation::Unknown:
            // Don't ASSERT here - the CCU may legitimately not know it's Location...
            return AVX3Types::SystemContext::None;
        default:
            _DEBUG_ASSERT_INFO_( false, "Unknown PropulsionLineLocation - Code extension required!" );
            return AVX3Types::SystemContext::Error;
        }
    }

    AVX3Types::SystemContext ConvertGlobalControlStationIndexToSystemContext( uint32_t globalControlStationIndex )
    {
        switch ( globalControlStationIndex )
        {
        case 0:
            return AVX3Types::SystemContext::ControlStation0;
        case 1:
            return AVX3Types::SystemContext::ControlStation1;
        case 2:
            return AVX3Types::SystemContext::ControlStation2;
        case 3:
            return AVX3Types::SystemContext::ControlStation3;
        case 4:
            return AVX3Types::SystemContext::ControlStation4;
        case 5:
            return AVX3Types::SystemContext::ControlStation5;
        default:
            return AVX3Types::SystemContext::Error;
        }
    }

    bool IsControlStationBased( AVX3Types::SystemContext systemContext )
    {
        return ( ( systemContext == AVX3Types::SystemContext::ControlStation0 ) ||
                 ( systemContext == AVX3Types::SystemContext::ControlStation1 ) ||
                 ( systemContext == AVX3Types::SystemContext::ControlStation2 ) ||
                 ( systemContext == AVX3Types::SystemContext::ControlStation3 ) ||
                 ( systemContext == AVX3Types::SystemContext::ControlStation4 ) ||
                 ( systemContext == AVX3Types::SystemContext::ControlStation5 ) );
    }

    bool IsRemoteEngineeringStationBased( AVX3Types::SystemContext systemContext )
    {
        return ( ( systemContext == AVX3Types::SystemContext::Vessel ) ||
                 ( systemContext == AVX3Types::SystemContext::Hybrid ) );
    }

    bool IsPropulsionLineBased( AVX3Types::SystemContext systemContext )
    {
        return ( ( systemContext == AVX3Types::SystemContext::PortOuter ) ||
                 ( systemContext == AVX3Types::SystemContext::PortInner ) ||
                 ( systemContext == AVX3Types::SystemContext::CentrePort ) ||
                 ( systemContext == AVX3Types::SystemContext::Centre ) ||
                 ( systemContext == AVX3Types::SystemContext::CentreStarboard ) ||
                 ( systemContext == AVX3Types::SystemContext::StarboardInner ) ||
                 ( systemContext == AVX3Types::SystemContext::StarboardOuter ) );
    }

    bool IsPropulsionLineBased( AVX3Types::NetworkContext networkContext )
    {
        return ( ( networkContext == AVX3Types::NetworkContext::PortOuter ) ||
                 ( networkContext == AVX3Types::NetworkContext::PortInner ) ||
                 ( networkContext == AVX3Types::NetworkContext::CentrePort ) ||
                 ( networkContext == AVX3Types::NetworkContext::Centre ) ||
                 ( networkContext == AVX3Types::NetworkContext::CentreStarboard ) ||
                 ( networkContext == AVX3Types::NetworkContext::StarboardInner ) ||
                 ( networkContext == AVX3Types::NetworkContext::StarboardOuter ) );
    }

    bool IsGearboxOutputFunction( HJTypes::OutputFunction function )
    {
        return ( function == HJTypes::OutputFunction::DriveGearboxSolenoid ) ||
               ( function == HJTypes::OutputFunction::NeutralGearboxSolenoid ) ||
               ( function == HJTypes::OutputFunction::BackflushGearboxSolenoid );
    }

    bool IsGearboxInputFunction( HJTypes::InputFunction function )
    {
        return ( function == HJTypes::InputFunction::DriveGearboxFeedback ) ||
               ( function == HJTypes::InputFunction::NeutralGearboxFeedback ) ||
               ( function == HJTypes::InputFunction::BackflushGearboxFeedback );
    }

    bool IsEngineOnlyOutputFunction( HJTypes::OutputFunction function )
    {
        return ( function == HJTypes::OutputFunction::EngineIgnition ) ||
               ( function == HJTypes::OutputFunction::EngineRunning ) ||
               ( function == HJTypes::OutputFunction::EngineStart ) ||
               ( function == HJTypes::OutputFunction::EngineStartInterlock );
    }

    bool IsAuxiliaryClutchOutputFunction( HamJet::Types::HJTypes::OutputFunction function )
    {
        return ( function == HJTypes::OutputFunction::AuxiliaryClutchEngage ) ||
               ( function == HJTypes::OutputFunction::AuxiliaryClutchDisengage );
    }

    const char* ToFriendlySerialNumberString( HJTypes::GUID28 guid, uint_fast8_t maxSignificantDigits /*=1*/ )
    {
        static char localBuffer[] = "123456...789";

        // Catch special values early
        if ( !IsInRange( guid ) )
        {
            return HJTypes::GUID28::ToString( guid );
        }

        // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
        // Which maps to GUID as  = 0YYDDDNNN
        // These are to be displayed as "1[xxxxx]...NNN" or "1[xxxxx]..." + {GUID % 1000}

        // Add the "1" to any PROPER GUIDs - i.e. anything that looks like it was a REAL Unit made since 2013
        // Max GUID28 = 0xFFFFFFE => 268435454
        // GUID >= 100000000 => FAKE - Unchanged    => E.g 123456789 => "1[xxxxx]...789"
        // GUID >   13000000 => REAL - add the '1'  => E.g 015123456 => "1[xxxxx]...456"
        // GUID <=  13000000 => FAKE - Unchanged    => E.g 000080012 => "0[xxxxx]...012"
        if ( (100000000uL > guid) && (guid > 13000000uL) )
        {
            guid = guid + 100000000uL;
        }

        if ( maxSignificantDigits < 1 )
        {
            maxSignificantDigits = 1;
        }
        if ( maxSignificantDigits > 6 )
        {
            maxSignificantDigits = 6;
        }
        uint32_t divisor = 100000000uL;
        uint32_t min = 1uL;
        for ( ; maxSignificantDigits > 1; maxSignificantDigits-- )
        {
            divisor /= 10uL;
            min *= 10uL;
        }
        while ( ((guid / divisor) < min) && (divisor > 1000uL) )
        {
            divisor /= 10uL;
        }
        StringHelper::Format( localBuffer, sizeof( localBuffer ), "%u...%03u", guid / divisor, guid % 1000uL );

        return localBuffer;
    }

}