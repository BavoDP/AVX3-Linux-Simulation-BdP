/// Class for applying debouncing to a Discrete signal, including
/// cases where the sensor measuring the signal can become faulty
///

#pragma once

// Includes
#include <stdint.h>

#include "HJTypes/Types.h"

namespace AVX3
{

    class DiscreteDebouncer
    {
    public:

        /// Constructor
        ///
        DiscreteDebouncer();

        /// Initialise the discrete debouncer
        ///
        /// @param faultSetDebounce     Specifies the number of times in a row Update must be called
        ///                             with Off before the debounced value is set to Off.
        ///                             Transitions from NotFitted to Off are not debounced.
        /// @param faultClearDebounce   Specifies the number of times in a row Update must be called
        ///                             with On before the debounced value is set to On.
        ///                             Transitions from NotFitted to On are not debounced.
        /// @param sensorFaultDebounce  Specifies the number of times in a row Update must be called
        ///                             with Error before the debounced value is set to Error.
        ///                             This debounce is applied to ALL transitions, including from NotFitted
        ///
        bool Init( uint_fast16_t faultSetDebounce, uint_fast16_t faultClearDebounce, uint_fast16_t sensorFaultDebounce );

        /// Update with a new value
        ///
        /// @param value  New value
        ///
        void Update( HamJet::Types::HJTypes::Discrete value );

        /// Get the current value of the signal, after applying debouncing
        ///
        HamJet::Types::HJTypes::Discrete Value() const { return _value; }

        /// Reset the debouncer to initial conditions
        ///
        void Reset();

    private:

        uint16_t _debouncer;

        uint16_t _faultSetDebounce;
        uint16_t _sensorFaultDebounce;
        uint16_t _faultClearDebounce;

        HamJet::Types::HJTypes::Discrete _value;
        bool _initialised;
    };
}
// namespace AVX3
