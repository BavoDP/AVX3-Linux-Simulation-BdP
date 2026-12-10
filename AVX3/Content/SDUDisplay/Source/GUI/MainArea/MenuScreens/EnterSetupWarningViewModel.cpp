/// Class that models the Enter Setup Warning
///

// Includes
#include "EnterSetupWarningViewModel.h"

// Defines & Macros
using namespace AVX3;

// Class Implementation

EnterSetupWarningViewModel::EnterSetupWarningViewModel() :
    _supportOperationsAreInitialising( "setup_warning", "initialising", false ),
    _supportOperationsAreAvailable( "setup_warning", "available", false )
{}

void EnterSetupWarningViewModel::Refresh()
{
    _supportOperationsAreInitialising.NotifyChanged();
    _supportOperationsAreAvailable.NotifyChanged();
}

bool EnterSetupWarningViewModel::SetSupportOperationsAreInitialising( bool value )
{
    return _supportOperationsAreInitialising.SetValue( value );
}

bool EnterSetupWarningViewModel::SetSupportOperationsAreAvailable( bool value )
{
    return _supportOperationsAreAvailable.SetValue( value );
}