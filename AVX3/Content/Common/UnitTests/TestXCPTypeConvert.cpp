/// Test the HJ to XCP Type converters
///

// Includes
#include "gtest/gtest.h"

#include "XCPTypeConvert.h"
#include "Utilities.h"
#include "HamRTime/Collections/IncrementIterator.h"

using namespace AVX3;
using namespace AVX3::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;


class TestXCPTypeConvert : public testing::Test
{
public:

    // These functions are for Tests of specific conversion use-cases of XCIUControlInterface `XCPOutputManager` class.
    // They need to be kept aligned with that code to be of any real use...
    static XCTypes::PercentageShortish ConvertToBipolar( HJTypes::SignalBipolar input )
    {
        return ToNumericXCType<XCTypes::PercentageShortish>( ClampToNominalLimits( input ) );
    }

    static XCTypes::PercentageShortish ConvertToUnipolar( HJTypes::SignalBipolar input )
    {
        auto unipolarValue = Depolarise<HJTypes::PercentageUnipolar>( input );
        return ToNumericXCType<XCTypes::PercentageShortish>( unipolarValue );
    }

    static XCTypes::PercentageShortish ConvertToReverse( HJTypes::SignalBipolar input )
    {
        return ToNumericXCType<XCTypes::PercentageShortish>( ApplyCombinedLeverReverseCurve( ClampToNominalLimits( input ),
                                                                                             HJTypes::SignalBipolar::FromConstant( 0 ),
                                                                                             CombinedReverseSaturation ) );
    }

    XCTypes::PercentageShortish ConvertToThrottle( HJTypes::SignalBipolar input )
    {
        return ToNumericXCType<XCTypes::PercentageShortish>( ApplyCombinedLeverThrottleCurve( ClampToNominalLimits( input ),
                                                                                              CombinedThrottleDeadband,
                                                                                              CombinedThrottleSaturation,
                                                                                              HJTypes::PercentageUnipolar::NominalMaximum ) );
    }

};

TEST_F( TestXCPTypeConvert, TestPercentageShort )
{
    HJTypes::PercentageShort hjValue = FloatTo<HJTypes::PercentageShort>( 33 );
    XCTypes::PercentageShort xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_FLOAT_EQ( ToFloat( hjValue ), ToFloat( xcValue ) );

    hjValue = HJTypes::PercentageShort::Minimum;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( ToFloat( hjValue ), xcValue );

    hjValue = HJTypes::PercentageShort::Maximum;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( ToFloat( hjValue ), xcValue );

    hjValue = HJTypes::PercentageShort::NotFitted;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( XCTypes::PercentageShort::NotFitted, xcValue );

    hjValue = HJTypes::PercentageShort::Error;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( XCTypes::PercentageShort::Error, xcValue );

    hjValue = HJTypes::PercentageShort::OK;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( FloatTo<XCTypes::PercentageShort>( 100.0f ), xcValue );

    hjValue = HJTypes::PercentageShort::OutOfLimit;
    xcValue = ToNumericXCType<XCTypes::PercentageShort>( hjValue );
    ASSERT_EQ( XCTypes::PercentageShort::Error, xcValue );

}


TEST_F( TestXCPTypeConvert, TestErrorDistance )
{
    HJTypes::DistanceLowBipolar hjValue = FloatTo<HJTypes::DistanceLowBipolar>( 12.1f );
    XCTypes::ErrorDistance xcValue = ToNumericXCType<XCTypes::ErrorDistance>( hjValue );
    // Distance, Low, Bipolar is in 0.1 m - Error, Distance is in mm - need to multiply by 1000
    ASSERT_FLOAT_EQ( 12100, ToFloat( xcValue )  );

    hjValue = FloatTo<HJTypes::DistanceLowBipolar>( 33 );
    xcValue = ToNumericXCType<XCTypes::ErrorDistance>( hjValue );
    ASSERT_EQ( XCTypes::ErrorDistance::Maximum, xcValue );

    hjValue = FloatTo<HJTypes::DistanceLowBipolar>( -33 );
    xcValue = ToNumericXCType<XCTypes::ErrorDistance>( hjValue );
    ASSERT_EQ( XCTypes::ErrorDistance::Minimum, xcValue );

    hjValue = HJTypes::DistanceLowBipolar::NotFitted;
    xcValue = ToNumericXCType<XCTypes::ErrorDistance>( hjValue );
    ASSERT_EQ( XCTypes::ErrorDistance::NotFitted, xcValue );

    hjValue = HJTypes::DistanceLowBipolar::Error;
    xcValue = ToNumericXCType<XCTypes::ErrorDistance>( hjValue );
    ASSERT_EQ( XCTypes::ErrorDistance::Error, xcValue );
}

