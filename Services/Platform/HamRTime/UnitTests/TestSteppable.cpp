/// Test the Steppable class.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Patterns/Steppable.h"


// Local Functions

using namespace HamJet::RTE::Patterns;

class TestSteppable : public testing::Test
{
protected:
    // A simple Unipolar HJ-Type
    class Numeric
    {
    public:
        typedef uint8_t BaseT;
        enum Values : BaseT
        {
            // 0xFF
            NotFitted = 255,
            // 0xFE
            Error = 254,
            // 0xFD
            Unknown = 253,
        };

        static const BaseT Minimum = 0;
        static const BaseT Maximum = 250;
        static const uint32_t Span = 250;
        constexpr Numeric() : _value( Minimum )
        { }
        explicit constexpr Numeric( BaseT Value ) : _value( Value )
        { }

        // Cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

    protected:
        BaseT _value;
    };

    // A simple Bipolar HJ-Type
    class NumericBipolar
    {
    public:
        typedef int8_t BaseT;
        enum Values : BaseT
        {
            // 0x7F
            NotFitted = 127,
            // 0x7E
            Error = 126,
            // 0x7D
            Unknown = 125,
        };

        static const BaseT Minimum = -125;
        static const BaseT Maximum = 125;
        static const uint32_t Span = 250;
        constexpr NumericBipolar() : _value( Minimum )
        { }
        explicit constexpr NumericBipolar( BaseT Value ) : _value( Value )
        { }

        // Cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

    protected:
        BaseT _value;
    };

    // A Bipolar HJ-Type with a smaller -ve range than +ve.
    // Used in slightly-out-of-range-tolerant values (like Signals)
    class LopsidedNumericBipolar
    {
    public:
        typedef int8_t BaseT;
        enum Values : BaseT
        {
            // 0x7F
            NotFitted = 127,
            // 0x7E
            Error = 126,
            // 0x7D
            Unknown = 125,
        };

        static const BaseT Minimum = -25;
        static const BaseT Maximum = 125;
        static const uint32_t Span = 150;
        constexpr LopsidedNumericBipolar() : _value( Minimum )
        { }
        explicit constexpr LopsidedNumericBipolar( BaseT Value ) : _value( Value )
        { }

        // Cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

    protected:
        BaseT _value;
    };

    // A direct clone of HJType::Signal (since I gave an example using this in the comments).
    class SignalLike
    {
    public:
        typedef int16_t BaseT;
        enum Values : BaseT
        {
            NotFitted = 0x7FFF,
            Error = 0x7FFE,
        };

        static const BaseT Minimum = -4000;
        static const BaseT Maximum = 24000;
        static const uint32_t Span = 28000;
        constexpr SignalLike() : _value( Minimum )
        { }
        explicit constexpr SignalLike( BaseT Value ) : _value( Value )
        { }

        // Cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

    protected:
        BaseT _value;
    };

    enum Colour : uint8_t
    {
        None = 0, Red, Orange, Yellow, Green, Blue, Indigo, Violent,
        Count
    };

    static bool IsValid( Colour value )
    {
        return (value != Colour::None && value != Colour::Count);
    }
};


