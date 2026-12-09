/// Class that models the View of a Lamp Test
///

// Includes
#include "LampTestViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

LampTestViewModel::LampTestViewModel() :
    _lampTestTime( "lamptest", "lampTestTime", 0 ),
    _lampTestInProgress( "lamptest", "lampTestInProgress", false ),
    _lampTestIsAvailable( "lamptest", "isAvailable", true )
{}

void LampTestViewModel::Refresh()
{
    _lampTestTime.NotifyChanged();
    _lampTestInProgress.NotifyChanged();
    _lampTestIsAvailable.NotifyChanged();
}

bool LampTestViewModel::SetLampTestTime( uint_fast8_t value )
{
    return _lampTestTime.SetValue( value );
}

uint_fast8_t LampTestViewModel::LampTestTime()
{
    return _lampTestTime.Value();
}

bool LampTestViewModel::SetLampTestInProgress( bool value )
{
    return _lampTestInProgress.SetValue( value );
}

bool LampTestViewModel::SetLampTestIsAvailable( bool value )
{
    return _lampTestIsAvailable.SetValue( value );
}
