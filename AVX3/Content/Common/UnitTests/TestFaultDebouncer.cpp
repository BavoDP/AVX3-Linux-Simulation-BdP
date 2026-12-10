/// Test the FaultDebouncer class
///
///

// Includes
#include "gtest/gtest.h"

#include "HJTypes/Types.h"
#include "FaultDebouncer.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace AVX3;


class TestFaultDebouncer : public testing::Test
{
};

TEST_F( TestFaultDebouncer, TestUnititialised )
{
    // WHEN1: Debouncer is used uninititialised
    // THEN1: Value should be NotFitted and FaultIsPresent should return false (no fault)
    FaultDebouncer<Voltage> debouncer;

    EXPECT_EQ( debouncer.Value(), Voltage::NotFitted );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestSensorLimitsNoDebounce )
{

    // WHEN1: The debouncer is initialised with sensor fault limits, and Update is called
    //        with a value within the limits.
    // THEN1: Value should return the value updated with, and HasFault should return false.

    // WHEN2: Update is called with a value below the sensor fault limits
    // THEN2: Value should return Error, and HasFault should return true.

    // WHEN3: Update is called with a value within the sensor fault limits again
    // THEN3: Value should return value, and HasFault should return false.

    // WHEN4: Update is called with a value above the sensor fault limits
    // THEN4: Value should return Error, and HasFault should return true.

    // WHEN5: Update is called with a value within the sensor fault limits again
    // THEN5: Value should return value, and HasFault should return false.

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 0, 0,
        Convert::IntegerTo<TemperatureBipolarShortish>(5), Convert::IntegerTo<TemperatureBipolarShortish>(7),
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(10) );

    const TemperatureBipolarShortish valid = Convert::IntegerTo<TemperatureBipolarShortish>( 6 );
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 2
    const TemperatureBipolarShortish tooLow = Convert::IntegerTo<TemperatureBipolarShortish>( -1 );
    debouncer.Update( tooLow );
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::Error );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    // 3
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 4
    const TemperatureBipolarShortish tooHigh = Convert::IntegerTo<TemperatureBipolarShortish>( 11 );
    debouncer.Update( tooHigh );
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::Error );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    // 5
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestSensorLimitsNoDebounceEdgeCases )
{
    // No debouncing is used for these tests!

    // WHEN1: Update is called with a value equal to the upper fault threshold
    // THEN1: Value should return the value updated with, and HasFault should return false.

    // WHEN2: Update is called with a value equal to the lower fault threshold
    // THEN2: Value should return the value updated with, and HasFault should return false.

    // WHEN3: Update is called with a value equal to the upper sensor fault threshold
    // THEN3: Value should return the value updated with, and HasFault should return true.

    // WHEN4: Update is called with a value equal to the lower sensor fault threshold
    // THEN4: Value should return the value updated with, and HasFault should return true.

    const TemperatureBipolarShortish lowerFaultThreshold = Convert::IntegerTo<TemperatureBipolarShortish>( 5 );
    const TemperatureBipolarShortish upperFaultThreshold = Convert::IntegerTo<TemperatureBipolarShortish>( 7 );
    const TemperatureBipolarShortish lowerSensorFaultThreshold = Convert::IntegerTo<TemperatureBipolarShortish>( 0 );
    const TemperatureBipolarShortish upperSensorFaultThreshold = Convert::IntegerTo<TemperatureBipolarShortish>( 10 );

    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 0, 0, lowerFaultThreshold, upperFaultThreshold, lowerSensorFaultThreshold, upperSensorFaultThreshold );

    // 1
    debouncer.Update( upperFaultThreshold );
    EXPECT_EQ( debouncer.Value(), upperFaultThreshold );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 2
    debouncer.Update( lowerFaultThreshold );
    EXPECT_EQ( debouncer.Value(), lowerFaultThreshold );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 3
    debouncer.Update( upperSensorFaultThreshold );
    EXPECT_EQ( debouncer.Value(), upperSensorFaultThreshold );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    // 4
    debouncer.Update( lowerSensorFaultThreshold );
    EXPECT_EQ( debouncer.Value(), lowerSensorFaultThreshold );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestSensorLimitsDebounce )
{
    // WHEN1: The debouncer is initialised with sensor fault limits, and a fault-set and a fault-clear debounce of 2,
    //        and Update is called with a value within the limits.
    // THEN1: Value should return the value updated with, and HasFault should return false.

    // WHEN2: Update is called 2 times with a value below the sensor fault limits
    // THEN2: Value should return Error, and HasFault should return false the second time and true the second.

    // WHEN3: Update is called 2 times with a value within the sensor fault limits again
    // THEN3: The first timesValue should return Error, and HasFault should return true.
    //        On the second call Value should return the value, and HasFault should return false.

    // WHEN4: Update is called 2 times with a value above the sensor fault limits
    // THEN4: Value should return Error, and HasFault should return false the second time and true the second.

    // WHEN5: Update is called 2 times with a value within the sensor fault limits again
    // THEN5: The first two time Value should return Error, and HasFault should return true.
    //        On the second call Value should return the value, and HasFault should return false.

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 2, 2,
        Convert::IntegerTo<TemperatureBipolarShortish>(5), Convert::IntegerTo<TemperatureBipolarShortish>(7),
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(10) );

    const TemperatureBipolarShortish valid = Convert::IntegerTo<TemperatureBipolarShortish>( 6 );
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );

    // 2
    const TemperatureBipolarShortish tooLow = Convert::IntegerTo<TemperatureBipolarShortish>( -1 );
    debouncer.Update( tooLow );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
    debouncer.Update( tooLow );
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::Error );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    // 3
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );

    // 4
    const TemperatureBipolarShortish tooHigh = Convert::IntegerTo<TemperatureBipolarShortish>( 11 );
    debouncer.Update( tooHigh );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );

    debouncer.Update( tooHigh );
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::Error );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    // 5
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestFaultLimitsDebounce )
{
    // WHEN1: The debouncer is initialised with fault limits, a fault-set debounce of 2 and a fault clear debounce of 3,
    //        and Update is called with a value within the limits.
    // THEN1: Value should return the value updated with, and HasFault should return false.

    // WHEN2: Update is called with a value below the fault limits, 2 times
    // THEN2: The first time HasFault should return false, and the second time true.
    //        Every time Value should return the actual value

    // WHEN3: Update is called 3 times with a value within the fault limits again
    // THEN3: The first two times HasFault should return true, and the third time false.
    //        Every time Value should return the actual value

    // WHEN4: Update is called with a value above the fault limits, 2 times
    // THEN4: The first time HasFault should return false, and the second time true.
    //        Every time Value should return the actual value

    // WHEN5: Update is called 3 times with a value within the fault limits again
    // THEN5: The first two times HasFault should return true, and the third time false.
    //        Every time Value should return the actual value

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 2, 3,
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(30),
        Convert::IntegerTo<TemperatureBipolarShortish>(-99), Convert::IntegerTo<TemperatureBipolarShortish>(99) );

    const TemperatureBipolarShortish valid = Convert::IntegerTo<TemperatureBipolarShortish>( 6 );
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 2
    const TemperatureBipolarShortish tooLow1 = Convert::IntegerTo<TemperatureBipolarShortish>( -1 );
    const TemperatureBipolarShortish tooLow2 = Convert::IntegerTo<TemperatureBipolarShortish>( -2 );
    const TemperatureBipolarShortish tooLow3 = Convert::IntegerTo<TemperatureBipolarShortish>( -3 );
    debouncer.Update( tooLow1 );
    EXPECT_EQ( debouncer.Value(), tooLow1 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( tooLow3 );
    EXPECT_EQ( debouncer.Value(), tooLow3 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    // 3
    const TemperatureBipolarShortish valid1 = Convert::IntegerTo<TemperatureBipolarShortish>( 1 );
    const TemperatureBipolarShortish valid2 = Convert::IntegerTo<TemperatureBipolarShortish>( 2 );
    const TemperatureBipolarShortish valid3 = Convert::IntegerTo<TemperatureBipolarShortish>( 3 );
    const TemperatureBipolarShortish valid4 = Convert::IntegerTo<TemperatureBipolarShortish>( 4 );
    debouncer.Update( valid1 );
    EXPECT_EQ( debouncer.Value(), valid1 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid3 );
    EXPECT_EQ( debouncer.Value(), valid3 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid4 );
    EXPECT_EQ( debouncer.Value(), valid4 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 4
    const TemperatureBipolarShortish tooHigh1 = Convert::IntegerTo<TemperatureBipolarShortish>( 31 );
    const TemperatureBipolarShortish tooHigh2 = Convert::IntegerTo<TemperatureBipolarShortish>( 32 );
    const TemperatureBipolarShortish tooHigh3 = Convert::IntegerTo<TemperatureBipolarShortish>( -3 );
    debouncer.Update( tooHigh1 );
    EXPECT_EQ( debouncer.Value(), tooHigh1 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( tooHigh3 );
    EXPECT_EQ( debouncer.Value(), tooHigh3 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    // 5
    const TemperatureBipolarShortish valid5 = Convert::IntegerTo<TemperatureBipolarShortish>( 29 );
    const TemperatureBipolarShortish valid6 = Convert::IntegerTo<TemperatureBipolarShortish>( 28 );
    const TemperatureBipolarShortish valid7 = Convert::IntegerTo<TemperatureBipolarShortish>( 27 );
    const TemperatureBipolarShortish valid8 = Convert::IntegerTo<TemperatureBipolarShortish>( 26 );
    debouncer.Update( valid5 );
    EXPECT_EQ( debouncer.Value(), valid5 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid7 );
    EXPECT_EQ( debouncer.Value(), valid7 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid8 );
    EXPECT_EQ( debouncer.Value(), valid8 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestFaultBouncing )
{
    // WHEN1: The debouncer is initialised with fault limits, a fault-set debounce of 2 and a fault clear debounce of 2,
    //        and Update is called over and over with a value within the limits and a value higher than the fault limit alternately.
    // THEN1: Value should return the value updated with, and HasFault should return false.

    // WHEN2: Update is called twice in a row with a value above the high fault limit
    // THEN2: FaultIsPresent returns true

    // WHEN3: As WHEN1 but using a value below the fault limit
    // THEN3: As THEN1

    // WHEN4: As WHEN2 with a value below the low fault limit
    // THEN4: As THEN2

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 2, 2,
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(30),
        Convert::IntegerTo<TemperatureBipolarShortish>(-99), Convert::IntegerTo<TemperatureBipolarShortish>(99) );

    const TemperatureBipolarShortish valid = Convert::IntegerTo<TemperatureBipolarShortish>( 29 );
    const TemperatureBipolarShortish invalid = Convert::IntegerTo<TemperatureBipolarShortish>( 31 );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 2
    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    const TemperatureBipolarShortish valid2 = Convert::IntegerTo<TemperatureBipolarShortish>( 1 );
    const TemperatureBipolarShortish invalid2 = Convert::IntegerTo<TemperatureBipolarShortish>( -1 );

    debouncer.Update( valid2 );
    EXPECT_EQ( debouncer.Value(), valid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid2 );
    EXPECT_EQ( debouncer.Value(), invalid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 3
    debouncer.Update( valid2 );
    EXPECT_EQ( debouncer.Value(), valid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid2 );
    EXPECT_EQ( debouncer.Value(), invalid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( valid2 );
    EXPECT_EQ( debouncer.Value(), valid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid2 );
    EXPECT_EQ( debouncer.Value(), invalid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( valid2 );
    EXPECT_EQ( debouncer.Value(), valid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 4
    debouncer.Update( invalid2 );
    EXPECT_EQ( debouncer.Value(), invalid2 );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid2 );
    EXPECT_EQ( debouncer.Value(), invalid2 );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

}

TEST_F( TestFaultDebouncer, TestReset )
{
    // WHEN1: The debouncer is initialised with a fault set debounce of 2
    //        and Update is called with a value outwith the limits twice, then Reset is called
    // THEN1: Before the Reset HasFault should return true. After Reset HasFault should return false
    //        and Value should return NotFitted

    // WHEN2: Update is called with an invalid value twice
    // THEN2: HasFault should return false and after the first call and true after the second

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 2, 2,
        Convert::IntegerTo<TemperatureBipolarShortish>(5), Convert::IntegerTo<TemperatureBipolarShortish>(7),
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(10) );

    const TemperatureBipolarShortish valid = Convert::IntegerTo<TemperatureBipolarShortish>( 6 );
    const TemperatureBipolarShortish invalid = Convert::IntegerTo<TemperatureBipolarShortish>( 4 );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

    debouncer.Reset();
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::NotFitted );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    // 2
    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );

    debouncer.Update( invalid );
    EXPECT_EQ( debouncer.Value(), invalid );
    EXPECT_TRUE( debouncer.FaultIsPresent() );

}

TEST_F( TestFaultDebouncer, TestUpdateNotFitted )
{
    // WHEN1: Update is called with NotFitted
    // THEN1: Value should return NotFitted and HasFault should return false

    // 1
    FaultDebouncer<TemperatureBipolarShortish> debouncer;
    debouncer.Init( 2, 2,
        Convert::IntegerTo<TemperatureBipolarShortish>(5), Convert::IntegerTo<TemperatureBipolarShortish>(7),
        Convert::IntegerTo<TemperatureBipolarShortish>(0), Convert::IntegerTo<TemperatureBipolarShortish>(10) );

    debouncer.Update( TemperatureBipolarShortish::NotFitted );
    EXPECT_EQ( debouncer.Value(), TemperatureBipolarShortish::NotFitted  );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
}

TEST_F( TestFaultDebouncer, TestPressureSensorLike )
{
    // Test a setup similar to the Danfoss pressure sensor where the low sensor limit
    // is the same as the fault limit, and the sensor value sometimes drops below the low limit
    // due to noise.
    FaultDebouncer<PressureBipolar> debouncer;
    debouncer.Init( 2, 2,
        Convert::IntegerTo<PressureBipolar>(1), Convert::IntegerTo<PressureBipolar>(7),
        Convert::IntegerTo<PressureBipolar>(0), Convert::IntegerTo<PressureBipolar>(10) );

    // WHEN1: set to a valid pressure
    // THEN1: expect valid values and no faults
    const PressureBipolar valid = Convert::IntegerTo<PressureBipolar>( 6 );
    debouncer.Update( valid );
    EXPECT_EQ( debouncer.Value(), valid );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );

    // WHEN2: set to the minimum valid pressure
    // THEN2: expect valid values and no faults
    const PressureBipolar validMin = Convert::IntegerTo<PressureBipolar>( 1 );
    debouncer.Update( validMin );
    EXPECT_EQ( debouncer.Value(), validMin );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );

    // WHEN2: set to the a faulty pressure
    // THEN2: expect no faults for the first time (debouncing) and the value set to the last valid (0)
    //        then on the second update get a fault but not a sensor fault
    const PressureBipolar tooLow = Convert::IntegerTo<PressureBipolar>( 0 );
    debouncer.Update( tooLow );
    EXPECT_EQ( debouncer.Value(), tooLow );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
    EXPECT_FALSE( debouncer.LowFaultIsPresent() );
    EXPECT_FALSE( debouncer.HighFaultIsPresent() );
    debouncer.Update( tooLow );
    EXPECT_EQ( debouncer.Value(), tooLow );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.LowFaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
    EXPECT_FALSE( debouncer.HighFaultIsPresent() );

    // WHEN2: pressure goes 1 below the limit
    // THEN2: expect no sensor faults for the first time (debouncing) and the value set to the last valid (0)
    //        then on the second update get sensor faults and the value set to Error
    const PressureBipolar sensorFaultLow = Convert::IntegerTo<PressureBipolar>( -1 );
    debouncer.Update( sensorFaultLow );
    EXPECT_EQ( debouncer.Value(), tooLow );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
    debouncer.Update( sensorFaultLow );
    EXPECT_EQ( debouncer.Value(), PressureBipolar::Error );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    // WHEN3: pressure comes back to minimum valid
    // THEN3: faults heal on second call
    debouncer.Update( validMin );
    EXPECT_EQ( debouncer.Value(), validMin );
    EXPECT_TRUE( debouncer.FaultIsPresent() );
    EXPECT_TRUE( debouncer.SensorFaultIsPresent() );

    debouncer.Update( validMin );
    EXPECT_EQ( debouncer.Value(), validMin );
    EXPECT_FALSE( debouncer.FaultIsPresent() );
    EXPECT_FALSE( debouncer.SensorFaultIsPresent() );
}
