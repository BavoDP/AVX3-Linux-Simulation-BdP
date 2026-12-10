#include "ConfirmationViewModel.h"

#include "IPCServer.h"
#include "Protocol.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

ConfirmationViewModel::ConfirmationViewModel( const char* pname ) :
    _title( "" )
{
    IPCServer::RegisterViewModel( pname, this );
}

IPCResult ConfirmationViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "title_text" ) == 0 )
    {
        result = PopulateQString( _title, value, changed );
        if ( changed )
        {
            emit titleChanged();
        }
    }
    else
    {
        // Not handled
    }

    return result;
}