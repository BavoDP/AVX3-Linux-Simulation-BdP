/// Static class to manage the SDU Display Button functionality, availability, and events.
/// Manages the three Navigation buttons, and the softkey buttons.
///
/// Terminology note: A Softkey is the display on the GUI of the SoftButton functionality
/// A SoftButton is the physical button
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "ButtonReceiver.h"
#include "HJDataUtilities/Enum.h"

// Defines

// Types

namespace AVX3
{
class DisplayButtonManager
{
public:
    enum class Function
    {
        None,
        NavigateUp,
        NavigateSelect,
        NavigateDown,
        IlluminationUp,
        IlluminationDown,
        GearboxPortOuter,
        GearboxPortInner,
        GearboxCentrePort,
        GearboxCentreStarboard,
        GearboxCentre,
        GearboxStarboardInner,
        GearboxStarboardOuter,
        Back,
        AlarmAcknowledge,
        EngineIdleAdjustmentShortcut,
        ThreeAxisGainAdjustmentShortcut,
        HybridAutomatic,
        HybridElectric,
        HybridBoost,
        HybridDiesel,
        HybridGeneration,
        // Remote Backup Buttons
        RemoteBackupToFeedbackScreen,
        RemoteBackupToConfirmationScreen,
        RemoteBackupExitToHomeScreen,
        RemoteBackupToHelpScreen,
        RemoteBackupNavUpButton,
        RemoteBackupNavSelectButton,
        RemoteBackupNavDownButton,
        RemoteBackupSteeringIncrement,
        RemoteBackupSteeringDecrement,
        RemoteBackupToGearboxSelect,
        RemoteBackupExitGearboxSelect,
        RemoteBackupSwitchToRPMControl,
        RemoteBackupSwitchToRevControl,
        RemoteBackupUnavailable,
        BackToHomeScreen,
        RemoteBackupToGearboxNVISSelect,

        // Night Vision
        NightVisionAdjustmentShortcut,
        // Shore Charging
        ShoreChargingScreenShortcut,
    };

    enum class Button : uint32_t
    {
        // It is important that the 5 soft buttons are 0..4 in this enum to make it possible to
        // easily map them to Softkeys, Sources, and availability in the SDUDisplayStatus message
        SoftButton0 = 0,
        SoftButton1 = 1,
        SoftButton2 = 2,
        SoftButton3 = 3,
        SoftButton4 = 4,
        SoftButtonCount,
        // The other values in this enum should just increment from SoftButtonCount
        NavUpButton = SoftButtonCount,
        NavSelectButton,
        NavDownButton,
        AlarmButton,
        AssociatedAlarmButton,
        TotalButtonCount
    };
    static constexpr auto SoftButtonCount = HamJet::Models::SystemModels::AVX3::DisplayController::SoftButtonCount;
    static_assert( SoftButtonCount == HamJet::Data::Utilities::Enum::Value( Button::SoftButtonCount ),
                   "Button enum needs refactoring for changed MaxSoftButtons" );
    static constexpr auto TotalButtonCount = HamJet::Data::Utilities::Enum::Value( Button::TotalButtonCount );

    enum class Authority : uint32_t
    {
        // For internal use only!
        Internal = 0,
        LowestAuthority = 1,
        // The MainArea in the GUI may set button function depending on GUI state:
        MainArea = LowestAuthority,
        // The Notification Manager may turn off or re-purpose buttons when
        // Notifications are active, no matter what the GUI state:
        NotificationManager,
        // If a button is configured as a Gearbox or Hybrid by BindingData, neither GUI
        // state nor Notifications can affect it:
        Binding,
        // Backup buttons are of higher priority than NotificationManager and GearboxBinding.
        RemoteBackupControl,
        // We always need a Back Button available, even where this button will be used by a Gearbox.
        BackButton,
        AuthorityCount,
    };
    static constexpr auto AuthorityCount = HamJet::Data::Utilities::Enum::Value( Authority::AuthorityCount );

    /// Initialise the SoftButtonManager
    ///
    static void Init();

