/// Class that models the Softkey Area in the GUI.
///
/// This contains icons for the current demand and feedback state of fitted gearboxes,
/// and an icon for the function of each soft button depending on GUI state.
///

// Includes
#include "SoftkeyViewModel.h"

// Class Implementation

using namespace AVX3;

SoftkeyViewModel::SoftkeyViewModel() :
    _softkeys
    {
        SoftkeyGUIAttributes { _name, "a_", static_cast<uint32_t>( SoftkeyState::NotFitted ) },
        SoftkeyGUIAttributes { _name, "b_", static_cast<uint32_t>( SoftkeyState::NotFitted ) },
        SoftkeyGUIAttributes { _name, "c_", static_cast<uint32_t>( SoftkeyState::NotFitted ) },
        SoftkeyGUIAttributes { _name, "d_", static_cast<uint32_t>( SoftkeyState::NotFitted ) }
    },
    _highlighted( _name, "highlighted_", false ),
    _shaftBrakeStatus( _name, "shaftBrakeStatus_",  ShaftBrakeStatus::NotFitted )
{
}

void SoftkeyViewModel::Refresh()
{
    for ( auto& attr : _softkeys )
    {
        attr.NotifyChanged();
    }
    _highlighted.NotifyChanged();
    _shaftBrakeStatus.NotifyChanged();
}

bool SoftkeyViewModel::SetSoftkey( uint32_t softkeyIndex, SoftkeyLabelState displayState, bool highlighted, ShaftBrakeStatus shaftBrakeStatus )
{
    if ( softkeyIndex >= SoftkeyCount )
    {
        // Invalid value
        _DEBUG_ASSERT_( false );
        return false;
    }

    bool anySoftkeyChanged = false;
    for ( uint32_t labelIndex = 0; labelIndex < displayState.Capacity(); labelIndex++ )
    {
        anySoftkeyChanged |= _softkeys[labelIndex].SetValue( softkeyIndex,
                                                             static_cast<uint32_t>( displayState[labelIndex] ) );
    }
    bool changedHighlighted = _highlighted.SetValue( softkeyIndex, highlighted );
    bool shaftBrakeStatusChanged = _shaftBrakeStatus.SetValue(softkeyIndex, shaftBrakeStatus );

    return anySoftkeyChanged || changedHighlighted || shaftBrakeStatusChanged;
}