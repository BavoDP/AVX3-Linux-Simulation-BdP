/// Structure describing a calendar date.
///
/// The fields are all expressed as "normal" Gregorian calendar values using 24 hour time,
/// e.g. { Seconds = 59, Minutes = 59, Hours = 16, Day = 25, Month = 12, Year = 2019 }
///      would be one seond before 5 pm on Christmas Day 2019.
/// This is different to the C standard library "tm" struct which is zero based and stores years since 1900.
///
/// The structure can be used to store times in any time zone,
/// but by convention all times in our embedded code are UTC.
///

#include "HamRTime/Timing/DateTime.h"
#include "HamRTime/Timing/TimeConverters.h"

using namespace HamJet::RTE::Timing;

bool DateTime::IsValid() const
{
    bool valid = true;

    valid &= (Month > 0) && (Month <= 12);
    valid &= TimeConverters::IsValidDayOfMonth(Day, Month, Year);
    valid &= (Hour < 24);
    valid &= (Minute < 60);
    valid &= (Second < 60);
    // Don't validate day of week as the date and time can be valid without this

    return valid;
}

bool DateTime::operator==(const DateTime& other) const
{
    bool equal = true;
    equal &= this->Year == other.Year;
    equal &= this->Month == other.Month;
    equal &= this->Day == other.Day;
    equal &= this->DayOfWeek == other.DayOfWeek;
    equal &= this->Hour == other.Hour;
    equal &= this->Minute == other.Minute;
    equal &= this->Second == other.Second;

    return equal;
}

