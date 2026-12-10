/// The ViewModel for Collection.
///

#include "CollectionViewModel.h"
#include "IPCServer.h"
#include "Protocol.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

CollectionViewModel::CollectionViewModel( const char *pname ) :
    _count( 0 ),
    _cursor( 0 )
{
    IPCServer::RegisterViewModel( pname, this );
}

IPCResult CollectionViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "count" ) == 0 )
    {
        result = PopulateInt( _count, value, changed );
        if ( changed )
        {
            emit countChanged();
        }
    }
    else if ( strcmp( attrib, "cursor" ) == 0 )
    {
        result = PopulateInt( _cursor, value, changed );
        if ( changed )
        {
            emit cursorChanged();
        }
    }
    else
    {
        // Not handled
    }

    return result;
}
