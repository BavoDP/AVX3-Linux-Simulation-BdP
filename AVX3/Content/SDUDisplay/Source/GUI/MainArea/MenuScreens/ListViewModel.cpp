/// Class that models a list of selectable items in the GUI
///
/// @file   ListViewModel.cpp
/// @date   23/01/17
///

// Includes
#include "ListViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

BaseListViewModel::BaseListViewModel( const char* name, Mode mode, uint32_t itemCount, bool wrap, uint32_t maximumItemCount ) :
_titleText( name, "title_text", "-" ),
_itemCount( name, "n_items", itemCount ),
_cursor(name, "cursor", 0 ),
_Mode(mode),
_Wrap( wrap ),
_MaximumItemCount(maximumItemCount)
{
}

void BaseListViewModel::Refresh()
{
    // Condition the Init on the Mode: Don't try and drive things the GUI won't handle
    if ( _Mode == Mode::FullControl )
    {
        _titleText.NotifyChanged();
        _itemCount.NotifyChanged();
        _cursor.NotifyChanged();
    }
    else if ( _Mode == Mode::TitleFixed )
    {
        _itemCount.NotifyChanged();
        _cursor.NotifyChanged();
    }
    else if ( _Mode == Mode::CursorOnly )
    {
        _cursor.NotifyChanged();
    }
    else
    {
        _DEBUG_ASSERT_( false );
    }
}

bool AVX3::BaseListViewModel::IsEmpty()
{
    return _itemCount.Value() == 0;
}

bool BaseListViewModel::SetTitleText( const char* pvalue )
{
    if ( pvalue == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( _Mode != Mode::FullControl )
    {
        // Title text is only available in FullControl mode
        _DEBUG_ASSERT_( false );
        return false;
    }
    HamJet::RTE::Utilities::StringHelper::Format( _titleTextBuffer, MaximumTitleTextLength, "%s", pvalue );
    return _titleText.SetValue( _titleTextBuffer );
}

bool BaseListViewModel::SetItemCount( uint8_t value )
{
    if ( value > _MaximumItemCount )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( _Mode == Mode::CursorOnly )
    {
        // Item Count is not available in CursorOnly mode
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( value <= Cursor() )
    {
        // Trying to remove the currently selected item.
        // Move the cursor to the bottom
        if ( value == 0 )
        {
            SetCursor( 0 );
        }
        else
        {
            SetCursor( value - 1 );
        }
    }
    return _itemCount.SetValue( value );
}

uint8_t BaseListViewModel::Cursor()
{
    return _cursor.Value();
}

bool BaseListViewModel::SetCursor( uint8_t value )
{
    uint32_t activeItemCount = _itemCount.Value();
    // If activeItemCount is 0 the only valid value is 0
    if ( ( ( activeItemCount == 0 ) && ( value != 0 ) ) || ( value > activeItemCount ) )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    return _cursor.SetValue( value );
}

bool BaseListViewModel::CursorUp()
{
    uint32_t activeItemCount = _itemCount.Value();
    uint32_t current = _cursor.Value();
    if ( current == 0 )
    {
        if ( _Wrap )
        {
            // Wrap to bottom
            if ( activeItemCount > 1 )
            {
                return _cursor.SetValue( activeItemCount - 1 );
            }
            else
            {
                // Already at the bottom (0 or 1)
                return false;
            }
        }
        else
        {
            // Can't go up any more
            return false;
        }
    }
    return _cursor.SetValue( current - 1 );
}

bool BaseListViewModel::CursorDown()
{
    uint32_t activeItemCount = _itemCount.Value();
    uint32_t current = _cursor.Value();
    if ( ( activeItemCount == 0 ) ||
        ( current >= ( activeItemCount - 1 ) ) )
    {
        if ( _Wrap )
        {
            // Wrap to top
            return _cursor.SetValue( 0 );
        }
        else
        {
            // Can't go down any more
            return false;
        }
    }
    return _cursor.SetValue( current + 1 );
}
