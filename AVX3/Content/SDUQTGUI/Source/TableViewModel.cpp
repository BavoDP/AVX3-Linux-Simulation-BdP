/// The ViewModel for pages with text on them.
///

#include "TableViewModel.h"
#include "IPCServer.h"
#include "Protocol.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

TableViewModel::TableViewModel( const char *pname ) :
    CollectionViewModel( pname )
{
    for ( int32_t i = 0; i < _MaximumColumnCount; i++ )
    {
        _row0.append( "" );
        _row1.append( "" );
    }

    IPCServer::RegisterViewModel( pname, this );
}

IPCResult TableViewModel::Populate( int32_t argc, char *argv[] )
{
    CollectionViewModel::Populate( argc, argv );

    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    int32_t index;
    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( ( sscanf( attrib, "row_0_text_%d", &index ) == 1 ) && index >= 0 && index < _MaximumColumnCount )
    {
        result = PopulateQString( _row0[index], value, changed );
        if ( changed )
        {
            emit row0Changed();
        }
    }
    else if ( ( sscanf( attrib, "row_1_text_%d", &index ) == 1 ) && index >= 0 && index < _MaximumColumnCount )
    {
        result = PopulateQString( _row1[index], value, changed );
        if ( changed )
        {
            emit row1Changed();
        }
    }
    else
    {
        // Not handled
    }

    return result;
}
