/// Controls the ramp (rate of change) of a value between maximum and minimum values over a set time.
/// Can be used for any standard type of 32 bits or less (must be < int64_t).
///
/// Once a ramp is complete the variable will no longer be ramped - i.e. the output will stay at the target set-point
/// until a new ramp is started.
///
/// The ramp is completed when:
///   * The time has elapsed
///   * The ramp is no longer requested
///   * The Rampable is re-configured (e.g. for a new maximum time)
///
/// If the target changes by more than a defined amount (defaults to 5% of the total span) and the ramp is still 'On',
/// then a new ramp will be started to the new target set-point from the current process-variable position.
///
/// #7921 (http://hamctl/trac/ticket/7921):
/// A ramp can be configured to wait for a PV to start following-up. In this case the ramp will "Hold" just beyond a constant mutiple of the
/// 'movement detected' threshold until it detects that the PV has moved. The ramp will then continue unabated (like a
/// steam train) to its final destination set-point - and as normal will stay there until a new ramp is started.
///

#pragma once

// Includes
#include <stdint.h>

#include <HamRTime/Math/Math.h>
#include <HamRTime/Timing/SystemTick.h>
#include <HamRTime/Diagnostics/Debug.h>


namespace HamJet::RTE::Patterns
{
    // Types

    /// Controls the ramp (rate of change) of a value between maximum and minimum values over a set time.
    ///
    template<typename T>
    class Rampable
    {
    public:
        // Reconfigure the Ramp for a new full-span Ramp Time.
        // This is the time in System Ticks to ramp the full span from Minimum to Maximum.
        // NOTE that changing the time will cancel a running Ramp.
        //
        void SetMaxRampTime( uint32_t maxRampTime )
        {
            if ( maxRampTime != _maxRampTime )
            {
                _maxRampTime = maxRampTime;
                // Cancel current ramp if there is one so the next time we call Update() the new max ramp time will take effect.
                // NOTE that calls to Value() will now just return the target set-point.
                CancelRamping();
            }
        }

        // Reconfigure the Ramp for a new full-span.
        // ALWAYS cancels a running Ramp AND will re-set the "Target Changed Restart" threshold to the default.
        //
        void SetLimits( T minimum, T maximum )
        {
            _minimum = minimum;
            _maximum = maximum;
            _span = (uint32_t)HamJet::RTE::Math::Abs( (int64_t)maximum - minimum );
            _targetChangeRestartThreshold = _span * HamJet::RTE::Math::Min( _DefaultRestartSpanPercentage, 100u ) / 100uL;

            // Cancel current ramp if there is one so the next time we call Update() the new span will take effect.
            // NOTE that calls to Value() will now just return the target set-point.
            CancelRamping();
        }

        // Reconfigure the Ramp for a new "Target Change Restart" threshold.
        // This is the threshold for changes to the `targetSP` passed to `Update()` that will trigger a restart of an existing Ramp.
        // If the target changes by less than this amount, a running ramp will continue unabated to the original target.
        // If the target changes by this amount or more, a whole new ramp will begin from the specified `currentPV` value.
        // Has no effect on any running ramps - will be applied at the next 'Update()'.
        // This can effectively disable restarts by setting a value greater than the span.
        //
        void SetTargetChangeRestartThreshold( T threshold )
        {
            _targetChangeRestartThreshold = (uint32_t)threshold;
        }

        // Reconfigure the Ramp for a new "PV Follow-Up Change" threshold.
        // This is the threshold for changes to the `currentPV` passed to `Update()` that will indicate the PV is following-up.
        // Until this threshold is reached by the PV, the Ramp will "hold" at the first ramped point beyond a constant multiple of this threshold.
        // It does this by adjusting the recorded Ramp start time.
        // Restrictions:
        //  - Must be equal to or less than a quarter of the span or will be disabled
        //  - Must be large enough that a user of the Ramp Value sees a change of `_HoldPointFollowUpThresholdFactor` times this threshold as a
        //      significant change that *must* be followed-up (i.e. must not be within the noise)
        // See #7921 (http://hamctl/trac/ticket/7921) and also #8222 (http://hamctl/trac/ticket/8222).
        //
        void SetPVFollowUpChangeThreshold( T threshold )
        {
            _pvFollowUpChangeThreshold = (uint32_t)threshold;
            if ( _pvFollowUpChangeThreshold > (_span / 4) )
            {
                _pvFollowUpChangeThreshold = 0uL;
            }
        }