TEST_F( TestXCPTypeConvert, TestErrorAngular )
{
    HJTypes::AngleDegreesBipolarShortish hjValue = FloatTo<HJTypes::AngleDegreesBipolarShortish>( 12.1f );
    XCTypes::ErrorAngular xcValue = ToNumericXCType<XCTypes::ErrorAngular>( hjValue );
    // Angle, Degrees, Bipolar, Shortish is in degrees 0 Error, Angular is in mrad - need to multiply by 1000
    ASSERT_FLOAT_EQ( 211.2f, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::AngleDegreesBipolarShortish>( 180 );
    xcValue = ToNumericXCType<XCTypes::ErrorAngular>( hjValue );
    ASSERT_FLOAT_EQ( 3141.6f, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::AngleDegreesBipolarShortish>( -180 );
    xcValue = ToNumericXCType<XCTypes::ErrorAngular>( hjValue );
    ASSERT_FLOAT_EQ( -3141.6f, ToFloat( xcValue ) );

    hjValue = HJTypes::AngleDegreesBipolarShortish::NotFitted;
    xcValue = ToNumericXCType<XCTypes::ErrorAngular>( hjValue );
    ASSERT_EQ( XCTypes::ErrorAngular::NotFitted, xcValue );

    hjValue = HJTypes::AngleDegreesBipolarShortish::Error;
    xcValue = ToNumericXCType<XCTypes::ErrorAngular>( hjValue );
    ASSERT_EQ( XCTypes::ErrorAngular::Error, xcValue );
}

TEST_F( TestXCPTypeConvert, TestHeading )
{
    {
        // From "Angle Radians"
        auto hjValue = FloatTo<HJTypes::AngleRadians>( 1.23f );
        auto xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 70.47f, ToFloat( xcValue ) );

        hjValue = FloatTo<HJTypes::AngleRadians>( 3.1416f );
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 180.0f, ToFloat( xcValue ) );

        hjValue = FloatTo<HJTypes::AngleRadians>( 6.2831f );
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 359.99f, ToFloat( xcValue ) );

        // Test that 360.00 => 0.0f
        hjValue = HJTypes::AngleRadians::Maximum;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( 0.0f, ToFloat( xcValue ) );

        hjValue = HJTypes::AngleRadians::Minimum;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Minimum, xcValue );

        hjValue = HJTypes::AngleRadians::NotFitted;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Error, xcValue );

        hjValue = HJTypes::AngleRadians::Error;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Error, xcValue );
    }
    {
        // From "Angle Degrees"
        auto hjValue = FloatTo<HJTypes::AngleDegrees>( 12.34f );
        auto xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 12.34f, ToFloat( xcValue ) );

        hjValue = FloatTo<HJTypes::AngleDegrees>( 180.0f );
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 180.0f, ToFloat( xcValue ) );

        hjValue = FloatTo<HJTypes::AngleDegrees>( 359.99f );
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_FLOAT_EQ( 359.99f, ToFloat( xcValue ) );

        // Test that 360.00 => 0.0
        hjValue = HJTypes::AngleDegrees::Maximum;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( 0.0f, ToFloat( xcValue ) );

        hjValue = HJTypes::AngleDegrees::Minimum;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Minimum, xcValue );

        hjValue = HJTypes::AngleDegrees::NotFitted;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Error, xcValue );

        hjValue = HJTypes::AngleDegrees::Error;
        xcValue = ToNumericXCType<XCTypes::Heading>( hjValue );
        ASSERT_EQ( XCTypes::Heading::Error, xcValue );
    }
}


