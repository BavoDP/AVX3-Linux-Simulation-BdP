/// Dummy test for types to ensure that they build correctly for unit tests
///
/// @file   TestTypes.cpp
/// @date   13/05/2016
///

// Includes

#include "Generated/mocked.h"
#include "cxxtest/TestSuite.h"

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

class TestTypes : public CxxTest::TestSuite
{
public:
    void setUp()
    {
        test::setUp();
    }

    void tearDown()
    {
    }

    void TestThatTrueIsStillTrue()
    {
        TS_ASSERT(true);
    }
};
