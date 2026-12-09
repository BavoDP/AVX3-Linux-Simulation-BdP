/// Static class to manage the Notification Area of the GUI. This Area is an overlay over the MainArea.
/// This controls what Notification is shown in the main area, and how it is populated.
///

// Includes
#include "NotificationAreaManager.h"
#include "DisplayNotificationManager.h"
#include "DynamicNotifications/AlignmentNotification.h"

#include "AVX3Types/Types.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;

// Types

// External Functions & Data

// Global data

// Local data
AlertViewModel NotificationAreaManager::_alertViewModel;
InformationViewModel NotificationAreaManager::_infoViewModel;

// Constant data

// Local Functions

// Class Implementation

void NotificationAreaManager::UpdateStaticNotifications()
{
    UpdateAlert();
    _alertViewModel.Refresh();
    UpdateInfo();
    _infoViewModel.Refresh();
}

void NotificationAreaManager::UpdateDynamicNotifications()
{
    const DisplayNotificationData* pnotification = DisplayNotificationManager::IndicatedNotification();
    if ( pnotification != nullptr )
    {
        HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode = DisplayNotificationManager::IndicatedNotificationSubCode();
        AlignmentNotification::SetSubCode( subCode );
    }

    AlignmentNotification::SetNotification( pnotification );
    AlignmentNotification::Refresh();
}

void NotificationAreaManager::UpdateAlert()
{
    bool notificationIsAlert = false;
    uint32_t alarmCount = DisplayNotificationManager::ScheduledAlarmCount();
    const DisplayNotificationData* pnotification = DisplayNotificationManager::IndicatedNotification();
    // Ignore Dynamic Notification Layouts
    if ( ( pnotification != nullptr ) && ( pnotification->Layout() != DisplayNotificationData::NotificationLayout::Dynamic ) )
    {
        NotificationData::NotificationLevel level = pnotification->Level();
        switch ( level )
        {
            case NotificationData::NotificationLevel::Warning:
                _alertViewModel.SetLevel( NotificationViewModel::NotificationLevel::AlertWarning );
                notificationIsAlert = true;
                break;
            case NotificationData::NotificationLevel::Alarm:
                _alertViewModel.SetLevel( NotificationViewModel::NotificationLevel::AlertAlarm );
                notificationIsAlert = true;
                break;
            case NotificationData::NotificationLevel::None:
            case NotificationData::NotificationLevel::Confirmation:
            case NotificationData::NotificationLevel::Guidance:
            default:
                notificationIsAlert = false;
                break;
        }
        if ( notificationIsAlert )
        {
            NotificationViewModel::NotificationLayout layout = TranslateLayout( pnotification->Layout() );
            _alertViewModel.SetLayout( layout );
            switch ( layout )
            {
                case NotificationViewModel::NotificationLayout::SingleText:
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Single, pnotification->Title() );
                    break;
                case NotificationViewModel::NotificationLayout::DoubleText:
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Top, pnotification->Title() );
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Bottom, pnotification->SecondTitle() );
                    break;
                case NotificationViewModel::NotificationLayout::TextAndIcon:
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Single, pnotification->Title() );
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Single, TranslateIcon( pnotification->Icon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Single, pnotification->IconText() );
                    break;
                case NotificationViewModel::NotificationLayout::DoubleIcon:
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Top, TranslateIcon( pnotification->Icon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Top, pnotification->IconText() );
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Bottom, TranslateIcon( pnotification->SecondIcon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Bottom, pnotification->SecondIconText() );
                    break;
                case NotificationViewModel::NotificationLayout::TextAndDoubleIcon:
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Top, pnotification->Title() );
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Top, TranslateIcon( pnotification->Icon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Top, pnotification->IconText() );
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Bottom, TranslateIcon( pnotification->SecondIcon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Bottom, pnotification->SecondIconText() );
                    break;
                case NotificationViewModel::NotificationLayout::SingleIcon:
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Single, TranslateIcon( pnotification->Icon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Single, pnotification->IconText() );
                    break;
                case NotificationViewModel::NotificationLayout::DoubleTextAndIcon:
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Top, pnotification->Title() );
                    _alertViewModel.SetTitleText( NotificationViewModel::Location::Bottom, pnotification->SecondTitle() );
                    _alertViewModel.SetIcon( NotificationViewModel::Location::Single, TranslateIcon( pnotification->Icon() ) );
                    _alertViewModel.SetIconText( NotificationViewModel::Location::Single, pnotification->IconText() );
                    break;
                default:
                    // Not supported by AlertViewModel
                    _DEBUG_ASSERT_( false );
                    break;
            }
        }
    }
    _alertViewModel.SetShow( notificationIsAlert );
    _alertViewModel.SetAlarmCount( alarmCount );
}

