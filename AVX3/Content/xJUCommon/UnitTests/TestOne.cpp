/// A dummy test
///

#include "HamRTime/Extensions/UnitTest/GoogleTest.h"


class TestOne : public testing::Test
{
};

TEST_F( TestOne, TestIsOne )
{
    ASSERT_EQ( 1, 1 );
}