TEST_F( TestXCPTypeConvert, TestRateOfTurn )
{
    auto hjValue = FloatTo<HJTypes::AngularVelocityBipolar>( 0.69f );
    auto xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    // NOTE: There's a bit of poetic license for float's here - determined empirically
    ASSERT_FLOAT_EQ( 39.533897f, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::AngularVelocityBipolar>( 0.0f );
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    ASSERT_FLOAT_EQ( 0.0f, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::AngularVelocityBipolar>( -1.0f );
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    // NOTE: There's a bit of poetic license for float's here - determined empirically
    ASSERT_FLOAT_EQ( -57.295498f, ToFloat( xcValue ) );

    hjValue = HJTypes::AngularVelocityBipolar::Maximum;
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    ASSERT_FLOAT_EQ( 62.580055f, ToFloat( xcValue ) );

    hjValue = HJTypes::AngularVelocityBipolar::Minimum;
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    ASSERT_FLOAT_EQ( -62.580055f, ToFloat( xcValue ) );

    hjValue = HJTypes::AngularVelocityBipolar::NotFitted;
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    ASSERT_EQ( XCTypes::RateOfTurn::Unknown, xcValue );

    hjValue = HJTypes::AngularVelocityBipolar::Error;
    xcValue = ToNumericXCType<XCTypes::RateOfTurn>( hjValue );
    ASSERT_EQ( XCTypes::RateOfTurn::Error, xcValue );
}


TEST_F( TestXCPTypeConvert, TestVelocity )
{
    HJTypes::VelocityBipolar hjValue = FloatTo<HJTypes::VelocityBipolar>( 25.2f );
    XCTypes::Velocity xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    // Velocity, Bipolar is in 0.1 m/s - Velocity is in mm/s - need to multiply by 1000
    ASSERT_FLOAT_EQ( 25200, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::VelocityBipolar>( 32.7f );
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_FLOAT_EQ( 32700, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::VelocityBipolar>( -32.7f );
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_FLOAT_EQ( -32700, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::VelocityBipolar>( 25.2f );
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_FLOAT_EQ( 25200, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::VelocityBipolar>( 34 );
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_EQ( XCTypes::Velocity::Maximum, xcValue );

    hjValue = HJTypes::VelocityBipolar::Maximum;
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_EQ( XCTypes::Velocity::Maximum, xcValue );

    hjValue = HJTypes::VelocityBipolar::Minimum;
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_FLOAT_EQ( XCTypes::Velocity::Minimum, xcValue );

    hjValue = HJTypes::VelocityBipolar::NotFitted;
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_EQ( XCTypes::Velocity::Unknown, xcValue );

    hjValue = HJTypes::VelocityBipolar::Error;
    xcValue = ToNumericXCType<XCTypes::Velocity>( hjValue );
    ASSERT_EQ( XCTypes::Velocity::Error, xcValue );
}

TEST_F( TestXCPTypeConvert, TestSatellites )
{
    HJTypes::CountShorter hjValue = FloatTo<HJTypes::CountShorter>( 32 );
    XCTypes::Satellites xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( 32, xcValue );

    hjValue = HJTypes::CountShorter::Maximum;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( HJTypes::CountShorter::Maximum, xcValue );

    hjValue = HJTypes::CountShorter::Minimum;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( HJTypes::CountShorter::Minimum, xcValue );

    hjValue = HJTypes::CountShorter::NotFitted;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( XCTypes::Satellites::Unknown, xcValue );

    hjValue = HJTypes::CountShorter::Error;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( XCTypes::Satellites::Error, xcValue );

    hjValue = HJTypes::CountShorter::Unknown;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( XCTypes::Satellites::Unknown, xcValue );

    hjValue = HJTypes::CountShorter::OutOfRangeHigh;
    xcValue = ToNumericXCType<XCTypes::Satellites>( hjValue );
    ASSERT_EQ( XCTypes::Satellites::Unknown, xcValue );
}

TEST_F( TestXCPTypeConvert, TestHDOP )
{
    HJTypes::PercentageLowShort hjValue = FloatTo<HJTypes::PercentageLowShort>( 12.5f );
    XCTypes::HDOP xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( 125, xcValue );

    hjValue = FloatTo<HJTypes::PercentageLowShort>( 24.9f );
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_FLOAT_EQ( 24.9f, ToFloat( xcValue ) );

    hjValue = HJTypes::PercentageLowShort::Maximum;
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( HJTypes::PercentageLowShort::Maximum, xcValue );

    hjValue = HJTypes::PercentageLowShort::Minimum;
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( HJTypes::PercentageLowShort::Minimum, xcValue );

    hjValue = HJTypes::PercentageLowShort::NotFitted;
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( XCTypes::HDOP::Unknown, xcValue );

    hjValue = HJTypes::PercentageLowShort::Error;
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( XCTypes::HDOP::Error, xcValue );

    hjValue = HJTypes::PercentageLowShort::Unknown;
    xcValue = ToNumericXCType<XCTypes::HDOP>( hjValue );
    ASSERT_EQ( XCTypes::HDOP::Unknown, xcValue );
}

TEST_F( TestXCPTypeConvert, TestRPM )
{
    HJTypes::RPM hjValue = FloatTo<HJTypes::RPM>( 5214 );
    XCTypes::RPM xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_FLOAT_EQ( 5214.0f, ToFloat(xcValue) );

    hjValue = FloatTo<HJTypes::RPM>( 24 );
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_FLOAT_EQ( 24.0f, ToFloat( xcValue ) );

    hjValue = FloatTo<HJTypes::RPM>( 8031 );
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_FLOAT_EQ( 8031, ToFloat( xcValue ) );

    hjValue = HJTypes::RPM::Maximum;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Maximum, xcValue );

    hjValue = HJTypes::RPM::Minimum;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( HJTypes::RPM::Minimum, xcValue );

    hjValue = HJTypes::RPM::NotFitted;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::NotFitted, xcValue );

    hjValue = HJTypes::RPM::Error;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Error, xcValue );

    hjValue = HJTypes::RPM::OutOfRange;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Error, xcValue );

    hjValue = HJTypes::RPM::OutOfRangeHigh;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Error, xcValue );

    hjValue = HJTypes::RPM::OutOfRangeLow;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Error, xcValue );

    hjValue = HJTypes::RPM::InvalidCalibration;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Error, xcValue );

    hjValue = HJTypes::RPM::Stopped;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::Minimum, xcValue );

    hjValue = HJTypes::RPM::Running;
    xcValue = ToNumericXCType<XCTypes::RPM>( hjValue );
    ASSERT_EQ( XCTypes::RPM::NotFitted, xcValue );
}

