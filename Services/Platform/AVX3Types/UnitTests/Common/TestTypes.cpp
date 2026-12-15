/// Dummy test for types to ensure that they build correctly for unit tests
///
/// @file   TestTypes.cpp
/// @date   13/05/2016
///

// Includes

#include "gtest/gtest.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace Types
{

}

class TestTypes : public testing::Test
{
};

TEST_F( TestTypes, TestTrueIsStillTrue )
{
    ASSERT_TRUE(true);
}
