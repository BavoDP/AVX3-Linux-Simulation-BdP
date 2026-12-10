/// Class representing a reading that will mask transient Error values, with a method to
/// check whether the reading is within certain limits, optionally applying hysteresis.
/// If Update is called with T::Error, then the value of the reading will not be updated
/// as long as there have been less than a given number of Error readings in a row.
/// The reading is set to T::NotFitted by default, and the first valid reading must be within the
/// tighter "heal" thresholds in order for the reading to be considered "OK" (this is to prevent
/// flip-flopping when units reset and "forget" the state they were in before).
///
/// PENDING - This class could be made more general by using a caller-defined function
///           to decide what values are Error values rather than just assuming T::Error.
///
/// @file MonitoredReading.h
/// @date 09/02/2016
///

#ifndef __MONITORED_READING__
#define __MONITORED_READING__

#include "HJTypes/Types.h"

namespace AVX3
{

template <typename T>
class MonitoredReading
{
public:

    /// Full constructor
    ///
    /// @param maxPermittedErrors    Maximum subsequent T::Error values (passed to Update) that will be ignored
    /// @param faultThresholdLow     Value below which the reading is considered to be faulty (not OK). Fault checking
    ///                              can be disabled by setting EITHER this parameter or faultThresholdHigh to an out-of-range value.
    /// @param faultThresholdHigh    Value above which the reading is considered to be faulty (not OK)
    /// @param healThresholdHigh     Value below which the reading must be for a reading that was previously above
    ///                              faultThresholdHigh to be considered OK again
    /// @param healThresholdLow      Value above which the reading must be for a reading that was previously below
    ///                              faultThresholdLow to be considered OK again
    ///
    MonitoredReading( uint32_t maxPermittedErrors, T faultThresholdLow, T faultThresholdHigh, T healThresholdLow, T healThresholdHigh ) :
        _maxPermittedErrors( maxPermittedErrors )
    {
        Init();
        SetLimits( faultThresholdLow, faultThresholdHigh, healThresholdLow, healThresholdHigh );
    };

    /// Alternative constructor specifying the amount of hysteris to apply, rather than explicit heal limits
    ///
    /// @param maxPermittedErrors    Maximum number of times in a row calling Update with T::Error will be ignored.
    /// @param faultThresholdLow     Value below which the reading is considered to be faulty (not OK)
    /// @param faultThresholdHigh    Value above which the reading is considered to be faulty (not OK)
    /// @param hysteresis            Amount of hysteresis to apply (e.g. how different the heal limits are to the fault limits)
    ///
    MonitoredReading( uint32_t maxPermittedErrors, T faultThresholdLow = T::NotFitted, T faultThresholdHigh = T::NotFitted, T hysteresis = 0 ) :
        _maxPermittedErrors( maxPermittedErrors )
    {
        Init();
        SetLimits( faultThresholdLow, faultThresholdHigh, hysteresis );
    };


    void SetLimits(T faultThresholdLow, T faultThresholdHigh, T hysteresis = 0 )
    {
        // Check that we can actually apply the requested hysteresis!
        // PENDING - Could do with a common way for doing "safe" arithmetic with HJTypes / AVX3Types.
        T healThresholdLow = T::NotFitted;
        T healThresholdHigh = T::NotFitted;
        if ( HamJet::Types::IsInRange(hysteresis) )
        {
            if ( HamJet::Types::IsInRange(faultThresholdLow) && ( faultThresholdLow <= (T::Maximum - hysteresis) ) )
            {
                healThresholdLow = faultThresholdLow + hysteresis;
            }
            if ( HamJet::Types::IsInRange(faultThresholdHigh) && ( faultThresholdHigh >= (T::Minimum + hysteresis) ) )
            {
                healThresholdHigh = faultThresholdHigh - hysteresis;
            }
        }

        SetLimits( faultThresholdLow, faultThresholdHigh, healThresholdLow, healThresholdHigh );
    }

    void SetLimits(T faultThresholdLow, T faultThresholdHigh, T healThresholdLow, T healThresholdHigh )
    {
        _faultThresholdLow = faultThresholdLow;
        _faultThresholdHigh = faultThresholdHigh;

        // If the heal thresholds are invalid, default to the fault thresholds
        _healThresholdLow = HamJet::Types::IsInRange(healThresholdLow) ? healThresholdLow : faultThresholdLow;
        _healThresholdHigh = HamJet::Types::IsInRange(healThresholdHigh) ? healThresholdHigh : faultThresholdHigh;

        // Only check faults if the high and low fault thresholds are valid.
        _checkHasFault = ( HamJet::Types::IsInRange(faultThresholdLow) && HamJet::Types::IsInRange(faultThresholdHigh) );

        if ( !_checkHasFault )
        {
            _hasFault = false;
        }
    }

