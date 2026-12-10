/// Implementation for Button Receiver Event Generator Rulesets, and Lockable Button Receiver functions
///
///

#include "ButtonReceiver.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;

ButtonStateEventGenerator::Event ButtonStateEventGenerator::DetermineEvent( ButtonStateEventGenerator::Button state,
                                                                            ButtonStateEventGenerator::Button priorState )
{
    ButtonEvent eventToFire = ButtonEvent::None;
    if ( state != priorState )
    {
        if ( state == ButtonState::IsUp )
        {
            // On release events
            if ( priorState == ButtonState::IsPressed )
            {
                eventToFire = ButtonEvent::ShortPress;
            }
            else if ( priorState == ButtonState::IsHeld )
            {
                eventToFire = ButtonEvent::LongPress;
            }
            else if ( priorState == ButtonState::IsStuck )
            {
                // Regardless of locking, always generate an Unstuck event if appropriate
                eventToFire = ButtonEvent::Unstuck;
            }
            else if ( priorState == ButtonState::IsUnknown || priorState == ButtonState::IsNotFitted )
            {
                // No event to fire
            }
            else
            {
                // Unhandled state
                _DEBUG_ASSERT_( false );
            }
        }
        else
        {
            // Other events:
            switch ( state )
            {
                case ButtonState::IsPressed:
                    eventToFire = ButtonEvent::Pressed;
                    break;
                case ButtonState::IsHeld:
                    eventToFire = ButtonEvent::Held;
                    break;
                case ButtonState::IsStuck:
                    eventToFire = ButtonEvent::Stuck;
                    break;
                case ButtonState::IsNotFitted:
                    eventToFire = ButtonEvent::Invalid;
                    break;
                case ButtonState::IsUp:
                case ButtonState::IsUnknown:
                default:
                    eventToFire = ButtonEvent::None;
                    break;
            }
        }
    }
    return eventToFire;
}

namespace AVX3
{
    template<typename EventGeneratorT>
    GenericButtonReceiver<EventGeneratorT>::GenericButtonReceiver() :
        // Start assuming the button is released
        _priorState( EventGeneratorT::UnknownState )
    {}

    template<typename EventGeneratorT>
    typename EventGeneratorT::Event GenericButtonReceiver<EventGeneratorT>::Update( typename EventGeneratorT::Button state )
    {
        const auto generatedEvent = EventGeneratorT::DetermineEvent( state, _priorState );
        _priorState = state;
        return generatedEvent;
    }

    template<typename EventGeneratorT>
    bool GenericButtonReceiver<EventGeneratorT>::LastButtonStateIsUp() const
    {
        return EventGeneratorT::IsUp( _priorState );
    }

    // There are currently only two implementations.
    // To keep the source in the .cpp, we can explicitly instantiate the implementations we need:
    template class GenericButtonReceiver<ButtonStateEventGenerator>;
    template class GenericButtonReceiver<DiscreteButtonEventGenerator>;

}

LockableButtonStateReceiver::LockableButtonStateReceiver() :
    _locked{ false }

{
    // Starts out unlocked. This means if a button is being held down at startup, the release will count as a press.
}

ButtonEvent LockableButtonStateReceiver::Update(ButtonState state)
{
    ButtonEvent eventToFire = _receiver.Update( state );
    // Mask ShortPress and LongPress (but not Unstuck) events when Locked
    if ( ( ( eventToFire == ButtonEvent::ShortPress ) ||
           ( eventToFire == ButtonEvent::LongPress ) ) && _locked )
    {
        eventToFire = ButtonEvent::None;
    }

    // We unlock when we see IsUp, no matter what the prior state
    if ( state == ButtonState::IsUp )
    {
        _locked = false;
    }
    return eventToFire;
}

void LockableButtonStateReceiver::Lock()
{
    if ( !_receiver.LastButtonStateIsUp() )
    {
        _locked = true;
    }
    else
    {
        // Don't lock, the button is already up
    }
}
