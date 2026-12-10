/// Test the PulsedOutput class
///

// Includes
#include "gtest/gtest.h"

#include "HJTypes/Types.h"
#include "PulsedOutput.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;

class TestPulsedOutput : public testing::Test
{};

TEST_F( TestPulsedOutput, TestDefault )
{
    PulsedOutput<uint8_t> output;

    EXPECT_EQ( output.Value(), Discrete::NotFitted );
}

TEST_F( TestPulsedOutput, TestTickDefault )
{
    PulsedOutput<uint8_t> output;
    for ( uint32_t i = 0; i < 100; i++ )
    {
        EXPECT_EQ( output.Value(), Discrete::NotFitted );
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestSetFalse )
{
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( false );

    EXPECT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestSetTrue )
{
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( true );

    EXPECT_EQ( output.Value(), Discrete::On );
}

TEST_F( TestPulsedOutput, TestSetIndefinitelyFalse )
{
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( false );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestSetIndefinitelyTrue )
{
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( true );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::On );
}

TEST_F( TestPulsedOutput, TestSetPulseFalse )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetPulse( false, PulseTimeInTicks );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestSetPulseTrue )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestSetPulseZeroTicks )
{
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, 0 );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}


TEST_F( TestPulsedOutput, TestSetPulseOneTick )
{
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, 1 );

    ASSERT_EQ( output.Value(), Discrete::On );
    output.Tick();

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestSetPulseMaximum )
{
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, UINT8_MAX );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestRepeatedlySetPulse )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        output.SetPulse( true, PulseTimeInTicks );
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        output.SetPulse( true, PulseTimeInTicks );
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestCancelPulse )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks / 2; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }

    output.SetPulse( false, PulseTimeInTicks );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestPulseAgain )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }

    output.SetPulse( false, PulseTimeInTicks );

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }

    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }

    for ( uint32_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestPulseAfterSetIndefinitelyFalse )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( false );
    EXPECT_EQ( output.Value(), Discrete::Off );

    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestPulseAfterSetIndefinitelyTrue )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    PulsedOutput<uint8_t> output;
    output.SetIndefinitely( true );
    EXPECT_EQ( output.Value(), Discrete::On );

    output.SetPulse( true, PulseTimeInTicks );

    for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );
}

TEST_F( TestPulsedOutput, TestRepeatingPulse )
{
    constexpr uint8_t PulseTimeInTicks = 42;
    RepeatingPulsedOutput<uint8_t> output;
    output.SetRepeatingPulse( true, PulseTimeInTicks );
    for ( uint32_t repeat = 0; repeat < 5; repeat++ )
    {
        for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
        {
            ASSERT_EQ( output.Value(), Discrete::On ) << i;
            output.Tick();
        }
        for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
        {
            ASSERT_EQ( output.Value(), Discrete::Off ) << i;
            output.Tick();
        }
    }
    output.SetRepeatingPulse( false, PulseTimeInTicks );
    for ( uint32_t repeat = 0; repeat < 5; repeat++ )
    {
        for ( uint32_t i = 0; i < PulseTimeInTicks; i++ )
        {
            ASSERT_EQ( output.Value(), Discrete::Off ) << i;
            output.Tick();
        }
    }
}

TEST_F( TestPulsedOutput, TestRepeatingPulseChangeTimeWhileActive )
{
    constexpr uint8_t InitialPulseTimeInTicks = 42;
    constexpr uint8_t ChangedPulseTimeInTicks = 10;

    RepeatingPulsedOutput<uint8_t> output;
    output.SetRepeatingPulse( true, InitialPulseTimeInTicks );
    output.SetRepeatingPulse( true, ChangedPulseTimeInTicks );
    // It doesn't matter when the change comes in, even if it is before it is ever ticked.
    // It will tick for the first pulse time, until the toggle, when it will continue at the changed pulse time.
    for ( uint32_t i = 0; i < InitialPulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < ChangedPulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < ChangedPulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < ChangedPulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
}

TEST_F( TestPulsedOutput, TestRepeatingPulseWithVariableDutyCycle )
{
    constexpr uint8_t ActivePulseTimeInTicks = 20;
    constexpr uint8_t InactivePulseTimeInTicks = 10;
    RepeatingPulsedOutput<uint8_t> output;
    output.SetRepeatingPulse( true, ActivePulseTimeInTicks, InactivePulseTimeInTicks );
    for ( uint32_t i = 0; i < ActivePulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < InactivePulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }

    output.SetRepeatingPulse( false, ActivePulseTimeInTicks, InactivePulseTimeInTicks );
    for ( uint32_t i = 0; i < ActivePulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }
    ASSERT_EQ( output.Value(), Discrete::Off );

    output.SetRepeatingPulse( true, ActivePulseTimeInTicks, InactivePulseTimeInTicks );
    for ( uint32_t i = 0; i < ActivePulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::On ) << i;
        output.Tick();
    }
    for ( uint32_t i = 0; i < InactivePulseTimeInTicks; i++ )
    {
        ASSERT_EQ( output.Value(), Discrete::Off ) << i;
        output.Tick();
    }

}
