/// Class that models the view of a collection.
///

#include "CollectionViewModel.h"

using namespace AVX3;

CollectionViewModel::CollectionViewModel( const char* pname ) :
    _count( pname, "count", 0 ),
    _cursor( pname, "cursor", 0 )
{}

void CollectionViewModel::Refresh()
{
    _count.NotifyChanged();
    _cursor.NotifyChanged();
}

bool CollectionViewModel::SetCount( uint8_t value )
{
    if ( value > _MaximumColumnCount )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( value <= _cursor.Value() )
    {
        // Trying to remove the currently selected item.
        // Move the cursor to the top
        if ( value == 0 )
        {
            SetCursor( 0 );
        }
        else
        {
            SetCursor( value - 1 );
        }
    }
    return _count.SetValue( value );
}

bool CollectionViewModel::SetCursor( uint8_t value )
{
    uint32_t count = _count.Value();
    // If activeItemCount is 0 the only valid value is 0
    if ( ( ( count == 0 ) && ( value != 0 ) ) || ( value > count ) )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    return _cursor.SetValue( value );
}

bool CollectionViewModel::CursorUp()
{
    uint32_t current = _cursor.Value();
    if ( current == 0 )
    {
        // Can't go up any more
        return false;
    }
    return _cursor.SetValue( current - 1 );
}

bool CollectionViewModel::CursorDown()
{
    uint32_t count = _count.Value();
    uint32_t current = _cursor.Value();
    if ( ( count == 0 ) ||
        ( current >= ( count - 1 ) ) )
    {
        // Can't go down any more
        return false;
    }
    return _cursor.SetValue( current + 1 );
}
