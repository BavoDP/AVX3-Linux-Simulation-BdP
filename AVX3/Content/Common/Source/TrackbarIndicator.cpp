/// A Trackbar is a special kind of AdjustableIndicator that has several states but only one level.
/// It is assumed to NOT be "Always Enabled" (i.e. - it can be turned OFF).
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"

#include "TrackbarIndicator.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;


namespace AVX3
{
    HamJet::RTE::Utilities::WrapCounter<uint8_t> TrackbarIndicator::_notFittedAnimationTickCount( _MaximumNotFittedAnimationTickCount );
    bool TrackbarIndicator::_notFittedAnimationState;

    // Local Functions

    TrackbarIndicator::TrackbarIndicator( const HamJet::Drivers::HWMap::PWMChannel* pwms, uint8_t npwms,
                                          uint16_t calibratedLevelMax, uint16_t calibratedLevelMin ) :
        PWMIndicator( pwms, npwms, calibratedLevelMax, calibratedLevelMin ),
        _pulseAnimationTickCount( _MaximumPulseAnimationTickCount )
    { }

    void TrackbarIndicator::SetState( bool active )
    {
        // This one can interrupt the pulse animation as this is just basic indicator
        // functionality and isn't expected to be used during normal operation.
        for ( uint8_t i = 0; i < _pwms.Count(); i++ )
        {
            // NOTE: If the global Indication is disabled, the PWM will have been set to '0' duty cycle
            HAL::EnablePWM( ( *_pwms.Item(i) ).Channel, active );
        }
    }

    void TrackbarIndicator::SetValue( uint_fast8_t value )
    {
        // Don't interrupt the pulse animation, let it finish
        if ( !_pulseAnimationIsActive )
        {
            // The given state should be compatible with the number of channels given at construction
            HamJet::RTE::Diagnostics::Debug::WriteLineIf( value > _pwms.Count(), "%s: Illegal value: %u > %u - will turn on ALL PWMs!", __FUNCTION__,
                                                                                    (uint32_t)value, _pwms.Count() );

            // Turn on all PWMs with indexes below the state given.
            // E.g. state = 3 turns on 0, 1, 2 and turns off the rest.
            for ( uint_fast8_t i = 0; i < _pwms.Count(); i++ )
            {
                // NOTE: If the global Indication is disabled, the PWM will have been set to '0' duty cycle
                HAL::EnablePWM( ( *_pwms.Item( i ) ).Channel, ( i < value ) );
            }
        }
    }

    void TrackbarIndicator::SetInvalid( bool cancelPulseAnimation )
    {
        // Don't interrupt the pulse animation unless instructed to.
        if ( cancelPulseAnimation )
        {
            StopPulseAnimation();
        }

        if ( !_pulseAnimationIsActive )
        {
            DisplayNotFittedAnimation();
        }
    }

    void TrackbarIndicator::SetPulse()
    {
        StartNewPulseAnimation();
        // The Pulse Animation is displayed on Tick rather than each time it is set.
        // This is so it may continue and finish the animation even once the Pulse stops.
    }

    void TrackbarIndicator::TickPulseAnimation()
    {
        if ( _pulseAnimationIsActive )
        {
            _pulseAnimationTickCount.Increment();
            AdvancePulseAnimation();
            DisplayPulseAnimation();
        }
    }


    void TrackbarIndicator::TickNotFittedAnimation()
    {
        _notFittedAnimationTickCount.Increment();
        AdvanceNotFittedAnimation();
    }

    void TrackbarIndicator::AdvanceNotFittedAnimation()
    {
        if ( ( _notFittedAnimationTickCount.Value() % _NotFittedAnimationAdvanceTicks ) == 0 )
        {
            _notFittedAnimationState = !_notFittedAnimationState;
        }
    }


    void TrackbarIndicator::AdvancePulseAnimation()
    {
        if ( ( _pulseAnimationTickCount.Value() % _PulseAnimationAdvanceTicks ) == 0 )
        {
            // Allow the pulseAnimationState to go past the end of the PWM List by the value of the cool-down.
            // This will leave the animation active even though it's not displaying anything.
            if ( _pulseAnimationState >= ( _pwms.Count() - 1 + _PulseAnimationCooldown ) )
            {
                StopPulseAnimation();
            }
            else
            {
                _pulseAnimationState++;
            }
        }
    }

    void TrackbarIndicator::DisplayNotFittedAnimation()
    {
        uint8_t lastPWM = ( _pwms.Count() - 1 );
        // Turn off all but the last one
        for ( uint8_t i = 0; i < lastPWM; i++ )
        {
            HAL::EnablePWM( ( *_pwms.Item( i ) ).Channel, false );
        }
        // Turn the last one on or off depending on the current animation state
        // NOTE: If the global Indication is disabled, the PWM will have been set to '0' duty cycle.
        HAL::EnablePWM( ( *_pwms.Item( lastPWM ) ).Channel, _notFittedAnimationState );
    }

    void TrackbarIndicator::DisplayPulseAnimation()
    {
        // Turn on just the one we want, and all the others off.
        // NOTE: if _pulseAnimationState >= _pwms.Count, it is in cool-down and all PWMs will be turned off.
        for ( uint8_t i = 0; i < _pwms.Count(); i++ )
        {
            // NOTE: If the global Indication is disabled, the PWM will have been set to '0' duty cycle
            HAL::EnablePWM( ( *_pwms.Item( i ) ).Channel, ( i == _pulseAnimationState ) );
        }
    }

    void TrackbarIndicator::StartNewPulseAnimation()
    {
        if ( !_pulseAnimationIsActive )
        {
            _pulseAnimationTickCount.Reset();
            _pulseAnimationState = 0;
            _pulseAnimationIsActive = true;
        }
    }

    void TrackbarIndicator::StopPulseAnimation()
    {
        _pulseAnimationIsActive = false;
    }

}
// namespace AVX3
