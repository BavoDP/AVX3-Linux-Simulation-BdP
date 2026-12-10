/// Base class for Gearbox Demand State Machines.
///
/// Provides a common interface to both Manual and Automatic Gearbox Demand State Machines for use
/// by Gearbox Managers / Control Panels.
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"
#include "NMEA2000Protocol/Protocol.h"

#include "Utilities.h"


namespace AVX3
{
    class GenericGearboxDemandSTM
    {
    public:

        virtual ~GenericGearboxDemandSTM() = default;

        virtual HamJet::Types::HJTypes::GearboxState GearboxDemand() const = 0;

        virtual void CheckExpiry() = 0;

        virtual void ForceNotFitted() = 0;
        virtual void GearboxFitted() = 0;

        virtual void HandleGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive ) = 0;

        // Update from received Gearbox Feedback
        virtual void Update( HamJet::Types::HJTypes::GearboxState gearboxFeedbackState,
                             bool forceNeutral, bool allowForceUnknown ) = 0;

        // Update from received Gearbox Output
        virtual void Update( HamJet::Types::HJTypes::GearboxState gearboxOutputState,
                             bool propulsionLineNotUnderControl ) = 0;

        // Update from received Gearbox Demand
        virtual void Update( HamJet::Types::HJTypes::GearboxState gearboxDemandState ) = 0;

        // Command to a specific state
        virtual void Command( HamJet::Types::HJTypes::GearboxState gearboxCommandState,
                              HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) = 0;

        virtual bool AutoEngageEnabled() const
        {
            return false;
        }

        virtual void SetAutoEngage( bool engage, bool disableAutoEngage )
        {
            // Do nothing by default - not all state machines need to auto-engage
        }

        // For some Gearboxes (*cough* Automatic) the controller will pause between sensing a change in Demand from (a)D->N and
        // actually changing the physical output signals to trigger the transmission change.
        // This is to allow time for these Jets to return to zero throttle and zero (mid-point) Steering.
        // We want this separate to the 'Gear-Change Wait Time' so that it only affects *some* transitions and not all
        // (i.e. (a)D->N transitions when in Remote Control).
        virtual void SetDisengageDelayTime( HamJet::Types::HJTypes::TimeInterval delayTime )
        {
            // Do nothing by default - not all state machines need a disengage delay
        }

        /// Time between emitting the gear change demand and when the state machine will revert and cancel the gear change.
        /// Systems team preference is for this to be a single value across the entire vessel (even with different gearboxes across
        /// different PLine configurations) the idea being this value is set to the value required by the slowest gearbox ... and
        /// faster gearboxes will have the same timeout, but this will only be observed when there is some failure to change gear anyway.
        virtual void SetGearChangeWaitTime( HamJet::Types::HJTypes::TimeInterval waitTime )
        {
            static_assert( HamJet::Types::HJTypes::TimeInterval::Scale == 1000, "Assuming ms resolution for TimeInterval" );

            if ( waitTime != _waitTime )
            {
                // Limit to some kind of a sensible value... All cases can be escaped with a Button Press
                // in the case that the Gearbox does not follow up
                _waitTime = static_cast<uint32_t>( AVX3::Utilities::InRangeValueOrFallback( waitTime, { HamJet::Types::HJTypes::TimeInterval::Maximum } ) );
                if ( _waitForGearChangeTimer.IsActive() )
                {
                    // Re-start with the new time. In some cases, this may extend the timeout a little,
                    // but this should only happen during hybrid mode transitions, when things will take a little longer anyway...
                    _waitForGearChangeTimer.Start( _waitTime );
                }
            }
        }

        void SetLocation( HamJet::Types::HJTypes::PropulsionLineLocation location ) { _location = location; }
        HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }
        virtual void SetGearboxButtonAvailable( bool available ) { _gearboxButtonAvailable = available; }
        void SetBackflushAvailable( bool available ) { _backflushAvailable = available; }

    protected:
        // Protected constructor as this should only be constructed as part of a derived class - never as stand-alone
        GenericGearboxDemandSTM() :
            _location( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown ),
            _gearboxButtonAvailable( false ),
            _backflushAvailable( false ),
            // Default to 2 seconds if never set:
            _waitTime( 2000 )
        { };

        HamJet::Types::HJTypes::PropulsionLineLocation _location;
        bool _gearboxButtonAvailable;
        bool _backflushAvailable;

        /// Timer for tracking whether a gear change we demanded actually happened
        HamJet::RTE::Timing::ExpiryTimer _waitForGearChangeTimer;
        // NOTE: This could be a `uint16_t` or even a `TimeInterval` if we wanted to add anything more to this class.
        // But right now it makes no size difference to have it as a `uint32_t` - and that's what `ExpiryTimer`'s take...
        uint32_t _waitTime;
    };
}
// namespace AVX3