TEST_F( TestXCPTypeConvert, TestLatitude )
{
    HJTypes::AngleDegreesBipolarLong latitude = FloatTo<HJTypes::AngleDegreesBipolarLong>(81.12f);

    XCTypes::LatitudeDegrees latitudeDegrees = XCTypes::LatitudeDegrees::Unknown;
    XCTypes::FractionOfADegree latitudeFraction = XCTypes::FractionOfADegree::Error;

    SplitLatitudeDegreesAndFractions( latitude, latitudeDegrees, latitudeFraction );

    ASSERT_EQ( ToFloat( latitude ), ToFloat<XCTypes::LatitudeDegrees>( latitudeDegrees ) +
                                    ToFloat<XCTypes::FractionOfADegree>( latitudeFraction ) );
    latitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( 91.2f );
    SplitLatitudeDegreesAndFractions( latitude, latitudeDegrees, latitudeFraction );
    ASSERT_EQ( XCTypes::LatitudeDegrees::Error, latitudeDegrees );
    ASSERT_EQ( XCTypes::FractionOfADegree::Error, latitudeFraction );


    latitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( -21.85f );
    latitudeDegrees = XCTypes::LatitudeDegrees::Unknown;
    latitudeFraction = XCTypes::FractionOfADegree::Error;
    SplitLatitudeDegreesAndFractions( latitude, latitudeDegrees, latitudeFraction );
    ASSERT_EQ( ToFloat( latitude ), ToFloat<XCTypes::LatitudeDegrees>( latitudeDegrees ) +
                                    ToFloat<XCTypes::FractionOfADegree>( latitudeFraction ) );

    latitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( 34.12345f );
    SplitLatitudeDegreesAndFractions( latitude, latitudeDegrees, latitudeFraction );
    ASSERT_EQ( XCTypes::LatitudeDegrees::FromConstant( 34 ), latitudeDegrees );
    // NOTE: There's a bit of poetic license for float's here - determined empirically
    ASSERT_EQ( XCTypes::FractionOfADegree::FromConstant( 0.1234512f ), latitudeFraction );

    latitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( -34.12345f );
    SplitLatitudeDegreesAndFractions( latitude, latitudeDegrees, latitudeFraction );
    ASSERT_EQ( XCTypes::LatitudeDegrees::FromConstant( -34 ), latitudeDegrees );
    // NOTE: There's a bit of poetic license for float's here - determined empirically
    ASSERT_EQ( XCTypes::FractionOfADegree::FromConstant( -0.1234512f ), latitudeFraction );
}


