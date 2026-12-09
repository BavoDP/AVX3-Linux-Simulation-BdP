/// Notification Data for the SDUDisplay
///

#pragma once

#include "SummaryNotificationData.h"
#include "HJTypes/Types.h"

namespace AVX3
{
class DisplayNotificationData : public SummaryNotificationData
{
public:
    enum class NotificationLayout
    {
        Dynamic = -1,
        SingleText = 0,
        DoubleText = 1,
        TextAndIcon = 2,
        DoubleIcon = 3,
        TextAndDoubleIcon = 4,
        SingleIcon = 5,
        DoubleTextAndIcon = 6,
    };

    enum class NotificationIcon
    {
        None = 0,
        Position = 1,
        Jet = 2,
        AP = 3,
        NotAP = 4,
        ThrottleShutdown = 5,
        Manual = 6,
        Helm = 7,
        BoatWithPulse = 8,
        BoatWithArrow = 9,
        BoatWithAnchor = 10,
        ControlModeAndActionDependent = 11,
        GPSNoFix = 12,
        Anchor = 13,
        Unlocked = 14,
        Locked = 15,
        Battery = 16,
        ElectricMachine = 17,
        Inverter = 18,
        DCDCConverter = 19,
        BoatWithForwardArrow = 20,
        BowThruster = 21,
        BowThrusterUnavailable = 22,
        JETfighter = 23,
        JETfighterDeactivated = 24,
        Generator = 25,
        HouseLoad = 26,
        ECS = 27,
        ShoreChargingController = 28,
        ShoreChargingInlet = 29,
        ShoreChargingSupply = 30,
        BatteryStack = 31
    };

    /// Get the Layout for this Notification
    ///
    NotificationLayout Layout() const { return _layout; }

    /// Get the Title for this notification
    /// May be empty if not supported by Layout
    ///
    const char* Title() const { return _title; }

    /// Get the Second Title for this notification
    /// May be empty if not supported by Layout
    ///
    const char* SecondTitle() const { return _secondTitle; }

    /// Get the Icon for this notification
    /// Will be NotificationIcon::None if not supported by Layout
    ///
    NotificationIcon Icon() const { return _icon; }

    /// Get the Icon Text for this notification
    /// May be nullptr if not supported by Layout
    ///
    const char* IconText() const { return _iconText; }

    /// Get the second Icon for this notification
    /// Will be NotificationIcon::None if not supported by Layout
    ///
    NotificationIcon SecondIcon() const { return _secondIcon; }

    /// Get the second Icon Text for this notification
    /// May be empty if not supported by Layout
    ///
    const char* SecondIconText() const { return _secondIconText; }

    /// Construct some Display Notification Data with the given values
    /// The intent is for this to only be used by a NotificationDatabase
    ///
    DisplayNotificationData( HamJet::Types::AVX3Types::NotificationID id,
                             NotificationLevel level,
                             NotificationPriority priority,
                             HamJet::Types::AVX3Types::NotificationSound sound,
                             NotificationLayout layout,
                             const char* psummary,
                             const char* ptitle,
                             const char* psecondTitle,
                             NotificationIcon icon,
                             const char* piconText,
                             NotificationIcon secondIcon,
                             const char* psecondIconText ) :
        SummaryNotificationData( id, level, psummary, priority, sound ),
        _layout( layout ),
        _ptokenizedTitle( ptitle ),
        _ptokenizedSecondTitle( psecondTitle ),
        _tokenizedIcon( icon ),
        _ptokenizedIconText( piconText ),
        _tokenizedSecondIcon( secondIcon ),
        _ptokenizedSecondIconText( psecondIconText )
    {}

    /// @see NotificationData::ProcessSubcode
    ///
    void ProcessSubcode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode ) override;

    /// The maximum length of the Title char* ( including terminating '\0' )
    /// Note depending on Layout the actual maximum length may be different!
    /// Maximum: 6 Lines * 30 characters = 187
    static const uint32_t MaximumTitleText0Length = ( 6 * ( 30 + 1 ) ) + 1;

    /// The maximum length of the SecondTitle char* ( including terminating '\0' )
    /// Maximum = 2 lines, 30 characters = 63
    static const uint32_t MaximumTitleText1Length = ( 2 * ( 30 + 1 ) ) + 1;

    /// The maximum length of the IconText char* ( including terminating '\0' )
    /// Maximum = 2 lines, 23 characters = 49
    static const uint32_t MaximumIconTextLength = ( 2 * ( 23 + 1 ) ) + 1;

private:
    void ReplaceTokens(const NotificationIcon input, NotificationIcon& output,
                       HamJet::Types::HJTypes::ControlMode mode,
                       HamJet::Types::HJTypes::ControlAction action);

    NotificationLayout _layout;
    const char* _ptokenizedTitle;
    char _title[MaximumTitleText0Length];
    const char* _ptokenizedSecondTitle;
    char _secondTitle[MaximumTitleText1Length];
    NotificationIcon _tokenizedIcon;
    NotificationIcon _icon = NotificationIcon::None;
    const char* _ptokenizedIconText;
    char _iconText[MaximumIconTextLength];
    NotificationIcon _tokenizedSecondIcon;
    NotificationIcon _secondIcon = NotificationIcon::None;
    const char* _ptokenizedSecondIconText;
    char _secondIconText[MaximumIconTextLength];
};

}
// namespace AVX3
