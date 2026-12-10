/// Class that models a generic dropdown attribute in the GUI
/// Note that with a generic dropdown you can move the selection up and down,
/// but you cannot set or get the currently selected item.
/// This is deliberate: for the values to mean anything Selected and SetSelected must be implemented with an enum type
/// that corresponds to an element in the GUI. They may call the protected templated functions to avoid
/// re-implementing the code.
///
/// @file   DropdownViewModel.cpp
/// @date   27/09/16
///

// Includes
#include "DropdownViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

DropdownViewModel::DropdownViewModel( const char* name, uint32_t itemCount, bool wrap ) :
_state( name, "state", static_cast<uint32_t>(DropdownState::NotSelected) ),
_selection( name, "selection", 0 ),
_itemCount( itemCount ),
_wrap(wrap)
{
}

void DropdownViewModel::Refresh()
{
    _state.NotifyChanged();
    _selection.NotifyChanged();
}

DropdownViewModel::DropdownState DropdownViewModel::State()
{
    return static_cast<DropdownState>(_state.Value());
}

bool DropdownViewModel::SetState( DropdownState value )
{
    return _state.SetValue( static_cast<uint32_t>(value) );
}

bool DropdownViewModel::SelectionUp()
{
    uint32_t current = _selection.Value();
    if ( current == 0 )
    {
        if ( _wrap )
        {
            // Wrap to bottom
            return _selection.SetValue( _itemCount - 1 );
        }
        else
        {
            // Can't go up any more
            return false;
        }
    }
    return _selection.SetValue( current - 1 );
}

bool DropdownViewModel::SelectionDown()
{
    uint32_t current = _selection.Value();
    if ( current >= ( _itemCount - 1 ) )
    {
        if ( _wrap )
        {
            // Wrap to top
            return _selection.SetValue( 0 );
        }
        else
        {
            // Can't go down any more
            return false;
        }
    }
    return _selection.SetValue( current + 1 );
}