TEST_F( TestXCPTypeConvert, TestLongitude )
{
    HJTypes::AngleDegreesBipolarLong longitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( 123.45f );
    XCTypes::LongitudeDegrees longitudeDegrees = XCTypes::LatitudeDegrees::Unknown;
    XCTypes::FractionOfADegree longitudeFraction = XCTypes::LatitudeDegrees::Unknown;
    SplitLongitudeDegreesAndFractions( longitude, longitudeDegrees, longitudeFraction );
    ASSERT_EQ( ToFloat( longitude ), ToFloat<XCTypes::LongitudeDegrees>( longitudeDegrees ) +
                                     ToFloat<XCTypes::FractionOfADegree>( longitudeFraction ) );

   longitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( -176.54f );
   longitudeDegrees = XCTypes::LatitudeDegrees::Unknown;
   longitudeFraction = XCTypes::LatitudeDegrees::Unknown;
   SplitLongitudeDegreesAndFractions( longitude, longitudeDegrees, longitudeFraction );
   ASSERT_EQ( ToFloat( longitude ), ToFloat<XCTypes::LongitudeDegrees>( longitudeDegrees ) +
                                    ToFloat<XCTypes::FractionOfADegree>( longitudeFraction ) );


   longitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( 123.12345f );
   SplitLongitudeDegreesAndFractions( longitude, longitudeDegrees, longitudeFraction );
   ASSERT_EQ( XCTypes::LongitudeDegrees::FromConstant( 123 ), longitudeDegrees );
   // NOTE: There's a bit of poetic license for float's here - determined empirically
   ASSERT_EQ( XCTypes::FractionOfADegree::FromConstant( 0.12345886f ), longitudeFraction );

   longitude = FloatTo<HJTypes::AngleDegreesBipolarLong>( -123.12345f );
   SplitLongitudeDegreesAndFractions( longitude, longitudeDegrees, longitudeFraction );
   ASSERT_EQ( XCTypes::LongitudeDegrees::FromConstant( -123 ), longitudeDegrees );
   // NOTE: There's a bit of poetic license for float's here - determined empirically
   ASSERT_EQ( XCTypes::FractionOfADegree::FromConstant( -0.12345886f ), longitudeFraction );
}


