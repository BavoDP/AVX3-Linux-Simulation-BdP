/// The ViewModel for Notifications
///
/// There are different kinds of notifications:
/// Alert Notifications, drawn in a box with a Warning/Alarm banner
/// Informational (confirmation and guidance) which have no banner.
///
/// For simplicity they all support the same basic layouts and attributes.
/// and unused attributes will just be ignored.
///

#include "NotificationViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

NotificationViewModel::NotificationViewModel( const char *pname, bool isAlert )
    :
    _IsAlert( isAlert ),
    _show( 0 ),
    _alarmCount( 0 ),
    _level( SDUGUITypes::NotificationLevel::None ),
    _layout( SDUGUITypes::NotificationLayout::None ),
    _icon0Text( "" ),
    _icon1Text( "" ),
    _titleText0( "" ),
    _titleText1( "" ),
    _icon0( SDUGUITypes::NotificationIcon::None ),
    _icon1( SDUGUITypes::NotificationIcon::None )
{
    IPCServer::RegisterViewModel( pname, this );
}

QUrl NotificationViewModel::GetIcon( SDUGUITypes::NotificationIcon icon )
{
    QUrl iconURL;

    switch ( icon )
    {
        case SDUGUITypes::NotificationIcon::Position:
            iconURL = "Position.svg";
            break;
        case SDUGUITypes::NotificationIcon::Jet:
            iconURL = "Jet.svg";
            break;
        case SDUGUITypes::NotificationIcon::AP:
            iconURL = "AP.svg";
            break;
        case SDUGUITypes::NotificationIcon::NotAP:
            iconURL = "APNot.svg";
            break;
        case SDUGUITypes::NotificationIcon::ThrottleShutdown:
            iconURL = "LowRPM.svg";
            break;
        case SDUGUITypes::NotificationIcon::Manual:
            iconURL = "Manual.svg";
            break;
        case SDUGUITypes::NotificationIcon::Helm:
            iconURL = "Wheel.svg";
            break;
        case SDUGUITypes::NotificationIcon::BoatWithPulse:
            iconURL = "BoatIconWithPulse.svg";
            break;
        case SDUGUITypes::NotificationIcon::BoatWithArrow:
            iconURL = "BoatIconWithArrow.svg";
            break;
        case SDUGUITypes::NotificationIcon::BoatWithAnchor:
            iconURL = "BoatIconWithAnchor.svg";
            break;
        case SDUGUITypes::NotificationIcon::GPSNoFix:
            iconURL = "GPSNoFix.svg";
            break;
        case SDUGUITypes::NotificationIcon::Anchor:
            iconURL = "Anchor.svg";
            break;
        case SDUGUITypes::NotificationIcon::Unlocked:
            iconURL = "LockOpen.svg";
            break;
        case SDUGUITypes::NotificationIcon::Locked:
            iconURL = "Lock.svg";
            break;
        case SDUGUITypes::NotificationIcon::Battery:
            iconURL = "BatteryIcon.svg";
            break;
        case SDUGUITypes::NotificationIcon::ElectricMachine:
            iconURL = "ElectricMachineIconHorizontal.svg";
            break;
        case SDUGUITypes::NotificationIcon::Inverter:
            iconURL = "Inverter.svg";
            break;
        case SDUGUITypes::NotificationIcon::DCDCConverter:
            iconURL = "DCDCConverter.svg";
            break;
       case SDUGUITypes::NotificationIcon::BoatWithForwardArrow:
            iconURL = "BoatIconWithForwardArrow.svg";
            break;
       case SDUGUITypes::NotificationIcon::JETfighter:
           iconURL = "JETfighter.svg";
           break;
       case SDUGUITypes::NotificationIcon::JETfighterDeactivated:
           iconURL = "JETfighterDeactivated.svg";
           break;
       case SDUGUITypes::NotificationIcon::Generator:
            iconURL = "Generator.svg";
           break;
       case SDUGUITypes::NotificationIcon::HouseLoad:
            iconURL = "HouseLoad.svg";
           break;
       case SDUGUITypes::NotificationIcon::ECS:
           iconURL = "ECS.svg";
           break;
       case SDUGUITypes::NotificationIcon::ShoreChargingController:
           iconURL = "ShoreChargingController.svg";
           break;
       case SDUGUITypes::NotificationIcon::ShoreChargingInlet:
           iconURL = "ShoreChargingInlet.svg";
           break;
       case SDUGUITypes::NotificationIcon::ShoreChargingSupply:
           iconURL = "ShoreChargingSupply.svg";
           break;
       case SDUGUITypes::NotificationIcon::BatteryStack:
           iconURL = "BatteryStackIcon.svg";
           break;
        default:
            iconURL = "Empty.svg";
            break;
    }
    return iconURL;
}

