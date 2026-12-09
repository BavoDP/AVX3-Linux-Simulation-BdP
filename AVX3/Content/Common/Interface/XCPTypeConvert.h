/// Converts HJ Types into XC Types, and vice versa.
///

#pragma once

// Includes
#include <type_traits>
#include <optional>

// ALWAYS #include Types before 'Convert' (or anything that might #include 'Convert').
// We include ALL Types that might be in play - even if we don't currently need them. This is to avoid getting caught out later...
#include "XCTypes/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Geometry.h"


// Defines

// Types

namespace AVX3
{

    // Numeric Type conversions => XCType

    template<typename XCT, typename FromT>
    constexpr XCT ConvertViaFloatTo( FromT value, float scale )
    {
        if ( !HamJet::Types::IsInRange( value ) )
        {
            // We need to scale but we have no comparable thing in XCP-land -
            // the best we can do is 'Unknown/Error', which are generally the same value.
            // Error is usually not part of the XCP spec, however it is required as part of our Numeric Types concept
            // to work with our existing conversion functions. So in most cases, Error is just an alias for Unknown.
            // Even if it is a different value, Error is probably the correct thing to report here as it is a case we have failed to handle
            // This is also the same as what Convert::TypeTo would give in this case, because consistent interfaces are double-plus good.
            return XCT::Error;
        }
        else
        {
            return HamJet::Data::Utilities::Convert::FloatTo<XCT>( HamJet::Data::Utilities::Convert::ToFloat( value ) * scale, true );
        }
    }

    // Most conversions are able to use Convert::TypeTo, however some require a specific implementation due to differences in units and
    // conventions between HJTypes and XCTypes. These are handled by the extra compile-time conditions in this function.
    // Note that this handling is not exhaustive, it only covers current use cases.
    // Whenever using this function with new types it should be checked for completeness.
    template<typename XCT, typename FromT>
    constexpr XCT ToNumericXCType( FromT other )
    {
        using namespace HamJet::Types;
        using namespace HamJet::RTE::Math;

        // Perform NotFitted handling for types that have it before doing anything else.
        // If XCT does not, and FromT does, it will be converted to XCT::Error below.
        if constexpr ( HamJet::Data::Utilities::HasNotFitted<XCT>::value && HamJet::Data::Utilities::HasNotFitted<FromT>::value )
        {
            if ( other == FromT::NotFitted )
            {
                return XCT::NotFitted;
            }
        }

        // Note that while this looks like a lot of branching, it is actually creating multiple instances of this function,
        // with only the code used by the branch contained within. That is, all of this branching is removed at compile time
        // and replaced with a set of overloaded function template specialisations.
        if constexpr ( ( std::is_same_v<XCT, XCTypes::ErrorDistance> && std::is_same_v<FromT, HJTypes::DistanceLowBipolar> ) ||
                       ( std::is_same_v<XCT, XCTypes::Velocity> && std::is_same_v<FromT, HJTypes::VelocityBipolar> ) )
        {
            // Distance, Low, Bipolar is in 0.1 m - XCTypes::Error, Distance is in mm
            // Velocity, Bipolar is in m/s - XCTypes::Velocity is in mm/s
            // - need to multiply by 1000
            return ConvertViaFloatTo<XCT>( other, 1000.0f );
        }
        else if constexpr ( std::is_same_v<XCT, XCTypes::RateOfTurn> && std::is_same_v<FromT, HJTypes::AngularVelocityBipolar> )
        {
            // The HJType is in Radians, and the XCType is in Degrees.
            // Note that we always clamp to range as Angular Velocity goes +/- ~188 deg and Rate Of Turn only goes to +/- 62.58 deg
            // So we must clamp so that it doesn't error at the top end
            return ConvertViaFloatTo<XCT>( other, RadiansToDegreesScale<float> );
        }
        else if constexpr ( std::is_same_v<XCT, XCTypes::Heading> && std::is_same_v<FromT, HJTypes::AngleRadians> )
        {
            // Note that Heading goes up to 359.99 and AngleRadians goes to ~360.00
            // So we 'wrap' at the very top end so 360.00 => 0.0
            if ( other == FromT::Maximum )
            {
                return XCT::Minimum;
            }
            // The HJType is in Radians, and the XCType is in Degrees.
            return ConvertViaFloatTo<XCT>( other, RadiansToDegreesScale<float> );
        }
        else if constexpr ( ( std::is_same_v<XCT, XCTypes::Heading> && std::is_same_v<FromT, HJTypes::AngleDegrees> ) ||
                            ( std::is_same_v<XCT, XCTypes::Heading> && std::is_same_v<FromT, HJTypes::AngleDegreesShortish> ) )
        {
            // Note that Heading goes up to 359.99 and: AngleDegrees goes to 360.00; AngleDegreesShortish goes to 360.0
            // So we 'wrap' at the very top end so 360.00 => 0.0
            if ( other == FromT::Maximum )
            {
                return XCT::Minimum;
            }
            // No special handling performed, just use the basic conversion function
            return HamJet::Data::Utilities::Convert::TypeTo<XCT>( other );
        }
        else if constexpr ( std::is_same_v<XCT, XCTypes::ErrorAngular> && std::is_same_v<FromT, HJTypes::AngleDegreesBipolarShortish> )
        {
            // Angle, Degrees, Bipolar, Shortish is in degrees - XCTypes::Error, Angular is in mrad
            // - need to convert to radians and then multiply by 1000
            return ConvertViaFloatTo<XCT>( other, 1000.0f * DegreesToRadiansScale<float> );
        }
        else if constexpr ( std::is_same_v<XCT, XCTypes::PercentageShort> && std::is_same_v<FromT, HJTypes::PercentageShort> )
        {
            if ( other == FromT::OK )
            {
                // "OK" = 100%
                return HamJet::Data::Utilities::Convert::ConstantTo<XCT>( 100 );
            }
            // Any other special value will be returned as 'Error' (e.g. Out Of Limit)
        }
        else if constexpr ( std::is_same_v<XCT, XCTypes::RPM> && std::is_same_v<FromT, HJTypes::RPM> )
        {
            if ( other == FromT::Running )
            {
                // PENDING:(WLF:-XCIU-:) We have no comparable value in XCP. We could return some non-zero value, but what???
                // Seeing this value from the AVX-side means the engine is running but we have no means to measure the actual RPM.
                // Since we also provide "Engine Is Running" separately, we will set this to "Not Fitted" here.
                // I'm open to other ideas...
                return XCT::NotFitted;
            }
            else if ( other == FromT::Stopped )
            {
                // We have no comparable value in XCP - return a Zero value...
                return XCT::Minimum;
            }
            else
            {
                // Any other special value will be returned as 'Error' (Invalid Calibration / OOR / OOR-High / OOR-Low)
                // XCP RPM and AVX RPM have different Maximums, but TypeTo<>() will automagically take care of that for us and will clamp
                // Continue to end
            }
        }
        else if constexpr ( HamJet::Data::Utilities::HasUnlimited<XCT>::value && HamJet::Data::Utilities::HasOutOfRangeHigh<FromT>::value )
        {
            if ( other == FromT::OutOfRangeHigh )
            {
                return XCT::Unlimited;
            }
            // Continue to normal TypeTo conversion
        }
        // PENDING - This special handling could be avoided if we made TypeTo a bit smarter - see http://hamctl-reviewboard/reviews/r/4215/
        else if constexpr ( HamJet::Data::Utilities::HasOutOfRangeHigh<XCT>::value && HamJet::Data::Utilities::HasOutOfRangeHigh<FromT>::value )
        {
            if ( other == FromT::OutOfRangeHigh )
            {
                return XCT::OutOfRangeHigh;
            }
            // Continue to normal TypeTo conversion
        }
        else
        {
            // No special values or scaling to handle (or there's another branch to add here...)
        }
        // No special handling performed, just use the basic conversion function - but with "Clamp-To-Range". This ensures that an in-range
        // input will always result in an in-range output.
        return HamJet::Data::Utilities::Convert::TypeTo<XCT>( other );
    }