    /// Get the current value of the reading
    ///
    T Value() { return _value; };

    /// Determine whether a voltage reading is OK, too low, or in error
    ///
    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown (e.g. the last value was T::NotFitted)
    /// Discrete::Error = An error occurred while reading.
    ///
    HamJet::Types::HJTypes::Discrete IsOk(bool allowTooHigh = false, bool allowTooLow = false)
    {
        HamJet::Types::HJTypes::Discrete isOk = HamJet::Types::HJTypes::Discrete::NotFitted;

        if (_value == T::NotFitted)
        {
            isOk = HamJet::Types::HJTypes::Discrete::NotFitted;
        }
        else if ( ! HamJet::Types::IsInRange(_value) )
        {
            isOk = HamJet::Types::HJTypes::Discrete::Error;
        }
        else
        {
            if (_checkHasFault && _hasFault)
            {
                isOk = HamJet::Types::HJTypes::Discrete::Off;
                if ( (allowTooHigh && (_value > _healThresholdHigh)) ||
                     (allowTooLow && (_value < _healThresholdLow)) )
                {
                    // Mask the fault as the relevant allow flag was set
                    isOk = HamJet::Types::HJTypes::Discrete::On;
                }
            }
            else
            {
                // No fault (or not doing fault checking)
                isOk = HamJet::Types::HJTypes::Discrete::On;
            }
        }
        return isOk;
    };

    /// Update the reading
    ///
    /// @param   newValue   New reading value. If this is T::Error, and the last _maxPermittedErrors newValues
    ///                     were not T::Error, the value will not be updated.
    ///
    void Update( T newValue )
    {
        if ( newValue == T::Error )
        {
            if ( _errorCount < _maxPermittedErrors )
            {
                // An error, but we've had less than the maximum permitted, so
                // leave _value at the last good value.
                _errorCount++;
            }
            else
            {
                // New value is an error, and we've gone past the
                // maximum permitted errors. Set _value to Error.
                // Don't update _errorCount anymore to avoid overflow.
                _value = T::Error;

                // We don't know the value currently. Set _hasFault to true so that next
                // time we know the value we require it to be within the heal limits to be OK.
                // If anyone calls IsOk while we're in this state they'll get Discrete::Error.

                _hasFault = true;
            }
        }
        else
        {
            _errorCount = 0;

            if ( _checkHasFault && HamJet::Types::IsInRange( newValue ) )
            {
                if ( !_hasFault )
                {
                    // Check whether there is a fault
                    // PENDING - currently assume that the value has to be between the low and high thresholds.
                    // No option to require that the value is outside the thresholds
                    _hasFault = ( (newValue > _faultThresholdHigh) || (newValue < _faultThresholdLow) );
                }
                else
                {
                    // Check whether fault has healed
                    if ( ! HamJet::Types::IsInRange(_value) )
                    {
                        // Were out of range last time. Require the value to be within the heal thresholds
                        _hasFault = ( ( newValue > _healThresholdHigh ) || ( newValue < _healThresholdLow ) );
                    }
                    else if ( _value > _healThresholdHigh )
                    {
                        // Were out of range on the high side
                        if ( ( newValue <= _healThresholdHigh ) && ( newValue >= _faultThresholdLow ) )
                        {
                            _hasFault = false;
                        }
                    }
                    else
                    {
                        // Were out of range on the low side
                        if ( ( newValue >= _healThresholdLow ) && ( newValue <= _faultThresholdHigh ) )
                        {
                            _hasFault = false;
                        }
                    }
                }
            }
            _value = newValue;
        }
    };

    /// Force the reading to error
    ///
    void SetError() { _value = T::Error; };

private:

    void Init()
    {
        _value = T::NotFitted;
        _errorCount = 0;
        _hasFault = true;
    };

    const uint32_t _maxPermittedErrors;

    T _faultThresholdLow;
    T _faultThresholdHigh;
    T _healThresholdLow;
    T _healThresholdHigh;
    bool _checkHasFault;

    T _value;

    uint32_t _errorCount;
    bool _hasFault;
};

typedef MonitoredReading<HamJet::Types::HJTypes::Voltage> VoltageReading;
typedef MonitoredReading<HamJet::Types::HJTypes::VoltageBipolar> VoltageBipolarReading;
typedef MonitoredReading<HamJet::Types::HJTypes::TemperatureBipolarShortish> TemperatureReading;
typedef MonitoredReading<HamJet::Types::HJTypes::CurrentBipolar> CurrentReading;

} // namespace AVX3

#endif //__MONITORED_READING__