        // Returns true if a ramp is currently in progress or has reached the target but hasn't been stopped - otherwise false.
        // NOTE that this will return 'false' immediately after a new Ramp has been started via `Update()`. The Ramp doesn't
        // actually start until a subsequent call to `Update()` or `Value()`.
        // Also returns 'false' if the Ramp is being "Held" waiting for the PV to follow-up - this is not counted as "ramping".
        //
        bool IsRamping() { return _rampInProgress && !IsHolding(); };

        // Get the current value of the ramp.
        // If no ramp is in-progress this will be the target set-point value from the last 'Update()'.
        // The first call to this after an 'Update()' has started a Ramp is where the ramping actually gets kicked off.
        //
        T Value()
        {
            if ( _rampTime != 0uL )
            {
                // A Ramp is actually in-progress... RFN!
                return RampValue();
            }
            return _target;
        }

    protected:
        // Protected constructor as this should only be constructed as part of a derived class - never as stand-alone
        Rampable( T minimum, T maximum, uint32_t maxRampTime = 0uL );

        // Update the Rampable with a target set-point and the current process-variable.
        //  - If no Ramp is requested, this will return the `targetSP` unchanged (as will subsequent calls to `Value()`).
        //  - If a Ramp is requested and is started as a result of this call, this will return `currentPV` and the ramping will kick off at the
        //      next call to `Value()` or `Update()` (NOTE that `IsRamping()` returns false until the Ramp is actually under way).
        // - If an existing Ramp is in-progress, this will return the next value of that Ramp.
        //      NOTE that once a Ramp completes, this function returns the `targetSP` value unchanged until a new Ramp is started (i.e. it is a
        //      one-shot and not a sawtooth generator). `IsRamping()` continues to return true until a new Ramp is started or ramping is turned off.
        //  - If a Ramp is requested BUT CANNOT be started (i.e. due to out-of-range target set-point or current process-variable, OR Ramp Time
        //      set to 0), this will return `targetSP` as if no Ramp has been requested.
        //  - If bung values are used but an existing Ramp is in-progress, this will simply return the next value of that Ramp.
        T Update( T currentPV, T targetSP, bool withRamp );

        void CancelRamping()
        {
            _rampInProgress = false;
            _rampTime = 0uL;
        }

        /// Returns true if a Ramp is currently being 'Held' waiting for the PV to follow-up.
        /// Only really makes sense if a Ramp is actually in progress.
        ///
        bool IsHolding() { return (!_pvHasFollowedUp && ( 0uL != _tick1Delta )); }

        /// Minimum Value Limit - values less than this are invalid
        T _minimum;
        /// Maximum Value Limit - values greater than this are invalid
        T _maximum;
        /// Total distance from min <-> max (stored to reduce time recalculating it every time we need it)
        uint32_t _span;
        /// Time to complete the full ramp span from minimum to maximum
        uint32_t _maxRampTime;
        /// Threshold for changes to the `targetSP` passed to `Update()` that will trigger a restart of an existing Ramp.
        /// If set to greater than or equal to the 'span', restarts by target change are disabled.
        /// Units are same as `T`.
        uint32_t _targetChangeRestartThreshold;
        /// Threshold for changes to the `currentPV` passed to `Update()` that will indicate the PV is following-up and the Ramp can continue.
        /// If set to '0', PV is ALWAYS assumed to be following-up and it will not be checked.
        /// Units are same as `T`.
        uint32_t _pvFollowUpChangeThreshold;

        /// Initial PV value at the time the Ramp was started
        T _initial;
        /// Target SP value of the Ramp (or current value of the PV if no Ramp is in progress)
        T _target;

        /// Tick count when the current Ramp started
        uint32_t _tick0;
        /// Tick count from Tick '0' when the current Ramp passed the PV Follow-Up "Hold" point (if applicable)
        /// or '0' if that hasn't happened yet
        uint32_t _tick1Delta;
        /// Time required to complete the current Ramp
        uint32_t _rampTime;

