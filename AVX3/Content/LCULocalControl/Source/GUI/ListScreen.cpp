/// Class to manage a List Screen
///
/// See: ListScreen.h for description
///
/// @file   ListScreen.cpp
/// @date   7/6/2019
///

// Includes
#include "ListScreen.h"
#include "HamRTime/Utilities/StringHelper.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Drivers;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation


ListScreen::ListScreen( const char* ptitle,
                        bool selectableItems,
                        uint32_t itemsPerScreen,
                        const RGBColour& backgroundColour ) :
    _ItemsPerScreen( itemsPerScreen ),
    _backgroundColour( backgroundColour ),
    _title( Widgets::White, ( ( Margin + ScrollbarWidth ) / 2 ), Margin, TextAnchor::TopLeft, TextFont::Bold36, ptitle ),
    _cursor( Widgets::White, backgroundColour, ( ListLeft - Margin ), ListTop, ( Screen::_ScreenWidth - 15 ), ItemPixelHeight ),
    _scrollbar( Widgets::White, Widgets::Grey, Margin, ListTop, ScrollbarWidth, ( Screen::_ScreenHeight - ListTop - Margin ), 0, 1, _ItemsPerScreen ),
    _selectableItems( selectableItems ),
    _itemOffset( 0 ),
    _cursorOffset( 0 )
{

}

void ListScreen::EnterFromTop()
{
    // Reset cursor to top of list
    _cursorOffset = 0;
    _itemOffset = 0;
}

void ListScreen::Draw( GraphicsDriver& graphicsDriver )
{
    Populate();
    UpdateViewWindow();

    // Draw Background
    graphicsDriver.DrawRectangle( _backgroundColour, 0, 0, ( Screen::_ScreenWidth - 1 ), ( Screen::_ScreenHeight - 1 ), 1 );

    // Draw Title
    _title.Draw( graphicsDriver );

    uint32_t itemCount = ItemCount();

    // Draw Cursor, if required
    if ( _selectableItems && itemCount > 0 )
    {
        _cursor.CursorIndex = _cursorOffset;
        _cursor.Draw( graphicsDriver );
    }

    // Draw List items
    for ( uint32_t item = 0; ( item < _ItemsPerScreen ) && ( ( _itemOffset + item ) < itemCount ); ++item )
    {
        DrawItem( graphicsDriver, item );
    }

    // Draw Scrollbar, if requried
    if ( itemCount > _ItemsPerScreen )
    {
        _scrollbar.Range = ( itemCount - _ItemsPerScreen );
        _scrollbar.Value = _itemOffset;
        _scrollbar.Draw( graphicsDriver );
    }
}

void ListScreen::UpdateViewWindow()
{
    uint32_t previousSelection = ( _itemOffset + _cursorOffset );
    uint32_t itemCount = ItemCount();

    if ( itemCount <= _ItemsPerScreen )
    {
        _itemOffset = 0;
    }
    else if ( ( _itemOffset + _ItemsPerScreen ) > itemCount )
    {
        // The number of items in the list has reduced,
        // and we were previously viewing the end of list.
        // Set the view port to the bottom of the list
        _itemOffset = ( itemCount - _ItemsPerScreen );
    }
    else
    {
        // Current _itemOffset is still good - leave as is
    }

    if ( _selectableItems )
    {
        _cursorOffset = ( previousSelection - _itemOffset );
    }
}

bool ListScreen::HandleNavUp()
{
    if ( _selectableItems )
    {
        if ( _cursorOffset > 0 )
        {
            --_cursorOffset;
        }
        else if ( _itemOffset > 0 )
        {
            --_itemOffset;
        }
        else
        {
            // We're at the top - we've run out of 'up'!
        }
    }
    else
    {
        if ( _itemOffset > 0 )
        {
            --_itemOffset;
        }
    }

    return true;
}


bool ListScreen::HandleNavDown()
{
    uint32_t itemCount = ItemCount();
    if ( _selectableItems )
    {
        if ( _cursorOffset < ( _ItemsPerScreen - 1 ) )
        {
            if ( _cursorOffset < ( itemCount - 1 ) )
            {
                ++_cursorOffset;
            }
        }
        else if ( ( _itemOffset + _ItemsPerScreen ) < itemCount )
        {
            ++_itemOffset;
        }
        else
        {
            // We're at the bottom - we've run out of 'down'!
        }
    }
    else
    {
        if ( ( _itemOffset + _ItemsPerScreen ) < itemCount )
        {
            ++_itemOffset;
        }
    }

    return true;
}

bool ListScreen::SelectedItem()
{
    return ( ( _itemOffset + _cursorOffset ) < ItemCount() );
}

uint32_t ListScreen::SelectedItemIndex()
{
    return ( _itemOffset + _cursorOffset );
}
