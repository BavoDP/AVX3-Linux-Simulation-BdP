#include "gtest/gtest.h"

#include "HJDataUtilities/BitArithmetic.h"

class TestBitArithmetic : public testing::Test
{};

TEST_F( TestBitArithmetic, TestSignExtend )
{
    // Two's complement: this signed 13 bits is -4081
    EXPECT_EQ( (int32_t) -4081, SIGN_EXTEND_INT32( 0b0001'0000'0000'1111, 13 ) );
    EXPECT_EQ( (int64_t) -4081, SIGN_EXTEND_INT64( 0b0001'0000'0000'1111, 13 ) );

    // Two's complement: this signed 13 bits is 15
    EXPECT_EQ( (int32_t) 15, SIGN_EXTEND_INT32( 0b0000'0000'0000'1111, 13 ) );
    EXPECT_EQ( (int64_t) 15, SIGN_EXTEND_INT64( 0b0000'0000'0000'1111, 13 ) );

    // Two's complement: this signed 16 bits is -32753
    EXPECT_EQ( (int32_t) -32753, SIGN_EXTEND_INT32( 0b1000'0000'0000'1111, 16 ) );
    EXPECT_EQ( (int64_t) -32753, SIGN_EXTEND_INT64( 0b1000'0000'0000'1111, 16 ) );

    // Two's complement: this signed 16 bits is 15
    EXPECT_EQ( (int32_t) 15, SIGN_EXTEND_INT32( 0b0000'0000'0000'1111, 16 ) );
    EXPECT_EQ( (int64_t) 15, SIGN_EXTEND_INT64( 0b0000'0000'0000'1111, 16 ) );
}

TEST_F( TestBitArithmetic, TestSignTruncate )
{
    // Two's complement: this signed 13 bits is -4081
    EXPECT_EQ( 0b0001'0000'0000'1111, SIGN_TRUNCATE_INT32( (int32_t) -4081, 13 ) );
    EXPECT_EQ( 0b0001'0000'0000'1111, SIGN_TRUNCATE_INT64( (int64_t) -4081, 13 ) );

    // Two's complement: this signed 13 bits is 15
    EXPECT_EQ( 0b0000'0000'0000'1111, SIGN_TRUNCATE_INT32( (int32_t) 15, 13 ) );
    EXPECT_EQ( 0b0000'0000'0000'1111, SIGN_TRUNCATE_INT64( (int64_t) 15, 13 ) );

    // Two's complement: this signed 16 bits is -32753
    EXPECT_EQ( 0b1000'0000'0000'1111, SIGN_TRUNCATE_INT32( (int32_t) -32753, 16 ) );
    EXPECT_EQ( 0b1000'0000'0000'1111, SIGN_TRUNCATE_INT64( (int64_t) -32753, 16 ) );

    // Two's complement: this signed 16 bits is 15
    EXPECT_EQ( 0b0000'0000'0000'1111, SIGN_TRUNCATE_INT32( (int32_t) 15, 16 ) );
    EXPECT_EQ( 0b0000'0000'0000'1111, SIGN_TRUNCATE_INT64( (int64_t) 15, 16 ) );
}
