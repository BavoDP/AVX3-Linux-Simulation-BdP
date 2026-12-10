/// Test the MonitoredReading class
///
/// @file   TestMonitoredReading.cpp
/// @date   26/09/2017
///

// Includes
#include "gtest/gtest.h"
#include "MonitoredReading.h"
#include "HJTypes/Types.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;

typedef MonitoredReading<Voltage> VoltageReading;

class TestMonitoredReading : public testing::Test
{
};

// Check without any fault checking
TEST_F( TestMonitoredReading, TestNoLimits )
{
    VoltageReading reading(0);

    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );
    reading.Update( 5 * Voltage::Scale );
    EXPECT_EQ( reading.Value(), 5 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);
    reading.Update( Voltage::Minimum );
    EXPECT_EQ( reading.Value(), Voltage::Minimum );
    EXPECT_EQ( reading.IsOk(), Discrete::On);
    reading.Update( Voltage::Maximum );
    EXPECT_EQ( reading.Value(), Voltage::Maximum );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    // IsOk should return NotFitted when value is NotFitted
    reading.Update( Voltage::NotFitted );
    EXPECT_EQ( reading.Value(), Voltage::NotFitted );
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted);

    // IsOk should return Error when value is any out-of-range value other than NotFitted
    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.IsOk(), Discrete::Error);
    reading.Update( Voltage::Maximum+1 );
    EXPECT_EQ( reading.IsOk(), Discrete::Error);

}

