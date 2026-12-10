
#include "SelectionListViewModel.h"
#include "IPCServer.h"

#include <cstdio>

using namespace AVX3;
using namespace HamJet::Protocols::GUIProtocol;

SelectionListViewModel::SelectionListViewModel() :
    TextListViewModel( "selection_list", SDUGUITypes::MenuBackground::DarkBlue, "" ),
    _statusText(""),
    _pulseStatus(false),
    _showStatus(true)
{
    for ( int32_t i = 0; i < _MaxTextItems; i++ )
    {
        // All text items in the list are "enabled" by default.
        _textEnabled.append( true );
    }
}

HamJet::Protocols::GUIProtocol::IPCResult AVX3::SelectionListViewModel::Populate( int32_t argc, char* argv[] )
{
    IPCResult result = TextListViewModel::Populate( argc, argv );
    if ( result != IPCResult::Unknown )
    {
        // Attribute handled by TextListViewModel
        return result;
    }

    char n[] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    bool changed = false;
    int32_t index;

    if ( strcmp( attrib, "statusText" ) == 0 )
    {
        result = PopulateQString( _statusText, value, changed );
        if ( changed )
        {
            emit statusTextChanged();
        }
    }
    else if ( strcmp( attrib, "pulseStatus" ) == 0 )
    {
        result = PopulateBool( _pulseStatus, value, changed );
        if ( changed )
        {
            emit pulseStatusChanged();
        }
    }
    else if ( strcmp( attrib, "showStatus" ) == 0 )
    {
        result = PopulateBool( _showStatus, value, changed );
        if ( changed )
        {
            emit showStatusChanged();
        }
    }
    else if ( ( sscanf( attrib, "enabled_%d", &index ) == 1 ) && index >= 0 && index < _MaxTextItems )
    {
        result = PopulateBool( _textEnabled[ index ], value, changed );
        if ( changed )
        {
            emit textEnabledChanged();
        }
    }

    return result;
}
