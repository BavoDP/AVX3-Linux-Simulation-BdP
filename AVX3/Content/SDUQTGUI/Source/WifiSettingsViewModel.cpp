/// The ViewModel for the Wifi Settimgs Screen
/// Also handles messages for the Wifi Indicator on the Main Area
///
/// @file WifiSettingsViewModel.cpp
///

#include "WifiSettingsViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

WifiSettingsViewModel::WifiSettingsViewModel()
    :
    _enableSetting( "wifi_enable" ),
    _wifiState( SDUGUITypes::WifiState::Disabled ),
    _essid( "-" ),
    _passkey( "-" )
{
    IPCServer::RegisterViewModel( "wifi", this);
}

IPCResult WifiSettingsViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "essid" ) == 0 )
    {
        result = PopulateQString( _essid, value, changed );
        if ( changed )
        {
            emit essidChanged();
        }
    }
    else if( strcmp( attrib, "passkey" ) == 0 )
    {
        result = PopulateQString( _passkey, value, changed );
        if ( changed )
        {
            emit passkeyChanged();
        }
    }
    else if( strcmp( attrib, "enable" ) == 0 )
    {
        result = PopulateEnum( _wifiState, value, SDUGUITypes::WifiState::Count, changed );
        if ( changed )
        {
            emit wifiStateChanged();
        }
    }
    else
    {
    }

    return result;
}
