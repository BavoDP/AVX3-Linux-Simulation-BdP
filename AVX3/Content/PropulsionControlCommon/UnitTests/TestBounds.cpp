/// Test the Propulsion Control Bounds utility class.
/// This is a pretty basic class but these tests did find 2 basic bugs, making a fool of me.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Bounds.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

class TestBounds : public testing::Test
{
public:
    using Bounds = AVX3::PropulsionControl::Bounds<RPM>;

    // A random selection of In-Range RPM values:
    static constexpr RPM RPMs[]
    {
        RPM::Minimum,
        RPM::FromConstant( 10.0 ),
        RPM::FromConstant( 35.0 ),
        RPM::FromConstant( 100.0 ),
        RPM::FromConstant( 350.0 ),
        RPM::FromConstant( 710.0 ),
        RPM::FromConstant( 800.0 ),
        RPM::FromConstant( 1205.0 ),
        RPM::FromConstant( 1453.0 ),
        RPM::FromConstant( 1796.0 ),
        RPM::FromConstant( 3123.0 ),
        RPM::FromConstant( 4559.0 ),
        RPM::FromConstant( 7331.0 ),
        RPM::FromConstant( 8000.0 ),
        RPM::Maximum,
    };
};

TEST_F( TestBounds, TestApplyNotFittedIsNoOp )
{
    // Default constructed to NotFitted
    {
        Bounds bounds;
        for ( const auto rpm : RPMs )
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
    }

    // Explicitly constructed to NotFitted
    {
        constexpr auto min = RPM::NotFitted;
        constexpr auto max = RPM::NotFitted;
        constexpr auto tol = RPM::NotFitted;
        EXPECT_TRUE( Bounds::AreValid( min, max ) );

        Bounds bounds{ min, max, tol };
        for ( const auto rpm : RPMs )
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestApplyMinimum )
{
    constexpr auto min = RPM::FromConstant( 1452.0 );
    constexpr auto max = RPM::NotFitted;
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < min )
        {
            ASSERT_EQ( min, bounds.Apply( rpm ) );
        }
        else
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestApplyMaximum )
{
    constexpr auto min = RPM::NotFitted;
    constexpr auto max = RPM::FromConstant( 1452.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };

    for ( const auto rpm : RPMs )
    {
        if ( rpm <= max )
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
        else
        {
            ASSERT_EQ( max, bounds.Apply( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestApplyMinimumAndMaximum )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < min )
        {
            ASSERT_EQ( min, bounds.Apply( rpm ) );
        }
        else if ( rpm <= max )
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
        else
        {
            ASSERT_EQ( max, bounds.Apply( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestApplyWithOORIsNoOp )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    // Test all OOR values:
    for ( RPM rpm = RPM::Maximum + 1; rpm <= RPM::NotFitted; rpm = ( rpm + 1 ) )
    {
        ASSERT_EQ( rpm, bounds.Apply( rpm ) );
    }
}

TEST_F( TestBounds, TestApplyWithInvertedRange )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_FALSE( Bounds::AreValid( max, min ) );

    Bounds bounds{ max, min, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm <= min )
        {
            ASSERT_EQ( min, bounds.Apply( rpm ) );
        }
        else if ( rpm < max )
        {
            ASSERT_EQ( rpm, bounds.Apply( rpm ) );
        }
        else
        {
            ASSERT_EQ( max, bounds.Apply( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedNotFittedIsAlwaysTrue )
{
    // Default constructed to NotFitted
    {
        Bounds bounds;
        for ( const auto rpm : RPMs )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }

    // Explicitly constructed to NotFitted
    {
        constexpr auto min = RPM::NotFitted;
        constexpr auto max = RPM::NotFitted;
        constexpr auto tol = RPM::NotFitted;
        EXPECT_TRUE( Bounds::AreValid( min, max ) );

        Bounds bounds{ min, max, tol };
        for ( const auto rpm : RPMs )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }

    // NotFitted, but with a tolerance
    {
        constexpr auto min = RPM::NotFitted;
        constexpr auto max = RPM::NotFitted;
        constexpr auto tol = RPM::FromConstant( 1 );
        EXPECT_TRUE( Bounds::AreValid( min, max ) );

        Bounds bounds{ min, max, tol };
        for ( const auto rpm : RPMs )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }

    // NotFitted, but with Zero tolerance
    {
        constexpr auto min = RPM::NotFitted;
        constexpr auto max = RPM::NotFitted;
        constexpr auto tol = Zero<RPM>;
        EXPECT_TRUE( Bounds::AreValid( min, max ) );

        Bounds bounds{ min, max, tol };
        for ( const auto rpm : RPMs )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumWithNotFittedTolerance )
{
    constexpr auto min = RPM::FromConstant( 1452.0 );
    constexpr auto max = RPM::NotFitted;
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // A Not Fitted Tolerance means "I don't care": All In Range values are considered within bounds.
    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        ASSERT_TRUE( bounds.IsBounded( rpm ) );
    }
}

TEST_F( TestBounds, TestIsBoundedMaximumWithNotFittedTolerance )
{
    constexpr auto min = RPM::NotFitted;
    constexpr auto max = RPM::FromConstant( 1452.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // A Not Fitted Tolerance means "I don't care": All In Range values are considered within bounds.
    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        ASSERT_TRUE( bounds.IsBounded( rpm ) );
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumAndMaximumWithNotFittedTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // A Not Fitted Tolerance means "I don't care": All In Range values are considered within bounds.
    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        ASSERT_TRUE( bounds.IsBounded( rpm ) );
    }
}

TEST_F( TestBounds, TestIsBoundedWithOORIsAlwaysFalseWithNotFittedTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::NotFitted;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // A Not Fitted Tolerance means "I don't care": All In Range values are considered within bounds.
    // However: These aren't In Range values, so are never within bounds.
    Bounds bounds{ min, max, tol };
    // Test all OOR values:
    for ( RPM rpm = RPM::Maximum + 1; rpm <= RPM::NotFitted; rpm = ( rpm + 1 ) )
    {
        ASSERT_FALSE( bounds.IsBounded( rpm ) );
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumWithSomeTolerance )
{
    constexpr auto min = RPM::FromConstant( 1452.0 );
    constexpr auto max = RPM::NotFitted;
    constexpr auto tol = RPM::FromConstant( 50 );
    constexpr auto minWithTol = min - tol;

    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < minWithTol )
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedMaximumWithSomeTolerance )
{
    constexpr auto min = RPM::NotFitted;
    constexpr auto max = RPM::FromConstant( 1452.0 );
    constexpr auto tol = RPM::FromConstant( 50 );
    constexpr auto maxWithTol = max + tol;

    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };

    for ( const auto rpm : RPMs )
    {
        if ( rpm <= maxWithTol )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumAndMaximumWithSomeTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::FromConstant( 50 );
    constexpr auto minWithTol = min - tol;
    constexpr auto maxWithTol = max + tol;

    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < minWithTol )
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
        else if ( rpm <= maxWithTol )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedWithOORIsAlwaysFalseWithSomeTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = RPM::FromConstant( 50 );
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // Out of Range values are never within bounds, with or without a tolerance.
    Bounds bounds{ min, max, tol };
    // Test all OOR values:
    for ( RPM rpm = RPM::Maximum + 1; rpm <= RPM::NotFitted; rpm = ( rpm + 1 ) )
    {
        ASSERT_FALSE( bounds.IsBounded( rpm ) );
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumWithZeroTolerance )
{
    constexpr auto min = RPM::FromConstant( 1452.0 );
    constexpr auto max = RPM::NotFitted;
    constexpr auto tol = Zero<RPM>;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < min )
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedMaximumWithZeroTolerance )
{
    constexpr auto min = RPM::NotFitted;
    constexpr auto max = RPM::FromConstant( 1452.0 );
    constexpr auto tol = Zero<RPM>;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };

    for ( const auto rpm : RPMs )
    {
        if ( rpm <= max )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedMinimumAndMaximumWithZeroTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = Zero<RPM>;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    Bounds bounds{ min, max, tol };
    for ( const auto rpm : RPMs )
    {
        if ( rpm < min )
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
        else if ( rpm <= max )
        {
            ASSERT_TRUE( bounds.IsBounded( rpm ) );
        }
        else
        {
            ASSERT_FALSE( bounds.IsBounded( rpm ) );
        }
    }
}

TEST_F( TestBounds, TestIsBoundedWithOORIsAlwaysFalseWithZeroTolerance )
{
    constexpr auto min = RPM::FromConstant( 790.0 );
    constexpr auto max = RPM::FromConstant( 4600.0 );
    constexpr auto tol = Zero<RPM>;
    EXPECT_TRUE( Bounds::AreValid( min, max ) );

    // Out of Range values are never within bounds, with or without a tolerance.
    Bounds bounds{ min, max, tol };
    // Test all OOR values:
    for ( RPM rpm = RPM::Maximum + 1; rpm <= RPM::NotFitted; rpm = ( rpm + 1 ) )
    {
        ASSERT_FALSE( bounds.IsBounded( rpm ) );
    }
}