TEST_F( TestSteppable, TestSimpleNumeric )
{
    Steppable<Numeric, 10> test;

    ASSERT_EQ( test.Value(), Numeric::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Decrement();
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Increment();
    test.Increment();
    test.Increment();
    test.Increment();
    ASSERT_EQ( test, (uint8_t)100 );
    test.Increment();
    test.Increment();
    test.Increment();
    test.Increment();
    ASSERT_EQ( test, (uint8_t)200 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), Numeric::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );
    test.Increment();
    ASSERT_EQ( test.Value(), Numeric::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );

    test.Set( Numeric::Maximum + 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( Numeric::NotFitted );
    ASSERT_EQ( test.Value(), 0 );
}

TEST_F( TestSteppable, TestSnap )
{
    Steppable<Numeric, 10> test;

    test.Set( 69 );
    ASSERT_EQ( test.Value(), 69 );
    test.Increment();
    ASSERT_EQ( test.Value(), 75 );

    test.Set( 69 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 50 );

    Steppable<Numeric, 3> testOddSteps;
    auto stepSize = Numeric::Span / 3;

    // Max value but step * step size != Max value.
    // But here we say value is aligned with step because we map max step to max value.
    // Decrement will go to next step down.
    testOddSteps.Set( Numeric::Maximum );
    testOddSteps.Decrement();
    ASSERT_EQ( testOddSteps.Value(), stepSize * 2 );

    testOddSteps.Set( Numeric::Minimum );
    testOddSteps.Increment();
    ASSERT_EQ( testOddSteps.Value(), stepSize * 1 );
}

TEST_F( TestSteppable, TestSnapBipolar )
{
    Steppable<NumericBipolar, 10> test;

    // Manually set value to 1 - not a step value
    test.Set( 1 );
    ASSERT_EQ( test.Value(), 1 );
    // Increment. Expect to go to the next step up value from 1.
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );

    // Manually set value to 1 - not a step value
    test.Set( 1 );
    // Decrement. Expect to go to the next step down value from 1.
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );

    // Manually set value to 30 - not a step value
    test.Set( 30 );
    ASSERT_EQ( test.Value(), 30 );
    // Increment. Expect to go to the next step up value from 30.
    test.Increment();
    ASSERT_EQ( test.Value(), 50 );

    // Manually set value to 30 - not a step value
    test.Set( 30 );
    // Decrement. Expect to go to the next step down value from 30.
    test.Decrement();
    ASSERT_EQ( test.Value(), 25 );

    // Manually set value to NEGATIVE 1 - not a step value
    test.Set( -1 );
    ASSERT_EQ( test.Value(), -1 );
    // Decrement. Expect to go to the next step down value from NEGATIVE 1.
    test.Decrement();
    ASSERT_EQ( test.Value(), -25 );

    // Manually set value to NEGATIVE 1 - not a step value
    test.Set( -1 );
    // Increment. Expect to go to the next step up value from NEGATIVE 1.
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );

    // Manually set value to NEGATIVE 30 - not a step value
    test.Set( -30 );
    ASSERT_EQ( test.Value(), -30 );
    // Increment. Expect to go to the next step up value from NEGATIVE 30.
    test.Increment();
    ASSERT_EQ( test.Value(), -25 );

    // Manually set value to NEGATIVE 30 - not a step value
    test.Set( -30 );
    // Decrement. Expect to go to the next step down value from NEGATIVE 30.
    test.Decrement();
    ASSERT_EQ( test.Value(), -50 );

}

TEST_F( TestSteppable, TestOddStepsRounding )
{
    // Odd steps results in smaller step size than expected because of integer division.
    const uint32_t oddSteps = 3;

    // Increment to top step and check that we can reach the maximum value.
    Steppable<Numeric, oddSteps> test;
    for ( uint32_t i = 0; i < oddSteps; i++ )
    {
        test.Increment();
    }
    ASSERT_EQ( test.Value(), Numeric::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );

    // Increment to bottom step and check that we can reach the minimum value.
    for ( uint32_t i = 0; i < oddSteps; i++ )
    {
        test.Decrement();
    }
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
}

