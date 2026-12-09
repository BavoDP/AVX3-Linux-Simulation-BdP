/// Test the ISO11783Time implementation
///

// Includes
#include "gtest/gtest.h"

#include "ISO11783Time.h"
#include "ISO11783Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HamRTime/Timing/DateTime.h"
#include "HJDataUtilities/Convert.h"

using AVX3::ISO11783Time;
using namespace HamJet::Types::ISO11783Types;
using HamJet::Types::HJTypes::UnixTime;
using HamJet::Types::HJTypes::CentiSeconds;
using namespace HamJet::Data::Utilities;

class TestISO11783Time : public testing::Test
{
public:
    static inline UnixTime CreateUnixTime( HamJet::RTE::Timing::DateTime dateTime )
    {
        // We could provide an independent implementation here, but ISO11783Time uses TimeConverters
        // under the hood, which has its own Unit Tests. These tests are for ISO11783Time, not TimeConverters.
        uint32_t timestamp = 0;
        HamJet::RTE::Timing::TimeConverters::UTCToUnixTime( dateTime, timestamp );
        return UnixTime{ timestamp };
    }

    static inline DayOfMonth DayAndQuarter( int integerDay, int quarterOfDay )
    {
        // From the comment on DayOfMonth:
        float fractionalDay = ( integerDay - 1 ) + ( 0.25f * quarterOfDay );
        return Convert::FloatTo<DayOfMonth>( fractionalDay );
    }
};

/// Tests for the `ToFractionalDay` function.
class TestToFractionalDay : public TestISO11783Time
{};

TEST_F( TestToFractionalDay, TestOutOfRangeIntegerDay )
{
    static_assert( DayOfMonth::Maximum == 127 );
    ASSERT_EQ( DayOfMonth::Error, ISO11783Time::ToFractionalDay( DayOfMonth::Error, Hours::FromConstant( 12 ) ) );
    ASSERT_EQ( DayOfMonth::NotFitted, ISO11783Time::ToFractionalDay( DayOfMonth::NotFitted, Hours::FromConstant( 12 ) ) );
    ASSERT_EQ( DayOfMonth{ 250 }, ISO11783Time::ToFractionalDay( DayOfMonth{ 250 }, Hours::FromConstant( 12 ) ) );
    ASSERT_EQ( DayOfMonth{ 128 }, ISO11783Time::ToFractionalDay( DayOfMonth{ 128 }, Hours::FromConstant( 12 ) ) );
}

TEST_F( TestToFractionalDay, TestOutOfRangeHoursDoNotAlterDay )
{
    const DayOfMonth day = DayOfMonth::FromConstant( 10.0 );

    EXPECT_EQ( day, ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 24 ) ) );
    EXPECT_EQ( day, ISO11783Time::ToFractionalDay( day, Hours::Error ) );
    EXPECT_EQ( day, ISO11783Time::ToFractionalDay( day, Hours::NotFitted ) );
}

TEST_F( TestToFractionalDay, TestQuarterBoundariesOnDay1 )
{
    const DayOfMonth day = DayOfMonth::FromConstant( 1.0 );

    EXPECT_EQ( DayAndQuarter( 1, 1 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 0 ) ) );
    EXPECT_EQ( DayAndQuarter( 1, 1 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 5 ) ) );

    EXPECT_EQ( DayAndQuarter( 1, 2 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 6 ) ) );
    EXPECT_EQ( DayAndQuarter( 1, 2 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 11 ) ) );

    EXPECT_EQ( DayAndQuarter( 1, 3 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 12 ) ) );
    EXPECT_EQ( DayAndQuarter( 1, 3 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 17 ) ) );

    EXPECT_EQ( DayAndQuarter( 1, 4 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 18 ) ) );
    EXPECT_EQ( DayAndQuarter( 1, 4 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 23 ) ) );
}

