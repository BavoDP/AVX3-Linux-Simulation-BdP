/// Helper functions from converting between different time fromats
///

// Includes
#include "HamRTime/Timing/TimeConverters.h"
#include "HamRTime/Timing/DateTime.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;

const uint32_t TimeConverters::_MonthDays[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
const uint32_t TimeConverters::_MonthDaysLeapYear[] = { 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

void TimeConverters::UnixTimeToUTC(uint32_t unixTime, DateTime& utcDateTime)
{
    // The C++ standard library provides a nice implementation of Unix Time to UTC
    // and vice-versa with localtime and mktime. The only problem is they
    // store the Unix time as time_t which for ARM is defined to be signed int32_t...
    // which is only good until 2038, and our system needs to work beyond that

    // Leap years occur on years divisible by 4, UNLESS the year is divisible
    // by 100 but not divisible by 400.
    // So 1900, 2100, 2200 are NOT leap years but 2000 IS.
    // This means that 1970 is a pretty annoying choice for epoch as it is mid way through a cycle.
    // The Windows FILETIME epoch is 1601 which is a much better choice as it is the start of a 400 year cycle.
    // So we rebase the UnixTime to seconds since 1/1/1601 00:00:00
    static const uint64_t secondsBetweenUnixAndFiletimeEpochs = 11644473600;
    uint64_t secondsSinceFiletimeEpoch = unixTime + secondsBetweenUnixAndFiletimeEpochs;

    // Now we break the time down into 400-year cycles ("Gregorian cycles"), then 100-year cycles, then 4-year cycles.
    // A normal 4-year cycle has a leap year as the 4th year.
    // A normal 100-year cycle consists of 25 4-year cycles, where the 25th 4-year cycle does *not* have a leap year.
    // A 400-year cycle consists of 4 100-year cycles, where the 4th 100-year cycle *does* have a leap year in it's 25th 4-year cycle.

    // A normal 4-year cycle has one leap year, so one extra day.
    static const uint32_t fourYearCycleSeconds = _SecondsPerYear * 4 + _SecondsPerDay;
    // A normal 100-year cycle has one less day than 25 4-year cycles
    static const uint32_t hundredYearCycleSeconds = fourYearCycleSeconds * 25 - _SecondsPerDay;
    // A normal 400-year cycle has one more day than 4 hundred year cycles
    static const uint64_t gregorianCycleSeconds = ((uint64_t) hundredYearCycleSeconds) * 4 + _SecondsPerDay;

    static_assert(gregorianCycleSeconds == (146097ull * _SecondsPerDay), "Either the logic here is flawed or Wikipedia is WRONG");

    uint32_t gregorianCycle = (uint32_t)( secondsSinceFiletimeEpoch / gregorianCycleSeconds );
    uint64_t secondsIntoGregorianCycle = secondsSinceFiletimeEpoch % gregorianCycleSeconds;

    // Since the last 100 year cycle is slightly longer need to clamp this to 3
    // We know that these will fit into a uint32_t since hundredYearCycleSeconds < UINT32_MAX
    uint32_t hundredYearCycle = (uint32_t)(Math::Min<uint64_t>(secondsIntoGregorianCycle / hundredYearCycleSeconds, 3ull));
    uint32_t secondsIntoHundredYearCycle = (uint32_t)( secondsIntoGregorianCycle - ( hundredYearCycle *  hundredYearCycleSeconds ) );

    // There are 25 4-year cycles within a hundred year cycle. The last one (i.e. the 24th) is slightly shorter
    uint32_t fourYearCycle = secondsIntoHundredYearCycle / fourYearCycleSeconds;
    uint32_t secondsIntoFourYearCycle = secondsIntoHundredYearCycle % fourYearCycleSeconds;

    // The fourth year in the cycle may or may not be a leap year
    uint32_t fourYearYear = Math::Min(secondsIntoFourYearCycle / _SecondsPerYear, 3u);
    uint32_t secondsIntoYear = (secondsIntoFourYearCycle - fourYearYear * _SecondsPerYear);

    uint32_t year  = 1601 + gregorianCycle*400 + hundredYearCycle*100 + fourYearCycle*4 + fourYearYear;
    uint32_t daysIntoYear = secondsIntoYear / _SecondsPerDay;
    uint32_t secondsIntoDay = secondsIntoYear % _SecondsPerDay;

    // Zero indexed
    uint32_t month = 0;
    int32_t dayOfMonth = -1;

    const uint32_t* pmonthDays = (IsLeapYear(year)) ? _MonthDaysLeapYear : _MonthDays;

    uint32_t tmp = daysIntoYear;
    while ( dayOfMonth == -1 )
    {
        if (tmp < pmonthDays[month])
        {
            dayOfMonth = tmp;
        }
        else
        {
            tmp -= pmonthDays[month];
            month++;
        }
    }

    uint32_t hoursIntoDay = secondsIntoDay / _SecondsPerHour;
    uint32_t secondsIntoHour = secondsIntoDay % _SecondsPerHour;

    uint32_t minutesIntoHour = secondsIntoHour / _SecondsPerMinute;
    uint32_t secondsIntoMinute = secondsIntoHour % _SecondsPerMinute;

    utcDateTime.Year = year;
    utcDateTime.Month = month + 1;
    utcDateTime.Day = dayOfMonth + 1;
    utcDateTime.Hour = hoursIntoDay;
    utcDateTime.Minute = minutesIntoHour;
    utcDateTime.Second = secondsIntoMinute;

    uint32_t daysSinceEpoch = unixTime / _SecondsPerDay;
    // Zero indexed day
    // Epoch was on a Thursday, i.e. day 3 if Monday is 0
    uint32_t day = (3 + daysSinceEpoch) % 7;

    // Day of Week
    utcDateTime.DayOfWeek = day+1;
}

bool TimeConverters::UTCToUnixTime(const DateTime& utcDateTime, uint32_t& unixTime)
{
    if (!utcDateTime.IsValid())
    {
        return false;
    }
    if ((utcDateTime.Year >= _MaxUnixTime.Year) &&
        (utcDateTime.Month >= _MaxUnixTime.Month) &&
        (utcDateTime.Day >= _MaxUnixTime.Day) &&
        (utcDateTime.Hour >= _MaxUnixTime.Hour) &&
        (utcDateTime.Minute >= _MaxUnixTime.Minute) &&
        (utcDateTime.Second >= _MaxUnixTime.Second))
    {
        // Date is too big for unsigned 32-bit Unix Time
        return false;
    }

    unixTime = 0;

    // Figure out the number of leap years between 1970 and the
    // year in question, not including the year in question
    uint32_t leapYearCount = ( (utcDateTime.Year-1) - 1968 ) / 4;
    if (utcDateTime.Year >= 2100)
    {
        static_assert(_MaxUnixTime.Year < 2200, "Invalid assumption on Max Unix Time");
        // Between 1970 and 2199, 2100 is the only leap year not divisible by 4
        leapYearCount -= 1;
    }

    unixTime += (utcDateTime.Year - 1970) * _SecondsPerYear + leapYearCount * _SecondsPerDay;

    // Add seconds for whole months
    bool leapYear = IsLeapYear(utcDateTime.Year);
    const uint32_t* pmonthDays = (leapYear) ? _MonthDaysLeapYear : _MonthDays;
    for (uint32_t month = 0; month < ((uint32_t)(utcDateTime.Month-1)); month++)
    {
        unixTime += pmonthDays[month] * _SecondsPerDay;
    }

    // Add seconds for whole days, hours, and minutes
    unixTime += (utcDateTime.Day-1) * _SecondsPerDay;
    unixTime += (utcDateTime.Hour) * _SecondsPerHour;
    unixTime += (utcDateTime.Minute) * _SecondsPerMinute;

    // And finally add the seconds
    unixTime += utcDateTime.Second;

    return true;
}

bool TimeConverters::IsLeapYear(uint32_t year)
{
    if ((year % 4) != 0)
    {
        return false;
    }
    else if ((year % 100) != 0)
    {
        return true;
    }
    else if ((year % 400) != 0)
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool TimeConverters::IsValidDayOfMonth(uint8_t dayOfMonth, uint8_t month, uint32_t year)
{
    if ((month == 0) || (month > 12))
    {
        return false;
    }

    const uint32_t* pmonthDays = (IsLeapYear(year)) ? _MonthDaysLeapYear : _MonthDays;

    return (dayOfMonth > 0 && dayOfMonth <= pmonthDays[month - 1]);

}

HoursAndMinutes HamJet::RTE::Timing::TimeConverters::ToHoursAndMinutes( uint32_t totalSeconds )
{
    uint32_t hours = ( totalSeconds + 59 ) / 3600;
    uint32_t minutes = ( ( totalSeconds + 59 ) % 3600 ) / 60;
    return HoursAndMinutes{ hours, minutes };
}

