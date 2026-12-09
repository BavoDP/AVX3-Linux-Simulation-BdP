/// Unit tests for Win32RTCDriver
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "HJHAL/Extensions/Win32RTCDriver.h"
#include <ctime>

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

class TestWin32RTCDriver : public testing::Test
{
public:
    void SetUp() override
    {
        RTC.ResetToSystemTime();
    }
    Win32RTCDriver RTC;
protected:

};

TEST_F( TestWin32RTCDriver, TestTime )
{
    UnixTime now = (uint32_t) std::time(nullptr);
    UnixTime currentTime;
    CentiSeconds centiSeconds;

    RTC.Time(currentTime, centiSeconds);

    ASSERT_NEAR(now, currentTime, 1);
    ASSERT_LT(centiSeconds, 100);

    // Sleep for 10 centi-seconds
    Sleep(100);
    UnixTime currentTime2;
    CentiSeconds centiSeconds2;
    RTC.Time(currentTime2, centiSeconds2);
    int32_t elapsedCentiSeconds = abs(((int32_t)centiSeconds2 - centiSeconds) % 100);

    // time should still be within a second of when we started
    ASSERT_NEAR(now, currentTime2, 1);
    // Testing the elapsed centi-seconds is unreliable due to the
    // multi-tasking nature of Windows. Should still be less than 100 though!
    ASSERT_LT(centiSeconds, 100);
}

TEST_F( TestWin32RTCDriver, TestSetTimePast )
{
    // 05/08/1986 00:00:00
    UnixTime pastTime = 523584000;
    RTC.SetTime(pastTime, 0);

    UnixTime currentTime;
    CentiSeconds centiSeconds;
    RTC.Time(currentTime, centiSeconds);

    ASSERT_NEAR(pastTime, currentTime, 1);
    ASSERT_LT(centiSeconds, 100);

    // Sleep 2 seconds
    Sleep(2000);
    RTC.Time(currentTime, centiSeconds);
    ASSERT_NEAR(pastTime+2, currentTime, 1);
    ASSERT_LT(centiSeconds, 100);
}

TEST_F( TestWin32RTCDriver, TestSetTimeFuture )
{
    // 01/01/2038 00:00:00
    UnixTime futureTime = 2145916800;
    RTC.SetTime(futureTime, 0);

    UnixTime currentTime;
    CentiSeconds centiSeconds;
    RTC.Time(currentTime, centiSeconds);

    ASSERT_NEAR(futureTime, currentTime, 1);
    ASSERT_LT(centiSeconds, 100);

    // Sleep 2 seconds
    Sleep(2000);
    RTC.Time(currentTime, centiSeconds);
    ASSERT_NEAR(futureTime+2, currentTime, 1);
    ASSERT_LT(centiSeconds, 100);
}
