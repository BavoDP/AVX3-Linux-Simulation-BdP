/// Class that models a generic notification in the GUI
///

// Includes
#include "AlertViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

const char* AlertViewModel::_name = "alert";

AlertViewModel::AlertViewModel( ) :
NotificationViewModel( _name, NotificationType::Alert ),
_icon1( _name, "icon_1", static_cast<uint32_t>( IconType::None ) ),
_icon1Text( _name, "icon_1_text", "" )
{
}

void AlertViewModel::Refresh()
{
    _icon1.NotifyChanged();
    _icon1Text.NotifyChanged();
    NotificationViewModel::Refresh();
}

bool AlertViewModel::SetIcon( Location location, IconType value )
{
    if ( location == Location::Single || location == Location::Top )
    {
        return NotificationViewModel::SetIcon( location, value );
    }
    else if ( location == Location::Bottom )
    {
        if ( LocationIsSupported( location ) == false )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
        else
        {
            return _icon1.SetValue( static_cast<uint32_t>( value ) );
        }
    }
    else
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
}

bool AlertViewModel::SetIconText( Location location, const char* value )
{
    if ( location == Location::Single || location == Location::Top )
    {
        return NotificationViewModel::SetIconText( location, value );
    }
    else if ( location == Location::Bottom )
    {
        if ( LocationIsSupported( location ) == false )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
        else
        {
            return _icon1Text.SetValue( value );
        }
    }
    else
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
}

bool AlertViewModel::SetAlarmCount( uint32_t count )
{
    return _alarmCount.SetValue( count );
}