    /// Set the function of a Button. When an event from this button is
    /// received, the appropriate trigger will be fired. If another class with
    /// a higher authority has set the button function, this will have no
    /// effect until that class relinquishes its authority. This fires the
    /// ButtonFunctionChanged trigger automatically if needed. It returns
    /// whether the button availability changed, so that the caller can know
    /// whether to call the ButtonAvailabilityChanged Trigger or not.
    ///
    static bool SetButtonFunction( Button button, Function function, Authority authority );

    /// Release the authority over a button to relinquish control. The button
    /// function will revert to the next highest authority. If you release the
    /// lowest authority, the button function will be set to None. This fires
    /// the ButtonFunctionChanged trigger automatically if needed. It returns
    /// whether the button availability changed, so that the caller can know
    /// whether to call the ButtonAvailabilityChanged Trigger or not.
    ///
    static void SetAdjustmentShortcutAvailability( bool isAvailable );

    /// Set whether the Backup button is available.
    /// This allows the availability to be changed without releasing the authority on the function
    ///
    static void SetRemoteBackupControlAvailability( bool isAvailable );

    /// Release the authority over a button to relinquish control. The button function will revert to the next highest authority.
    /// If you release the lowest authority, the button function will be set to None.
    /// This fires the ButtonFunctionChanged trigger automatically if needed.
    /// It returns whether the button availability changed, so that the caller can know whether to call the
    /// ButtonAvailabilityChanged Trigger or not.
    ///
    static bool ReleaseAuthority( Button button, Authority authority );

    /// Get the function of a Button
    ///
    static Function GetButtonFunction( Button button );

    /// Get the availability of a Button
    ///
    static HamJet::Types::HJTypes::Discrete GetButtonAvailability( Button button );

    /// Handle Button updates and generate events depending on current functionality
    ///
    /// @attribute Handler(DisplayButtonInputsUpdated, Function)
    ///
    static void HandleDisplayButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::DisplayController& displayController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle Button updates and generate events from the associated Alarm Ack Or Silence Input
    ///
    /// @attribute Handler(AssociatedAlarmAckOrSilenceButtonInputUpdated, Function)
    ///
    static void HandleAssociatedAlarmAckOrSilenceButtonInputUpdated( HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI& sender,
                                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


    /// A Button or Buttons have become available or unavailable
    ///
    /// This should be called by users after they're
    /// done changing button functions
    ///
    /// @attribute Trigger(ButtonAvailabilityChanged, Function)
    ///
    static void ButtonAvailabilityChanged();

    /// Button events:

    /// An event has occurred on the Button with button functionality
    /// Will not fire for ButtonEvent::None
    ///
    /// @attribute Trigger(DisplayButtonEvent, Function)
    ///
    static void DisplayButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent, Function function );

    /// An event has occurred on the Button with Alarm Acknowledge/Silence button functionality
    /// Will not fire for ButtonEvent::None
    ///
    /// @attribute Trigger(AlarmButtonEvent, Function)
    ///
    static void AlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

private:
    // Private constructor as this is a static class
    DisplayButtonManager() = delete;
    ~DisplayButtonManager() = delete;

    static bool FunctionIsAssignedToSoftButton( Function function );

    static void HandleButtonFunctionChanged( Button button, Function function );

    /// A Button has changed functionality.
    ///
    /// @attribute Trigger(ButtonFunctionChanged, Function)
    ///
    static void ButtonFunctionChanged( Button button, Function function );

    /// Fire the event for a given function
    ///
    static void FireEvent( Function function, HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    static LockableButtonStateReceiver _buttons[TotalButtonCount];

    // Which authority is currently active for each button?
    static Authority _activeAuthority[TotalButtonCount];

    struct Request
    {
        bool AuthorityRequested;
        Function FunctionRequested;
    };

    // A 2 dimensional array of Requests for each authority over each button
    static Request _requests[AuthorityCount][TotalButtonCount];

    static bool _adjustmentShortcutAvailability;
    static bool _remoteBackupControlAvailability;
};
}
