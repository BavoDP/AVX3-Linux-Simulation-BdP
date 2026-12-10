/// Test the HJDataUtilities Data Helper functions
///

// Includes
#include "gtest/gtest.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Data::Utilities;


class TestDataHelpers : public testing::Test
{
};


TEST_F( TestDataHelpers, TestMaximum )
{
    EXPECT_EQ( 16, Maximum( 15, 16 ) );
    EXPECT_EQ( 16, Maximum( 15, 16, 13 ) );
    EXPECT_EQ( 18, Maximum( 18, 16, 13, 16 ) );
    EXPECT_EQ( 18, Maximum( 16, 16, 13, 18 ) );
    EXPECT_EQ( 13, Maximum( 13, 13, 13 ) );

    EXPECT_EQ( 16, Maximum( -15, 16 ) );
    EXPECT_EQ( 15, Maximum( 15, -16, 13 ) );
    EXPECT_EQ( -13, Maximum( -13, -16, -18, -16 ) );
}

TEST_F( TestDataHelpers, TestMinimum )
{
    EXPECT_EQ( 15, Minimum( 15, 16 ) );
    EXPECT_EQ( 13, Minimum( 15, 16, 13 ) );
    EXPECT_EQ( 13, Minimum( 13, 16, 18, 16 ) );
    EXPECT_EQ( 13, Minimum( 16, 16, 13, 18 ) );
    EXPECT_EQ( 13, Minimum( 13, 13, 13 ) );

    EXPECT_EQ( -15, Minimum( -15, 16 ) );
    EXPECT_EQ( -16, Minimum( 15, -16, 13 ) );
    EXPECT_EQ( -18, Minimum( -13, -16, -18, -16 ) );
}

TEST_F( TestDataHelpers, TestIndexInArray )
{
    uint32_t data[5] = { 5u, 10u, 20u, 30u, 50u };

    EXPECT_EQ( 0, IndexInArray( data, 5u ) );
    EXPECT_EQ( 2, IndexInArray( data, 20u ) );
    EXPECT_EQ( 4, IndexInArray( data, 50u ) );
    EXPECT_EQ( UINT32_MAX, IndexInArray( data, 15u ) );
}

TEST_F( TestDataHelpers, TestRemoveFromArray )
{
    uint32_t data[] = { 5u, 10u, 20u, 30u, 50u, 80u, 130u, 210u };

    EXPECT_TRUE( RemoveIndexFromArray( data, 7u, 0u  ) );
    EXPECT_EQ( data[0], 5u );
    EXPECT_EQ( data[1], 10u );
    EXPECT_EQ( data[6], 130u );
    EXPECT_EQ( data[7], 0u );

    EXPECT_TRUE( RemoveIndexFromArray( data, 0u, 0u  ) );
    EXPECT_EQ( data[0], 10u );
    EXPECT_EQ( data[1], 20u );
    EXPECT_EQ( data[5], 130u );
    EXPECT_EQ( data[6], 0u );
    EXPECT_EQ( data[7], 0u );

    EXPECT_TRUE( RemoveIndexFromArray( data, 2u, 0u  ) );
    EXPECT_EQ( data[0], 10u );
    EXPECT_EQ( data[1], 20u );
    EXPECT_EQ( data[2], 50u );
    EXPECT_EQ( data[3], 80u );
    EXPECT_EQ( data[4], 130u );
    EXPECT_EQ( data[5], 0u );
    EXPECT_EQ( data[6], 0u );
    EXPECT_EQ( data[7], 0u );

    EXPECT_FALSE( RemoveIndexFromArray( data, 8u, 0u  ) );
}
