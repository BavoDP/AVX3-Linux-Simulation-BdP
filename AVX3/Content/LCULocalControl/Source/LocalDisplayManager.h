/// Manages the GUI display for the LCU LCD Screen
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "OperatingConditionSTM.h"
#include "Indicator.h"
#include "HamRTime/Collections/Stack.h"

#include "GUI/PropulsionLineStatusScreen.h"
#include "GUI/MenuHelpers/MenuScreen.h"
#include "GUI/ConfirmationOverlayScreen.h"
#include "GUI/AlarmOverlayScreen.h"
#include "GUI/WarningOverlayScreen.h"
#include "GUI/AdjustmentScreen.h"
#include "GUI/NotParticipatingScreen.h"


namespace AVX3
{
    class LocalDisplayManager
    {
    public:
        static constexpr uint32_t NavigationStackDepth = 10;

        /// Initialise the display manager with the graphics driver and the Backlight indicator
        ///
        static void Init( HamJet::Drivers::GraphicsDriver& graphicsDriver, AdjustableIndicator& backlight );

        /// Initialises the graphics driver.
        /// Refreshes the display at this rate when driver is ready.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// @attribute Handler(NavigateUpButtonEvent, Function)
        ///
        static void HandleNavigateUpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// @attribute Handler(NavigateDownButtonEvent, Function)
        ///
        static void HandleNavigateDownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// @attribute Handler(NavigateSelectButtonEvent, Function)
        ///
        static void HandleNavigateSelectButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// @attribute Handler(NavigateEscapeButtonEvent, Function)
        ///
        static void HandleNavigateEscapeButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        /// Sets the text and handlers for the active confirmation screen
        ///
        static void SetActiveConfirmation( const char* pconfirmationText1, const char* pconfirmationText2,
                                           void( *pconfirmHandler )(void), void( *pcancelHandler )(void) );

        /// Clears the active confirmation screen
        ///
        static void ClearActiveConfirmation();

        /// Sets the text and handlers for the active alarm screen
        ///
        static void SetActiveAlarm( const char* palarmText1, const char* palarmText2 );

        /// Clears the active alarm screen
        ///
        static void ClearActiveAlarm();

        /// Sets the text for the active warning screen and sets the warning screen active
        ///
        static void SetActiveWarning( const char* palarmText1, const char* palarmText2 );

        /// Clears the active warning screen
        ///
        static void ClearActiveWarning();

        /// Does the display driver have a fault?
        ///
        static bool DisplayControlFaultIsPresent() { return ( _pgraphicsDriver->Status() != ErrorOK ); };

        /// Push a new background screen onto the navigation stack and display it
        ///
        static void PushBackgroundScreen( Screen* pscreen );

        /// Push a new adjustment screen onto the navigation stack and display it
        /// Configures the screen for the passed in adjustment
        ///
        static void PushAdjustmentScreen( SettingsModel::BaseAdjustment* padjustment );

        /// Handle Active Fault List screen requesting to exit to the Unit Fault List screen
        ///
        /// @attribute Handler(ActiveFaultListExitToUnitFaultList, Function)
        ///
        static void HandleActiveFaultListExitToUnitFaultList( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );


        /// Handle Unit Fault List screen requesting to exit to the Node Fault List screen
        ///
        /// @attribute Handler(UnitFaultListExitToNodeFaultList, Function)
        ///
        static void HandleUnitFaultListExitToNodeFaultList( HamJet::Types::HJTypes::GUID28 unitGUID,
                                                            HamJet::Types::AVX3Types::NodeType nodeType,
                                                            HamJet::Types::HJTypes::NodeNumber nodeNumber,
                                                            bool nodeIsRedundant );

        /// Dismiss the current background screen and pop a prior background screen from the navigation stack
        ///
        static void PopBackgroundScreen();

    private:
        // Private constructor as this is a static class
        LocalDisplayManager() = delete;

        static bool ButtonWasPressed( HamJet::Types::HJTypes::ButtonEvent buttonEvent );
        static void HandleButtonPress( Screen::ButtonPress buttonpress );

        // Refresh the display
        static void Refresh();

        // Returns true if press is handled by the 'state machine' (screen changes)
        static bool StateMachineHandleButtonPress( Screen::ButtonPress press );

        static bool _isOperational;

        static HamJet::Drivers::GraphicsDriver* _pgraphicsDriver;
        static AdjustableIndicator* _pbacklight;

        // Screens
        static NotParticipatingScreen _notParticipatingScreen;
        static PropulsionLineStatusScreen _propulsionLineStatusScreen;
        static MenuScreen _menuScreen;
        static ConfirmationOverlayScreen _confirmationOverlayScreen;
        static bool _confirmationScreenWantsActive;
        static AlarmOverlayScreen _alarmOverlayScreen;
        static bool _alarmScreenWantsActive;
        static WarningOverlayScreen _warningOverlayScreen;
        static bool _warningScreenWantsActive;
        static AdjustmentScreen _adjustmentScreen;

        // Active Screen pointers
        static Screen* _pactiveForegroundScreen;
        static Screen* _pactiveBackgroundScreen;

        // Navigation stack (for background screens)
        static HamJet::RTE::Collections::Stack<Screen*, NavigationStackDepth> _navigationStack;
    };

}
