/// Helper functions from converting between different time formats
///

#pragma once

#include <stdint.h>
#include <utility>

#include "HamRTime/Timing/DateTime.h"

namespace HamJet::RTE::Timing
{
    struct HoursAndMinutes
    {
        HoursAndMinutes( uint32_t hours, uint32_t minutes )
        {
            Hours = hours;
            Minutes = minutes;
        }

        bool operator==( const HoursAndMinutes& other ) const
        {
            return other.Hours == this->Hours &&
                   other.Minutes == this->Minutes;
        }

        uint32_t Hours;
        uint32_t Minutes;
    };

    class TimeConverters
    {
    public:

        /// Convert from a Unix Time (seconds since Epoch) into
        /// UTC date and time, stored in a DateTime structure
        ///
        static void UnixTimeToUTC(uint32_t unixTime, DateTime& utcDateTime);

        /// Convert from a UTC time stored in a DateTime structure to
        /// Unix Time (seconds since Epoch).
        ///
        /// Will return false if utcDateTime is invalid, or the resulting Unix Time
        /// is too big to fit into a uint32
        ///
        static bool UTCToUnixTime(const DateTime& utcDateTime, uint32_t& unixTime);

        /// Is year a leap year?
        ///
        static bool IsLeapYear(uint32_t year);

        /// Is dayOfMonth valid, given month and year. Accounts for leap years
        ///
        static bool IsValidDayOfMonth(uint8_t dayOfMonth, uint8_t month, uint32_t year);

        /// Given a total number of seconds, returns the number of whole hours and
        /// the remaining minutes (rounded up) as a pair of (hours, minutes).
        /// For example
        ///     * 3601 will return (1, 1)
        ///     * 3600 will return (1, 0)
        ///     * 3540 will return (0, 59)
        ///     * 59 will return (0, 1)
        ///
        static HoursAndMinutes ToHoursAndMinutes( uint32_t totalSeconds );

    private:
        /// Private and deleted as this is a static class
        TimeConverters() = delete;

        static constexpr uint32_t _SecondsPerMinute = 60;
        static constexpr uint32_t _SecondsPerHour = _SecondsPerMinute*60;
        static constexpr uint32_t _SecondsPerDay = _SecondsPerHour*24;
        static constexpr uint32_t _SecondsPerYear = 365 * _SecondsPerDay;

        static const uint32_t _MonthDaysLeapYear[12];
        static const uint32_t _MonthDays[12];

        /// The maximum time that can be encoded using an unsigned 32-bit UnixTime.
        /// This is actually two seconds less than the maximum for an unsigned 32-bit integer
        /// in order to be compatible with the UnixTime HJType which reserves two values for
        /// special values
        static constexpr DateTime _MaxUnixTime = { 2106, 02, 07, 06, 28, 13 };
    };

}

