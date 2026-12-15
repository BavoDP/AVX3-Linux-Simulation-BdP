/// Test the TimeConverters class
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HamRTime/Timing/DateTime.h"

using namespace HamJet::RTE::Timing;

class TestTimeConverters : public testing::Test
{};


TEST_F( TestTimeConverters, TestUTCToUnix )
{
    bool success;
    uint32_t unixTime = UINT32_MAX;

    DateTime time { 1970, 1, 1, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_TRUE(success);
    ASSERT_EQ(unixTime, 0);

    time = { 1986, 8, 5, 23, 59, 59, 2 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_TRUE(success);
    ASSERT_EQ(unixTime, 523670399);

    time = { 2019, 7, 10, 05, 45, 40, 3 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_TRUE(success);
    ASSERT_EQ(unixTime, 1562737540);

    time = { 2104, 2, 29, 11, 59, 59, 5 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_TRUE(success);
    ASSERT_EQ(unixTime, 4233729599);
}

TEST_F(TestTimeConverters, TestUTCToUnixInvalid)
{
    bool success;
    uint32_t unixTime = UINT32_MAX;

    DateTime time{ 1970, 2, 29, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 0, 1, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 1, 0, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 1, 32, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 13, 1, 0, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 1, 1, 24, 0, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 1, 1, 0, 60, 0, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 1970, 1, 1, 0, 0, 60, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);
}

TEST_F(TestTimeConverters, TestUTCToUnixTooBig)
{
    // Valid dates but too far in the futures
    bool success;
    uint32_t unixTime = UINT32_MAX;

    DateTime time{ 2106, 2, 7, 6, 28, 14, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);

    time = { 2211, 2, 7, 6, 28, 14, 4 };
    success = TimeConverters::UTCToUnixTime(time, unixTime);
    ASSERT_FALSE(success);
}

TEST_F( TestTimeConverters, TestUnixToUTC )
{
    DateTime dateTime;
    DateTime expectedDateTime;

    TimeConverters::UnixTimeToUTC(0, dateTime);
    expectedDateTime = { 1970, 1, 1, 0, 0, 0, 4 };
    ASSERT_EQ(dateTime, expectedDateTime );

    expectedDateTime  = { 1986, 8, 5, 23, 59, 59, 2 };
    TimeConverters::UnixTimeToUTC(523670399, dateTime);
    ASSERT_EQ(dateTime, expectedDateTime );

    expectedDateTime  = { 2019, 7, 10, 05, 45, 40, 3 };
    TimeConverters::UnixTimeToUTC(1562737540, dateTime);
    ASSERT_EQ(dateTime, expectedDateTime );

    expectedDateTime  = { 2104, 2, 29, 11, 59, 59, 5 };
    TimeConverters::UnixTimeToUTC(4233729599, dateTime);
    ASSERT_EQ(dateTime, expectedDateTime );
}

TEST_F( TestTimeConverters, TestToHoursAndMinutes )
{

    EXPECT_EQ( HoursAndMinutes( 2, 10 ), TimeConverters::ToHoursAndMinutes( 7800 ) );
    EXPECT_EQ( HoursAndMinutes( 2, 0 ), TimeConverters::ToHoursAndMinutes( 7200 ) );
    EXPECT_EQ( HoursAndMinutes( 2, 0 ), TimeConverters::ToHoursAndMinutes( 7141 ) );
    EXPECT_EQ( HoursAndMinutes( 1, 59 ), TimeConverters::ToHoursAndMinutes( 7140 ) );
    EXPECT_EQ( HoursAndMinutes( 1, 1 ), TimeConverters::ToHoursAndMinutes( 3601 ) );
    EXPECT_EQ( HoursAndMinutes( 1, 0 ), TimeConverters::ToHoursAndMinutes( 3600 ) );
    EXPECT_EQ( HoursAndMinutes( 1, 0 ), TimeConverters::ToHoursAndMinutes( 3599 ) );
    EXPECT_EQ( HoursAndMinutes( 1, 0 ), TimeConverters::ToHoursAndMinutes( 3541 ) );
    EXPECT_EQ( HoursAndMinutes( 0, 59 ), TimeConverters::ToHoursAndMinutes( 3540 ) );
    EXPECT_EQ( HoursAndMinutes( 0, 1 ), TimeConverters::ToHoursAndMinutes( 60 ) );
    EXPECT_EQ( HoursAndMinutes( 0, 1 ), TimeConverters::ToHoursAndMinutes( 1 ) );
    EXPECT_EQ( HoursAndMinutes( 0, 0 ), TimeConverters::ToHoursAndMinutes( 0 ) );
}
