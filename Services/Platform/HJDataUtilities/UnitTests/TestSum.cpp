/// Tests the Sum implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HJDataUtilities/Utilities.h"

using namespace HamJet::Data::Utilities;

namespace TestTypes
{
    template<typename T, int64_t MinValue, int64_t MaxValue, int64_t ErrorValue>
    class TestTypeNumber
    {
    public:
        typedef T BaseT;
        enum Values : BaseT
        {
            Error = ErrorValue,
        };

        static const BaseT Minimum = MinValue;
        static const BaseT Maximum = MaxValue;

        constexpr TestTypeNumber() : _value( Values::Error ) { }
        constexpr TestTypeNumber( BaseT value ) : _value( value ) { }

        template<typename T>
        static constexpr TestTypeNumber FromConstant( T value )
        {
            // No scaling implemented on this type
            return TestTypeNumber( value );
        }

        // Allow implicit cast to base type - Sum<T> needs this for the addition op.
        constexpr operator T() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

    protected:
        BaseT _value;
    };

    template<typename TestType>
    bool IsInRange( TestType value )
    {
        return value.IsInRange();
    }

    using TestTypeU8 = TestTypeNumber<uint8_t, 0, 250, 255>;
    using TestTypeI16 = TestTypeNumber<int16_t, -32500, 32500, 32767>;
}

class TestSum : public testing::Test
{};

TEST_F( TestSum, TestAdd )
{
    Sum<TestTypes::TestTypeU8> sum;
    sum.Add( 10 );
    EXPECT_EQ( sum.Value(), 10 );
}

TEST_F( TestSum, TestNoAdd )
{
    Sum<TestTypes::TestTypeU8> sum;
    EXPECT_EQ( sum.Value(), TestTypes::TestTypeU8::Error );
}

TEST_F( TestSum, TestAddZero )
{
    Sum<TestTypes::TestTypeU8> sum;
    sum.Add( 0 );
    EXPECT_EQ( sum.Value(), 0 );
}

TEST_F( TestSum, TestSumOutOfRange )
{
    Sum<TestTypes::TestTypeU8> sum;
    sum.Add( 200 );
    sum.Add( 53 );
    EXPECT_EQ( sum.Value(), TestTypes::TestTypeU8::Error );
}

TEST_F( TestSum, TestOverflowI16 )
{
    Sum<TestTypes::TestTypeI16> sum;
    sum.Add( 32500 );
    sum.Add( 500 );
    EXPECT_EQ( sum.Value(), TestTypes::TestTypeI16::Error );
}

TEST_F( TestSum, TestUnderflowI16 )
{
    Sum<TestTypes::TestTypeI16> sum;
    sum.Add( -32500 );
    sum.Add( -500 );
    EXPECT_EQ( sum.Value(), TestTypes::TestTypeI16::Error );
}