        /// True if a Ramp is in progress or has completed but is still being demanded
        bool _rampInProgress;
        /// True if we're ramping UP - used for detecting when we cross the "PV Follow-Up Change Threshold" (if applicable)
        bool _isRampingUp;
        /// True if a Ramp is in progress and the PV has "followed-up" (i.e. started to move).
        /// Allows a Ramp to hold at the first 'Update' point until movement of the PV is detected.
        bool _pvHasFollowedUp;

        /// True to turn on Debug messages
        static const bool _Trace = false;

        /// A running Ramp will be restarted if the target value has changed by this percentage of the span (or more).
        /// NOTE that Ramps are NEVER cancelled via Update() with Ramping on - they either run to completion or get restarted with a new target.
        /// The only ways to cancel a running Ramp are to change the Max Ramp Time or the Span, or call Update() with `withRamp` = false.
        static constexpr auto _DefaultRestartSpanPercentage = 5u;

        /// When we 'Hold' we must do so at a point that is far enough away from the current PV that it *must* attempt to follow-up.
        /// This constant is the multiple of the Follow-Up Threshold that determines where the minimum 'Hold' Point is. We will actually Hold
        /// at the first Ramp value BEYOND this point.
        /// I.e. : Hold-Point > PV-Follow-Up-Change-Threshold * (this factor).
        static constexpr uint32_t _HoldPointFollowUpThresholdFactor = 3;

    private:
        // Try to Start a new Ramp - only ever called by Update().
        // Assumes 'initial' and 'target' have already been checked for validity.
        T Start( T initial, T target );

        // Get the current value of the in-progress Ramp
        T RampValue();

        // Check if a value is withing the allowed limits
        bool IsInRange( T value ) const
        {
            return (_minimum <= value) && (value <= _maximum);
        }

    };


    // Global data

    // Macros

    // Functions

    template<typename T>
    Rampable<T>::Rampable( T minimum, T maximum, uint32_t maxRampTime /*=0*/ ) :
        _minimum( minimum ), _maximum( maximum ),
        _span( (uint32_t)HamJet::RTE::Math::Abs( (int64_t)maximum - minimum ) ),
        _maxRampTime( maxRampTime ),
        _targetChangeRestartThreshold( _span * HamJet::RTE::Math::Min( _DefaultRestartSpanPercentage, 100u ) / 100uL ),
        _pvFollowUpChangeThreshold( 0uL ),
        _rampTime( 0u ),
        _rampInProgress( false ),
        _pvHasFollowedUp( true )
    {
        // IMPORTANT: MUST be 32 bits or less
        static_assert( sizeof( T ) <= sizeof( uint32_t ), "Rampable only works on types of 32 bits or less" );
        _DEBUG_ASSERT_( _maximum > _minimum );
    }

