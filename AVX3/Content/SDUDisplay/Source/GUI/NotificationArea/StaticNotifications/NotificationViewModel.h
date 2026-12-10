/// Class that models a generic notification in the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class NotificationViewModel : public ViewModel
{
public:
    /// The type of this notification
    /// Not sent to the GUI, but used to ensure correct usage
    enum class NotificationType
    {
        Alert,
        Info
    };

    /// The location of TitleText, Icons and IconText
    /// Not sent over the wire, but used to determine which attribute to
    /// populate
    enum class Location
    {
        Single = 0,
        Top = 1,
        Bottom = 2
    };

    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    /// The level the notification can be in.
    /// Note that the supported levels are dependent on NotificationType
    enum class NotificationLevel
    {
        None = 0,
        AlertWarning = 1,
        AlertAlarm = 2,
        InfoConfirmation = 1,
        InfoGuidance = 2
    };

    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    enum class NotificationLayout
    {
        // Should never be set
        Unknown = -1,
        SingleText = 0,
        DoubleText = 1,
        TextAndIcon = 2,
        // Special Note: Only supported by Alert
        DoubleIcon = 3,
        // Special Note: Only supported by Alert
        TextAndDoubleIcon = 4,
        SingleIcon = 5,
        // Special Note: Only supported by Alert
        DoubleTextAndIcon = 6
    };

    enum class IconType
    {
        None = 0,
        Position = 1,
        Jet = 2,
        AutopilotEngaged = 3,
        AutopilotDisengaged = 4,
        ThrottleShutdown = 5,
        Manual = 6,
        Helm = 7,
        BoatWithPulse = 8,
        BoatWithArrow = 9,
        BoatWithAnchor = 10,
        GPSNoFix = 11,
        Anchor = 12,
        Unlocked = 13,
        Locked = 14,
        Battery = 15,
        ElectricMachine = 16,
        Inverter = 17,
        DCDCConverter = 18,
        BoatWithForwardArrow = 19,
        BowThruster = 20,
        BowThrusterUnavailable = 21,
        JETfighter = 22,
        JETfighterDeactivated = 23,
        Generator = 24,
        HouseLoad = 25,
        ECS = 26,
        ShoreChargingController = 27,
        ShoreChargingInlet = 28,
        ShoreChargingSupply = 29,
        BatteryStack = 30,
    };

    /// Construct a NotificationViewModel with a given name and type
    ///
    NotificationViewModel( const char* pname, NotificationType type);

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set whether the Notification is being shown
    ///
    bool SetShow( bool value );

    /// Set the level of the Notification
    ///
    bool SetLevel( NotificationLevel value );

    /// Set the layout of the Notification
    ///
    bool SetLayout( NotificationLayout value );

    /// Set the TitleText of the Notification for a given Location
    /// Note that only certain locations are valid depending on the NotificationLayout
    ///
    bool SetTitleText( Location location, const char* value );

    /// Set the Icon of the Notification for a given Location
    /// Note that only certain locations are valid depending on the NotificationLayout
    /// This base implementation only supports Location::Single and Location::Top
    ///
    virtual bool SetIcon( Location location, IconType value );

    /// Set the IconText of the Notification for a given Location
    /// Note that only certain locations are valid depending on the NotificationLayout
    /// This base implementation only supports Location::Single and Location::Top
    ///
    virtual bool SetIconText( Location location, const char* value );

protected:
    /// Returns whether a Location is supported by the configured NotificationType
    ///
    bool LayoutIsSupported( NotificationLayout layout );

    /// Returns whether a Location is supported by the currently configured NotificationLayout
    ///
    bool LocationIsSupported( Location location );

    // Set to 0 in this class, but settable by inheriting classes.
    GUIAttribute<uint32_t> _alarmCount;

private:
    // The attributes of this ViewModel
    GUIAttribute<bool> _show;
    GUIAttribute<uint32_t> _level;
    GUIAttribute<uint32_t> _layout;
    GUIAttribute<const char*> _titleText0;
    GUIAttribute<const char*> _titleText1;
    GUIAttribute<uint32_t> _icon0;
    GUIAttribute<const char*> _icon0Text;

    const NotificationType _type;

};
}
