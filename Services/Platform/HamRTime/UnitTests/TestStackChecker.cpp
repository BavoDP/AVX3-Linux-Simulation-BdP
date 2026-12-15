/// Test the StackChecker class.
///
/// @file   TestStackChecker.cpp
/// @date   13/11/2008
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Diagnostics/StackChecker.h"

using namespace HamJet::RTE::Diagnostics;

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

class TestStackChecker : public testing::Test
{
public:
    void SetUp() override
    {
        // Start with empty stacks
        memset( _stack, StackChecker::Fill8, StackSize );

        _pcheckableStack = new CheckableStack<StackSize>;
    }

    void TearDown() override
    {
        //delete _pthreadContext;
        delete _pcheckableStack;
    }

protected:
    // We get more accurate results from StackChecker if the stack size is a power of 2 (which suits the binary search)
    static constexpr uint32_t StackSize = 1024;
    uint8_t _stack[StackSize];

    CheckableStack<StackSize>* _pcheckableStack;

    void UseStackBytes( uint8_t* pstack, uint32_t size, uint32_t numToUse )
    {
        memset( &pstack[size - numToUse], 0x69, numToUse );
    }

    uint32_t WordAlign( uint32_t val )
    {
        return ( val / 4 ) * 4;
    }
};

/// Test the StackChecker BytesFree() function on a simple array of bytes.
/// We expect BytesFree to be accurate within 8 bytes and usage to be accurate to 3%
///
TEST_F( TestStackChecker, TestBytesFreeSimple )
{
    uint8_t usage = INT8_MAX;

    // StackChecker is not accurate to byte level ... so these are the tolerences/inaccuracies we allow
    constexpr uint32_t byteTolerance = 8;
    constexpr uint32_t percentTolerance = 3;

    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), StackSize, byteTolerance );
    ASSERT_NEAR( usage, 0, percentTolerance );

    UseStackBytes( _stack, StackSize, 1 );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), WordAlign( StackSize - 4 ), byteTolerance );
    ASSERT_NEAR( usage, 1, percentTolerance );

    UseStackBytes( _stack, StackSize, ( StackSize / 10 ) );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), WordAlign( StackSize - ( StackSize / 10 ) ), byteTolerance );
    ASSERT_NEAR( usage, 10, percentTolerance );

    UseStackBytes( _stack, StackSize, ( StackSize / 3 ) );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), WordAlign( StackSize - ( StackSize / 3 ) ), byteTolerance );
    ASSERT_NEAR( usage, 34, percentTolerance );

    UseStackBytes( _stack, StackSize, ( StackSize / 2 ) );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), WordAlign( StackSize - ( StackSize / 2 ) ), byteTolerance );
    ASSERT_NEAR( usage, 50, percentTolerance );

    UseStackBytes( _stack, StackSize, WordAlign( ( StackSize * 99 ) / 100 ) );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), WordAlign( StackSize - WordAlign( ( ( StackSize * 99 ) / 100 ) ) ), byteTolerance );
    ASSERT_NEAR( usage, 99, percentTolerance );

    UseStackBytes( _stack, StackSize, StackSize - 4 );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), 4, byteTolerance );
    ASSERT_NEAR( usage, 100, percentTolerance );

    UseStackBytes( _stack, StackSize, StackSize );
    ASSERT_NEAR( StackChecker::BytesFree( _stack, StackSize, &usage ), 0, byteTolerance );
    ASSERT_NEAR( usage, 100, percentTolerance );
}

/// Test the StackChecker BytesFree() function returns 'Unsupported' when expected.
///
TEST_F( TestStackChecker, TestBytesFreeUnsupported )
{
    uint8_t usage = 42;

    ASSERT_EQ( StackChecker::BytesFree( nullptr, StackSize, nullptr ), UINT16_MAX );

    ASSERT_EQ( StackChecker::BytesFree( _stack, 0, &usage ), UINT16_MAX );
    ASSERT_EQ( usage, INT8_MAX );

    ASSERT_EQ( StackChecker::BytesFree( nullptr, StackSize, &usage ), UINT16_MAX );
    ASSERT_EQ( usage, INT8_MAX );
}