void NotificationAreaManager::UpdateInfo()
{
    bool notificationIsInfo = false;
    const DisplayNotificationData* pnotification = DisplayNotificationManager::IndicatedNotification();
    // Ignore Dynamic Notification Layouts
    if ( ( pnotification != nullptr ) && ( pnotification->Layout() != DisplayNotificationData::NotificationLayout::Dynamic ) )
    {
        NotificationData::NotificationLevel level = pnotification->Level();
        switch ( level )
        {
            case NotificationData::NotificationLevel::Confirmation:
                _infoViewModel.SetLevel( NotificationViewModel::NotificationLevel::InfoConfirmation );
                notificationIsInfo = true;
                break;
            case NotificationData::NotificationLevel::Guidance:
                // Note some Guidance Notifications are handled by Dynamic Notifications
                _infoViewModel.SetLevel( NotificationViewModel::NotificationLevel::InfoGuidance );
                notificationIsInfo = true;
                break;
            case NotificationData::NotificationLevel::None:
            case NotificationData::NotificationLevel::Warning:
            case NotificationData::NotificationLevel::Alarm:
            default:
                notificationIsInfo = false;
                break;
        }
        if ( notificationIsInfo )
        {
            NotificationViewModel::NotificationLayout layout = TranslateLayout( pnotification->Layout() );
            _infoViewModel.SetLayout( layout );
            switch ( layout )
            {
                case NotificationViewModel::NotificationLayout::SingleText:
                    _infoViewModel.SetTitleText( NotificationViewModel::Location::Single, pnotification->Title() );
                    break;
                case NotificationViewModel::NotificationLayout::DoubleText:
                    _infoViewModel.SetTitleText( NotificationViewModel::Location::Top, pnotification->Title() );
                    _infoViewModel.SetTitleText( NotificationViewModel::Location::Bottom, pnotification->SecondTitle() );
                    break;
                case NotificationViewModel::NotificationLayout::TextAndIcon:
                    _infoViewModel.SetTitleText( NotificationViewModel::Location::Single, pnotification->Title() );
                    _infoViewModel.SetIcon( NotificationViewModel::Location::Single, TranslateIcon( pnotification->Icon() ) );
                    _infoViewModel.SetIconText( NotificationViewModel::Location::Single, pnotification->IconText() );
                    break;
                case NotificationViewModel::NotificationLayout::SingleIcon:
                    _infoViewModel.SetIcon( NotificationViewModel::Location::Single, TranslateIcon( pnotification->Icon() ) );
                    _infoViewModel.SetIconText( NotificationViewModel::Location::Single, pnotification->IconText() );
                    break;
                case NotificationViewModel::NotificationLayout::Unknown:
                case NotificationViewModel::NotificationLayout::DoubleIcon:
                case NotificationViewModel::NotificationLayout::TextAndDoubleIcon:
                case NotificationViewModel::NotificationLayout::DoubleTextAndIcon:
                default:
                    // Not supported by InformationViewModel
                    _DEBUG_ASSERT_( false );
                    break;
        }
        }
    }
    _infoViewModel.SetShow( notificationIsInfo );
}

NotificationViewModel::NotificationLayout NotificationAreaManager::TranslateLayout( DisplayNotificationData::NotificationLayout layout )
{
    NotificationViewModel::NotificationLayout viewModelLayout;
    switch ( layout )
    {
        case DisplayNotificationData::NotificationLayout::SingleText:
            viewModelLayout = NotificationViewModel::NotificationLayout::SingleText;
            break;
        case DisplayNotificationData::NotificationLayout::DoubleText:
            viewModelLayout = NotificationViewModel::NotificationLayout::DoubleText;
            break;
        case DisplayNotificationData::NotificationLayout::TextAndIcon:
            viewModelLayout = NotificationViewModel::NotificationLayout::TextAndIcon;
            break;
        case DisplayNotificationData::NotificationLayout::DoubleIcon:
            viewModelLayout = NotificationViewModel::NotificationLayout::DoubleIcon;
            break;
        case DisplayNotificationData::NotificationLayout::TextAndDoubleIcon:
            viewModelLayout = NotificationViewModel::NotificationLayout::TextAndDoubleIcon;
            break;
        case DisplayNotificationData::NotificationLayout::SingleIcon:
            viewModelLayout = NotificationViewModel::NotificationLayout::SingleIcon;
            break;
        case DisplayNotificationData::NotificationLayout::DoubleTextAndIcon:
            viewModelLayout = NotificationViewModel::NotificationLayout::DoubleTextAndIcon;
            break;
        case DisplayNotificationData::NotificationLayout::Dynamic:
        default:
            // Set to Unknown
            viewModelLayout = NotificationViewModel::NotificationLayout::Unknown;
            break;
    }
    return viewModelLayout;
}

