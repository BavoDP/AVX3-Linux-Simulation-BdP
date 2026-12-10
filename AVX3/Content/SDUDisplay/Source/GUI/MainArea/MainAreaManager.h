/// Static class to manage the Main Area of the GUI. This controls what screen is shown in the main area,
/// and redirects button events to the MainAreaSTM. The MenuScreens are all owned by this class, while the HomeScreens
/// are just Initialised and Refreshed by this Manager.
///

#pragma once

// Includes
#include <stdint.h>

#include "MainAreaSTM.h"
#include "MainViewModel.h"
#include "MainAreaViewModel.h"
#include "OperatingConditionSTM.h"
#include "WifiIndicatorViewModel.h"
#include "WifiAccessPoint.h"
#include "GUI/StandardControlSetScreenViewModel.h"
#include "GUI/CommonFeedbackViewModel.h"
#include "GUI/ShoreChargingViewModel.h"
#include "GUI/BatteryStatusViewModel.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "DisplayButtonManager.h"

#include "MenuScreens/MainMenuScreen.h"
#include "MenuScreens/AlarmMenuScreen.h"
#include "MenuScreens/SystemMenuScreen.h"
#include "MenuScreens/ActiveAlarmListScreen.h"
#include "MenuScreens/ActiveFaultListScreen.h"
#include "MenuScreens/UnitFaultListScreen.h"
#include "MenuScreens/NodeFaultListScreen.h"
#include "MenuScreens/WifiSettingsScreen.h"
#include "MenuScreens/SupportPasscodeScreen.h"
#include "MenuScreens/LampTestScreen.h"
#include "MenuScreens/DiagnosticScreens/DiagnosticMenuScreen.h"
#include "MenuScreens/DiagnosticScreens/DiagnosticSubMenuScreen.h"
#include "MenuScreens/DiagnosticScreens/DiagnosticListScreen.h"
#include "MenuScreens/SettingsMenuScreen.h"
#include "MenuScreens/AdjustmentListScreen.h"
#include "MenuScreens/AdjustmentScreen.h"
#include "MenuScreens/SelectionListScreen.h"
#include "MenuScreens/PropulsionSettingsMenuScreen.h"
#include "MenuScreens/PropulsionSettingCategoryListScreen.h"
#include "MenuScreens/PropulsionAdjustmentListScreen.h"
#include "MenuScreens/JetSetupProcedureListScreen.h"
#include "MenuScreens/JetSetupScreen.h"
#include "MenuScreens/JetSetupSummaryScreen.h"
#include "MenuScreens/NTUCANTerminationScreen.h"
#include "MenuScreens/NTUCANTerminationWarningScreen.h"
#include "MenuScreens/RepairMenuScreen.h"
#include "MenuScreens/RegistrationStatusScreen.h"
#include "MenuScreens/EnterSetupWarningScreen.h"
#include "MenuScreens/SystemRecoveryScreen.h"
#include "MenuScreens/UnitReplacementScreen.h"
#include "MenuScreens/MissingUnitListScreen.h"
#include "MenuScreens/UnexpectedUnitListScreen.h"
#include "MenuScreens/MovedUnitListScreen.h"
#include "MenuScreens/ReplacementConfirmationListScreen.h"
#include "MenuScreens/ReplacementConfirmationProgressScreen.h"
#include "MenuScreens/UpdateRegistrationScreen.h"
#include "MenuScreens/SoftwareCompatibilityScreen.h"
#include "MenuScreens/SoftwareUpdateProgressScreen.h"
#include "MenuScreens/ClearElectricalSystemFaultsConfirmationScreen.h"
#include "MenuScreens/UnitReplacementUnavailableScreen.h"
#include "MenuScreens/ShoreChargingScreen.h"

#include "BackupScreens/RemoteBackupControlFeedbackScreen.h"
#include "BackupScreens/RemoteBackupHelpScreen.h"
#include "BackupScreens/RemoteBackupConfirmationScreen.h"


// Defines

// Types

namespace AVX3
{
class MainAreaManager
{
public:
    /// Initialise the Main Area
    ///
    static void Init();

