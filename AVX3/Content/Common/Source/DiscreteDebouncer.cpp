///

#include "DiscreteDebouncer.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using HamJet::Types::HJTypes::Discrete;

DiscreteDebouncer::DiscreteDebouncer() :
    _debouncer( 0 ),
    _faultSetDebounce( 0 ),
    _sensorFaultDebounce( 0 ),
    _faultClearDebounce( 0 ),
    _value( Discrete::NotFitted ),
    _initialised( false )
{
}

bool DiscreteDebouncer::Init( uint_fast16_t faultSetDebounce, uint_fast16_t faultClearDebounce, uint_fast16_t sensorFaultDebounce )
{
    Reset();

    _faultSetDebounce = faultSetDebounce;
    _faultClearDebounce = faultClearDebounce;
    _sensorFaultDebounce = sensorFaultDebounce;

    _initialised = true;

    return _initialised;
}

void DiscreteDebouncer::Update( Discrete value )
{
    switch ( value )
    {
    case Discrete::NotFitted:
        _debouncer = 0;
        _value = Discrete::NotFitted;
        break;

    case Discrete::Off:
        if ( ( _value == Discrete::On ) || ( _value == Discrete::Error ) )
        {
            // Debounce change-of-state from Error or On:
            //  - Error -> Off uses '_sensorFaultDebounce'
            //  - On    -> Off uses '_faultSetDebounce'
            _debouncer++;
            if ( ( ( _value == Discrete::On ) && ( _debouncer >= _faultSetDebounce ) ) ||
                 ( ( _value == Discrete::Error ) && ( _debouncer >= _sensorFaultDebounce ) ) )
            {
                // Set the Fault
                _debouncer = 0;
                _value = Discrete::Off;
            }
            else
            {
                // Leave _value at existing state
            }
        }
        else
        {
            // No debouncing for change-of-state from Off or NotFitted:
            //   Off       -> Off
            //   NotFitted -> Off
            _debouncer = 0;
            _value = Discrete::Off;
        }
        break;

    case Discrete::On:
        if ( ( _value == Discrete::Off ) || ( _value == Discrete::Error ) )
        {
            // Debounce change-of-state from Error or Off:
            //  - Error -> On uses '_sensorFaultDebounce '
            //  - Off   -> On uses '_faultClearDebounce '
            _debouncer++;
            if ( ( ( _value == Discrete::Off ) && ( _debouncer >= _faultClearDebounce ) ) ||
                 ( ( _value == Discrete::Error ) && ( _debouncer >= _sensorFaultDebounce ) ) )
            {
                // Clear the Fault
                _debouncer = 0;
                _value = Discrete::On;
            }
            else
            {
                // Leave _value at existing state
            }
        }
        else
        {
            // No debouncing for change-of-state from On or NotFitted:
            //   On        -> On
            //   NotFitted -> On
            _debouncer = 0;
            _value = Discrete::On;
        }
        break;

    case Discrete::Error:
        if ( _value != Discrete::Error )
        {
            // Debounce any change of state:
            //   On        -> Error
            //   Off       -> Error
            //   NotFitted -> Error
            if ( ++_debouncer < _sensorFaultDebounce )
            {
                // Don't have a cow just yet - We may pass through the 'Fault' stage on our
                // way from Good <-> Bad...
            }
            else
            {
                _value = Discrete::Error;
                _debouncer = 0;
            }
        }
        else
        {
            // Leave _value at existing state
        }
        break;
    default:
        // Should never happen
        _debouncer = 0;
        _value = Discrete::Error;
        _DEBUG_ASSERT_( false );
        break;
    }
}

void DiscreteDebouncer::Reset()
{
    _value = Discrete::NotFitted;
    _debouncer = 0;
}