NotificationViewModel::IconType NotificationAreaManager::TranslateIcon( DisplayNotificationData::NotificationIcon icon )
{
    NotificationViewModel::IconType viewModelIcon;
    switch ( icon )
    {
        case DisplayNotificationData::NotificationIcon::Position:
            viewModelIcon = NotificationViewModel::IconType::Position;
            break;
        case DisplayNotificationData::NotificationIcon::Jet:
            viewModelIcon = NotificationViewModel::IconType::Jet;
            break;
        case DisplayNotificationData::NotificationIcon::AP:
            viewModelIcon = NotificationViewModel::IconType::AutopilotEngaged;
            break;
        case DisplayNotificationData::NotificationIcon::NotAP:
            viewModelIcon = NotificationViewModel::IconType::AutopilotDisengaged;
            break;
        case DisplayNotificationData::NotificationIcon::ThrottleShutdown:
            viewModelIcon = NotificationViewModel::IconType::ThrottleShutdown;
            break;
        case DisplayNotificationData::NotificationIcon::Manual:
            viewModelIcon = NotificationViewModel::IconType::Manual;
            break;
        case DisplayNotificationData::NotificationIcon::Helm:
            viewModelIcon = NotificationViewModel::IconType::Helm;
            break;
        case DisplayNotificationData::NotificationIcon::BoatWithPulse:
            viewModelIcon = NotificationViewModel::IconType::BoatWithPulse;
            break;
        case DisplayNotificationData::NotificationIcon::BoatWithArrow:
            viewModelIcon = NotificationViewModel::IconType::BoatWithArrow;
            break;
        case DisplayNotificationData::NotificationIcon::BoatWithAnchor:
            viewModelIcon = NotificationViewModel::IconType::BoatWithAnchor;
            break;
        case DisplayNotificationData::NotificationIcon::GPSNoFix:
            viewModelIcon = NotificationViewModel::IconType::GPSNoFix;
            break;
        case DisplayNotificationData::NotificationIcon::Anchor:
            viewModelIcon = NotificationViewModel::IconType::Anchor;
            break;
        case DisplayNotificationData::NotificationIcon::Unlocked:
            viewModelIcon = NotificationViewModel::IconType::Unlocked;
            break;
        case DisplayNotificationData::NotificationIcon::Battery:
            viewModelIcon = NotificationViewModel::IconType::Battery;
            break;
        case DisplayNotificationData::NotificationIcon::ElectricMachine:
            viewModelIcon = NotificationViewModel::IconType::ElectricMachine;
            break;
        case DisplayNotificationData::NotificationIcon::Inverter:
            viewModelIcon = NotificationViewModel::IconType::Inverter;
            break;
        case DisplayNotificationData::NotificationIcon::DCDCConverter:
            viewModelIcon = NotificationViewModel::IconType::DCDCConverter;
            break;
        case DisplayNotificationData::NotificationIcon::BoatWithForwardArrow:
            viewModelIcon = NotificationViewModel::IconType::BoatWithForwardArrow;
            break;
        case DisplayNotificationData::NotificationIcon::JETfighter:
            viewModelIcon = NotificationViewModel::IconType::JETfighter;
            break;
        case DisplayNotificationData::NotificationIcon::JETfighterDeactivated:
            viewModelIcon = NotificationViewModel::IconType::JETfighterDeactivated;
            break;
        case DisplayNotificationData::NotificationIcon::Generator:
            viewModelIcon = NotificationViewModel::IconType::Generator;
            break;
        case DisplayNotificationData::NotificationIcon::HouseLoad:
            viewModelIcon = NotificationViewModel::IconType::HouseLoad;
            break;
        case DisplayNotificationData::NotificationIcon::ECS:
            viewModelIcon = NotificationViewModel::IconType::ECS;
            break;
        case DisplayNotificationData::NotificationIcon::ShoreChargingController:
            viewModelIcon = NotificationViewModel::IconType::ShoreChargingController;
            break;
        case DisplayNotificationData::NotificationIcon::ShoreChargingInlet:
            viewModelIcon = NotificationViewModel::IconType::ShoreChargingInlet;
            break;
        case DisplayNotificationData::NotificationIcon::ShoreChargingSupply:
            viewModelIcon = NotificationViewModel::IconType::ShoreChargingSupply;
            break;
        case DisplayNotificationData::NotificationIcon::BatteryStack:
            viewModelIcon = NotificationViewModel::IconType::BatteryStack;
            break;
        case DisplayNotificationData::NotificationIcon::None:
        default:
            viewModelIcon = NotificationViewModel::IconType::None;
            break;
    }
    return viewModelIcon;
}
