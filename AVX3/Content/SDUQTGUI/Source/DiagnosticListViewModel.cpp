/// The ViewModel for DiagnosticList
///

#include "DiagnosticListViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

DiagnosticListViewModel::DiagnosticListViewModel()
    :
    CollectionViewModel( "diagnostic_list" ),
    _title( "" ),
    _currentPageIndex( 0 ),
    _pageCount( 0 )
{
    for ( int32_t i = 0; i < _MaxItems; i++ )
    {
        _labelList.append( "" );
        _valueList.append( "" );
    }
}

IPCResult DiagnosticListViewModel::Populate( int32_t argc, char *argv[] )
{
    CollectionViewModel::Populate( argc, argv );

    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    int32_t index;
    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "title" ) == 0 )
    {
        result = PopulateQString( _title, value, changed );
        if ( changed )
        {
            emit titleChanged();
        }
    }
    else if ( ( sscanf( attrib, "label_%d", &index ) == 1 ) && index >= 0 && index < _MaxItems )
    {
        result = PopulateQString( _labelList[index], value, changed );
        if ( changed )
        {
            emit labelListChanged();
        }
    }
    else if ( ( sscanf( attrib, "value_%d", &index ) == 1 ) && index >= 0 && index < _MaxItems )
    {
        result = PopulateQString( _valueList[index], value, changed );
        if ( changed )
        {
            emit valueListChanged();
        }
    }
    else if ( strcmp( attrib, "current_page" ) == 0 )
    {
        result = PopulateInt( _currentPageIndex, value, changed );
        if ( changed )
        {
            emit currentPageIndexChanged();
        }
    }
    else if ( strcmp( attrib, "page_count" ) == 0 )
    {
        result = PopulateInt( _pageCount, value, changed );
        if ( changed )
        {
            emit pageCountChanged();
        }
    }
    else
    {
    }

    return result;
}
