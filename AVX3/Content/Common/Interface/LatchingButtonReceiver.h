/// A button receiver which will latch to a single button until it has
/// been released (or expired) at which point it will latch to the next button press.
///
/// Needs to be driven by ButtonState inputs.
/// Returns events depending on current and past inputs.
///

#pragma once

// Includes
#include "ButtonReceiver.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Compatibility.h"

// Defines

// Types
namespace AVX3
{

template<typename EventGeneratorT, typename LatchingIDT>
class GenericLatchingButtonReceiver
{
public:
    /// Create a ButtonReceiver, one is required for every button you want to handle
    ///
    GenericLatchingButtonReceiver() = default;

    /// Update with the current state of the button (usually acquired over CAN)
    ///
    /// @param state        The current state of the button
    /// @param id           Some unique identifier of the button input
    ///
    /// @return             The event that updating with the current state caused
    ///
    /// HLDM #988: Agreed to noinline this function.
    /// The implementation was previously never inlined as it was defined in the cpp, the only reason it is now eligible
    /// for inlining is because it has been changed to be a template that needs to be exposed in the header.
    /// Marking this as noinline therefore restores the prior, known OK inlining decision, and saves (at time of writing):
    ///     ~3.5K in VesselControlCommon (VCU, CCU)
    ///     ~1.2K in PCUBackupControl
    ///
    RCWARM_NOINLINE
    typename EventGeneratorT::Event Update( typename EventGeneratorT::Button state, const LatchingIDT& id )
    {
        bool buttonIsActuated = EventGeneratorT::IsActuated( state );

        auto eventToFire = EventGeneratorT::NoEvent;

        if ( IsLatched() )
        {
            // Check the latched is still worthy
            if ( MatchesLatched( id ) && !buttonIsActuated )
            {
                // Latched button no longer actioned
                eventToFire = EventGeneratorT::DetermineEvent( state, _latchedButtonState );

                Unlatch();
            }
            else if ( !MatchesLatched( id ) && ( ( HamJet::RTE::Timing::SystemTick::GetTickCount() - _latchedLastSeen ) > _ExpiryAge ) )
            {
                // Latched expired
                // Don't throw an event as we don't want a lost id to action a button
                Unlatch();
            }
            else
            {
                // Latched is fine, do nothing
            }
        }

        // Only consider to enter/update latched if button is actuated.
        if ( buttonIsActuated )
        {
            if ( !IsLatched() ||
                 MatchesLatched( id ) )
            {
                eventToFire = EventGeneratorT::DetermineEvent( state, _latchedButtonState );

                UpdateLatched( state, id );
            }
            else
            {
                // Already latched to another id, do nothing
            }
        }

        return eventToFire;
    }

    /// Unlatch the ButtonReceiver
    ///
    void Unlatch()
    {
        _latchedID = {};
        _latchedLastSeen = 0;
        _latchedButtonState = EventGeneratorT::UnknownState;
    }

    /// Returns whether the ButtonReceiver is latched
    /// that is, whether any button is currently being held down
    ///
    bool IsLatched() const
    {
        return _latchedButtonState != EventGeneratorT::UnknownState;
    }

private:
    // PENDING: Determine actual desired timeout
    static constexpr uint32_t _ExpiryAge = 2000;

    void UpdateLatched( typename EventGeneratorT::Button buttonState, const LatchingIDT& id )
    {
        _latchedButtonState = buttonState;
        _latchedID = id;
        _latchedLastSeen = HamJet::RTE::Timing::SystemTick::GetTickCount();
    }

    bool MatchesLatched( const LatchingIDT& id ) const
    {
        return IsLatched() && ( _latchedID == id );
    }

    typename EventGeneratorT::Button _latchedButtonState = EventGeneratorT::UnknownState;
    LatchingIDT _latchedID = {};
    uint32_t _latchedLastSeen = 0;
};

// It can be helpful to reduce memory usage and improve type safety to tailor the size of the ID type used for latching.
// It only needs to be big enough to uniquely identify the source of a Button.
// The only operations the ID type needs to support are:
// a default constructor, and
// `bool operator==(const LatchingIDT& other) const`
// which could mean using an integer ID or a custom structure, as required.
template<typename LatchingIDT>
using LatchingButtonStateReceiver = GenericLatchingButtonReceiver<ButtonStateEventGenerator, LatchingIDT>;

template<typename LatchingIDT>
using LatchingDiscreteButtonReceiver = GenericLatchingButtonReceiver<DiscreteButtonEventGenerator, LatchingIDT>;
}

// Global data

// Macros

// Functions
