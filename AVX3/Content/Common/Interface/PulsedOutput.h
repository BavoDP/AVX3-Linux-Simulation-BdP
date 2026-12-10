/// A small wrapper around the state and logic required for a pulsed output.
/// A pulsed output will only go active (Discrete::On) for a specified period
/// after a rising edge of the active condition passed in.
/// After this period, it will go inactive (Discrete::Off).
/// It will not go active again until the active condition returns to false, and then true again.
/// Upon the active condition going false the pulse, if any, will be cancelled.
/// If the pulsed output is never updated, the value will remain Discrete::NotFitted.
/// The value may also be set indefinitely to disable the pulsed output behaviour.
/// A Pulse that is started after an indefinite set to true does not wait for the condition to return to false,
/// it will simply continue the On state for the duration of the pulse.
/// Alternatively, a Repeated Pulse can be triggered where it will alternate On and Off indefinitely, using the same pulse time.
/// This functionality must be opted into by using a RepeatedPulseOutput, as this ability involves a memory size trade-off.
///

#pragma once

#include <stdint.h>
#include <optional>
#include <type_traits>
#include "HamRTime/Math/Arithmetic.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    namespace Internal
    {
        enum class Pulse : uint8_t
        {
            IndefinitelyInactive,
            IndefinitelyActive,
            OneShot,
            // It is not possible to set these in the non-Repeating Pulsed Output class, but they are defined here, common to both.
            // It doesn't cost any extra memory, 8 bits are already reserved for this enum.
            RepeatingActive,
            RepeatingInactive,
            NotFitted
        };

        // Both Repeating and non-Repeating Pulsed Outputs have the same core Ticker. Pulling this out allows the implementation
        // to be shared without requiring some awkward inheritance, or adding unnecessary memory usage to Pulsed Output.
        template<typename TickCount>
        struct Ticker
        {
            static_assert( std::is_unsigned_v<TickCount>, "The type for TickCount should be unsigned" );

            void SetOneShotPulse( bool active, TickCount pulseTime )
            {
                if ( !active )
                {
                    // Cancel any pulse if in progress
                    SetIndefinitely( false );
                }
                else if ( _pulse != Pulse::OneShot )
                {
                    // Start new pulse (includes cancelling a Repeating pulse)
                    Set( Pulse::OneShot, pulseTime );
                }
                else
                {
                    // Continue any existing pulse
                }
            }

            void SetIndefinitely( bool active )
            {
                Set( active ? Pulse::IndefinitelyActive : Pulse::IndefinitelyInactive, 0 );
            }

            void SetRepeatingPulse( bool active, TickCount activeTime )
            {
                if ( !active )
                {
                    SetIndefinitely( false );
                }
                else if ( ( _pulse != Pulse::RepeatingActive ) &&
                          ( _pulse != Pulse::RepeatingInactive ) )
                {
                    // Start new repeating pulse (includes cancelling a OneShot pulse).
                    // Repeating pulses always start in the active state.
                    Set( Pulse::RepeatingActive, activeTime );
                }
                else
                {
                    // Continue any existing pulse
                }
            }

            void Tick()
            {
                // If there is no Pulse (repeating or otherwise), the ticks remaining does not actually matter.
                // In these cases it is currently set to 0 anyway, so this will be a No-Op without needing an extra check.
                _ticksRemaining = HamJet::RTE::Math::SubtractOnlyToZero<TickCount>( _ticksRemaining, 1 );
            }

            void TickAndCheckRepeatingPulse( TickCount activePulseTime, TickCount inactivePulseTime )
            {
                Tick();
                if ( _ticksRemaining == 0 )
                {
                    if ( _pulse == Pulse::RepeatingActive )
                    {
                        Set( Pulse::RepeatingInactive, inactivePulseTime );
                    }
                    else if ( _pulse == Pulse::RepeatingInactive )
                    {
                        Set( Pulse::RepeatingActive, activePulseTime );
                    }
                    else
                    {
                        // Not a repeating pulse, nothing to do.
                    }
                }
            }

            HamJet::Types::HJTypes::Discrete Value() const
            {
                switch ( _pulse )
                {
                case Pulse::IndefinitelyInactive:
                case Pulse::RepeatingInactive:
                    return HamJet::Types::HJTypes::Discrete::Off;
                case Pulse::IndefinitelyActive:
                case Pulse::RepeatingActive:
                    return HamJet::Types::HJTypes::Discrete::On;
                case Pulse::OneShot:
                    return ( _ticksRemaining > 0 ) ? HamJet::Types::HJTypes::Discrete::On : HamJet::Types::HJTypes::Discrete::Off;
                case Pulse::NotFitted:
                default:
                    return HamJet::Types::HJTypes::Discrete::NotFitted;
                }
            }

            private:
                void Set( Pulse pulse, TickCount remaining )
                {
                    _pulse = pulse;
                    _ticksRemaining = remaining;
                }

                TickCount _ticksRemaining = 0;
                Pulse _pulse = Pulse::NotFitted;
        };
    }

    template<typename TickCount>
    struct PulsedOutput
    {
        PulsedOutput() = default;

        void SetPulse( bool active, TickCount pulseTimeInTicks ) { _ticker.SetOneShotPulse( active, pulseTimeInTicks ); }

        void SetIndefinitely( bool active ) { _ticker.SetIndefinitely( active ); }

        /// For correct timing, the Pulsed Output should be ticked only after getting the value (and using it to set an Output).
        /// Consider the case where the pulse time is 1 tick: You need to set the value once first before ticking it down to 0,
        /// to achieve your single tick pulse. Otherwise you will end the pulse one tick early.
        ///
        void Tick() {  _ticker.Tick(); }

        HamJet::Types::HJTypes::Discrete Value() const {  return _ticker.Value(); }

    private:
        // This class only uses a subset of the Ticker functionality: No Repeating Pulses are ever triggered.
        // This means that this class does not need any extra overhead of storing the pulseTime.
        Internal::Ticker<TickCount> _ticker;
    };

    template<typename TickCount>
    struct RepeatingPulsedOutput
    {
        RepeatingPulsedOutput() = default;

        void SetPulse( bool active, TickCount pulseTimeInTicks ) { _ticker.SetOneShotPulse( active, pulseTimeInTicks ); }

        void SetIndefinitely( bool active ) { _ticker.SetIndefinitely( active ); }

        /// Set a Repeating Pulse. Setting active false turns off any in progress pulse, repeating or otherwise.
        /// If the activeTimeInTicks is changed while a repeating pulse is active, the change in time will take effect on the next toggle.
        /// @param active If true, starts or continues the repeating pulse. If false, turns off any in-progress pulse.
        /// @param activeTimeInTicks Duration of the active (ON) state in ticks.
        /// @param inactiveTimeInTicks Duration of the inactive (OFF) state in ticks.

        void SetRepeatingPulse( bool active, TickCount activeTimeInTicks, TickCount inactiveTimeInTicks )
        {
            _ticker.SetRepeatingPulse( active, activeTimeInTicks );
            // Store the pulse time for when it toggles. We don't need to check active here: if we are not active,
            // it doesn't matter what this is set to.
            _activeTimeInTicks = activeTimeInTicks;
            _inactiveTimeInTicks = inactiveTimeInTicks;
        }

        /// Set a Repeating pulse with a single pulse time.
        /// This will result in a repeating pulse with a 50% duty cycle.

        void SetRepeatingPulse( bool active, TickCount pulseTimeInTicks )
        {
            SetRepeatingPulse( active, pulseTimeInTicks, pulseTimeInTicks );
        }

        /// For correct timing, the Pulsed Output should be ticked only after getting the value (and using it to set an Output).
        /// Consider the case where the pulse time is 1 tick: You need to set the value once first before ticking it down to 0,
        /// to achieve your single tick pulse. Otherwise you will end the pulse one tick early.
        ///
        void Tick() { _ticker.TickAndCheckRepeatingPulse( _activeTimeInTicks, _inactiveTimeInTicks ); }

        HamJet::Types::HJTypes::Discrete Value() const { return _ticker.Value(); }

    private:
        // This class uses the Repeating Pulse facility of the Ticker. The active pulse and inactive pulse time is stored here so that users only
        // pay for what they use. If you do not need to ever SetRepeatingPulse, you can use the plain PulsedOutput and save
        // some memory. The motivation to jump through this particular hoop is to avoid expanding the memory usage of existing
        // users of PulsedOutput, while still being able to add this functionality for new usage.
        // The benefit of using this class over an ExpiryTimer is after all partially a memory optimisation.
        TickCount _activeTimeInTicks = {};
        TickCount _inactiveTimeInTicks = {};
        Internal::Ticker<TickCount> _ticker;
    };
}