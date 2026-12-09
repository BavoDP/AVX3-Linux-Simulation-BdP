/// Test the BatteryStateOfCharge class
///

// Includes
#include "gtest/gtest.h"

#include "BatteryStateOfCharge.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;

class TestBatteryStateOfCharge : public testing::Test
{
public:
};

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeFull)
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );

    constexpr auto high = Convert::ConstantTo<Signal>( 100 );
    constexpr auto low = Convert::ConstantTo<Signal>( 94 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Full, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 100 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 100 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeHigh )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );

    constexpr auto high = Convert::ConstantTo<Signal>( 93.999 );
    constexpr auto low = Convert::ConstantTo<Signal>( 64.5 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::High, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 99.999 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 60.135 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeMedium )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    constexpr auto high = Convert::ConstantTo<Signal>( 64.4 );
    constexpr auto low = Convert::ConstantTo<Signal>( 49.6 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Medium, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 60.0 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 40 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeLow )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    constexpr auto high = Convert::ConstantTo<Signal>( 49.499 );
    constexpr auto low = Convert::ConstantTo<Signal>( 30 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Low, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 39.86 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 13.515 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeFlat )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    constexpr auto high = Convert::ConstantTo<Signal>( 29.999 );
    constexpr auto low = Convert::ConstantTo<Signal>( 20 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Flat, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 13.505 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 0 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeDeadFlat )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    // Below 20% down to 0% behaviour is the same as Flat, except it is always reported as 0%
    constexpr auto high = Convert::ConstantTo<Signal>( 19.999 );
    constexpr auto low = Convert::ConstantTo<Signal>( 0 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Flat, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 0 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 0 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeAboveNominal )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    constexpr auto high = Convert::ConstantTo<Signal>( 120 );
    constexpr auto low = Convert::ConstantTo<Signal>( 100.005 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Full, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 100 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 100 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeBelowNominal )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    constexpr auto high = Convert::ConstantTo<Signal>( -0.005 );
    constexpr auto low = Convert::ConstantTo<Signal>( -20 );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 1 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Flat, level );
    }
    {
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( high );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 0 ), userFacingHigh );
    }
    {
        Signal userFacingLow = batteryStateOfCharge.StateOfChargeToUserFacing( low );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 0 ), userFacingLow );
    }
}

TEST_F( TestBatteryStateOfCharge, TestStateOfChargeInvalid )
{
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    {
        Signal soc = Signal::Error;
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }

    {
        Signal soc = Signal::NotFitted;
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::NotFitted, userFacing );
    }
}

TEST_F( TestBatteryStateOfCharge, TestInvalidInit )
{
    constexpr auto high = Convert::ConstantTo<Signal>( 100 );
    constexpr auto low = Convert::ConstantTo<Signal>( 0 );

    BatteryStateOfCharge batteryStateOfCharge;

    batteryStateOfCharge.Init( PercentageShortish::Error,
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 10 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               PercentageShortish::Error,
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    for ( Signal soc = low; soc < high; soc = Signal( soc + 10 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               PercentageShortish::Error,
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    for ( Signal soc = low; soc < high; soc = Signal( soc + 10 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               PercentageShortish::Error,
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 10 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 20.0 ),
                               Convert::FloatTo<PercentageShortish>( 30.0 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 40.0 ),
                               PercentageShortish::Error );
    for ( Signal soc = low; soc < high; soc = Signal( soc  + 10 ) )
    {
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Unknown, level );
        ASSERT_EQ( Signal::Error, userFacing );
    }
}

TEST_F( TestBatteryStateOfCharge, TestAlternateConfig )
{
    const auto tolerance = Convert::ConstantTo<Signal>( 0.1 );
    BatteryStateOfCharge batteryStateOfCharge;
    batteryStateOfCharge.Init( Convert::FloatTo<PercentageShortish>( 0.0 ),
                               Convert::FloatTo<PercentageShortish>( 12.5 ),
                               Convert::FloatTo<PercentageShortish>( 94.0 ),
                               Convert::FloatTo<PercentageShortish>( 50.0 ),
                               Convert::FloatTo<PercentageShortish>( 60.0 ) );
    {
        auto soc = Convert::ConstantTo<Signal>( 94.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_EQ( Convert::ConstantTo<Signal>( 100.0 ), userFacing );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Full, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 93.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::High, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 57.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 60.6 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::High, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 56.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 59.6 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Medium, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 48.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 51.1 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Medium, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 46.0 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 48.9 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Low, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 12.6 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 13.4 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Low, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 12.5 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 13.3 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Low, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 12.4 );
        Signal userFacing = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 13.2 ), userFacing, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacing );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Flat, level );
    }
    {
        auto soc = Convert::ConstantTo<Signal>( 0.0 );
        Signal userFacingHigh = batteryStateOfCharge.StateOfChargeToUserFacing( soc );
        ASSERT_NEAR( Convert::ConstantTo<Signal>( 0.0 ), userFacingHigh, tolerance );
        BatteryStateOfCharge::QualitativeLevel level = batteryStateOfCharge.StateOfChargeToLevel( userFacingHigh );
        ASSERT_EQ( BatteryStateOfCharge::QualitativeLevel::Flat, level );
    }
}

