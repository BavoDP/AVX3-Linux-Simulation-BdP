/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush for the BIU.
///
/// Consists of three AdjustableIndicators for D, N, B; PLUS an "Availability" AdjustableIndicator.
///

// Includes
#include "BackupGearboxLamp.h"
#include "BIUConsole.h"

using namespace HamJet::Types;
using namespace HamJet::Protocols;


namespace AVX3
{
    // Local data
    uint8_t BackupGearboxLamp::_coolDownTicks = 0;


    // Class Implementation

    void BackupGearboxLamp::Handle( const AVX3Protocol::GearboxIndication& message,
                                    ISO11783Protocol::Address sourceAddress )
    {
        // PENDING: we want to check that the sourceAddress belongs to a trusted Leader
        (void)sourceAddress;

        // Don't need to check for Operational - always show indication if we can see it (confirmed with Systems Team)
        if ( BIUConsole::NodeRecordExists() )
        {
            // Only change the lamp state if this message is for our area/control station
            if ( ( message.Area == BIUConsole::Context().Local.AreaIndex ) &&
                 ( message.ControlStation == BIUConsole::Context().Local.ControlStationIndex ) )
            {
                // Set the state of the gearbox input availability indicator
                if ( message.GearboxInputAvailability )
                {
                    _buttonState = LampState::Active;
                }
                else
                {
                    _buttonState = LampState::Inactive;
                }
            }

            UpdateIndication( message.Gearbox, message.GearboxDemand );

            // We can safely set this whether or not any of our lamps are flashing
            _flashTicks = (uint8_t)( 4 * ( _FlashPeriod / _TickPeriod ) );

            // Reset the cool-down ticks
            static_assert( ( _CoolDownPeriod / _TickPeriod ) <= UINT8_MAX, "Size of BackupGearboxLamp::_coolDownTicks is too small." );
            _coolDownTicks = (uint8_t)( _CoolDownPeriod / _TickPeriod );
        }
        else
        {
            // No Node Record: Don't light up anything
        }
    }


    void BackupGearboxLamp::Tick()
    {
        if ( _coolDownTicks == 0 )
        {
            _driveState = LampState::Inactive;
            _neutralState = LampState::Inactive;
            _backflushState = LampState::Inactive;
            _buttonState = LampState::Inactive;
        }
        else
        {
            _coolDownTicks--;
        }
        // Tick the base class
        GearboxLamp::Tick();
    }

}
// namespace AVX3