    static void Configure( uint8_t propulsionLineCount, uint8_t threeAxisControlSetCount, bool shoreChargingIsFitted );

    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlMethodUpdated, Function)
    ///
    static void HandleControlMethodUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteAvailabilityUpdated, Function)
    ///
    static void HandleRemoteAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteElectricalSystemControlAvailabilityUpdated, Function)
    ///
    static void HandleRemoteElectricalSystemControlAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(AdvancedControlSetpointStatusUpdated, Function)
    ///
    static void HandleAdvancedControlsSetpointStatusUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteBackupControlUpdated, Function)
    ///
    static void HandleRemoteBackupControlUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteBackupOpenLoopControlUpdated, Function)
    ///
    static void HandleVesselOpenLoopControlUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(EnergyStorageSystemStatusUpdated, Function)
    ///
    static void HandleEnergyStorageSystemStatusUpdated( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem& ess,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ElectricalSystemStatusUpdated, Function)
    ///
    static void HandleElectricalSystemStatusUpdated( const HamJet::Models::SystemModels::AVX3::ElectricalSystem& electricalSystem,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(NTUCANTerminationStateChanged, Function)
    ///
    static void HandleCANTerminationStatusUpdated();


    /// Refresh the Main Area every 100ms (10fps)
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Update the Common Feedback View Model
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void UpdateCommonFeedback();

    /// Handle MainAreaSTM State Change
    ///
    /// @attribute Handler(MainAreaSTMStateChanged, Function)
    ///
    static void HandleMainAreaSTMStateChanged( AVX3::MainAreaSTM::State previous, AVX3::MainAreaSTM::State current );

    /// Handle MainAreaSTM Signals (Button Passthroughs)
    ///
    /// @attribute Handler(MainAreaSTMSignal, Function)
    ///
    static void HandleMainAreaSTMSignal( AVX3::MainAreaSTM::Signal signal );

    /// Handle OperatingConditionSTM Signal
    ///
    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous,
                                                         OperatingConditionSTM::State current );
    /// Handle a Display button event
    ///
    /// @attribute Handler(DisplayButtonEvent, Function)
    ///
    static void HandleDisplayButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent, DisplayButtonManager::Function function );


    static bool SoftButtonIsAvailable( DisplayButtonManager::Function softFunction );

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Force the main area to show the software upgrade screen.
    ///
    static void ShowSystemSoftwareUpgrade();

    /// Force the main area to show the Wifi setting screen when
    /// there is external programming happening.
    ///
    static void SetExternalProgrammingIsInProgress( bool state );

