/// Delay the "rising edge/falling edge" of a boolean value.
/// Applies a delay to changes in either the rising or falling direction.
/// If the value changes back to the original value during the delay,
/// the output will not change (e.g. the change will be completely filtered out)
///
#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include <optional>

namespace HamJet::RTE::Utilities
{
    class DelayFilter
    {
    public:
        /// Default constructs to the same value as a boolean, i.e false
        ///
        DelayFilter() = default;

        /// May be constructed to an initial value. Construction  is not considered a rising/falling edge,
        /// so this is just a simple value assignment with no delay required.
        ///
        explicit DelayFilter( bool initial ) : _filteredValue{ initial }, _lastValue{ initial } {}

        /// Use {} (nullopt) for an indefinite delay (Value never changes untill overridden by calling Update with a valid delay ).
        /// Use 0 for no filter (immediately follow the value).
        /// Use some T for a delay of T ms.
        ///
        /// Only the delay given at the exact instant of the falling edge will be used.
        /// The delay cannot be changed once it starts, and delays passed in before the falling edge/ rising edge are simply ignored.
        /// If the delay passed in is changed while the falling edge / rising edge delay are active, even during an indefinite delay,
        /// the new delay will only be applied on the next falling edge.
        ///
        void Update( bool value, std::optional<uint32_t> delay )
        {
            // If the input changed before the delay expired, stop the current delay
            if ( value != _lastValue )
            {
                _timer.Stop();
            }
            _lastValue = value;
            if ( value )
            {
                // Delay the rising edge
                if ( !_filteredValue && delay.has_value() )
                {
                    // Keep _value low, start the timer for the delay
                    _timer.StartIfNotAlreadyRunning( delay.value() );
                }
            }
            else
            {
                // Delay the falling edge
                if ( _filteredValue && delay.has_value() )
                {
                    // Keep _filteredValue high, start the timer for the delay
                    _timer.StartIfNotAlreadyRunning( delay.value() );
                }
            }

            // Now that the above has been taken care of, check for the end of the delay.
            if ( _timer.IsExpired() )
            {
                _filteredValue = value;
               _timer.Stop();
            }
        }

        /// Get the value from the last Update.
        /// This is a simple const getter, and does not honour the delay by itself.
        /// Like all other filters, Update must be continuously called.
        /// The upside is that this value won't unexpectedly change on you with repeated access.
        ///
        bool Value() const { return _filteredValue; }

    private:
        HamJet::RTE::Timing::ExpiryTimer _timer{};
        bool _filteredValue{};
        bool _lastValue{};
    };
}
