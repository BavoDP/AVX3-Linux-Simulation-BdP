/// Add hysteresis to a numeric comparison by specifying both low and high thresholds.
/// If the filter value is false, it will require being strictly above the high threshold to become true.
/// If the filter value is true, it will require being strictly below the low threshold to become false.
/// Otherwise, the filter will remain where it is.
///

#pragma once

namespace HamJet::RTE::Utilities
{
    template<typename T>
    class HysteresisFilter
    {
    public:
        using RangeCheck = bool( T );

        HysteresisFilter() = default;

        /// Update the filter and return the filtered value.
        /// No validity checking, it is assumed that
        /// all values are "In Range" for T (ie, numerically comparable).
        ///
        /// The low threshold should be lower or equal to the high threshold.
        /// If it is not the behaviour will be to "take the high road" and ignore
        /// the low threshold completely.
        ///
        /// This is an arbitrary choice but it prevents oscillations on repeated calls with
        /// the same value between the bounds, which would be worse.
        /// It is recommended for callers to ensure that low <= high themselves.
        ///
        bool Update( T value, T low, T high )
        {
            const T threshold = ( _filterValue && ( low <= high ) ) ? low : high;
            if ( value != threshold )
            {
                _filterValue = ( value > threshold );
            }
            return _filterValue;
        }

        /// Update the filter and return the filtered value, if the range check
        /// succeeds for ALL parameters.
        /// If any parameter fails the check, the filter will be reset and will return false.
        /// Otherwise, the behaviour is identical to Update without the range check.
        ///
        bool Update( T value, T low, T high, RangeCheck* pcheck )
        {
            if ( ( pcheck != nullptr ) &&
                 ( *pcheck )( value ) &&
                 ( *pcheck )( low ) &&
                 ( *pcheck )( high ) )
            {
                return Update( value, low, high );
            }
            else
            {
                _filterValue = false;
                return _filterValue;
            }
        }

        /// Get the filtered value since the last update.
        ///
        bool Get() const
        {
            return _filterValue;
        }

    private:
        bool _filterValue = false;
    };
}