// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "DanfossSeriesHybridOutput.h"
#include "Dummies/MockESIUControlInterfaceParameters.h"
#include "DanfossSeriesHybridOutput.h"


using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::DanfossECSTypes;
using namespace MockParameters;

using HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair;
using HamJet::Types::HJTypes::PowerUltraHigh;

class TestDanfossSeriesHybridOutput : public testing::Test
{
public:
    TestDanfossSeriesHybridOutput()
    {
    }


protected:
};

// PENDING: More tests:
// - Genset start/stop hysteresis and delays
// - Mode output determination
// - Mode feedback determination

// A simple genset curve that is zero at low power and non-zero above a certain point.
TEST_F( TestDanfossSeriesHybridOutput, TestBuildGensetStopAllowedLookupSimple )
{
    PropulsionPowerGensetContributionPair points[] =
    {
        { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 0 ) },
        { PowerUltraHigh::FromConstant( 9'000 ), PowerUltraHigh::FromConstant( 0 ) },
        { PowerUltraHigh::FromConstant( 10'000 ), PowerUltraHigh::FromConstant( 5'000 ) },
        { PowerUltraHigh::FromConstant( 20'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 30'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
    };

    constexpr auto hysteresis = PowerUltraHigh::FromConstant( 5'000 );
    auto gensetCurve = Span{ points, points + std::size( points ) };
    auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );

    EXPECT_TRUE( stopAllowed.IsValid() );

    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 4'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 5'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 10'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 20'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 30'000 ) ), false );
    // OOR clamps
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 0 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 50'000 ) ), false );
}

TEST_F( TestDanfossSeriesHybridOutput, TestBuildGensetStopAllowedNoZeroes )
{
    PropulsionPowerGensetContributionPair points[] =
    {
        { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 99'000 ), PowerUltraHigh::FromConstant( 100'000 ) },
    };

    constexpr auto hysteresis = PowerUltraHigh::FromConstant( 5'000 );
    auto gensetCurve = Span{ points, points + std::size( points ) };
    auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );

    EXPECT_TRUE( stopAllowed.IsValid() );

    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 50'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 99'000 ) ), false );
    // OOR clamps
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 0 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 150'000 ) ), false );
}

// A valid genset power curve that isn't monotonic in Y and returns to zero
TEST_F( TestDanfossSeriesHybridOutput, TestBuildGensetStopAllowedComplicated )
{
    PropulsionPowerGensetContributionPair points[] =
    {
        { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 9'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 10'000 ), PowerUltraHigh::FromConstant( 0'000 ) },
        { PowerUltraHigh::FromConstant( 20'000 ), PowerUltraHigh::FromConstant( 0'000 ) },
        { PowerUltraHigh::FromConstant( 21'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 49'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        { PowerUltraHigh::FromConstant( 50'000 ), PowerUltraHigh::FromConstant( 0'000 ) },
    };

    constexpr auto hysteresis = PowerUltraHigh::FromConstant( 2'000 );
    auto gensetCurve = Span{ points, points + std::size( points ) };
    auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );

    EXPECT_TRUE( stopAllowed.IsValid() );

    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 5'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 10'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 11'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 12'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 15'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 18'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 19'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 50'000 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 52'000 ) ), true );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 53'000 ) ), true );
    // OOR clamps
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 0 ) ), false );
    EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 150'000 ) ), true );
}

// A single point - this is valid and will return result depending on whether the demanded power is
// before (including hysteresis), or after the single point (a single point represents a step function at that point).
TEST_F( TestDanfossSeriesHybridOutput, TestBuildGensetStopAllowedLookupSinglePoint )
{
    constexpr auto hysteresis = PowerUltraHigh::FromConstant( 2'000 );

    // Single point is non-zero:
    {
        PropulsionPowerGensetContributionPair points[] =
        {
            { PowerUltraHigh::FromConstant( 5'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        };

        auto gensetCurve = Span{ points, points + std::size( points ) };
        auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );
        EXPECT_TRUE( stopAllowed.IsValid() );

        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 0 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 2'999 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 3'000 ) ), false );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 10'000 ) ), false );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 100'000 ) ), false );
    }

    // Single point is zero (even though it's a step, it's a step from 0 to 0):
    {
        PropulsionPowerGensetContributionPair points[] =
        {
            { PowerUltraHigh::FromConstant( 100'000 ), PowerUltraHigh::FromConstant( 0'000 ) },
        };

        auto gensetCurve = Span{ points, points + std::size( points ) };
        auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );
        EXPECT_TRUE( stopAllowed.IsValid() );

        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 0 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 10'000 ) ), true );
        EXPECT_EQ( stopAllowed.Get( PowerUltraHigh::FromConstant( 100'000 ) ), true );
    }

}

TEST_F( TestDanfossSeriesHybridOutput, TestBuildGensetStopAllowedLookupInvalid )
{
    constexpr auto hysteresis = PowerUltraHigh::FromConstant( 2'000 );

    // Empty:
    {
        auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( {}, hysteresis );
        EXPECT_FALSE( stopAllowed.IsValid() );

        EXPECT_FALSE( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ).has_value() );
    }

    // Non-monotonic:
    {
        PropulsionPowerGensetContributionPair points[] =
        {
            { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
            { PowerUltraHigh::FromConstant( 2'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
            { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        };

        auto gensetCurve = Span{ points, points + std::size( points ) };
        auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );
        EXPECT_FALSE( stopAllowed.IsValid() );

        EXPECT_FALSE( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ).has_value() );
    }

    // Monotonic but not increasing
    {
        PropulsionPowerGensetContributionPair points[] =
        {
            { PowerUltraHigh::FromConstant( 3'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
            { PowerUltraHigh::FromConstant( 2'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
            { PowerUltraHigh::FromConstant( 1'000 ), PowerUltraHigh::FromConstant( 10'000 ) },
        };

        auto gensetCurve = Span{ points, points + std::size( points ) };
        auto stopAllowed = DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( gensetCurve, hysteresis );
        EXPECT_FALSE( stopAllowed.IsValid() );

        EXPECT_FALSE( stopAllowed.Get( PowerUltraHigh::FromConstant( 1'000 ) ).has_value() );
    }
}

