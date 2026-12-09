/// Converts HJTypes into ISO11783 Types, and vice versa.
///

#include "ISO11783Time.h"
#include "HamRTime/Timing/DateTime.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;
using namespace HamJet::Types;

ISO11783Time ISO11783Time::FromHJTypes( HJTypes::UnixTime unixTime, HJTypes::CentiSeconds centiseconds )
{
    Timing::DateTime utcTime;
    Timing::TimeConverters::UnixTimeToUTC( unixTime.BaseValue(), utcTime );
    if ( utcTime.IsValid() )
    {
        // We need to have the conversion to Seconds clamp to range here: the resolution of Seconds is only 0.25, and the maximum is 59.75.
        // We are going to be OK with rounding normally, but we can't have 59.90 round up to 60s.
        // We already know that if DateTime is valid, that utcTime.Second is less than 60, so this clamp isn't able to mask an invalid value.
        // The alternative would be to round up to the next minute (and hour, and day, and month, and year...).
        // Possible, but more difficult to get right.
        // Treat OOR centiseconds as 0: assume this just means a lack of precision available, and not invalid data.
        const float fractionalSeconds = Convert::ToFloat( centiseconds, 0.0f );
        const auto seconds = Convert::FloatTo<ISO11783Types::Seconds>( utcTime.Second + fractionalSeconds, true );
        const auto minutes = Convert::IntegerTo<ISO11783Types::Minutes>( utcTime.Minute );
        const auto hours = Convert::IntegerTo<ISO11783Types::Hours>( utcTime.Hour );
        const auto month = Convert::IntegerTo<ISO11783Types::Month>( utcTime.Month );
        const auto integerDay = Convert::IntegerTo<ISO11783Types::DayOfMonth>( utcTime.Day );
        // Sending fractional days: we don't *need* this in the EHDU, but it could be more compatible with other consumers.
        const auto fractionalDay = ToFractionalDay( integerDay, hours );
        const auto year = Convert::IntegerTo<ISO11783Types::Year>( utcTime.Year );

        return ISO11783Time
        {
            seconds, minutes, hours,
            fractionalDay, month, year
        };
    }
    // else: return the default, all OOR struct
    return {};
}

bool ISO11783Time::IsInRange() const
{
    return ( HamJet::Types::IsInRange( Seconds ) &&
             HamJet::Types::IsInRange( Minutes ) &&
             HamJet::Types::IsInRange( Hours ) &&
             HamJet::Types::IsInRange( Day ) &&
             HamJet::Types::IsInRange( Month ) &&
             HamJet::Types::IsInRange( Year ) );
}

ISO11783Types::DayOfMonth ISO11783Time::ToFractionalDay( ISO11783Types::DayOfMonth integerDay, ISO11783Types::Hours hours )
{
    // Don't accidentally turn something OOR to a garbage in-range value.
    // This logic preserve the OOR day value, or ignore the hours and preserve the integer day.
    // The end result will be one or the other is OOR, and we won't send it anyway.
    if ( !HamJet::Types::IsInRange( integerDay ) || !HamJet::Types::IsInRange( hours ) )
    {
        return integerDay;
    }
    // We can simplify the calculation and avoid float maths by subtracting the "quarters remaining" in terms of BaseT
    // from the integer day, rather than subtracting 1 day then adding back on the "quarters spent".
    // e.g integerDay = 1st (BaseT 4);
    // hours = 0..23
    // quartersRemaining = 3, 2, 1, 0 (note 0 is OOR for DayOfMonth but mathematically valid as BaseT here)
    // fractionalDay = ( integerDay.BaseValue - quartersRemaining ) = 0.25, 0.5, 0.75. 1.0 (BaseT 1, 2, 3, 4).
    static_assert( ISO11783Types::DayOfMonth::Scale == 4 );
    // Deliberate integer division truncation to floor: ( hour / 6 ) => 0, 1, 2, 3.
    const ISO11783Types::DayOfMonth::BaseT quartersRemaining( 3 - ( Convert::ToInteger<ISO11783Types::DayOfMonth::BaseT>( hours ) / 6 ) );

    // Deliberate mathematics in terms of BaseT: this could be done using the DayOfMonth operator- but that would
    // set up a trap for us if in future that operator changed to check for InRange.
    return ISO11783Types::DayOfMonth{ ISO11783Types::DayOfMonth::BaseT( integerDay.BaseValue() - quartersRemaining ) };
}
