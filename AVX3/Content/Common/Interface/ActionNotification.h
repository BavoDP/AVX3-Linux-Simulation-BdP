/// Helper classes for action notifications
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    // Note: We could choose to save ~8.5K of code size using RCWARM_NOINLINE here,
    // particularly on all of the Activate, Supersede, and Notify functions.
    // Given that we want prioritize execution speed over code size in the VCU,
    // and we still have a lot of flash free, we have chosen not to do this for now.
    //
    // CRTP: Depends on the inheriting class passing its own type as `T`,
    // so that this Base can access `IsActive()` via casting to the derived `T`
    template <typename T>
    class BaseActionNotification
    {
    public:
        static const uint32_t SupercededActiveTime = 2000;

        BaseActionNotification() : _state{} {}

        bool Activate( uint32_t timeout )
        {
            if ( !IsDisabled() )
            {
                _state.IsSuperseded = false;
                Timer.Start( timeout );
                // Actions are always retriggered on Activate, until the first Notify
                _state.IsRetriggered = true;
            }

            return DerivedIsActive();
        }

        void Supersede()
        {
            if ( DerivedIsActive() && !IsSuperseded() )
            {
                _state.IsSuperseded = true;
                Timer.Start( SupercededActiveTime );
            }
        }

        bool IsSuperseded() const
        {
            return _state.IsSuperseded;
        }

        /// Prevents this Action from being Activated again
        ///
        /// NOTE: Allows currently Activated Actions to expire,
        ///       it only prevents new Activations.
        ///
        void Disable()
        {
            _state.IsDisabled = true;
        }

        bool IsDisabled() const
        {
            return _state.IsDisabled;
        }

        void Notify( bool& isActive, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
        {
            isAckRequired = false;
            isActive = DerivedIsActive();
            if ( isActive )
            {
                hasRetriggered = _state.IsRetriggered;
                isSuperseded = IsSuperseded();
            }
            else
            {
                _state.IsSuperseded = false;
            }
            _state.IsRetriggered = false;
        }

        HamJet::RTE::Timing::ExpiryTimer Timer;

    protected:

        struct StateFlags
        {
        public:
            bool IsRetriggered;
            bool IsSuperseded;
            bool IsDisabled;
        } _state;

    private:
        bool DerivedIsActive() const
        {
            return static_cast<const T&>( *this ).IsActive();
        }
    };

    class ActionNotification : public BaseActionNotification<ActionNotification>
    {
    public:
        ActionNotification() = default;

        bool IsActive() const
        {
            return Timer.IsRunning() && !Timer.IsExpired();
        }
    };

    class DelayedActionNotification : public BaseActionNotification<DelayedActionNotification>
    {
    public:
        DelayedActionNotification() = default;

        bool Activate( uint32_t timeout, uint32_t delay )
        {
            if ( BaseActionNotification<DelayedActionNotification>::Activate( timeout + delay ) )
            {
                DelayTimer.Start( delay );
            }

            return IsActive();
        }

        bool IsActive() const
        {
            return ( !DelayTimer.IsActive() ) && Timer.IsActive();
        }

        void Supersede()
        {
            DelayTimer.Stop();
            if ( IsActive() && !IsSuperseded() )
            {
                _state.IsSuperseded = true;
                Timer.Start( SupercededActiveTime );
            }
            else
            {
                Timer.Stop();
            }
        }

        /// Either active and not superseded now, or waiting to start
        bool IsScheduled()
        {
            return ( DelayTimer.IsRunning() || ( IsActive() && !IsSuperseded() ) );
        }

        HamJet::RTE::Timing::ExpiryTimer DelayTimer;
    };
}