/// Test the StackChecker BytesFree() function on a CheckableStack.
///
TEST_F( TestStackChecker, TestBytesFreeThread )
{
    uint8_t usage = INT8_MAX;
    uint8_t* pstack = const_cast<uint8_t*>( _pcheckableStack->Bottom() );

    // StackChecker is not accurate to byte level ... so these are the tolerences/inaccuracies we allow
    constexpr uint32_t byteTolerance = 8;
    constexpr uint32_t percentTolerance = 3;

    ASSERT_EQ( StackChecker::BytesFree( nullptr, &usage ), UINT16_MAX );
    ASSERT_EQ( usage, INT8_MAX );

    ASSERT_NEAR( StackChecker::BytesFree( _pcheckableStack, &usage ), StackSize, byteTolerance );
    ASSERT_NEAR( usage, 0, percentTolerance );

    UseStackBytes( pstack, StackSize, 1 );
    ASSERT_NEAR( StackChecker::BytesFree( _pcheckableStack, &usage ), WordAlign( StackSize-1 ), byteTolerance );
    ASSERT_NEAR( usage, 1, percentTolerance );

    UseStackBytes( pstack, StackSize, 500 );
    ASSERT_NEAR( StackChecker::BytesFree( _pcheckableStack, &usage ), WordAlign( StackSize-500 ), byteTolerance );
    ASSERT_NEAR( usage, 50, percentTolerance );

    UseStackBytes( pstack, StackSize, WordAlign( StackSize-1 ) );
    ASSERT_NEAR( StackChecker::BytesFree( _pcheckableStack, &usage ), 4, byteTolerance );
    ASSERT_NEAR( usage, 100, percentTolerance );

    UseStackBytes( pstack, StackSize, StackSize-1 );
    ASSERT_NEAR( StackChecker::BytesFree( _pcheckableStack, &usage ), 0, byteTolerance );
    ASSERT_NEAR( usage, 100, percentTolerance );

    CheckableStack<1024> win32Stack;
    ASSERT_NEAR( StackChecker::BytesFree( &win32Stack, &usage ), 1024, byteTolerance );
    ASSERT_NEAR( usage, 0, percentTolerance );
}

/// Test the StackChecker BytesFree() function on different sizes of byte arrays.
///
TEST_F( TestStackChecker, TestBytesFreeWithOddSizes )
{
    uint32_t stackSize;
    uint32_t sizes[] = { 3072, 692, 512, 420 };
    const uint32_t sizesCount = sizeof( sizes ) / sizeof( sizes[0] );
    uint8_t usage = INT8_MAX;

    // For odd sized (not power of 2) stacks, there is more rounding error (when we divide an odd number by 2) that occurs
    // during the binary search, so we allow a slightly larger tolerance in these tests
    constexpr uint32_t byteTolerance = 20;
    constexpr uint32_t percentTolerance = 4;

    for ( uint32_t i = 0; i < sizesCount; i++ )
    {
        stackSize = sizes[i];
        uint8_t* pstack = new uint8_t[stackSize];

        memset( pstack, StackChecker::Fill8, stackSize );

        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), stackSize, byteTolerance );
        ASSERT_NEAR( usage, 0, percentTolerance );

        UseStackBytes( pstack, stackSize, 1 );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), WordAlign( stackSize - 1 ), byteTolerance );
        ASSERT_NEAR( usage, 4, percentTolerance );

        UseStackBytes( pstack, stackSize, stackSize / 10 );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), WordAlign( stackSize - ( stackSize / 10 ) ), byteTolerance );
        ASSERT_NEAR( usage, 10, percentTolerance );

        UseStackBytes( pstack, stackSize, stackSize / 3 );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), WordAlign( stackSize - ( stackSize / 3 ) ), byteTolerance );
        ASSERT_NEAR( usage, 34, percentTolerance );

        UseStackBytes( pstack, stackSize, stackSize / 2 );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), WordAlign( stackSize - ( stackSize / 2 ) ), byteTolerance );
        ASSERT_NEAR( usage, 50, percentTolerance );

        UseStackBytes( pstack, stackSize, ( stackSize * 99 ) / 100 );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), WordAlign( stackSize - ( ( stackSize * 99 ) / 100 ) ), byteTolerance );
        ASSERT_NEAR( usage, 99, percentTolerance );

        UseStackBytes( pstack, stackSize, stackSize );
        ASSERT_NEAR( StackChecker::BytesFree( pstack, stackSize, &usage ), 0, byteTolerance );
        ASSERT_NEAR( usage, 100, percentTolerance );

        delete[] pstack;
    }
}

/// Test the StackChecker CheckGuards() function.
///
TEST_F( TestStackChecker, TestCheckGuards )
{
    uint32_t* pstack = (uint32_t*)( const_cast<uint8_t*>( _pcheckableStack->Bottom() ) );

    ASSERT_FALSE( StackChecker::CheckGuards( nullptr ) );
    ASSERT_FALSE( StackChecker::CheckGuards( _pcheckableStack ) );

    pstack[-1] = 0xDEADBABE;
    ASSERT_TRUE( StackChecker::CheckGuards( _pcheckableStack ) );

    pstack[-1] = StackChecker::Guard;
    ASSERT_FALSE( StackChecker::CheckGuards( _pcheckableStack ) );

    pstack[256] = 0xDEADBABE;
    ASSERT_TRUE( StackChecker::CheckGuards( _pcheckableStack ) );

    CheckableStack<1000> win32Stack;
    ASSERT_FALSE( StackChecker::CheckGuards( &win32Stack ) );
}

