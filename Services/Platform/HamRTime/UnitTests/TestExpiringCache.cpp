/// Unit tests for the ExpiringCache
///

#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HamRTime/Utilities/ExpiringCache.h"

using namespace HamJet::RTE::Utilities;

// Defines

// Types
namespace
{
    struct DefaultIs42
    {
        uint32_t Value = 42;
    };

    struct NoDefaultConstructor
    {
        NoDefaultConstructor() = delete;
    };

    struct NotCopyAssignable
    {
        NotCopyAssignable& operator=( const NotCopyAssignable& other ) = delete;
    };

    // These lines should fail to compile with nice error messages, uncomment to check if modifying the class:
    // ExpiringCache<uint32_t, 0> zeroTicksUntilExpiryCache;
    // ExpiringCache<NoDefaultConstructor, 1> noDefaultConstructorCache;
    // ExpiringCache<NotCopyAssignable, 1> notCopyAssignableCache;
}

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestExpiringCache : public testing::Test
{
};

TEST_F( TestExpiringCache, TestInitialInteger )
{
    ExpiringCache<uint32_t, 1> cache;
    ASSERT_EQ( 0, cache.Value() );
    ASSERT_FALSE( cache.IsFunctional() );
}

TEST_F( TestExpiringCache, TestInitialStruct )
{
    ExpiringCache<DefaultIs42, 1> cache;
    ASSERT_EQ( 42, cache.Value().Value );
    ASSERT_FALSE( cache.IsFunctional() );
}

TEST_F( TestExpiringCache, TestIntegerReset )
{
    ExpiringCache<uint32_t, 1> cache;
    cache.Set( 5 );
    EXPECT_EQ( 5, cache.Value() );

    cache.Reset();
    ASSERT_EQ( 0, cache.Value() );
    ASSERT_FALSE( cache.IsFunctional() );
}

TEST_F( TestExpiringCache, TestStructReset )
{
    ExpiringCache<DefaultIs42, 1> cache;
    cache.Set( { 5 } );
    EXPECT_EQ( 5, cache.Value().Value );

    cache.Reset();
    ASSERT_EQ( 42, cache.Value().Value );
    ASSERT_FALSE( cache.IsFunctional() );
}

TEST_F( TestExpiringCache, TestFailSet )
{
    ExpiringCache<uint32_t, 1> cache;
    cache.Set( 5 );
    EXPECT_EQ( 5, cache.Value() );
    EXPECT_TRUE( cache.IsFunctional() );
    // Tick for a while it should go non-functional after one tick, but fail set indefinitely
    for ( uint8_t i = 0; i < UINT8_MAX; i++ )
    {
        cache.Tick();
        ASSERT_EQ( 5, cache.Value() );
        ASSERT_FALSE( cache.IsFunctional() );
    }
}

TEST_F( TestExpiringCache, TestMaxTicksUntilExpiry )
{
    ExpiringCache<uint32_t, UINT8_MAX> cache;
    cache.Set( 5 );
    // Tick for 255 ticks, it should expire just after this loop of 255 ticks is done
    for ( uint8_t i = 0; i < UINT8_MAX; i++ )
    {
        ASSERT_TRUE( cache.IsFunctional() );
        cache.Tick();
    }
    // Expired:
    ASSERT_FALSE( cache.IsFunctional() );

    // It should also not wrap back into Functional:
    for ( uint8_t i = 0; i < UINT8_MAX; i++ )
    {
        cache.Tick();
        ASSERT_FALSE( cache.IsFunctional() );
    }
}