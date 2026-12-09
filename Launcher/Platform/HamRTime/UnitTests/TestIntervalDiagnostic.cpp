/// Tests the Interval Diagnostic implementation.
///
/// @file   TestIntervalDiagnostic.cpp
/// @date   05/01/2017
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
using namespace HamJet::RTE::Diagnostics;

class TestIntervalDiagnostic : public testing::Test
{
public:
    void SetUp() override
    {
        _counts = 0;
    }

protected:
    static constexpr uint32_t _PrescaleValue = 10;
    static uint32_t _counts;

    static void Spin( uint32_t counts )
    {
        _counts += counts;
    }

    static uint32_t GetTickCounts()
    {
        return _counts;
    }

    static void MeasureTimeInterval ( IntervalDiagnostic& intervalD, uint32_t spin )
    {
        intervalD.Start();
        Spin( spin );
        intervalD.Stop();
    }
};

uint32_t TestIntervalDiagnostic::_counts;

TEST_F( TestIntervalDiagnostic, TestInitial )
{
    IntervalDiagnostic interval( GetTickCounts );

    ASSERT_EQ( interval.Lap(), 0 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Count(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), UINT16_MAX );
    ASSERT_EQ( interval.Average(), 0 );
}

TEST_F( TestIntervalDiagnostic, TestSimple )
{
    IntervalDiagnostic interval( GetTickCounts );

    interval.Start();
    Spin( 100 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 100 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 100 );
    ASSERT_EQ( interval.Minimum(), 100 );
    ASSERT_EQ( interval.Average(), 100 );
}

TEST_F( TestIntervalDiagnostic, TestSimplePrescale )
{
    IntervalDiagnostic interval( GetTickCounts );
    interval.SetPrescale( _PrescaleValue );

    interval.Start();
    Spin( 100 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 10 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 10 );
    ASSERT_EQ( interval.Minimum(), 10 );
    ASSERT_EQ( interval.Average(), 10 );
}

TEST_F( TestIntervalDiagnostic, TestLap )
{
    IntervalDiagnostic interval( GetTickCounts );

    interval.Start();
    Spin( 100 );
    ASSERT_EQ( interval.Lap(), 100 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 150 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 200 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 200 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 200 );
    ASSERT_EQ( interval.Minimum(), 200 );
    ASSERT_EQ( interval.Average(), 200 );
}

TEST_F( TestIntervalDiagnostic, TestLapPrescale )
{
    IntervalDiagnostic interval( GetTickCounts );
    interval.SetPrescale( _PrescaleValue );

    interval.Start();
    Spin( 100 );
    ASSERT_EQ( interval.Lap(), 10 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 15 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 20 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 20 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 20 );
    ASSERT_EQ( interval.Minimum(), 20 );
    ASSERT_EQ( interval.Average(), 20 );
}

TEST_F( TestIntervalDiagnostic, TestWrapWithLap )
{
    IntervalDiagnostic interval( GetTickCounts );

    Spin( UINT32_MAX - 100 );
    interval.Start();
    Spin( 100 );
    ASSERT_EQ( interval.Lap(), 100 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 150 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 200 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 200 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 200 );
    ASSERT_EQ( interval.Minimum(), 200 );
    ASSERT_EQ( interval.Average(), 200 );
}

TEST_F( TestIntervalDiagnostic, TestWrapWithLapPrescale )
{
    IntervalDiagnostic interval( GetTickCounts );
    interval.SetPrescale( _PrescaleValue );

    Spin( UINT32_MAX - 100 );
    interval.Start();
    Spin( 100 );
    ASSERT_EQ( interval.Lap(), 10 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 15 );
    Spin( 50 );
    ASSERT_EQ( interval.Lap(), 20 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 20 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 20 );
    ASSERT_EQ( interval.Minimum(), 20 );
    ASSERT_EQ( interval.Average(), 20 );
}

