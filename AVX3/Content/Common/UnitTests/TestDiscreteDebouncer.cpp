/// Test the DiscreteDebouncer class
///
/// @file   TestDiscreteDebouncer.cpp
/// @date   26/09/2017
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "DiscreteDebouncer.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace AVX3;


class TestDiscreteDebouncer : public testing::Test
{
};

HJ_CONTAINS_DEATH( TestDiscreteDebouncer );


TEST_F( TestDiscreteDebouncer, TestUnititialised )
{
    // WHEN1: Debouncer is used uninititialised
    // THEN1: Value should be NotFitted
    DiscreteDebouncer debouncer;

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );
}

TEST_F( TestDiscreteDebouncer, TestSensorLimitsNoDebounce )
{

    // WHEN1: The debouncer is initialised with no debouncing
    // THEN1: Value should always return the last value updated with

    // WHEN2: Update is called with a value below the sensor fault limits
    // THEN2: Value should return Error, and HasFault should return true.

    // WHEN3: Update is called with a value within the sensor fault limits again
    // THEN3: Value should return value, and HasFault should return false.

    // WHEN4: Update is called with a value above the sensor fault limits
    // THEN4: Value should return Error, and HasFault should return true.

    // WHEN5: Update is called with a value within the sensor fault limits again
    // THEN5: Value should return value, and HasFault should return false.

    // 1
    DiscreteDebouncer debouncer;
    debouncer.Init( 0, 0, 0 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::NotFitted );
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::NotFitted );
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::NotFitted );
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );
}

TEST_F( TestDiscreteDebouncer, TestFaultSetDebounce )
{
    // WHEN1: The debouncer is initialised with a faultSetDebounce of 3
    //        and Update is called with Discrete::On then Discrete::Off 3 times
    // THEN1: Value should return Discrete::On until after the 3rd Update with Discrete::Off

    // 1:
    DiscreteDebouncer debouncer;
    debouncer.Init( 3, 0, 0 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );
}

TEST_F( TestDiscreteDebouncer, TestFaultClearDebounce )
{
    // WHEN1: The debouncer is initialised with a faultClearDebounce of 3
    //        and Update is called with Discrete::Off then Discrete::On 3 times
    // THEN1: Value should return Discrete::Off until after the 3rd Update with Discrete::On

    // 1:
    DiscreteDebouncer debouncer;
    debouncer.Init( 0, 3, 0 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );
}

TEST_F( TestDiscreteDebouncer, TestSensorFaultDebounce )
{
    // WHEN1: The debouncer is initialised with a sensorFaultDebounce of 3
    //        and Update is called with Discrete::Error 3 times
    // THEN1: Value should return Discrete::NotFitted until after the 3rd Update with Discrete::Error

    // WHEN2: The debouncer is then called with Discrete::On 3 times
    // THEN2: Value should return Discrete::Error until after the 3rd Update with Discrete::On

    // WHEN2: The debouncer is then called with Discrete::Error 3 times
    // THEN2: Value should return Discrete::On until after the 3rd Update with Discrete::Error

    // 1:
    DiscreteDebouncer debouncer;
    debouncer.Init( 0, 0, 3 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    // 2:
    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Error );
    EXPECT_EQ( debouncer.Value(), Discrete::Error );

}

TEST_F( TestDiscreteDebouncer, TestReset )
{
    // WHEN1: The debouncer is initialised with a faultSetDebounce of 3
    //        and Update is called with Discrete::On then Discrete::Off, then Reset() is called, then Discrete::Off is called 3 times
    // THEN1: Value should return Discrete::On until after the 4th Update with Discrete::Off

    // 1
    DiscreteDebouncer debouncer;
    debouncer.Init( 3, 0, 0 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Reset();
    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    debouncer.Update( Discrete::On );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::On );

    debouncer.Update( Discrete::Off );
    EXPECT_EQ( debouncer.Value(), Discrete::Off );
}

HJ_DEATH_TEST_F( TestDiscreteDebouncer, TestInvalidUpdate )
{
    // WHEN1: Update is called with an invalid enum value
    // THEN1: DEBUG_ASSERT is called. In Release mode, value is set to error
    DiscreteDebouncer debouncer;
    debouncer.Init( 3, 0, 0 );

    EXPECT_EQ( debouncer.Value(), Discrete::NotFitted );

    EXPECT_HJ_DEBUG_ASSERTS_OR_EQ( Discrete::Error, [ &debouncer ] () -> Discrete
            { debouncer.Update( ((Discrete) 0xFF ) );
              return debouncer.Value();
            }() );


}
