/// State machine for a single button receiver
/// Needs to be driven by ButtonState inputs.
/// Returns events depending on current and past inputs.
///
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"

// Defines

// Types
namespace AVX3
{
    /// A ruleset to generate a ButtonEvent result, based on a ButtonState
    class ButtonStateEventGenerator
    {
    public:
        // In: HJTypes::Button State
        using Button = HamJet::Types::HJTypes::ButtonState;
        // Out: HJTypes::Button Event
        using Event = HamJet::Types::HJTypes::ButtonEvent;

        // Default values for generic code using this Event Generator:
        static constexpr Button UnknownState = HamJet::Types::HJTypes::ButtonState::IsUnknown;
        static constexpr Event NoEvent = Event::None;

        // Basic "Up or Down" decisions for Button State:
        static bool IsActuated( Button state )
        {
            return ( state == HamJet::Types::HJTypes::ButtonState::IsPressed ) ||
                   ( state == HamJet::Types::HJTypes::ButtonState::IsHeld );
        }
        static bool IsUp( Button state ) { return ( state == HamJet::Types::HJTypes::ButtonState::IsUp ); }

        // Core logic for generating events from buttons:
        static Event DetermineEvent( Button state, Button priorState );
    };

    /// A ruleset to generate a boolean button press result, based on a Discrete
    class DiscreteButtonEventGenerator
    {
    public:
        // In: HJTypes::Discrete
        using Button = HamJet::Types::HJTypes::Discrete;
        // Out: bool
        using Event = bool;

        // Default values for generic code using this Event Generator:
        static constexpr Button UnknownState = HamJet::Types::HJTypes::Discrete::Error;
        static constexpr Event NoEvent = false;

        // Basic "Up or Down" decisions for Discrete:
        static bool IsActuated( Button state ) { return ( state == HamJet::Types::HJTypes::Discrete::On ); }
        static bool IsUp( Button state ) { return ( state == HamJet::Types::HJTypes::Discrete::Off ); }

        // Core logic for generating events from buttons:
        // As the State cannot be Held or Stuck, it's as simple as detecting the edge where the Button is released.
        static Event DetermineEvent( Button state, Button priorState )
        {
            return IsActuated( priorState ) && IsUp( state );
        }
    };

    /// A Button Receiver uses an Event Generator ruleset in combination with tracking the prior state of a single button,
    /// in order to generate events.
    template<typename EventGeneratorT>
    class GenericButtonReceiver
    {
    public:
        GenericButtonReceiver();

        typename EventGeneratorT::Event Update( typename EventGeneratorT::Button state );

        bool LastButtonStateIsUp() const;

    private:
        typename EventGeneratorT::Button _priorState;
    };

    /// A Button Receiver that uses the Button State Event Generator ruleset:
    using ButtonStateReceiver = GenericButtonReceiver<ButtonStateEventGenerator>;
    // A Button Receiver that uses the Discrete Button Event Generator ruleset:
    using DiscreteButtonReceiver = GenericButtonReceiver<DiscreteButtonEventGenerator>;

    /// A Lockable Button State Receiver behaves like a normal Button State Receiver, with an extra feature that it can be Locked.
    /// This should be used to handle buttons that may change functionality:
    /// We don't want to action events that started with one functionality and ended with another!
    /// If a Button does not change functionality, it does not need to be Lockable and can use another Button Receiver.
    /// Note that this is not generic: We don't currently have any Discrete Buttons that can change functionality.
    ///
    class LockableButtonStateReceiver
    {
    public:
        /// Create a ButtonReceiver, one is required for every button you want to handle
        ///
        LockableButtonStateReceiver();

        /// Update with the current state of the button (usually acquired over CAN)
        ///
        /// @param state        The current state of the button
        ///
        /// @return             The event that updating with the current state caused
        ///
        HamJet::Types::HJTypes::ButtonEvent Update( HamJet::Types::HJTypes::ButtonState state );

        /// Lock this ButtonReceiver so that it will not generate press (ShortPress, LongPress) events until
        /// it is unlocked by updating with an IsUp button state. It will only lock if the last state wasn't IsUp.
        ///
        void Lock();

    private:
        // Could use inheritance here to hide the Update function with our Locking version, but that would still leave the possibility
        // of the wrong (non-Locking) Update being called by a reference to base.
        // The possible solutions to this problem would be either making Update virtual (so that the correct function will be called),
        // at the cost of some extra memory for a vfptr, or using private inheritance to prevent accessing the base entirely.
        // Using composition here avoids that pitfall while not incurring the usual cost of writing extra forwarding functions,
        // in this case there is only one function that's actually needed (Update), and that's one we *want* to wrap.
        ButtonStateReceiver _receiver;
        bool _locked;
    };
}