TEST_F( TestXCPTypeConvert, TestToHJVelocity )
{
    // XCTypes Velocity is bipolar, mm/s, and 1/bit
    // HJTypes Velocity, Bipolar is m/s, and 0.002/bit
    auto xcValue = FloatTo<XCTypes::Velocity>( 12345.0f );
    auto hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_FLOAT_EQ( 12.346f, ToFloat( hjValue ) );

    xcValue = FloatTo<XCTypes::Velocity>( 0.0f );
    hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_FLOAT_EQ( 0.0f, ToFloat( hjValue ) );

    xcValue = FloatTo<XCTypes::Velocity>( -12345.0f );
    hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_FLOAT_EQ( -12.346f, ToFloat( hjValue ) );

    xcValue = XCTypes::Velocity::Maximum;
    hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_FLOAT_EQ( 32.768f, ToFloat( hjValue ) );

    xcValue = XCTypes::Velocity::Minimum;
    hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_FLOAT_EQ( -32.768f, ToFloat( hjValue ) );

    xcValue = XCTypes::Velocity::Error;
    hjValue = ToNumericNonXCType<HJTypes::VelocityBipolar>( xcValue );
    ASSERT_EQ( HJTypes::VelocityBipolar::Error, hjValue );
}

TEST_F( TestXCPTypeConvert, TestToHJHeading )
{
    // XCTypes Heading is 0 - 359.99 deg, and 0.01/bit
    // HJTypes Angle Degrees is 0 - 360.00 deg, and 0.01/bit
    auto xcValue = FloatTo<XCTypes::Heading>( 123.45f );
    auto hjValue = ToNumericNonXCType<HJTypes::AngleDegrees>( xcValue );
    ASSERT_FLOAT_EQ( 123.45f, ToFloat( hjValue ) );

    xcValue = XCTypes::Heading::Maximum;
    hjValue = ToNumericNonXCType<HJTypes::AngleDegrees>( xcValue );
    ASSERT_FLOAT_EQ( 359.99f, ToFloat( hjValue ) );

    xcValue = XCTypes::Heading::Minimum;
    hjValue = ToNumericNonXCType<HJTypes::AngleDegrees>( xcValue );
    ASSERT_FLOAT_EQ( HJTypes::AngleDegrees::Minimum, hjValue );

    xcValue = XCTypes::Heading::Error;
    hjValue = ToNumericNonXCType<HJTypes::AngleDegrees>( xcValue );
    ASSERT_EQ( HJTypes::AngleDegrees::Error, hjValue );

    // Just checking this doesn't work - XCTypes::Heading is 0 - 359.99 deg
    xcValue = FloatTo<XCTypes::Heading>( 360.0f );
    ASSERT_EQ( XCTypes::Heading::Error, xcValue );
}

