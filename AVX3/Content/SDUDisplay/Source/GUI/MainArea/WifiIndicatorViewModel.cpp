/// Class that models the Wifi indicator in the GUI
///

// Includes
#include "WifiIndicatorViewModel.h"
#include "HamRTime/Utilities/StringHelper.h"
#include <stdio.h>

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

WifiIndicatorViewModel::WifiIndicatorViewModel() :
    _enable( _pName, "enable", static_cast<uint32_t>( EnabledState::DisabledGlobally ) ),
    _essid( _pName, "essid", "-" ),
    _passkey( _pName, "passkey", "-" )
{
    // No need to initialise the char buffers here
    // as they won't be used before they're set
}

void WifiIndicatorViewModel::Refresh()
{
    _enable.NotifyChanged();
    _essid.NotifyChanged();
    _passkey.NotifyChanged();
}

bool WifiIndicatorViewModel::SetEnabled( WifiIndicatorViewModel::EnabledState value )
{
    return _enable.SetValue( static_cast<uint32_t>( value ) );
}

bool WifiIndicatorViewModel::SetESSID( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _essidBuffer, MaximumESSIDLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _essid.SetValue( _essidBuffer );
    return _essid.NotifyChanged();
}

bool WifiIndicatorViewModel::SetPasskey( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _passkeyBuffer, MaximumPasskeyLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _passkey.SetValue( _passkeyBuffer );
    return _passkey.NotifyChanged();
}
