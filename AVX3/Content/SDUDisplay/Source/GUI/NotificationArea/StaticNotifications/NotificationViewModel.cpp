/// Class that models a generic notification in the GUI
///

// Includes
#include "NotificationViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

NotificationViewModel::NotificationViewModel( const char* pname, NotificationViewModel::NotificationType type ) :
    _alarmCount( pname, "alarm_count", 0 ),
    _show( pname, "show", false ),
    _level( pname, "level", static_cast<uint32_t>( NotificationLevel::None ) ),
    _layout( pname, "layout", static_cast<uint32_t>( NotificationLayout::SingleText ) ),
    _titleText0( pname, "title_text_0", "" ),
    _titleText1( pname, "title_text_1", "" ),
    _icon0( pname, "icon_0", static_cast<uint32_t>( IconType::None ) ),
    _icon0Text( pname, "icon_0_text", "" ),
    _type( type )
{
}

void NotificationViewModel::Refresh()
{
    _alarmCount.NotifyChanged();
    _level.NotifyChanged();
    _layout.NotifyChanged();
    _titleText0.NotifyChanged();
    _titleText1.NotifyChanged();
    _icon0.NotifyChanged();
    _icon0Text.NotifyChanged();
    // Always refresh show last
    _show.NotifyChanged();
}

bool NotificationViewModel::SetShow( bool value )
{
    return _show.SetValue( value );
}

bool NotificationViewModel::SetLevel( NotificationViewModel::NotificationLevel value )
{
    return _level.SetValue( static_cast<uint32_t>( value ) );
}

bool NotificationViewModel::SetLayout( NotificationViewModel::NotificationLayout value )
{
    if ( LayoutIsSupported( value ) == false)
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        return _layout.SetValue( static_cast<uint32_t>( value ) );
    }
}

bool NotificationViewModel::SetTitleText( Location location, const char* value )
{
    if ( LocationIsSupported( location ) == false )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        if ( value == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }

        if ( location == Location::Single || location == Location::Top )
        {
            return _titleText0.SetValue( value );
        }
        else if ( location == Location::Bottom )
        {
            return _titleText1.SetValue( value );
        }
        else
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
    }
}

bool NotificationViewModel::SetIcon( Location location, IconType value )
{
    if ( LocationIsSupported( location ) == false )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        if ( location == Location::Bottom )
        {
            // This base implementation only supports Single and Top!
            _DEBUG_ASSERT_( false );
            return false;
        }
        else
        {
            return _icon0.SetValue( static_cast<uint32_t>( value ) );
        }
    }
}

bool NotificationViewModel::SetIconText( Location location, const char* value )
{
    if ( LocationIsSupported( location ) == false )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        if ( location == Location::Bottom )
        {
            // This base implementation only supports Single and Top!
            _DEBUG_ASSERT_( false );
            return false;
        }
        else
        {
            return _icon0Text.SetValue( value );
        }
    }
}

bool NotificationViewModel::LayoutIsSupported( NotificationLayout layout )
{
    switch ( layout )
    {
        case NotificationLayout::SingleText:
            return ( _type == NotificationType::Alert || _type == NotificationType::Info );
            break;
        case NotificationLayout::DoubleText:
            return ( _type == NotificationType::Alert || _type == NotificationType::Info );
            break;
        case NotificationLayout::TextAndIcon:
            return ( _type == NotificationType::Alert || _type == NotificationType::Info );
            break;
        case NotificationLayout::DoubleIcon:
            return ( _type == NotificationType::Alert );
            break;
        case NotificationLayout::TextAndDoubleIcon:
            return ( _type == NotificationType::Alert );
            break;
        case NotificationLayout::SingleIcon:
            return ( _type == NotificationType::Alert || _type == NotificationType::Info );
            break;
        case NotificationLayout::DoubleTextAndIcon:
            return ( _type == NotificationType::Alert );
            break;
        case NotificationLayout::Unknown:
        default:
            _DEBUG_ASSERT_( false );
            return false;
            break;
    }
}

bool NotificationViewModel::LocationIsSupported( Location location )
{
    auto layout = static_cast<NotificationLayout>( _layout.Value() );
    switch ( layout )
    {
        case AVX3::NotificationViewModel::NotificationLayout::SingleText:
            return ( location == Location::Single );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::DoubleText:
            return ( location == Location::Top || location == Location::Bottom );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::TextAndIcon:
            return ( location == Location::Single );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::DoubleIcon:
                return ( location == Location::Top || location == Location::Bottom );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::TextAndDoubleIcon:
            return ( location == Location::Top || location == Location::Bottom );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::SingleIcon:
            return ( location == Location::Single );
            break;
        case AVX3::NotificationViewModel::NotificationLayout::DoubleTextAndIcon:
            return ( location == Location::Top || location == Location::Bottom || location == Location::Single );
            break;
        default:
            _DEBUG_ASSERT_( false );
            return false;
            break;
    }
}