TEST_F( TestXCPTypeConvert, TestToHJAngularVelocity )
{
    constexpr float RadiansTolerance = 0.00005f;
    {
        // XCTypes Rate Of Turn is -62.58005 - +62.58005 deg/s, and 0.00190985/bit
        // HJTypes Angular Velocity, Bipolar is -3.275 - +3.275 rad/s (~188 deg/s) and 0.0001/bit
        // HJTypes Angular Velocity is 0 - +3.275 rad/s (~188 deg/s) and 0.00005/bit
        auto xcValue = FloatTo<XCTypes::RateOfTurn>( 12.34f );
        auto hjValue = ToNumericNonXCType<HJTypes::AngularVelocityBipolar>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( 12.34f ), ToFloat( hjValue ), RadiansTolerance );
        auto unipolarHJValue = TypeTo<HJTypes::AngularVelocity>( Math::Abs( hjValue ) );
        ASSERT_NEAR( Math::DegreesToRadians( 12.34f ), ToFloat( unipolarHJValue ), RadiansTolerance );

        xcValue = FloatTo<XCTypes::RateOfTurn>( -12.34f );
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocityBipolar>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( -12.34f ), ToFloat( hjValue ), RadiansTolerance );
        unipolarHJValue = TypeTo<HJTypes::AngularVelocity>( Math::Abs( hjValue ) );
        ASSERT_NEAR( Math::DegreesToRadians( 12.34f ), ToFloat( unipolarHJValue ), RadiansTolerance );

        xcValue = XCTypes::RateOfTurn::Maximum;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocityBipolar>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( 62.58005f ), ToFloat( hjValue ), RadiansTolerance );
        unipolarHJValue = TypeTo<HJTypes::AngularVelocity>( Math::Abs( hjValue ) );
        ASSERT_NEAR( Math::DegreesToRadians( 62.58005f ), ToFloat( unipolarHJValue ), RadiansTolerance );

        xcValue = XCTypes::RateOfTurn::Minimum;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocityBipolar>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( -62.58005f ), ToFloat( hjValue ), RadiansTolerance );
        unipolarHJValue = TypeTo<HJTypes::AngularVelocity>( Math::Abs( hjValue ) );
        ASSERT_NEAR( Math::DegreesToRadians( 62.58005f ), ToFloat( unipolarHJValue ), RadiansTolerance );

        xcValue = XCTypes::RateOfTurn::Error;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocityBipolar>( xcValue );
        ASSERT_EQ( HJTypes::AngularVelocityBipolar::Error, hjValue );
        unipolarHJValue = TypeTo<HJTypes::AngularVelocity>( Math::Abs( hjValue ) );
        ASSERT_EQ( HJTypes::AngularVelocity::Error, unipolarHJValue );
    }
    {
        auto xcValue = FloatTo<XCTypes::MaximumRateOfTurn>( 12.5f );
        auto hjValue = ToNumericNonXCType<HJTypes::AngularVelocity>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( 12.5f ), ToFloat( hjValue ), RadiansTolerance );

        xcValue = XCTypes::MaximumRateOfTurn::Minimum;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocity>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( 0.25f ), ToFloat( hjValue ), RadiansTolerance );

        xcValue = XCTypes::MaximumRateOfTurn::Maximum;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocity>( xcValue );
        ASSERT_NEAR( Math::DegreesToRadians( 63.5f ), ToFloat( hjValue ), RadiansTolerance );

        xcValue = XCTypes::MaximumRateOfTurn::Unlimited;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocity>( xcValue );
        ASSERT_EQ( hjValue, HJTypes::AngularVelocity::Maximum );

        xcValue = XCTypes::MaximumRateOfTurn::Error;
        hjValue = ToNumericNonXCType<HJTypes::AngularVelocity>( xcValue );
        ASSERT_EQ( hjValue, HJTypes::AngularVelocity::Maximum );
    }
}

// This is a Test of a specific conversion use-case of XCIUControlInterface `XCPOutputManager` class.
// The functions used here need to be kept aligned with that code to be of any real use...
// This should be moved to XCIUControlInterface-UnitTest at the first opportunity (i.e. Once it's not an empty shell)...
TEST_F( TestXCPTypeConvert, TestXCIUThrottleLeverConversion )
{
    // Throttle Lever position needs to be de-polarised so that the Lever range of -100 - +100 maps to 0 - +100
    auto leverValue = HJTypes::SignalBipolar::FromConstant( 0 );
    auto outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 50 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 100 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -100 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 50 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 75 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -50 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 25 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 120 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -120 );
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::Values::NotFitted;
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::NotFitted );

    leverValue = HJTypes::SignalBipolar::Values::Error;
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::Error );

    leverValue = HJTypes::SignalBipolar::Values::OutOfRange;
    outputValue = ConvertToUnipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::Error );
}