TEST_F( TestSteppable, TestBipolar )
{
    Steppable<NumericBipolar, 10> test;

    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), -25 );
    test.Decrement();
    test.Decrement();
    ASSERT_EQ( test, (int8_t)-75 );
    test.Decrement();
    test.Decrement();
    ASSERT_EQ( test.Value(), NumericBipolar::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Decrement();
    ASSERT_EQ( test.Value(), NumericBipolar::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Set( 75 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), NumericBipolar::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );
    test.Increment();
    ASSERT_EQ( test.Value(), NumericBipolar::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );

    test.Set( NumericBipolar::Minimum - 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( NumericBipolar::Maximum + 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( NumericBipolar::NotFitted );
    ASSERT_EQ( test.Value(), 0 );

    // Double-check we can't 'wrap' when _step = 0
    test.Set( -124 );
    ASSERT_EQ( test.Value(), -124 );
    test.Decrement();
    ASSERT_EQ( test.Value(), NumericBipolar::Minimum );
    test.Set( -125 );
    ASSERT_EQ( test.Value(), -125 );
    test.Decrement();
    ASSERT_EQ( test.Value(), NumericBipolar::Minimum );
}

TEST_F( TestSteppable, TestOddStepsRoundingBipolar )
{
    // Odd steps results in smaller step size than expected because of integer division.
    {
        const uint32_t oddSteps = 3;
        const uint32_t zeroStep = 1;
        Steppable<NumericBipolar, oddSteps> testBipolar;
        // Delta = 83
        // Steps should = -125 : 0 : +83 : +125

        // Initial value is at Step Zero, which is 0.
        ASSERT_EQ( testBipolar.Value(), 0 );
        // Decrement to bottom/minimum
        for ( uint32_t i = 0; i < zeroStep; i++ )
        {
            testBipolar.Decrement();
        }
        ASSERT_EQ( testBipolar.Value(), NumericBipolar::Minimum );

        // Back to Step Zero
        for ( uint32_t i = 0; i < zeroStep; i++ )
        {
            testBipolar.Increment();
        }
        ASSERT_EQ( testBipolar.Value(), 0 );

        // Increment to top/maximum
        for ( uint32_t i = 0; i < (oddSteps - zeroStep); i++ )
        {
            testBipolar.Increment();
        }
        ASSERT_EQ( testBipolar.Value(), NumericBipolar::Maximum );
    }
    {
        const uint32_t oddSteps = 5;
        Steppable<NumericBipolar, oddSteps> testBipolar;
        // Delta = 50
        // Steps should = -125 : -50 : 0 : +50 : +100 : +125

        // Initial value is at Step Zero, which is 0.
        ASSERT_EQ( testBipolar.Value(), 0 );
        // Decrement to bottom/minimum
        testBipolar.Decrement();
        ASSERT_EQ( testBipolar.Value(), -50 );
        testBipolar.Decrement();
        ASSERT_EQ( testBipolar.Value(), NumericBipolar::Minimum );

        // Back to Step Zero
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), -50 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 0 );

        // Increment to top/maximum
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 50 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 100 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), NumericBipolar::Maximum );

        // Back down a step
        testBipolar.Decrement();
        ASSERT_EQ( testBipolar.Value(), 100 );
    }
}

TEST_F( TestSteppable, TestLopsidedBipolar )
{
    Steppable<LopsidedNumericBipolar, 6> test;
    // Delta = 25
    // Steps should = -25 : 0 : +25 : +50 : +75 : +100 : +125

    ASSERT_EQ( test.Value(), 0 );
    ASSERT_FALSE( test.IsAtMinimum() );
    ASSERT_FALSE( test.IsAtMaximum() );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test, (int8_t)50 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), 100 );
    test.Increment();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );
    test.Increment();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Maximum );

    test.Set( 80 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );

    test.Set( LopsidedNumericBipolar::Minimum - 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( LopsidedNumericBipolar::Maximum + 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( LopsidedNumericBipolar::NotFitted );
    ASSERT_EQ( test.Value(), 0 );

    // Double-check we can't 'wrap' when _step = 0
    test.Set( -24 );
    ASSERT_EQ( test.Value(), -24 );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Set( -25 );
    ASSERT_EQ( test.Value(), -25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
}

TEST_F( TestSteppable, TestLopsidedBipolarUnevenDelta )
{
    Steppable<LopsidedNumericBipolar, 10> test;
    // Delta = 15
    // Steps should = -25 : 0 : +15 : +30 : +45 : +60 : +75 : +90 : +105 : +120 : +125

    ASSERT_EQ( test.Value(), 0 );
    ASSERT_FALSE( test.IsAtMinimum() );
    ASSERT_FALSE( test.IsAtMaximum() );
    test.Decrement();
    // First step actually goes ALL the way down...
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    ASSERT_TRUE( test.IsAtMinimum() );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test, (int8_t)30 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), 60 );
    test.Increment();
    test.Increment();
    test.Increment();
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Maximum );
    ASSERT_TRUE( test.IsAtMaximum() );
    test.Increment();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Maximum );

    test.Set( 80 );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), 105 );
    ASSERT_FALSE( test.IsAtMaximum() );

    test.Set( LopsidedNumericBipolar::Minimum - 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( LopsidedNumericBipolar::Maximum + 1 );
    ASSERT_EQ( test.Value(), 0 );
    test.Set( LopsidedNumericBipolar::NotFitted );
    ASSERT_EQ( test.Value(), 0 );
}

