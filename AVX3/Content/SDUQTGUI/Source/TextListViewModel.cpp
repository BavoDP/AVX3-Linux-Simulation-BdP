/// The ViewModel for pages with text on them.
///
/// @file TextPageViewModel.cpp
///

#include "TextListViewModel.h"
#include "IPCServer.h"
#include "Protocol.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

TextListViewModel::TextListViewModel( const char *pname, SDUGUITypes::MenuBackground backgroundColour, QString title ) :
    _BackgroundColour( backgroundColour ),
    _title( title ),
    _textListCount( 0 ),
    _cursor( 0 ),
    _offset( 0 )
{
    for ( int32_t i = 0; i < _MaxTextItems; i++ )
    {
        _textList.append( "" );
    }

    IPCServer::RegisterViewModel( pname, this );
}

void TextListViewModel::SetTitle( QString &title )
{
    _title = title;
    emit titleChanged();
}

void TextListViewModel::SetTextItem( int32_t index, const QString &string )
{
    if ( index >= 0 && index < _MaxTextItems )
    {
        _textList[index] = string;
        emit textListChanged();
    }
}

void TextListViewModel::SetItemCount( int32_t count )
{
    if ( count < 0 )
    {
        _textListCount = 0;
    }
    else if ( count >_MaxTextItems )
    {
        _textListCount = _MaxTextItems;
    }
    else
    {
        _textListCount = count;
    }

    emit textListCountChanged();
}

IPCResult TextListViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    int32_t index;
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
    else if ( strcmp( attrib, "n_items" ) == 0 )
    {
        result = PopulateInt( _textListCount, value, changed );
        if ( changed )
        {
            emit textListCountChanged();
        }
    }
    else if ( strcmp( attrib, "cursor" ) == 0 )
    {
        result = PopulateInt( _cursor, value, changed );
        // PENDING: See if there is a better way to do this.
        // If one text page is loaded straight after another, the initial cursor position hasn't changed
        // so it just puts it at the start again...
        // emit the signal every time we get it to make it scroll
        if ( true )
        {
            emit cursorChanged();
        }
    }
    else if ( ( sscanf( attrib, "text_%d", &index ) == 1 ) && index >= 0 && index < _MaxTextItems )
    {
        result = PopulateQString( _textList[index], value, changed );
        if ( changed )
        {
            emit textListChanged();
        }
    }
    else
    {
        // Not handled
    }

    return result;
}