// This is a Test of a specific conversion use-case of XCIUControlInterface `XCPOutputManager` class.
// The functions used here need to be kept aligned with that code to be of any real use...
// This should be moved to XCIUControlInterface-UnitTest at the first opportunity (i.e. Once it's not an empty shell)...
TEST_F( TestXCPTypeConvert, TestXCIUCombinedLeverConversion )
{
    auto leverValue = HJTypes::SignalBipolar::FromConstant( 0 );
    auto reverse = ConvertToReverse( leverValue );
    auto throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( 0 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 100 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( 100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -100 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( -100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 16.5 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( 50 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -16.5 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( -50 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 66.5 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( 100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 50 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -66.5 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( -100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 50 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 120 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( 100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -120 );
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::FromConstant( -100 ) );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::Values::NotFitted;
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::Values::NotFitted );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::Values::NotFitted );

    leverValue = HJTypes::SignalBipolar::Values::Error;
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::Values::Error );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::Values::Error );

    leverValue = HJTypes::SignalBipolar::Values::OutOfRange;
    reverse = ConvertToReverse( leverValue );
    throttle = ConvertToThrottle( leverValue );
    EXPECT_EQ( reverse, XCTypes::PercentageShortish::Values::Error );
    EXPECT_EQ( throttle, XCTypes::PercentageShortish::Values::Error );
}

// This is a Test of a specific conversion use-case of XCIUControlInterface `XCPOutputManager` class.
// The functions used here need to be kept aligned with that code to be of any real use...
// This should be moved to XCIUControlInterface-UnitTest at the first opportunity (i.e. Once it's not an empty shell)...
TEST_F( TestXCPTypeConvert, TestXCIUBipolarInputConversion )
{
    // Reverse Lever (and MouseBoat Axis) position maps directly from -100 - +100
    auto leverValue = HJTypes::SignalBipolar::FromConstant( 0 );
    auto outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 0 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 100 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -100 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( -100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 50 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 50 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -50 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( -50 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( 120 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( 100 ) );

    leverValue = HJTypes::SignalBipolar::FromConstant( -120 );
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::FromConstant( -100 ) );

    leverValue = HJTypes::SignalBipolar::Values::NotFitted;
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::NotFitted );

    leverValue = HJTypes::SignalBipolar::Values::Error;
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::Error );

    leverValue = HJTypes::SignalBipolar::Values::OutOfRange;
    outputValue = ConvertToBipolar( leverValue );
    EXPECT_EQ( outputValue, XCTypes::PercentageShortish::Values::Error );
}

// This is a Test of a specific conversion use-case of XCIUControlInterface `XCPOutputManager` class.
// The functions used here need to be kept aligned with that code to be of any real use...
TEST_F( TestXCPTypeConvert, TestTimeIntervalSuperHighToRangeTimeConversion )
{
    // OOR High:
    {
        HJTypes::TimeIntervalSuperHigh timeInterval = HJTypes::TimeIntervalSuperHigh::OutOfRangeHigh;
        auto range = ToNumericXCType<XCTypes::RangeTime>( timeInterval );
        EXPECT_EQ( range, XCTypes::RangeTime::Unlimited );
    }
    // Error:
    {
        HJTypes::TimeIntervalSuperHigh timeInterval = HJTypes::TimeIntervalSuperHigh::Error;
        auto range = ToNumericXCType<XCTypes::RangeTime>( timeInterval );
        EXPECT_EQ( range, XCTypes::RangeTime::Error );
    }
    // NotFitted:
    {
        HJTypes::TimeIntervalSuperHigh timeInterval = HJTypes::TimeIntervalSuperHigh::NotFitted;
        auto range = ToNumericXCType<XCTypes::RangeTime>( timeInterval );
        EXPECT_EQ( range, XCTypes::RangeTime::NotFitted );
    }

    // In Range values happen to have the same resolution and offset, therefore conversion should be equivalent to a static_cast:
    const auto inRangeValues = Collections::MakeRangeInclusive( HJTypes::TimeIntervalSuperHigh{ HJTypes::TimeIntervalSuperHigh::Minimum },
                                                                HJTypes::TimeIntervalSuperHigh{ HJTypes::TimeIntervalSuperHigh::Maximum } );
    for ( const auto timeInterval : inRangeValues )
    {
        auto range = ToNumericXCType<XCTypes::RangeTime>( timeInterval );
        ASSERT_EQ( range, static_cast<XCTypes::RangeTime>( timeInterval ) );
    }
}
