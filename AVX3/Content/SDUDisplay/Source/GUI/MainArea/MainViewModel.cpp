/// Class that models the screen to show in the Main View of the GUI
///

// Includes
#include "MainViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

MainViewModel::MainViewModel() :
_externalProgrammingIsInProgress( _pName, "inSupportExternalProgramming", static_cast<uint32_t>( 0 ) ),
_nightVisionModeIsEnabled(_pName, "inNightVision", false )
{
}

void MainViewModel::Refresh()
{
    _externalProgrammingIsInProgress.NotifyChanged();
    _nightVisionModeIsEnabled.NotifyChanged();
}

bool MainViewModel::SetExternalProgrammingIsInProgress( uint32_t value )
{
    return _externalProgrammingIsInProgress.SetValue( static_cast<uint32_t>( value ) );
}

bool MainViewModel::SetNightVisionModeIsEnabled( bool value )
{
    return _nightVisionModeIsEnabled.SetValue( value );
}