TEST_F( TestSteppable, TestOddStepsRoundingLopsidedBipolar )
{
    {
        // Odd steps results in uneven step size because of integer division.
        const uint32_t oddSteps = 3;
        Steppable<LopsidedNumericBipolar, oddSteps> testBipolar;
        // Delta = 50
        // Steps should = -25 : 0 : +50 : +125
        const uint32_t zeroStep = 1;

        // Initial value is at Step Zero, which is 0.
        ASSERT_EQ( testBipolar.Value(), 0 );
        // Decrement to bottom/minimum
        for ( uint32_t i = 0; i < zeroStep; i++ )
        {
            testBipolar.Decrement();
        }
        ASSERT_EQ( testBipolar.Value(), LopsidedNumericBipolar::Minimum );

        // Back to Step Zero
        for ( uint32_t i = 0; i < zeroStep; i++ )
        {
            testBipolar.Increment();
        }
        ASSERT_EQ( testBipolar.Value(), 0 );

        // Increment to top/maximum
        for ( uint32_t i = 0; i < (oddSteps - zeroStep); i++ )
        {
            testBipolar.Increment();
        }
        ASSERT_EQ( testBipolar.Value(), LopsidedNumericBipolar::Maximum );
    }
    {
        // Odd steps results in uneven step size because of integer division.
        const uint32_t oddSteps = 7;
        Steppable<LopsidedNumericBipolar, oddSteps> testBipolar;
        // Delta = 21
        // Steps should = -25 : 0 : +21 : +42 : +63 : +84 : +105 : +125

        // Initial value is at Step Zero, which is 0.
        ASSERT_EQ( testBipolar.Value(), 0 );
        // Decrement to bottom/minimum
        testBipolar.Decrement();
        ASSERT_EQ( testBipolar.Value(), LopsidedNumericBipolar::Minimum );

        // Back to Step Zero
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 0 );

        // Increment to top/maximum
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 21 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 42 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 63 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 84 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), 105 );
        testBipolar.Increment();
        ASSERT_EQ( testBipolar.Value(), NumericBipolar::Maximum );

        // Back down a step
        testBipolar.Decrement();
        ASSERT_EQ( testBipolar.Value(), 105 );
    }
}

TEST_F( TestSteppable, TestSnapMargin )
{
    Steppable<Numeric, 10> test;
    // Delta = 25
    // Steps should = 0 : +25 : +50 : +75 : +100 ...

    // Snap down to 0
    test.Set( 9, 10 );
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Set( 10, 10 );
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    // Don't Snap
    test.Set( 11, 10 );
    ASSERT_EQ( test.Value(), 11 );
    test.Decrement();
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    test.Set( 14, 10 );
    ASSERT_EQ( test.Value(), 14 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    // Snap up to first Step
    test.Set( 15, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), Numeric::Minimum );
    test.Set( 16, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Increment();
    ASSERT_EQ( test.Value(), 50 );

    test.Set( 69, 10 );
    ASSERT_EQ( test.Value(), 75 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 50 );

    test.Set( 64, 10 );
    ASSERT_EQ( test.Value(), 64 );
    test.Increment();
    ASSERT_EQ( test.Value(), 75 );


    Steppable<Numeric, 5> testMidStep;

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 25, 25 );
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 50 );
    // ... even with a dumb margin
    testMidStep.Set( 25, 50 );
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );
    testMidStep.Set( 40, 50 );
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );
    testMidStep.Set( 25, -50 );
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );
    testMidStep.Set( 40, -50 );
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 75, 25 );
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Decrement();
    ASSERT_EQ( testMidStep.Value(), Numeric::Minimum );
    // ... even with a dumb margin
    testMidStep.Set( 75, 50 );
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Set( 90, 50 );
    ASSERT_EQ( testMidStep.Value(), 50 );
}

