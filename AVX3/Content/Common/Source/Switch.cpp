/// Interface for inputs connected to Switches.
/// Provides debouncing, State determination, amd Change detection.
///

#include "Switch.h"


using namespace AVX3;
using namespace HamJet::Types::HJTypes;


HamJet::RTE::Collections::ReferenceVector<Switch, Switch::_MaximumCapacity> Switch::_switches;


bool Switch::HasStateChanged()
{
    bool result = _stateChanged;
    _stateChanged = false;
    return result;
}

void Switch::SetState( Discrete state )
{
    // NOTE that this will only ever SET the 'changed' Flag - it only gets cleared when someone calls 'HasStateChanged()'
    _stateChangeDetector.DetectChange( _stateChanged, state );
    _state = state;
}


void Switch::Tick()
{
    // Update the internal state of all the Switches
    for ( auto& iterator : _switches )
    {
        iterator.Item().Poll();
    }
}

Switch* Switch::Get( SwitchID id )
{
    return _switches.ItemIfExists( (uint32_t)id );
}

Discrete Switch::State( SwitchID id )
{
    if ( (uint32_t)id < _switches.Count() )
    {
        return Get( id )->State();
    }
    return Discrete::NotFitted;
}