bool NotificationViewModel::UseFixedIconSize( SDUGUITypes::NotificationIcon icon )
{
    // Most pre-existing icons have a native size set, which has been designed to control how they are displayed.
    // However when taking icon svg directly off the Figma EHDU design, the icons are in general far too large.
    // Rather than spend time fiddling with scaling and window bounding to get the correct display,
    // we can let the view scale the icon to a consistent, correct size.
    // An upside of this approach is that even when the source icons have different aspect ratios, the placement of the icon text does not
    // move around for different icons.
    // Note this cannot be applied right now to the pre-existing icons, as even though they are svg, they aren't actually created to scale nicely.
    // So they end up looking really bad, in the absence of a re-drawn version.
    // PENDING: We anticipate using more of the EHDU icons for consistency with EHX Notifications, so this list will grow over time.
    return ( ( icon == SDUGUITypes::NotificationIcon::Battery ) ||
             ( icon == SDUGUITypes::NotificationIcon::BatteryStack ) ||
             ( icon == SDUGUITypes::NotificationIcon::ElectricMachine ) ||
             ( icon == SDUGUITypes::NotificationIcon::Inverter ) ||
             ( icon == SDUGUITypes::NotificationIcon::DCDCConverter ) ||
             ( icon == SDUGUITypes::NotificationIcon::Generator ) ||
             ( icon == SDUGUITypes::NotificationIcon::HouseLoad ) ||
             ( icon == SDUGUITypes::NotificationIcon::ECS ) ||
             ( icon == SDUGUITypes::NotificationIcon::ShoreChargingController ) ||
             ( icon == SDUGUITypes::NotificationIcon::ShoreChargingInlet ) ||
             ( icon == SDUGUITypes::NotificationIcon::ShoreChargingSupply ) );
}

IPCResult NotificationViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "title_text_0" ) == 0 )
    {
        result = PopulateQString( _titleText0, value, changed );
        if ( changed )
        {
            emit titleText0Changed();
        }
    }
    else if ( strcmp( attrib, "title_text_1" ) == 0 )
    {
        result = PopulateQString( _titleText1, value, changed );
        if ( changed )
        {
            emit titleText1Changed();
        }
    }
    else if ( strcmp( attrib, "icon_0_text" ) == 0 )
    {
        result = PopulateQString( _icon0Text, value, changed );
        if ( changed )
        {
            emit icon0TextChanged();
        }
    }
    else if ( strcmp( attrib, "icon_1_text" ) == 0 )
    {
        result = PopulateQString( _icon1Text, value, changed );
        if ( changed )
        {
            emit icon1TextChanged();
        }
    }
    else if ( strcmp( attrib, "icon_0" ) == 0 )
    {
        result = PopulateEnum( _icon0, value, SDUGUITypes::NotificationIcon::Count, changed );
        if ( changed )
        {
            emit icon0Changed();
            emit useFixedIconSize0Changed();
        }
    }
    else if ( strcmp( attrib, "icon_1" ) == 0 )
    {
        result = PopulateEnum( _icon1, value, SDUGUITypes::NotificationIcon::Count, changed );
        if ( changed )
        {
            emit icon1Changed();
            emit useFixedIconSize1Changed();
        }
    }
    else if ( strcmp( attrib, "layout" ) == 0 )
    {
        result = PopulateEnum( _layout, value, SDUGUITypes::NotificationLayout::Count, changed );
        if ( changed )
        {
            emit layoutChanged();
        }
    }
    else if ( strcmp( attrib, "level" ) == 0 )
    {
        result = PopulateEnum( _level, value, SDUGUITypes::NotificationLevel::Count, changed );
        if ( changed )
        {
            emit levelChanged();
        }
    }
    else if ( strcmp( attrib, "show" ) == 0 )
    {
        result = PopulateInt( _show, value, changed );
        if ( changed )
        {
            emit showChanged();
        }
    }
    else if ( strcmp( attrib, "alarm_count" ) == 0 )
    {
        result = PopulateInt( _alarmCount, value, changed );
        if ( changed )
        {
            emit alarmCountChanged();
        }
    }
    else
    {
    }
    return result;
}