TEST_F( TestMonitoredReading, TestHysteresis )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale, 6 * Voltage::Scale, 9 * Voltage::Scale);

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // In range - should be On (= OK)
    reading.Update( 7 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Still above heal high limit
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Below heal high limit - should be On
    reading.Update( (Voltage::BaseT) ( 8.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Should still be in range
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Still below heal low limit
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Above heal low limit - should be On
    reading.Update( (Voltage::BaseT) ( 6.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Should still be ok
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
}

// Test using the overloaded constructore specifying a single symmetric hysteresis value
TEST_F( TestMonitoredReading, TestSymmetricHysteresis )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale, 1 * Voltage::Scale );

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // In range - should be On (= OK)
    reading.Update( (Voltage::BaseT) ( 7 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Still above heal high limit
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Below heal high limit - should be On
    reading.Update( (Voltage::BaseT) ( 8.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Should still be in range
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Still below heal low limit
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Above heal low limit - should be On
    reading.Update( (Voltage::BaseT) ( 6.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Should still be ok
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

}

TEST_F( TestMonitoredReading, TestHysteresisJumpsHighLow )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale, 6 * Voltage::Scale, 9 * Voltage::Scale);

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // In range - should be On (= OK)
    reading.Update( (Voltage::BaseT) ( 7.0 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Jump to between the low heal limit and the low fault limit - Should be OK
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Jump to between the high heal limit and high low fault limit - Should be OK
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Jump to exactly the low fault limit - Should be OK
    reading.Update( (Voltage::BaseT) ( 5u * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // Jump to exactly the high fault limit - Should be OK
    reading.Update( (Voltage::BaseT) ( 10u * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );


}

TEST_F( TestMonitoredReading, TestNoHysteresis )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale);

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // In range - should be On (= OK)
    reading.Update( (Voltage::BaseT) ( 7.0 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // No hysteresis so should be OK now
    reading.Update( (Voltage::BaseT) ( 10u * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.9f * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // No hysteresis so should be OK now
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );
}

TEST_F( TestMonitoredReading, TestAllowLowHigh )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale, 1 * Voltage::Scale);

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );
    // Allow to be out of range high - Should be OK
    EXPECT_EQ( reading.IsOk(true, false), Discrete::On );
    // Allow to be out of range low - Should be Not OK
    EXPECT_EQ( reading.IsOk(false, true), Discrete::Off );
    // Allow to be out of range low AND high - Should be OK
    EXPECT_EQ( reading.IsOk(true, true), Discrete::On );

    // Still should be Not OK on the high side
    reading.Update( (Voltage::BaseT) ( 9.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );
    // Allow to be out of range high - Should be OK
    EXPECT_EQ( reading.IsOk(true, false), Discrete::On );
    // Allow to be out of range low - Should be Not OK
    EXPECT_EQ( reading.IsOk(false, true), Discrete::Off );
    // Allow to be out of range low AND high - Should be OK
    EXPECT_EQ( reading.IsOk(true, true), Discrete::On );

    // Out of range low - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 4.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );
    // Allow to be out of range low - Should be OK
    EXPECT_EQ( reading.IsOk(false, true), Discrete::On );
    // Allow to be out of range high - Should be Not OK
    EXPECT_EQ( reading.IsOk(true, false), Discrete::Off );
    // Allow to be out of range low AND high - Should be OK
    EXPECT_EQ( reading.IsOk(true, true), Discrete::On );

    // Still should be Not OK on the low side
    reading.Update( (Voltage::BaseT) ( 5.5 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );
    // Allow to be out of range low - Should be OK
    EXPECT_EQ( reading.IsOk(false, true), Discrete::On );
    // Allow to be out of range high - Should be Not OK
    EXPECT_EQ( reading.IsOk(true, false), Discrete::Off );
    // Allow to be out of range low AND high - Should be OK
    EXPECT_EQ( reading.IsOk(true, true), Discrete::On );
}


TEST_F( TestMonitoredReading, TestHysteresisWithError )
{
    VoltageReading reading(0, 5 * Voltage::Scale, 10 * Voltage::Scale, 6 * Voltage::Scale, 9 * Voltage::Scale);

    // Should start as NotFitted
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );

    // Out of range high - should be Off (= not OK)
    reading.Update( (Voltage::BaseT) ( 10.1 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // An error occurs
    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.IsOk(), Discrete::Error );

    // Now read a value. IsOk should report "Off" because
    // after error we must be within the heal threshold
    reading.Update( (Voltage::BaseT) ( 9.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

    // OK again now
    reading.Update( (Voltage::BaseT) ( 8.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::On );

    // An error occurs
    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.IsOk(), Discrete::Error );

    // Now read a value. IsOk should again report "Off" because
    // after error we must be within the heal threshold
    reading.Update( (Voltage::BaseT) ( 9.9 * Voltage::Scale ) );
    EXPECT_EQ( reading.IsOk(), Discrete::Off );

}

TEST_F( TestMonitoredReading, TestErrorMasking )
{
    // Allow three errors before flagging a fault
    VoltageReading reading(3);

    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted );
    reading.Update( 5 * Voltage::Scale );
    EXPECT_EQ( reading.Value(), 5 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.Value(), 5 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.Value(), 5 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.Value(), 5 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Error );
    EXPECT_EQ( reading.Value(), Voltage::Error );
    EXPECT_EQ( reading.IsOk(), Discrete::Error);

    reading.Update( 6 * Voltage::Scale );
    EXPECT_EQ( reading.Value(), 6 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    // The masking only applies to Errors NOT other values like NotFitted
    reading.Update( Voltage::NotFitted );
    EXPECT_EQ( reading.Value(), Voltage::NotFitted );
    EXPECT_EQ( reading.IsOk(), Discrete::NotFitted);

}

TEST_F( TestMonitoredReading, TestNoRangeChecking )
{
    VoltageReading reading(0);

    reading.Update( 6 * Voltage::Scale );
    EXPECT_EQ( reading.Value(), 6 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Minimum );
    EXPECT_EQ( reading.Value(), Voltage::Minimum  );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Maximum );
    EXPECT_EQ( reading.Value(), Voltage::Maximum );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( 6 * Voltage::Scale );
    EXPECT_EQ( reading.Value(), 6 * Voltage::Scale );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Minimum );
    EXPECT_EQ( reading.Value(), Voltage::Minimum  );
    EXPECT_EQ( reading.IsOk(), Discrete::On);

    reading.Update( Voltage::Maximum );
    EXPECT_EQ( reading.Value(), Voltage::Maximum );
    EXPECT_EQ( reading.IsOk(), Discrete::On);
}

TEST_F( TestMonitoredReading, TestInvalidHysteresis )
{
    VoltageReading reading(0, Voltage::Maximum - 10, Voltage::Maximum - 5, 15);

    // Hysteresis would take the heal threshold out of range.
    // Expect the reading to behave as if NO hysteresis is applied on the low side,
    // so will set healLimitLow to Voltage::Maximum-10, but healLimitHigh to Voltahe::Maximum-5.
    // The first reading must be between these limits for the status to be OK - which
    // is impossible so it will always retrun Off.
    reading.Update( Voltage::Maximum - 6 );
    EXPECT_EQ( reading.IsOk(), Discrete::Off);

    reading.Update( Voltage::Maximum - 11 );
    EXPECT_EQ( reading.IsOk(), Discrete::Off);

    reading.Update( Voltage::Maximum - 10 );
    EXPECT_EQ( reading.IsOk(), Discrete::Off);

}