TEST_F( TestToFractionalDay, TestQuarterBoundariesOnDay31 )
{
    const DayOfMonth day = DayOfMonth::FromConstant( 31.0 );

    EXPECT_EQ( DayAndQuarter( 31, 1 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 0 ) ) );
    EXPECT_EQ( DayAndQuarter( 31, 1 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 5 ) ) );

    EXPECT_EQ( DayAndQuarter( 31, 2 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 6 ) ) );
    EXPECT_EQ( DayAndQuarter( 31, 2 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 11 ) ) );

    EXPECT_EQ( DayAndQuarter( 31, 3 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 12 ) ) );
    EXPECT_EQ( DayAndQuarter( 31, 3 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 17 ) ) );

    EXPECT_EQ( DayAndQuarter( 31, 4 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 18 ) ) );
    EXPECT_EQ( DayAndQuarter( 31, 4 ), ISO11783Time::ToFractionalDay( day, Hours::FromConstant( 23 ) ) );
}

// Tests for creating `ISO11783Time` structure by converting from HJTypes UnixTime + Centiseconds.
// Focuses on the details of the conversion specific to ISO11783: Fractional Days, Centi-Second rounding, and the range of valid Years.
// The gnarly details of leap years, midnight rollover etc are already tested as part of HamRTime's TimeConverters, and are not re-rested here.
class TestFromHJTypes : public TestISO11783Time
{};

TEST_F( TestFromHJTypes, TestDefaultConstructor )
{
    const ISO11783Time time;
    EXPECT_FALSE( time.IsInRange() );
    EXPECT_EQ( Seconds::NotFitted, time.Seconds );
    EXPECT_EQ( Minutes::NotFitted, time.Minutes );
    EXPECT_EQ( Hours::NotFitted, time.Hours );
    EXPECT_EQ( DayOfMonth::NotFitted, time.Day );
    EXPECT_EQ( Month::NotFitted, time.Month );
    EXPECT_EQ( Year::NotFitted, time.Year );
}

TEST_F( TestFromHJTypes, TestFromToday )
{
    // Smoke test time conversions and fractional day boundaries, based on the date this test was written.
    // 22 August 2025
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 0, 0, 0 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 0 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 1 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 5, 59, 59 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 59 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 5 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 1 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 6, 0, 0 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 6 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 2 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 11, 59, 59 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 59 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 11 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 2 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 12, 0, 0 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 12 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 3 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 17, 59, 59 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 59 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 17 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 3 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 18, 0, 0 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 18 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 4 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
    {
        const auto time = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 23, 59, 59 } ), Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 59 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 23 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 22, 4 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 8 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 2025 ), time.Year );
    }
}

TEST_F( TestFromHJTypes, TestCentiSecondsRounding )
{
    // CentiSeconds are rounded to the closest representation in ISO11783 Seconds (0.25 resolution), unless
    // that would result in rounding up to the next minute, where it is clamped to 59.75.
    const auto unixTime = CreateUnixTime( { 2025, 8, 22, 01, 02, 03 } );
    // Exact: 0
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.00 ), time.Seconds );
    }
    // Round down: 0.12
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.12 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.00 ), time.Seconds );
    }
    // Round up: 0.13
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.13 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.25 ), time.Seconds );
    }
    // Exact: 0.25
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.25 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.25 ), time.Seconds );
    }
    // Round down: 0.37
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.37 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.25 ), time.Seconds );
    }
    // Round up: 0.38
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.38 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.50 ), time.Seconds );
    }
    // Exact: 0.50
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.50 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.50 ), time.Seconds );
    }
    // Round down: 0.62
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.62 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.50 ), time.Seconds );
    }
    // Round up: 0.63
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.63 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.75 ), time.Seconds );
    }
    // Exact: 0.75
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.75 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.75 ), time.Seconds );
    }
    // Round down: 0.87
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.87 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 3.75 ), time.Seconds );
    }
    // Round up to next second: 0.88
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.88 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 4.0 ), time.Seconds );
    }
    // Round up to next second: 0.99
    {
        const auto time = ISO11783Time::FromHJTypes( unixTime, CentiSeconds::FromConstant( 0.99 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 4.0 ), time.Seconds );
    }

    const auto lastSecondOfMinute = CreateUnixTime( { 2025, 8, 22, 01, 02, 59 } );
    // Would round up but clamped: 0.88
    {
        const auto time = ISO11783Time::FromHJTypes( lastSecondOfMinute, CentiSeconds::FromConstant( 0.88 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59.75 ), time.Seconds );
    }
    // Would round up but clamped: 0.99
    {
        const auto time = ISO11783Time::FromHJTypes( lastSecondOfMinute, CentiSeconds::FromConstant( 0.99 ) );
        EXPECT_TRUE( time.IsInRange() );
        EXPECT_EQ( Seconds::FromConstant( 59.75 ), time.Seconds );
    }
}