TEST_F( TestIntervalDiagnostic, TestCountWrap )
{
    IntervalDiagnostic interval( GetTickCounts );
    for ( uint32_t i = 0; i < UINT16_MAX; i++ )
    {
        interval.Start();
        if ( ( i & 0x01 ) == 0 )
        {
            Spin( 50 );
        }
        else
        {
            Spin( 150 );
        }
        interval.Stop();
    }
    ASSERT_EQ( interval.Count(), UINT16_MAX );
    ASSERT_EQ( interval.Maximum(), 150 );
    ASSERT_EQ( interval.Minimum(), 50 );
    ASSERT_EQ( interval.Average(), ( ( 50 * ( UINT16_MAX / 2 ) ) + ( 150 * ( UINT16_MAX / 2 - 1 ) ) ) / UINT16_MAX );

    interval.Start();
    Spin( 150 );
    interval.Stop();

    ASSERT_EQ( interval.CurrentValue(), 150 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.Maximum(), 150 );
    ASSERT_EQ( interval.Minimum(), 50 );
    ASSERT_EQ( interval.Average(), 100 );
}

TEST_F( TestIntervalDiagnostic, TestClear )
{
    IntervalDiagnostic interval( GetTickCounts );

    interval.Start();
    Spin( 100 );
    interval.Stop();

    interval.Clear();

    ASSERT_EQ( interval.Lap(), 0 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Count(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), UINT16_MAX );
    ASSERT_EQ( interval.Average(), 0 );
}

TEST_F( TestIntervalDiagnostic, TestClearWhileRunning )
{
    IntervalDiagnostic interval( GetTickCounts );

    interval.Start();
    Spin( 100 );
    interval.Stop();
    interval.Start();
    Spin( 200 );

    interval.Clear();

    ASSERT_EQ( interval.Lap(), 0 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Count(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), UINT16_MAX );
    ASSERT_EQ( interval.Average(), 0 );
    interval.Stop();
    ASSERT_EQ( interval.Lap(), 0 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Count(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), UINT16_MAX );
    ASSERT_EQ( interval.Average(), 0 );
}

TEST_F( TestIntervalDiagnostic, TestPrescaleInitialValueLessThanPreScale )
{
    IntervalDiagnostic interval( GetTickCounts );
    interval.SetPrescale( _PrescaleValue );

    // Initial value is less than prescale Value. The stats remains zero even when there is actual
    //      interval happened.
    MeasureTimeInterval ( interval, 3 );
    ASSERT_EQ( interval.Count(), 1 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), 0 );
    ASSERT_EQ( interval.Average(), 0 );

    MeasureTimeInterval ( interval, 4 );
    ASSERT_EQ( interval.Count(), 2 );
    ASSERT_EQ( interval.CurrentValue(), 0 );
    ASSERT_EQ( interval.Maximum(), 0 );
    ASSERT_EQ( interval.Minimum(), 0 );
    ASSERT_EQ( interval.Average(), 0 );

    // increasing interval to 5 will round up as it is more than half the prescale value.
    MeasureTimeInterval ( interval, 5 );
    ASSERT_EQ( interval.Count(), 3 );
    ASSERT_EQ( interval.CurrentValue(), 1 );
    ASSERT_EQ( interval.Maximum(), 1 );
    ASSERT_EQ( interval.Minimum(), 0 );
    ASSERT_EQ( interval.Average(), 0 );
}

TEST_F( TestIntervalDiagnostic, TestPrescaleSpinAboveUINT16MAXPlusLessThanPreScale )
{
    IntervalDiagnostic interval( GetTickCounts );
    interval.SetPrescale( _PrescaleValue );

    // This is a scenario when the spin is above UINT16_MAX plus less than the prescale value.
    interval.Start();
    Spin( 100 );
    interval.Stop();

    interval.Start();
    Spin( ( UINT16_MAX * _PrescaleValue ) );
    interval.Stop();

    // 1. Time equal to or exceeding UINT16_MAX * _PrescaleValue is capped to UINT16_MAX
    ASSERT_EQ( interval.Count(), 2 );
    ASSERT_EQ( interval.CurrentValue(), UINT16_MAX );

    interval.Start();
    Spin( ( UINT16_MAX * _PrescaleValue ) + 500 );
    interval.Stop();

    ASSERT_EQ( interval.Count(), 3 );
    ASSERT_EQ( interval.CurrentValue(), UINT16_MAX );
}