    template<typename T>
    T Rampable<T>::Start( T initial, T target )
    {
        // NOTE: This assumes 'initial' and 'target' have already been checked for validity
        _initial = initial;
        _target = target;

        int64_t delta = HamJet::RTE::Math::Abs( (int64_t)_target - _initial );
        _rampTime = (uint32_t)( _maxRampTime * delta / _span );

        if ( _rampTime == 0uL )
        {
            // Ramp time is less than the timing resolution - set for a really short Ramp so the state gets set properly...
            _rampTime = 1uL;
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace && !HamJet::RTE::Diagnostics::Debug::TestMode,
                                                            "%p->%s: No ramp... %d => %d", this, __FUNCTION__, (int)_initial, (int)_target );
        }
        else
        {
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace && !HamJet::RTE::Diagnostics::Debug::TestMode,
                                                            "%p->%s: ->Starting from %d -> %d", this, __FUNCTION__, (int)_initial, (int)_target );
        }
        _tick0 = HamJet::RTE::Timing::SystemTick::GetTickCount();
        // This will get set to 'true' once the Ramp gets under way - our first value is at the current process-variable value
        // with Ramping OFF...
        _rampInProgress = false;
        _isRampingUp = _initial < _target;
        // If we're changing less than our 'Hold' point - don't bother checking for follow-up. We will just Ramp to the new point and stay there
        // until the Ramp gets turned off.
        _pvHasFollowedUp = (_pvFollowUpChangeThreshold == 0) || (delta < (_pvFollowUpChangeThreshold * _HoldPointFollowUpThresholdFactor));
        _tick1Delta = 0uL;

        return initial;
    }

    template<typename T>
    T Rampable<T>::Update( T currentPV, T targetSP, bool withRamp )
    {
        T value = targetSP;

        if ( withRamp )
        {
            // First check if we need to start a new ramp - NOTE: Can't start a Ramp without a valid target set-point AND
            // current process-variable!!!
            if ( IsInRange( targetSP ) && IsInRange( currentPV ) &&
                 (_maxRampTime > 0uL) &&
                 ( ( !_rampInProgress && (_rampTime == 0uL) ) ||
                   ( (uint32_t)HamJet::RTE::Math::Abs( (int64_t)_target - targetSP ) >= _targetChangeRestartThreshold ) ) )
            {
                // Either we weren't previously ramping and we should be (and we CAN be),
                // OR the target has moved too far since the start and we need to ramp to the new target...
                value = Start( currentPV, targetSP );
            }
            else if ( _rampTime != 0uL )
            {
                // Don't need to start a new Ramp - continue with an existing one...
                if ( _rampInProgress && !_pvHasFollowedUp )
                {
                    if ( IsInRange( currentPV ) &&
                         ( _isRampingUp ? ( currentPV >= (_initial + (T)_pvFollowUpChangeThreshold) )
                                        : ( currentPV <= (_initial - (T)_pvFollowUpChangeThreshold) ) ) )
                    {
                        _pvHasFollowedUp = true;
                    }
                    else if ( 0uL != _tick1Delta )
                    {
                        // We are HOLDING! Artificially adjust the Ramp start time...
                        uint32_t timeDelta = HamJet::RTE::Timing::SystemTick::GetTickCount() - _tick0;
                        _tick0 = _tick0 + timeDelta - _tick1Delta;
                    }
                    else
                    {
                        // Nothing to do - keep ramping and looking for the Ramp to pass the Follow-Up Threshold...
                    }
                }
                value = RampValue();
                if ( !_pvHasFollowedUp && ( 0uL == _tick1Delta ) )
                {
                    // Value must go BEYOND `_HoldPointFollowUpThresholdFactor` times the Follow-Up Threshold for us to determine that we
                    // have moved by at least the Threshold...
                    // See #8222 (http://hamctl/trac/ticket/8222).
                    if ( ( _isRampingUp && ( value > (_initial + (T)(_pvFollowUpChangeThreshold * _HoldPointFollowUpThresholdFactor)) ) ) ||
                        ( !_isRampingUp && ( value < (_initial - (T)(_pvFollowUpChangeThreshold * _HoldPointFollowUpThresholdFactor)) ) ) )
                    {
                        // Record the time from start that this happened at - we will use this to adjust the recorded Ramp start time
                        // (and effectively make time go backwards) to achieve our "Hold"..
                        _tick1Delta = HamJet::RTE::Timing::SystemTick::GetTickCount() - _tick0;
                    }
                }
            }
            else
            {
                // Existing Ramp has completed OR we can't start a new one due to bung values.
                // Leave value as 'targetSP' and store it in `_target` for use by Value().
                _target = value;
            }
        }
        else
        {
            // No Ramp - leave value unchanged as 'targetSP', and store it in `_target` for use by Value().
            _target = value;
            CancelRamping();
        }
        return value;
    }

    template<typename T>
    T Rampable<T>::RampValue()
    {
        _rampInProgress = true;

        T value = _target;
        if ( _rampTime == 0uL )
        {
            // We reached our Target already...
        }
        else if ( uint32_t timeDelta = HamJet::RTE::Timing::SystemTick::GetTickCount() - _tick0;
                  timeDelta >= _rampTime )
        {
            // Ramp has finished normally
            _rampTime = 0uL;
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace && !HamJet::RTE::Diagnostics::Debug::TestMode,
                                                          "%p->%s: ->%d Done!", this, __FUNCTION__, value );
            // We have reached our Target...
        }
        else
        {
            // Otherwise interpolate and calculate ramped value
            int64_t delta = (int64_t)_target - _initial;
            delta = delta * timeDelta / _rampTime;
            value = _initial + (T)( delta );
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace && !HamJet::RTE::Diagnostics::Debug::TestMode,
                                                          "%p->%s: Ramping->%d...", this, __FUNCTION__, value );
        }
        return value;
    }
}
