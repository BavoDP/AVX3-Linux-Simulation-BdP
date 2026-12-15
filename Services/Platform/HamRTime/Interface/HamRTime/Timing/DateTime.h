/// Structure describing a calendar date.
///
/// The fields are all expressed as "normal" Gregorian calendar values using 24 hour time,
/// e.g. { Seconds = 59, Minutes = 59, Hours = 16, Day = 25, Month = 12, Year = 2019 }
///      would be one seond before 5 pm on Christmas Day 2019.
/// This is different to the C standard library "tm" struct which is zero based and stores years since 1900.
///
/// The structure can be used to store times in any time zone, but by convention all times
/// in our embedded code are UTC.
///

#pragma once

#include <stdint.h>

namespace HamJet {
namespace RTE {
namespace Timing
{
struct DateTime
{
    uint16_t Year;

    /// Month of the year, where 1 is January and 12 is December
    ///
    uint8_t Month;

    /// Day of the month, starting from 1
    ///
    uint8_t Day;

    /// Hour of the day, starting from 0
    ///
    uint8_t Hour;

    /// Minute of the hour, starting from 0
    ///
    uint8_t Minute;

    /// Second of the minute, starting from 0
    ///
    uint8_t Second;

    /// Day of the week starting from 1, where 1 is Monday and 7 is Sunday
    /// May or may not be set - the structure will be considered valid without it
    ///
    uint8_t DayOfWeek;

    /// Is the date stored by this structure valid
    /// Accounts for leap years correctly (e.g. Feb 29th 1972
    /// is valid but Feb 29th 2100 is not)
    ///
    /// Does *NOT* check that the day of week is correct
    ///
    bool IsValid() const;

    bool operator==(const DateTime& other) const;
};
}
}
}
