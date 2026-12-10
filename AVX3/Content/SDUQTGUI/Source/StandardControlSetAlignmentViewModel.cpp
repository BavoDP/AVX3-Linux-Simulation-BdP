/// A specialisation of the StandardControlSetViewModel
/// It has the same fields but the meanings are Alignment rather than positional values.
/// It also controls the display mode for the overall screen depending on what needs alignment.
///

#include "StandardControlSetAlignmentViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

StandardControlSetAlignmentViewModel::StandardControlSetAlignmentViewModel()
    :
    _mode( SDUGUITypes::AlignmentMode::Normal ),
    _text0( "" ),
    _text1( "" )
{
    IPCServer::RegisterViewModel( "align", this );
}

IPCResult StandardControlSetAlignmentViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "mode" ) == 0 )
    {
        result = PopulateEnum( _mode, value, SDUGUITypes::AlignmentMode::Count, changed );
        if ( changed )
        {
            emit modeChanged();
        }
    }
    else if ( strcmp( attrib, "text_0" ) == 0 )
    {
        result = PopulateQString( _text0, value, changed );
        if ( changed )
        {
            emit text0Changed();
        }
    }
    else if ( strcmp( attrib, "text_1" ) == 0 )
    {
        result = PopulateQString( _text1, value, changed );
        if ( changed )
        {
            emit text1Changed();
        }
    }
    else if ( strcmp( attrib, "steering" ) == 0 )
    {
        result = PopulateEnum( _steering, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit steeringChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_0" ) == 0 )
    {
        result = PopulateEnum( _reverse0, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit reverse0Changed();
        }
    }
    else if ( strcmp( attrib, "reverse_1" ) == 0 )
    {
        result = PopulateEnum( _reverse1, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit reverse1Changed();
        }
    }
    else if ( strcmp( attrib, "throttle_0" ) == 0 )
    {
        result = PopulateEnum( _throttle0, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit throttle0Changed();
        }
    }
    else if ( strcmp( attrib, "throttle_1" ) == 0 )
    {
        result = PopulateEnum( _throttle1, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit throttle1Changed();
        }
    }
    else if ( strcmp( attrib, "combined_0" ) == 0 )
    {
        result = PopulateEnum( _combined0, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit combined0Changed();
        }
    }
    else if ( strcmp( attrib, "combined_1" ) == 0 )
    {
        result = PopulateEnum( _combined1, value, SDUGUITypes::Alignment::Count, changed );
        if ( changed )
        {
            emit combined1Changed();
        }
    }
    else
    {
    }
    return result;
}
