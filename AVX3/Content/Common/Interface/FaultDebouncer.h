/// Class for applying debouncing to a signal with fault thresholds,
/// and optionally additional thresholds beyond which the signal is
/// no longer considered valid and an error condition is set straight away.
///
/// Note the fault debouncing applies for fault threshold and sensor fault threshold at the same time.
/// If the value is consider to be a fault but not sensor fault for x amount of time (less than
/// the fault set debounce time), a sensor fault will be set if the combined time is greater than
/// the debounce time when the value changed to be considered a sensor fault (even this time alone is
/// less than the debounce time).
/// |<-----------fault reading------------>|<-sensor fault reading->|    Sensor fault is set!
/// |<------------------fault set debounce time---------------->|
///
///
/// On a transition from an invalid value (out-of-range or outside the sensor fault thresholds) to
/// one within fault thresholds, the invalid value is reported until debouncing is complete.
///
/// SignalT must be a HJ Type.
///

#pragma once

// Includes
#include <stdint.h>

namespace AVX3
{
    template< typename SignalT >
    class FaultDebouncer
    {
    public:

        /// Constructor
        ///
        FaultDebouncer()
            : _value( SignalT::NotFitted ), _lastFaultyValue( SignalT::NotFitted),
            _isOK( true ), _sensorIsOk( true ), _initialised( false ),
            _debouncer( 0 ), _faultSetDebounce( 0 ), _faultClearDebounce( 0 ),
            _faultThresholdLow( SignalT::NotFitted ), _faultThresholdHigh( SignalT::NotFitted ),
            _sensorFaultThresholdLow( SignalT::NotFitted ), _sensorFaultThresholdHigh( SignalT::NotFitted )
        {
        }

        /// Initialise the fault debouncer
        ///
        /// @param faultSetDebounce          Number of times in a row value must be outside of threshold to set the fault
        /// @param faultClearDebounce        Number of times in a row value must be inside of threshold to clear the fault
        /// @param faultThresholdLow         Value below which the signal is considered outside of threshold
        /// @param faultThresholdHigh        Value above which the signal is considered outside of threshold
        /// @param sensorFaultThresholdLow   Value below which the value is immediatly set to SignalT::Error (no debouncing)
        /// @param sensorFaultThresholdHigh  Value above which the value is immediatly set to SignalT::Error (no debouncing)
        ///
        bool Init( uint_fast16_t faultSetDebounce, uint_fast16_t faultClearDebounce,
            SignalT faultThresholdLow, SignalT faultThresholdHigh,
            SignalT sensorFaultThresholdLow, SignalT sensorFaultThresholdHigh )
        {
            Reset();

            // Fault thresholds are mandatory
            bool valid = HamJet::Types::IsInRange( faultThresholdLow ) && HamJet::Types::IsInRange( faultThresholdHigh );
            valid &= ( faultThresholdHigh > faultThresholdLow );

            // Sensor fault thresholds may be NotFitted
            if ( sensorFaultThresholdLow != SignalT::NotFitted )
            {
                valid &= HamJet::Types::IsInRange( sensorFaultThresholdLow );
            }
            if ( sensorFaultThresholdHigh != SignalT::NotFitted )
            {
                valid &= HamJet::Types::IsInRange( sensorFaultThresholdHigh );
            }
            // If both specified must be in order
            if ( ( sensorFaultThresholdLow != SignalT::NotFitted ) && ( sensorFaultThresholdHigh != SignalT::NotFitted ) )
            {
                valid &= ( sensorFaultThresholdHigh > sensorFaultThresholdLow );
            }

            if ( valid )
            {
                _faultSetDebounce = faultSetDebounce;
                _faultClearDebounce = faultClearDebounce;

                _faultThresholdHigh = faultThresholdHigh;
                _faultThresholdLow = faultThresholdLow;
                _sensorFaultThresholdLow = sensorFaultThresholdLow;
                _sensorFaultThresholdHigh = sensorFaultThresholdHigh;

                _initialised = true;
            }
            return valid;
        }

        /// Get the current value of the signal, after applying debouncing
        ///
        SignalT Value() const { return _value; }

