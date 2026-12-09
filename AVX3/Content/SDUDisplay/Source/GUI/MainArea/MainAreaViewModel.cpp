/// Class that models the screen to show in the Main Area of the GUI
///

// Includes
#include "MainAreaViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

MainAreaViewModel::MainAreaViewModel() :
_show( _pName, "show", static_cast<uint32_t>( Screen::HomeNotParticipating ) ),
_widescreen( _pName, "wide", false )
{
}

void MainAreaViewModel::Refresh()
{
    _show.NotifyChanged();
    _widescreen.NotifyChanged();
}

bool MainAreaViewModel::SetScreen( MainAreaViewModel::Screen value )
{
    return _show.SetValue( static_cast<uint32_t>( value ) );
}

bool MainAreaViewModel::SetWidescreen( bool value )
{
    return _widescreen.SetValue( value );
}