TEST_F( TestFromHJTypes, TestCentiSecondsDoNotAffectCalendar )
{
    const auto t0 = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 23, 59, 59 } ), Zero<CentiSeconds> );
    const auto t99 = ISO11783Time::FromHJTypes( CreateUnixTime( { 2025, 8, 22, 23, 59, 59 } ), CentiSeconds::FromConstant( 0.99 ) );

    EXPECT_TRUE( t0.IsInRange() );
    EXPECT_TRUE( t99.IsInRange() );

    EXPECT_EQ( Seconds::FromConstant( 59 ), t0.Seconds );
    EXPECT_EQ( Seconds::FromConstant( 59.75 ), t99.Seconds );
    EXPECT_EQ( t0.Minutes, t99.Minutes );
    EXPECT_EQ( t0.Hours, t99.Hours );
    EXPECT_EQ( t0.Day, t99.Day );
    EXPECT_EQ( t0.Month, t99.Month );
    EXPECT_EQ( t0.Year, t99.Year );
}

TEST_F( TestFromHJTypes, TestFromMinimumUnixTime )
{
    const auto time = ISO11783Time::FromHJTypes( UnixTime::Minimum, Zero<CentiSeconds> );
    // ISO11783 Year cannot represent any time before 1985.
    // However, the internal calculation for the other fields should still be valid.
    EXPECT_FALSE( time.IsInRange() );

    EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
    EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
    EXPECT_EQ( Hours::FromConstant( 0 ), time.Hours );

    EXPECT_EQ( DayAndQuarter( 1, 1 ), time.Day );
    EXPECT_EQ( Month::FromConstant( 1 ), time.Month );
    EXPECT_EQ( Year::Error, time.Year );
}

TEST_F( TestFromHJTypes, FromMaximumUnixTime )
{
    // ISO11783 Year can extend all the way to 2235, which exceeds the UnixTime we have. That means we can always encode the Maximum UnixTime.
    // The UnixTime comment says "07/02/2106 06:28:13", which is what we compare to here (but with 99 centi-seconds it will round up to :14).
    const auto time = ISO11783Time::FromHJTypes( UnixTime::Maximum, CentiSeconds::Maximum );
    EXPECT_TRUE( time.IsInRange() );

    EXPECT_EQ( Seconds::FromConstant( 14 ), time.Seconds );
    EXPECT_EQ( Minutes::FromConstant( 28 ), time.Minutes );
    EXPECT_EQ( Hours::FromConstant( 6 ), time.Hours );
    EXPECT_EQ( DayAndQuarter( 7, 2 ), time.Day );
    EXPECT_EQ( Month::FromConstant( 2 ), time.Month );
    EXPECT_EQ( Year::FromConstant( 2106 ), time.Year );
}

TEST_F( TestFromHJTypes, FromISO11783Epoch )
{
    // ISO11783 Year starts at 1985, so the first representable time is midnight on the 1 January, 1985:
    const auto minimum = CreateUnixTime( { 1985, 1, 1, 0, 0, 0 } );
    // At the epoch:
    {
        const auto time = ISO11783Time::FromHJTypes( minimum, Zero<CentiSeconds> );
        EXPECT_TRUE( time.IsInRange() );

        EXPECT_EQ( Seconds::FromConstant( 0 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 0 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 0 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 1, 1 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 1 ), time.Month );
        EXPECT_EQ( Year::FromConstant( 1985 ), time.Year );
    }
    // One 1/100th of a second before is OOR for Year, but the rest can still be calculated:
    {
        const auto time = ISO11783Time::FromHJTypes( minimum - 1, CentiSeconds::FromConstant( 0.9 ) );
        EXPECT_FALSE( time.IsInRange() );

        EXPECT_EQ( Seconds::FromConstant( 59.75 ), time.Seconds );
        EXPECT_EQ( Minutes::FromConstant( 59 ), time.Minutes );
        EXPECT_EQ( Hours::FromConstant( 23 ), time.Hours );
        EXPECT_EQ( DayAndQuarter( 31, 4 ), time.Day );
        EXPECT_EQ( Month::FromConstant( 12 ), time.Month );
        EXPECT_EQ( Year::Error, time.Year );
    }
}
