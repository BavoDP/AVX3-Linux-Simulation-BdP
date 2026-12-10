/// Represents the time (including date) in terms of ISO11783Types.
/// Not the same as the ISO11783Protocol::TimeDate PG: That PG includes additional information about the UTC offset,
/// and orders fields in the USA MM/DD/YYYY rather than the more familiar (and logically ascending) NZ DD/MM/YYYY order.

#pragma once

#include "HJTypes/Types.h"
#include "ISO11783Types/Types.h"

namespace AVX3
{
    /// Represents the time (including date) in terms of ISO11783Types.
    struct ISO11783Time
    {
        // Convert and create a ISO11783Time struct from HJTypes values (i.e. from HAL).
        static ISO11783Time FromHJTypes( HamJet::Types::HJTypes::UnixTime unixTime, HamJet::Types::HJTypes::CentiSeconds centiseconds );

        /// Upgrade an integer day (1.0, 2.0, ... 31.0) to a fractional day by accounting for the hour of the day.
        /// The result will always be less than or equal to the integer day passed in.
        /// OOR values will result in the integer day being returned unmodified.
        ///
        static HamJet::Types::ISO11783Types::DayOfMonth ToFractionalDay( HamJet::Types::ISO11783Types::DayOfMonth integerDay,
                                                                         HamJet::Types::ISO11783Types::Hours hours );

        /// Type defaults are all NotFitted
        ///
        ISO11783Time() = default;
        ISO11783Time( const HamJet::Types::ISO11783Types::Seconds& seconds,
                      const HamJet::Types::ISO11783Types::Minutes& minutes,
                      const HamJet::Types::ISO11783Types::Hours& hours,
                      const HamJet::Types::ISO11783Types::DayOfMonth& day,
                      const HamJet::Types::ISO11783Types::Month& month,
                      const HamJet::Types::ISO11783Types::Year& year ) :
            Seconds( seconds ), Minutes( minutes ), Hours( hours ), Day( day ), Month( month ), Year( year )
        {}

        HamJet::Types::ISO11783Types::Seconds Seconds;
        HamJet::Types::ISO11783Types::Minutes Minutes;
        HamJet::Types::ISO11783Types::Hours Hours;
        // NOTE: Fractional Days, meaning that each day is divided into four six-hour blocks.
        // The 1st of the month is represented as 0.25, 0.5, 0.75, and 1.0. This requires rounding up,
        // not rounding down or to nearest, to convert to the integer day of the month.
        HamJet::Types::ISO11783Types::DayOfMonth Day;
        HamJet::Types::ISO11783Types::Month Month;
        HamJet::Types::ISO11783Types::Year Year;

        bool IsInRange() const;
    };
}
