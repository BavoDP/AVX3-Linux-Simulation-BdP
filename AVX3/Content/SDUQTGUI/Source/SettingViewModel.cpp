/// The ViewModel for an editable setting.
///
/// @file SettingViewModel.cpp
///

#include "SettingViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

SettingViewModel::SettingViewModel( const char* pname )
    : _state( SDUGUITypes::SettingState::NotSelected ),
    _selection( 0 )
{
    IPCServer::RegisterViewModel( pname, this );
}

IPCResult SettingViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "selection" ) == 0 )
    {
        result = PopulateInt( _selection, value, changed );
        if ( changed )
        {
            emit selectionChanged();
        }
    }
    else if ( strcmp( attrib, "state" ) == 0 )
    {
        result = PopulateEnum( _state, value, SDUGUITypes::SettingState::Count, changed );
        if ( changed )
        {
            emit stateChanged();
        }
    }
    else
    {
    }

    return result;
}
