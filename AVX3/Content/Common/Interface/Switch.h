/// Interface for inputs connected to Switches.
/// Provides debouncing, State determination, amd Change detection.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Utilities/ChangeDetection.h"


// Defines

// Types
namespace AVX3
{

// Forward declaration of indexing enumeration. Define this somewhere in your Node App
enum class SwitchID;

class Switch
{
public:
    /// Create a base Switch (it will get automagically added to the List of managed Switches)
    ///
    Switch() :
        _state( HamJet::Types::HJTypes::Discrete::NotFitted ),
        _stateChangeDetector(),
        _stateChanged( false )
    {
        _switches.Add( *this );
    }

    /// Get the current state of the Switch.
    ///
    HamJet::Types::HJTypes::Discrete State() const
    {
        return _state;
    }

    /// Get whether or not the current state of the Switch has changed from the last time we asked if it had changed.
    /// NOTE that this will clear the internal 'changed' flag - so regard it as a one-shot.
    ///
    bool HasStateChanged();

    /// Is the Switch in an Ok state (not Error)?
    ///
    bool IsOk() const
    {
        return ( _state != HamJet::Types::HJTypes::Discrete::Error );
    }


    /// Poll ALL existing Switches to update themselves.
    ///
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Access the designated Switch (if it exists). Id is expected to match the order in which Switches were created and added.
    /// If the Switch does not exist, `nullptr` will be returned.
    ///
    static Switch* Get( SwitchID id );

    /// Get the current state of the designated Switch (if it exists). Id is expected to match the order in which Switches were created and added.
    /// If the Switch does not exist, `Discrete::NotFitted` will be returned.
    ///
    static HamJet::Types::HJTypes::Discrete State( SwitchID id );

protected:
    HamJet::Types::HJTypes::Discrete _state;
    HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::Discrete> _stateChangeDetector;
    bool _stateChanged;

    /// Poll the Switch to read any hardware and update its internal state
    ///
    virtual void Poll() = 0;

    /// Update the internal state of the switch (and the change detection)
    ///
    void SetState( HamJet::Types::HJTypes::Discrete state );

    // Currently just a guess - Only users so far are HRIURemoteInterface and HRJUConsole which have 1 Switch each
    static constexpr uint_fast8_t _MaximumCapacity = 2;
    static HamJet::RTE::Collections::ReferenceVector<Switch, _MaximumCapacity> _switches;

};

}
// namespace AVX3
