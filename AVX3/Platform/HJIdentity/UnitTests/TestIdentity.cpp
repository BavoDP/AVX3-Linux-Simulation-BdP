/// Trivial Identity test
///
/// @file   TestIdentity.cpp
/// @date   03/09/15
///

// Includes

#include "gtest/gtest.h"
#include "HJIdentity/CodeBlockHeader.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestIdentity : public testing::Test
{
public:
    void SetUp() override
    {
        // poke the mocked boot header stuff so that the compiler thinks everything is ok
        (void)__boot_header_start__;
        (void)__boot_header_end__;
        (void)__warm_reset_safe_start__;
        (void)__warm_reset_safe_end__;
    }
};

TEST_F(TestIdentity, TestThatTrueIsStillTrue )
{
    ASSERT_TRUE(true);
}