        /// Update with a new value
        ///
        void Update( SignalT value )
        {
            if ( _initialised )
            {
                if ( value == SignalT::NotFitted )
                {
                    _value = value;
                    _debouncer = 0;
                    _isOK = true;
                    _sensorIsOk = true;
                }
                else if ( !HamJet::Types::IsInRange( value ) || !IsWithinSensorLimits( value ) )
                {
                    // Value is invalid - either outside sensor limits or outside the range of the type
                    // PENDING - Would be good to have a separate sensorFaultDebounce parameter like in DiscreteDebouncer
                    if ( _sensorIsOk && ( ++_debouncer < _faultSetDebounce ) )
                    {
                        // Sensor fault present, but debouncing - leave _isSensorOK true and _isOK at whatever it was before.
                        // Leave value at the last OK value
                    }
                    else
                    {
                        // Set the fault and force the value to error
                        _value = SignalT::Error;
                        _debouncer = 0;
                        _sensorIsOk = false;
                        _isOK = false;
                    }
                }
                else if ( !IsWithinFaultLimits( value ) )
                {
                    // Value is valid, but at a value that indicates a fault

                    // WARNING - the order of these checks is important to ensure that
                    // there is no chance of double incrementing _debouncer
                    if ( !_sensorIsOk && ( ++_debouncer < _faultClearDebounce ) )
                    {
                        // Recovering from a sensor fault
                        // Still report a sensor fault but update the value as it is now valid
                        _value = value;
                        _lastFaultyValue = value;
                    }
                    else if ( _isOK && ( ++_debouncer < _faultSetDebounce ) )
                    {
                        // Fault present, but debouncing - leave OK but report the actual (faulty) value
                        _value = value;
                        _lastFaultyValue = value;
                    }
                    else
                    {
                        // Inside the sensor limit but outwith the fault limits, and no longer debouncing
                        _value = value;
                        _lastFaultyValue = value;
                        _debouncer = 0;
                        _isOK = false;
                        _sensorIsOk = true;
                    }
                }
                else
                {
                    // No fault

                    // WARNING - the order of these checks is important to ensure that
                    // there is no chance of double incrementing _debouncer
                    if ( !_sensorIsOk && ( ++_debouncer < _faultClearDebounce ) )
                    {
                        // Recovering from a sensor fault
                        // Still report a sensor fault but update the value as it is now valid
                        _value = value;
                    }
                    else if ( !_isOK && ( ++_debouncer < _faultClearDebounce ) )
                    {
                        // Recovering from a fault
                        _value = value;
                    }
                    else
                    {
                        // Clear the fault
                        _value = value;
                        _debouncer = 0;
                        _isOK = true;
                        _sensorIsOk = true;
                    }
                }
            }
        }

        /// Is the fault currently present, after applying debouncing?
        ///
        bool FaultIsPresent() const
        {
            return !_isOK;
        }

        /// Is there a sensor fault currently present, after applying debouncing?
        ///
        bool SensorFaultIsPresent() const
        {
            return !_sensorIsOk;
        }

        /// Is the value currently higher than the High fault threshold, after applying debouncing?
        /// If there is a sensor fault this method will return false as it isn't possible to determine
        /// if the fault is high or low - use SensorFaultIsPresent to check that the sensor is OK
        ///
        bool HighFaultIsPresent() const
        {
            return ( !_isOK && _sensorIsOk && ( _lastFaultyValue > _faultThresholdHigh ) );
        }

        /// Is the value currently lower than the Low fault threshold, after applying debouncing?
        /// If there is a sensor fault this method will return false as it isn't possible to determine
        /// if the fault is high or low - use SensorFaultIsPresent to check that the sensor is OK
        ///
        bool LowFaultIsPresent() const
        {
            return ( !_isOK && _sensorIsOk && ( _lastFaultyValue < _faultThresholdLow ) );
        }

        /// Reset the debouncer to initial conditions
        ///
        void Reset()
        {
            _isOK = true;
            _sensorIsOk = true;
            _value = SignalT::NotFitted;
            _debouncer = 0;
        }

    private:

        bool IsWithinFaultLimits( SignalT value ) const
        {
            return ( ( value <= _faultThresholdHigh ) && ( value >= _faultThresholdLow ) );
        }

        bool IsWithinSensorLimits( SignalT value ) const
        {
            return ( ( ( _sensorFaultThresholdHigh == SignalT::NotFitted ) || ( value <= _sensorFaultThresholdHigh ) ) &&
                ( ( _sensorFaultThresholdLow == SignalT::NotFitted ) || ( value >= _sensorFaultThresholdLow ) ) );
        }

        SignalT _value;
        SignalT _lastFaultyValue;
        bool _isOK;
        bool _sensorIsOk;
        bool _initialised;

        uint16_t _debouncer;
        uint16_t _faultSetDebounce;
        uint16_t _faultClearDebounce;

        SignalT _faultThresholdLow;
        SignalT _faultThresholdHigh;
        SignalT _sensorFaultThresholdLow;
        SignalT _sensorFaultThresholdHigh;

    };

}