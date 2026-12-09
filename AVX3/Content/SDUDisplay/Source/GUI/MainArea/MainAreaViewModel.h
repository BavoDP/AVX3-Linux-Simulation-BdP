/// Class that models the screen to show in the Main Area of the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class MainAreaViewModel : public ViewModel
{
public:
    /// Construct a MainAreaViewModel
    ///
    MainAreaViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    /// The possible screens to show in the Main view
    /// PENDING: duplicated in SDUQTGUI/Types.h
    enum class Screen : uint32_t
    {
        HomeInControl = 0,
        HomeNotInControl = 1,
        HomeNotInRemote = 2,
        MenuMain = 3,
        MenuAlarm = 4,
        MenuSystem = 5,
        ActiveAlarmList = 6,
        AlarmDetails = 7,
        SupportPasscode = 8,
        WifiSettings = 9,
        HomeNotParticipating = 10,
        ActiveFaultList = 11,
        UnitFaultList = 12,
        NodeFaultList = 13,
        HomeInControlThreeAxis = 14,
        HomeNotInControlThreeAxis = 15,
        MenuAdjustments = 16,
        HomeVirtualAnchor = 17,
        HomeSetPointTracking = 18,
        AdjustmentList = 19,
        Adjustment = 20,
        MenuPropulsionSettings = 21,
        PropulsionAdjustmentList = 22,
        PropulsionAdjustment = 23,
        PropulsionSettingCategoryList = 24,
        MenuRepair = 25,
        RegistrationStatus = 26,
        NTUCANTerminationWarning = 27,
        NTUCANTermination = 28,
        LampTest = 29,
        EnterSetupWarning = 30,
        SystemRecovery = 31,
        UnitReplacement = 32,
        MissingUnitList = 33,
        UnexpectedUnitList = 34,
        MovedUnitList = 35,
        ReplacementConfirmationList = 36,
        UpdateRegistration = 37,
        ReplacementConfirmationProgress = 38,
        SoftwareCompatibility = 39,
        AutomaticSoftwareUpdateProgress = 40,
        JetSetupProcedureList = 41,
        JetSetup = 42,
        JetSetupSummary = 43,
        MenuDiagnostic = 44,
        DiagnosticSubMenu = 45,
        DiagnosticList = 46,
        RemoteBackupConfirmation = 47,
        RemoteBackupHelp = 48,
        RemoteBackupFeedback = 49,
        HomeWifiSettings = 50,
        HomeHeadingAndVelocity = 51,
        HomeInControlWithBattery = 52,
        ClearElectricalSystemFaultsConfirmation = 53,
        UnitReplacementUnavailable = 54,
        SelectionList = 55,
        ShoreCharging = 56,
        PropulsionLineDiagnosticMenu = 57,
        PropulsionLineDiagnosticSubMenu = 58,
        PropulsionLineDiagnosticList = 59
    };

    /// Set the currently displayed screen
    ///
    bool SetScreen( Screen value );

    bool SetWidescreen( bool value );

private:
    const char* _pName = "mainArea";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    GUIAttribute<uint32_t> _show;
    GUIAttribute<bool> _widescreen;

};
}
