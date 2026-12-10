/// TerminatorSetupManager.
///
/// Static class for controlling the TerminatorSetupTM.
/// This class exists as we can not make the TerminatorSetupSTM and BaseTerminatorSetupSTM
/// classes static due to virtual functions.
/// This class creates an instance of a TerminatorSetupSTM and provides static
/// functions to control the Terminator Setup Process.
///
///

// Includes
#include "TerminatorSetupManager.h"
#include "BackupAvailabilityLamp.h"
#include "BackupJetAxesLamp.h"

#include "OperatingConditionManager.h"
#include "CANTerminator.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
TerminatorSetupSTM TerminatorSetupManager::_terminatorSetupSTM;

Patterns::Function<void> TerminatorSetupManager::_jetAxisFlashingCallback( &TerminatorSetupManager::ToggleJetAxisCross );
Timing::Timer TerminatorSetupManager::_jetAxisFlashingTimer( _jetAxisFlashingCallback );

// Constant data

// Local Functions

// Class Implementation

void TerminatorSetupManager::Init( )
{
    // Start machine when Init is called!
    _terminatorSetupSTM.StartMachine();
}

void TerminatorSetupManager::HandleStateChanged(BaseTerminatorSetupSTM::State previous, BaseTerminatorSetupSTM::State current)
{
    (void)previous;
    switch ( current )
    {
    case BaseTerminatorSetupSTM::State::WaitingForTwoButtonsPressed:

        // Left + Right arrows. All other lights OFF.
        BackupAvailabilityLamp::SetIndicators( false, true, true, false, false );
        _jetAxisFlashingTimer.Stop();
        JetAxesLamp::SetIndicatorsOff();

        break;
    case BaseTerminatorSetupSTM::State::WaitingForThirdButtonPress:

        // Left + Right arrows and OnOff button. All other lights OFF.
        BackupAvailabilityLamp::SetIndicators( true, true, true, false, false );
        _jetAxisFlashingTimer.Stop();
        JetAxesLamp::SetIndicatorsOff();

        break;
    case BaseTerminatorSetupSTM::State::TerminatorOn:

        // Up + Down arrows and OnOff button.
        // Jet axis flashes at fast rate. All other lights OFF.
        BackupAvailabilityLamp::SetIndicators( true, false, false, true, true );
        // Let the timer finish the current cycle before changing the rate for a smoother transition.
        _jetAxisFlashingTimer.ContinuePeriodic( _FastRateFlashInterval );

        break;
    case BaseTerminatorSetupSTM::State::TerminatorOff:

        // Up + Down arrows and OnOff button.
        // Jet axis flashes at slow rate. All other lights OFF.
        BackupAvailabilityLamp::SetIndicators( true, false, false, true, true );
        // Let the timer finish the current cycle before changing the rate for a smoother transition.
        _jetAxisFlashingTimer.ContinuePeriodic( _SlowRateFlashInterval );

        break;
    default:

        // Turn off all lights!
        BackupAvailabilityLamp::SetIndicators( false, false, false, false, false );
        _jetAxisFlashingTimer.Stop();
        JetAxesLamp::SetIndicatorsOff();

        break;
    }
}

void TerminatorSetupManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                      OperatingConditionSTM::State previous,
                                                                      OperatingConditionSTM::State current )
{
    (void)psignallingSTM, previous, current;
    if ( OperatingConditionManager::IsOperational() )
    {
        _terminatorSetupSTM.Operational();
    }
    else
    {
        _terminatorSetupSTM.NotOperational();
    }
}

void TerminatorSetupManager::HandleSteeringButtonsPressed()
{
    _terminatorSetupSTM.TwoButtonsPressed();
}

void TerminatorSetupManager::HandleOnOffButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ( buttonEvent == ButtonEvent::ShortPress ) || ( buttonEvent == ButtonEvent::LongPress ) )
    {
        _terminatorSetupSTM.ThirdButtonPress();
    }
}

void TerminatorSetupManager::HandleReverseIncrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ( buttonEvent == ButtonEvent::ShortPress ) || ( buttonEvent == ButtonEvent::LongPress ) )
    {
        Discrete previousState = CANTerminator::IsSet();

        // Always sets the terminator
        CANTerminator::Set( Discrete::On );
        if ( previousState != CANTerminator::IsSet() )
        {
            _terminatorSetupSTM.TerminatorChanged();
        }
    }
}

void TerminatorSetupManager::HandleReverseDecrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ( buttonEvent == ButtonEvent::ShortPress ) || ( buttonEvent == ButtonEvent::LongPress ) )
    {
        Discrete previousState = CANTerminator::IsSet();

        // Always sets the terminator
        CANTerminator::Set( Discrete::Off );
        if ( previousState != CANTerminator::IsSet() )
        {
            _terminatorSetupSTM.TerminatorChanged();
        }
    }
}

void TerminatorSetupManager::ToggleJetAxisCross()
{
    static bool active = false;
    active = !active;
    if ( active )
    {
        JetAxesLamp::SetIndicatorsOn();
    }
    else
    {
        JetAxesLamp::SetIndicatorsOff();
    }
}