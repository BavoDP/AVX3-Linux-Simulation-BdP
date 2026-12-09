/// A Trackbar is a special kind of AdjustableIndicator that has several states but only one level.
/// It is assumed to NOT be "Always Enabled" (i.e. - it can be turned OFF).
///

#pragma once

// Includes
#include "PWMIndicator.h"
#include "HamRTime/Utilities/WrapCounter.h"


// Types
namespace AVX3
{
    class TrackbarIndicator : public PWMIndicator
    {
    public:

        /// Create a Trackbar to wrap a list of PWM channels
        ///
        TrackbarIndicator( const HamJet::Drivers::HWMap::PWMChannel* pwms, uint8_t npwms,
                           uint16_t calibratedLevelMax, uint16_t calibratedLevelMin );

        /// @see Indicator::SetState
        ///
        /// In the case of a Trackbar this turns on ALL channels
        ///
        void SetState( bool active ) override;

        /// Lights up the channels up to the point given
        ///
        /// @param value        The value of the Trackbar, the valid range will depend on how many channels were supplied at construction
        ///
        void SetValue( uint_fast8_t value );

        /// Set the state to match the "Invalid Value" display.
        /// Animates with the correct timing on TickNotFittedAnimation.
        ///
        void SetInvalid( bool cancelPulseAnimation );

        /// Sets the state to pulse in one direction.
        /// Animates with the correct timing on TickPulseAnimation.
        ///
        void SetPulse();

        /// Tick the Pulse Animation if it is active.
        /// This has an independent tick count to NotFitted.
        ///
        void TickPulseAnimation();

        /// Get whether there is currently an active pulse animation.
        ///
        bool PulseAnimationIsActive() const { return _pulseAnimationIsActive; }

        /// Increment the shared NotFitted animation tick count,
        /// then advance the NotFitted animation state if appropriate.
        /// Affects all instances of TrackbarIndicator,
        /// so care should be taken to only call this in one place.
        ///
        static void TickNotFittedAnimation();

    private:
        // We want the NotFitted animations on all Trackbars to be synchronised.
        // There are two possible states for this animation, so 5 gives 10 ticks (1s) per cycle
        static constexpr uint8_t _NotFittedAnimationAdvanceTicks = 5;
        // This results in 2 * 3 = 600ms for Reverse, and 2 * 4 = 800ms for Steering (@100ms)
        static constexpr uint8_t _PulseAnimationAdvanceTicks = 2;

        // The animation tick counts must rollover on a multiple of the animation advance ticks,
        // to avoid discontinuities on rollover.
        // -1 so that rollover occurs just before the next time the animation would advance.
        // For example: for animations that advance on 5(A) and 2(B), the count goes:
        // 0(AB), 1, 2(B), 3, 4(B), 5(A), 6(B), 7, 8(B), 9, 0(AB) ...
        static constexpr uint8_t _MaximumNotFittedAnimationTickCount = _NotFittedAnimationAdvanceTicks - 1;
        static constexpr uint8_t _MaximumPulseAnimationTickCount = _PulseAnimationAdvanceTicks - 1;

        // Determine when to rollover the pulse animation state based on the number
        // of PWMs. Will be more than the number of PWMs to enforce a "cool-down"
        // where no PWMs are active.
        static constexpr uint8_t _PulseAnimationCooldown = _PulseAnimationAdvanceTicks;

        /// The NotFitted Animation tick count and state are static to allow them to be
        /// synchronised across all instances of TrackbarIndicator.
        static HamJet::RTE::Utilities::WrapCounter<uint8_t> _notFittedAnimationTickCount;
        static bool _notFittedAnimationState;

        /// Advance the NotFitted Animation state if the tick count warrants it.
        ///
        static void AdvanceNotFittedAnimation();

        /// Advance the Pulse Animation state if the tick count warrants it.
        ///
        void AdvancePulseAnimation();

        /// Configure the PWM channels to display the current state of the NotFitted Animation
        ///
        void DisplayNotFittedAnimation();

        /// Configure the PWM channels to display the current state of the Pulse Animation
        ///
        void DisplayPulseAnimation();

        /// Start a new Pulse Animation.
        /// Will have no effect if there's already a pulse animation active.
        ///
        void StartNewPulseAnimation();

        /// Stop a currently active Pulse Animation.
        /// Needs to be done once a Pulse Animation finishes,
        /// or when it needs to be cancelled.
        ///
        void StopPulseAnimation();

        HamJet::RTE::Utilities::WrapCounter<uint8_t> _pulseAnimationTickCount;
        uint8_t _pulseAnimationState;
        bool _pulseAnimationIsActive;

    };

}
// namespace AVX3