    // Numeric Type conversions => Non-XCTypes

    // Same comments as for ToNumericXCType apply... the key point being:
    // "Whenever using this function with new types it should be checked for completeness."
    template<typename ToT, typename XCT>
    constexpr ToT ToNumericNonXCType( XCT other )
    {
        using namespace HamJet::Types;
        using namespace HamJet::RTE::Math;

        // Perform NotFitted handling for types that have it before doing anything else.
        // If either one does not, it will be converted to ToT::Error below.
        if constexpr ( HamJet::Data::Utilities::HasNotFitted<ToT>::value && HamJet::Data::Utilities::HasNotFitted<XCT>::value )
        {
            if ( other == XCT::NotFitted )
            {
                return ToT::NotFitted;
            }
        }

        if constexpr ( ( std::is_same_v<ToT, HJTypes::DistanceLowBipolar> && std::is_same_v<XCT, XCTypes::ErrorDistance> ) ||
                       ( std::is_same_v<ToT, HJTypes::VelocityBipolar> && std::is_same_v<XCT, XCTypes::Velocity> ) )
        {
            // XCTypes::Error, Distance is in mm - Distance, Low, Bipolar is in 0.1 m
            // XCTypes::Velocity is in mm/s - Velocity, Bipolar is in m/s
            //  => need to divide by 1000
            return ConvertViaFloatTo<ToT>( other, 0.001f );
        }
        else if constexpr ( std::is_same_v<ToT, HJTypes::AngularVelocityBipolar> && std::is_same_v<XCT, XCTypes::RateOfTurn> )
        {
            // The XCType is in Degrees, and the HJType is in Radians.
            // Rate Of Turn only goes to +/- 62.58 deg/s while Angular Velocity goes +/- ~188 deg/s.
            return ConvertViaFloatTo<ToT>( other, DegreesToRadiansScale<float> );
        }
        else if constexpr ( std::is_same_v<ToT, HJTypes::AngularVelocity> && std::is_same_v<XCT, XCTypes::MaximumRateOfTurn> )
        {
            // The XCType is in Degrees, and the HJType is in Radians.
            // Maximum Rate Of Turn is limited to 0.25 - 63.25 deg/s while Angular Velocity goes +/- ~188 deg.
            // The desired behaviour is that for anything out-of-range, NO maximum rate of turn will be applied. The rate of turn will be unlimited.
            if ( !IsInRange( other ) )
            {
                return ToT::Maximum;
            }
            return ConvertViaFloatTo<ToT>( other, DegreesToRadiansScale<float> );
        }
        else
        {
            // No special values or scaling to handle (or there's another branch to add here...)
        }
        // No special handling performed, just use the basic conversion function - but with "Clamp-To-Range". This ensures that an in-range
        // input will always result in an in-range output.
        return HamJet::Data::Utilities::Convert::TypeTo<ToT, XCT>( other );
    }