TEST_F( TestSteppable, TestSnapMarginBipolar )
{
    Steppable<NumericBipolar, 10> test;
    // Delta = 25
    // Steps should = -125 : -100 ... -50 : -25 : 0 : +25 : +50 ... +100 : +125

    // Snap to 0
    test.Set( 9, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Set( -9, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), -25 );
    test.Set( 10, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Set( -10, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), -25 );
    // Don't Snap
    test.Set( 11, 10 );
    ASSERT_EQ( test.Value(), 11 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -11, 10 );
    ASSERT_EQ( test.Value(), -11 );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( 14, 10 );
    ASSERT_EQ( test.Value(), 14 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -14, 10 );
    ASSERT_EQ( test.Value(), -14 );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    // Snap up to first Step
    test.Set( 15, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -15, 10 );
    ASSERT_EQ( test.Value(), -25 );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( 16, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Increment();
    ASSERT_EQ( test.Value(), 50 );
    test.Set( -16, 10 );
    ASSERT_EQ( test.Value(), -25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), -50 );

    test.Set( 69, 10 );
    ASSERT_EQ( test.Value(), 75 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 50 );
    test.Set( -69, 10 );
    ASSERT_EQ( test.Value(), -75 );
    test.Increment();
    ASSERT_EQ( test.Value(), -50 );

    test.Set( 64, 10 );
    ASSERT_EQ( test.Value(), 64 );
    test.Increment();
    ASSERT_EQ( test.Value(), 75 );
    test.Set( -64, 10 );
    ASSERT_EQ( test.Value(), -64 );
    test.Decrement();
    ASSERT_EQ( test.Value(), -75 );


    Steppable<NumericBipolar, 5> testMidStep;

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 25, 25 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Set( -25, 25 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 50 );
    // ... even with a dumb margin
    testMidStep.Set( 25, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( 40, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -25, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -40, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -25, -50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -40, -50 );
    ASSERT_EQ( testMidStep.Value(), 0 );

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 75, 25 );
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Decrement();
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -75, 25 );
    ASSERT_EQ( testMidStep.Value(), -50 );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 0 );
    // ... even with a dumb margin
    testMidStep.Set( 75, 50 );
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Set( 90, 50 );
    ASSERT_EQ( testMidStep.Value(), 50 );
    testMidStep.Set( -75, 50 );
    ASSERT_EQ( testMidStep.Value(), -50 );
    testMidStep.Set( -90, 50 );
    ASSERT_EQ( testMidStep.Value(), -50 );
    testMidStep.Set( -75, -50 );
    ASSERT_EQ( testMidStep.Value(), -50 );
    testMidStep.Set( -90, -50 );
    ASSERT_EQ( testMidStep.Value(), -50 );
}