private:
    static constexpr uint32_t _MaximumBatterySystems = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
    // Private constructor as this is a static class
    MainAreaManager() = delete;

    /// Indicates to any handlers, that the MainArea screen has transition into or out of BackupScreen
    ///
    /// @attribute Trigger(MainAreaInBackupScreen, Function)
    ///
    static void MainAreaInBackupScreen( bool inBackupScreen );

    /// @attribute Trigger(MainAreaScreenChanged, Function)
    ///
    static void MainAreaScreenChanged();

    /// Check the PropulsionLines to see if any are Not In Remote and update the main area home
    /// to reflect the current state
    ///
    static void CheckPropulsionLines();

    /// Update the Main Area. Aligns the MainAreaViewModel with the MainAreaSTM.
    ///
    static void UpdateMainArea();

    /// Update the Wifi Indicator from the current state of our AccessPoint and that of the other
    /// SDUs at other Operating Positions
    ///
    static void UpdateWifiIndicator();

    /// Update the Battery Status View Model from the aggregated Energy Storage System Status
    ///
    static void UpdateAggregatedEnergyStorageSystemStatus( const HamJet::Models::SystemModels::AVX3::EnergyStorageSystem* pagregatedESS );

    /// Update the Battery Status View Model from the aggregated Shore Charging Inlet Status
    ///
    static void UpdateAggregatedShoreChargingInletStatus( const HamJet::Models::SystemModels::AVX3::ElectricalSystem* paggregatedSystem );

    /// Update the Battery Status View Model from the individual Energy Storage System Status(es)
    ///
    static void UpdateEnergyStorageSystemStatus();

    /// Get the currently displayed menu screen.
    /// Will return nullptr if not currently on a menu screen
    ///
    static MenuScreen* GetCurrentMenuScreen();

    /// Get a pointer to the Adjustment Category that contains the corresponding shortcut function.
    /// returns nullptr on an unhandled shortcut function
    ///
    static SettingsModel::SettingCategory* GetAdjustmentCategory( DisplayButtonManager::Function shortcutFunction );

    /// Get a pointer to the Adjustment that matches the corresponding shortcut function.
    /// returns nullptr on an unhandled shortcut function
    ///
    static SettingsModel::BaseAdjustment* GetAdjustmentShortcut( DisplayButtonManager::Function shortcutFunction );

    static MenuScreen* GetCurrentSettingScreen();

    static MainAreaViewModel::Screen GetCurrentSettingScreenID();

    static bool SetButtonFunction( DisplayButtonManager::Button button );

    /// Find out the state if in any of the RemoteBackupControlFeedback
    ///  Named specifically with the ScreenState it expects.
    static bool InBackupControlFeedbackScreen();
    static bool InBackupControlConfirmationScreen();
    static bool InBackupControlHelpScreen();

    static BackupScreenBase* GetCurrentBackupScreen();

    /// Process ButtonPress (SoftKey and NavButton).
    static void ProcessButtonPress( MenuScreen::ButtonPress button, void (*pfallbackHandler)() = nullptr );

    static bool _initialised;
    static bool _externalProgrammingIsInProgress;
    static bool _allowAccessToAdjustments;
    static bool _inAdjustmentScreenThruShortcutButton;
    static bool _allowAccessToClearElectricalSystemFaults;
    static bool _backButtonDirectToHome;

    // Keep all the ViewModels private
    static MainViewModel _mainViewModel;
    static MainAreaViewModel _mainAreaViewModel;

    // PENDING - this doesn't really belong here as the StandardControlSetScreenViewModel
    // controls anything using the StandardControlSetScreen, which includes alignment notifications
    // but we just need someone to instantiate it and Refresh it, and there isn't a higher-level manager
    static StandardControlSetScreenViewModel _standardControlSetScreen;

    static WifiIndicatorViewModel _wifiIndicatorViewModel;

    static CommonFeedbackViewModel _commonFeedbackViewModel;
    static BatteryStatusViewModel _batteryStatusViewModels[_MaximumBatterySystems];
    static BatteryStatusViewModel _aggregatedBatteryStatusViewModel;
    static ShoreChargingViewModel _shoreChargingViewModel;
    static bool _batteryFeedbackIsFitted;
    static inline bool _shoreChargingIsFitted = false;
    static inline bool _shoreChargingPlugIsConnected = false;

    static MainAreaSTM _mainAreaStateMachine;

    // Keep all the MenuScreens private
    static MainMenuScreen _mainMenuScreen;
    static AlarmMenuScreen _alarmMenuScreen;
    static SystemMenuScreen _systemMenuScreen;
    static ActiveAlarmListScreen _activeAlarmListScreen;
    static ActiveFaultListScreen _activeFaultListScreen;
    static UnitFaultListScreen _unitFaultListScreen;
    static NodeFaultListScreen _nodeFaultListScreen;
    static WifiSettingsScreen _wifiSettingsScreen;
    static SupportPasscodeScreen _supportPasscodeScreen;
    static LampTestScreen _lampTestScreen;
    static DiagnosticMenuScreen _diagnosticMenuScreen;
    static DiagnosticSubMenuScreen _diagnosticSubMenuScreen;
    static DiagnosticListScreen _diagnosticListScreen;
    static SettingsMenuScreen _vesselSettingsMenuScreen;
    static AdjustmentListScreen _adjustmentListScreen;
    static AdjustmentScreen _adjustmentScreen;
    static SelectionListScreen _selectionScreen;
    static PropulsionSettingsMenuScreen _propulsionSettingsMenuScreen;
    static PropulsionSettingCategoryListScreen _propulsionSettingCategoryListScreen;
    static PropulsionAdjustmentListScreen _propulsionAdjustmentListScreen;
    static JetSetupProcedureListScreen _jetSetupProcedureListScreen;
    static JetSetupScreen _jetSetupScreen;
    static JetSetupSummaryScreen _jetSetupSummaryScreen;
    static NTUCANTerminationScreen _ntuCANTerminationScreen;
    static NTUCANTerminationWarningScreen _ntuCANTerminationWarningScreen;
    static RepairMenuScreen _repairMenuScreen;
    static RegistrationStatusScreen _registrationStatusScreen;
    static EnterSetupWarningScreen _enterSetupWarningScreen;
    static SystemRecoveryScreen _systemRecoveryScreen;
    static UnitReplacementScreen _unitReplacementScreen;
    static MissingUnitListScreen _missingUnitListScreen;
    static UnexpectedUnitListScreen _unexpectedUnitListScreen;
    static MovedUnitListScreen _movedUnitListScreen;
    static ReplacementConfirmationListScreen _replacementConfirmationListScreen;
    static ReplacementConfirmationProgressScreen _replacementConfirmationProgressScreen;
    static UpdateRegistrationScreen _updateRegistrationScreen;
    static SoftwareCompatibilityScreen _softwareCompatibilityScreen;
    static SoftwareUpdateProgressScreen _softwareUpdateProgressScreen;
    static ClearElectricalSystemFaultsConfirmationScreen _clearElectricalSystemFaultsConfirmationScreen;
    static RemoteBackupHelpScreen _remoteBackupHelpScreen;
    static RemoteBackupConfirmationScreen _remoteBackupConfirmationScreen;
    static RemoteBackupControlFeedbackScreen _remoteBackupFeedbackScreen;
    static UnitReplacementUnavailableScreen _unitReplacementUnavailableScreen;
    static PropulsionLineDiagnosticMenuScreen _propulsionLineDiagnosticMenuScreen;
    static PropulsionLineDiagnosticSubMenuScreen _propulsionLineDiagnosticSubMenuScreen;
    static PropulsionLineDiagnosticListScreen _propulsionLineDiagnosticListScreen;
    static ShoreChargingScreen _shoreChargingScreen;
    static MenuScreen* const _pmenuScreens[];
    static SettingsModel::SettingType _currentSettingScreen;
};
}
