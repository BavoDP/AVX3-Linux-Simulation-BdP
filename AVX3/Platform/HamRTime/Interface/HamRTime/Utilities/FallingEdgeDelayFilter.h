/// Delay the "falling edge" of a boolean value.
/// Immediately rises on being set to true, but will only return to false
/// once a delay has passed. The delay may be indefinite for perpetual latching.
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include <optional>

namespace HamJet::RTE::Utilities
{
    class FallingEdgeDelayFilter
    {
    public:
        /// Default constructs to the same value as a boolean, i.e false
        ///
        FallingEdgeDelayFilter() = default;

        /// May be constructed to an initial value. Construction (even to false) is not considered a falling edge,
        /// so this is just a simple value assignment with no delay required.
        ///
        explicit FallingEdgeDelayFilter( bool initial ) : _value{ initial } {}

        /// Use {} (nullopt) for an indefinite filter (never return false once set true).
        /// Use 0 for no filter (immediately follow the value).
        /// Use some T for a delay on the falling edge of T ms.
        ///
        /// Only the delay given at the exact instant of the falling edge will be used.
        /// The delay cannot be changed once it starts, and delays passed in before the falling edge are simply ignored.
        /// If the delay passed in is changed while the falling edge delay is active, even during an indefinite delay,
        /// the new delay will only be applied on the next falling edge.
        ///
        bool Update( bool value, std::optional<uint32_t> delay )
        {
            if ( !value )
            {
                // Delay the falling edge
                if ( _value && delay.has_value() )
                {
                    // Keep _value high, but start the timer for the falling edge delay
                    _timer.StartIfNotAlreadyRunning( delay.value() );
                }
                // else: The value is already false, or the delay is indefinite.
                // If the former, the _timer will have already been stopped and there's nothing to do.
                // If the latter, and the _timer is already running we don't change the delay by stopping it,
                // and if it's not running in the first place then we don't need to stop it.
                // So in all cases, the correct thing to do here is nothing.
            }
            else
            {
                // May be a rising edge, or a continuation.
                // In any case, accept the value and ensure the timer is stopped.
                _value = true;
                _timer.Stop();
            }

            // Now that the above has been taken care of, check for the end of a falling edge delay.
            // This is the only place that the _value can ever be set false.
            if ( _timer.IsExpired() )
            {
                _value = false;
                _timer.Stop();
            }

            return _value;
        }

        /// Get the value from the last Update.
        /// This is a simple const getter, and does not honour the delay by itself.
        /// Like all other filters, Update must be continuously called.
        /// The upside is that this value won't unexpectedly change on you with repeated access.
        ///
        bool Value() const { return _value; }

    private:
        HamJet::RTE::Timing::ExpiryTimer _timer{};
        bool _value{};
    };
}