TEST_F( TestSteppable, TestSnapMarginLopsidedBipolar )
{
    Steppable<LopsidedNumericBipolar, 6> test;
    // Delta = 25
    // Steps should = -25 : 0 : +25 : +50 : +75 : +100 : +125

    // Snap to 0
    test.Set( 9, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Set( -9, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Set( 10, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 25 );
    test.Set( -10, 10 );
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    // Don't Snap
    test.Set( 11, 10 );
    ASSERT_EQ( test.Value(), 11 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -11, 10 );
    ASSERT_EQ( test.Value(), -11 );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( 14, 10 );
    ASSERT_EQ( test.Value(), 14 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -14, 10 );
    ASSERT_EQ( test.Value(), -14 );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    // Snap up to first Step
    test.Set( 15, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( -15, 10 );
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Set( 16, 10 );
    ASSERT_EQ( test.Value(), 25 );
    test.Increment();
    ASSERT_EQ( test.Value(), 50 );
    test.Set( -16, 10 );
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );

    test.Set( 69, 10 );
    ASSERT_EQ( test.Value(), 75 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 50 );

    test.Set( 64, 10 );
    ASSERT_EQ( test.Value(), 64 );
    test.Increment();
    ASSERT_EQ( test.Value(), 75 );

    // Double-check we can't 'wrap' when _step = 0
    test.Set( -25, 10 );
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );
    test.Decrement();
    ASSERT_EQ( test.Value(), LopsidedNumericBipolar::Minimum );

    Steppable<LopsidedNumericBipolar, 5> testMidStep;
    // Delta = 30
    // Steps should = -25 : 0 : +30 : +60 : +90 : +125

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 15, 30 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 30 );
    testMidStep.Set( -15, 30 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Increment();
    ASSERT_EQ( testMidStep.Value(), 30 );
    // ... even with a dumb margin
    testMidStep.Set( 15, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( 20, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -15, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );
    testMidStep.Set( -20, 50 );
    ASSERT_EQ( testMidStep.Value(), 0 );

    // ALWAYS rounds towards Zero when setting mid-step
    testMidStep.Set( 75, 30 );
    ASSERT_EQ( testMidStep.Value(), 60 );
    testMidStep.Decrement();
    ASSERT_EQ( testMidStep.Value(), 30 );
    // ... even with a dumb margin
    testMidStep.Set( 75, 50 );
    ASSERT_EQ( testMidStep.Value(), 60 );
    testMidStep.Set( 85, 50 );
    ASSERT_EQ( testMidStep.Value(), 60 );
    testMidStep.Set( 75, -50 );
    ASSERT_EQ( testMidStep.Value(), 60 );
    testMidStep.Set( 85, -50 );
    ASSERT_EQ( testMidStep.Value(), 60 );
}


TEST_F( TestSteppable, TestSignal )
{
    // Test that the comment in the code is true and accurate...

    // - Signed type: 5 steps total where: step 0 = -4000; step 1 = 0; step 5 = 20,000
    Steppable<SignalLike, 5> test;

    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 5600 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 0 );
    test.Decrement();
    ASSERT_EQ( test.Value(), SignalLike::Minimum );
    test.Increment();
    ASSERT_EQ( test.Value(), 0 );
    test.Increment();
    ASSERT_EQ( test.Value(), 5600 );
    test.Increment();
    ASSERT_EQ( test.Value(), 11200 );
    test.Increment();
    ASSERT_EQ( test.Value(), 16800 );
    test.Increment();
    ASSERT_EQ( test.Value(), SignalLike::Maximum );
    test.Decrement();
    ASSERT_EQ( test.Value(), 16800 );
}


TEST_F( TestSteppable, TestEnum )
{
    EnumSteppable<Colour, uint8_t, IsValid> test;

    ASSERT_EQ( test.Value(), Colour::Red );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Orange );
    test.Decrement();
    ASSERT_EQ( test, Colour::Red );
    test.Decrement();
    ASSERT_EQ( test, Colour::Red );
    test.Increment();
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Yellow );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Green );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Blue );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Indigo );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Violent );
    test.Increment();
    ASSERT_EQ( test.Value(), Colour::Violent );

    test.Set( Colour::None );
    ASSERT_EQ( test.Value(), Colour::Violent );
}

TEST_F( TestSteppable, TestConstructorWithValue )
{
    Steppable<Numeric, 10> test(169);
    ASSERT_EQ( test.Value(), 169 );
    test.Increment();
    ASSERT_EQ( test.Value(), 175 );
    test.Decrement();
    test.Decrement();
    ASSERT_EQ( test.Value(), 125 );

    test.Set( 69 );
    ASSERT_EQ( test.Value(), 69 );
    test.Increment();
    ASSERT_EQ( test.Value(), 75 );

    test.Set( 69 );
    test.Decrement();
    ASSERT_EQ( test.Value(), 50 );
}