    // Special Numeric conversions

    // The XCP treats the whole and fraction parts of coordinates separately
    void SplitLatitudeDegreesAndFractions( HamJet::Types::HJTypes::AngleDegreesBipolarLong latitude,
                                           HamJet::Types::XCTypes::LatitudeDegrees& degrees, HamJet::Types::XCTypes::FractionOfADegree& fraction );
    void SplitLongitudeDegreesAndFractions( HamJet::Types::HJTypes::AngleDegreesBipolarLong longitude,
                                            HamJet::Types::XCTypes::LongitudeDegrees& degrees, HamJet::Types::XCTypes::FractionOfADegree& fraction );


    // Enum Type conversions => XCTypes

    HamJet::Types::XCTypes::ShaftDirection ToShaftDirection( std::optional<HamJet::Types::HJTypes::GearboxState> gearboxState );
    HamJet::Types::XCTypes::Discrete ToDiscrete( HamJet::Types::HJTypes::Discrete value );
    HamJet::Types::XCTypes::Discrete ToDiscrete( std::optional<bool> latched );
    HamJet::Types::XCTypes::Discrete ToDiscrete( HamJet::Types::HJTypes::SwitchState value );
    HamJet::Types::XCTypes::TransmissionGear ToTransmissionGear( std::optional<HamJet::Types::HJTypes::GearboxState> gearboxState );
    HamJet::Types::XCTypes::ShaftBrakeStatus ToShaftBrakeStatus( HamJet::Types::HJTypes::ShaftBrakeStatus value );
    HamJet::Types::XCTypes::AdvancedControlMode ToAdvancedControlMode( HamJet::Types::HJTypes::ControlMode mode,
                                                                       HamJet::Types::HJTypes::ControlAction action );
    HamJet::Types::XCTypes::ElectricMachineMode ToElectricMachineMode( HamJet::Types::HJTypes::ElectricMachineMode mode );
    HamJet::Types::XCTypes::OperationalStatus ToOperationalStatus( HamJet::Types::HJTypes::OperationalStatus status );
    HamJet::Types::XCTypes::OperationalStatus ToOperationalStatus( HamJet::Types::HJTypes::Discrete status );
    HamJet::Types::XCTypes::MonitoredStatus ToMonitoredStatus( HamJet::Types::HJTypes::MonitoredStatus status );
    HamJet::Types::XCTypes::VesselPowerMode ToVesselPowerMode( HamJet::Types::AVX3Types::VesselPowerMode mode );
    HamJet::Types::XCTypes::PropulsionLinePowerMode ToPropulsionLinePowerMode( HamJet::Types::AVX3Types::PropulsionLinePowerMode mode );
    HamJet::Types::XCTypes::ElectricalSystemStartStopStatus ToElectricalSystemStartStopStatus( HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus status );
    HamJet::Types::XCTypes::ElectricalSystemPowerMode ToElectricalSystemPowerMode( HamJet::Types::AVX3Types::ElectricalSystemPowerMode mode );
    HamJet::Types::XCTypes::ShoreChargingChargeState ToShoreChargingChargeState( HamJet::Types::HJTypes::ShoreChargingChargeState state );

    // Enum Type conversions => Non-XCTypes

    HamJet::Types::HJTypes::GearboxState ToGearboxState( HamJet::Types::XCTypes::TransmissionGear gear );
    HamJet::Types::HJTypes::ElectricMachineMode ToElectricMachineMode( HamJet::Types::XCTypes::ElectricMachineMode mode );
    HamJet::Types::HJTypes::EnergyStorageSystemStatus ToEnergyStorageSystemStatus( HamJet::Types::XCTypes::EnergyStorageSystemStatus mode );
    HamJet::Types::HJTypes::Discrete ToDiscrete( HamJet::Types::XCTypes::Discrete state );
    HamJet::Types::HJTypes::OperationalStatus ToOperationalStatus( HamJet::Types::XCTypes::OperationalStatus status );

}
// namespace AVX3
