/// Class that models a set of Soft-key Function/Gearbox State displays in the GUI.
///
/// This contains icons for the current demand and feedback state of fitted gearboxes,
/// and an icon for the function of each soft button depending on GUI state.
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HamRTime/Collections/Array.h"

// Defines

// Types

namespace AVX3 {

class SoftkeyViewModel : public ViewModel
{
public:
    // Must be kept up to date with SDUQTGUI/.../SoftkeyAreaViewModel.h
    static const uint32_t SoftkeyCount = 5;
    // Must be kept up to date with SDUQTGUI/.../SoftkeyViewModel.h
    static const uint32_t MaximumSoftkeyLabels = 4;

    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    // PENDING - Must be kept aligned with SDUQTGUI Types.h
    // Gearbox State with no qualifier is as given
    // <State>To<State> means it is changing to the next gear
    enum class SoftkeyState : uint32_t
    {
        // Gearbox States
        UnknownSoftkeyState = 0,
        NotFitted = 10,
        Backflush = 11,
        NeutralToBackflush = 12,
        Neutral = 13,
        BackflushToNeutral = 14,
        Drive = 15,
        NeutralToDrive = 16,
        DriveToNeutral = 17,
        Drive2 = 18,
        NeutralToDrive2 = 19,
        Neutral2ToDrive2 = 20,
        Drive2ToNeutral = 21,
        Neutral2ToNeutral = 22,
        Drive2ToDrive = 23,
        DriveToDrive2 = 24,
        // Automatically Engage-able Gearbox States
        AutoDrive = 25,
        AutoNeutral = 26,
        AutoNeutralToAutoDrive = 27,
        AutoDriveToAutoNeutral = 28,
        AutoDriveToNeutral = 29,
        // Soft-key States
        Back = 40,
        EngineIdleAdjustment = 42,
        ThreeAxisGainAdjustment = 43,
        EnterBackupControlConfirmation = 44,
        BackupControlExitToHomeScreen = 45,
        BackupControlSteeringDec = 46,
        BackupControlSteeringInc = 47,
        BackupControlToGearboxSelect = 48,
        BackupControlSwitchToRevControl = 49,
        BackupControlSwitchToRPMControl = 50,
        BackupControlToHelpScreen = 51,
        BackupUnavailable = 52,
        NightVisionModeAdjustment = 53,
        BackToHomeScreen = 54,
        BackupControlToGearboxNVISSelect = 55,
        // Shore charging
        ShoreChargingScreen = 36,

        // Hybrid States
        HybridAutomaticInactive = 130,
        HybridAutomaticActive = 131,
        HybridElectricInactive = 132,
        HybridElectricUnavailable = 133,
        HybridElectricEngaging = 134,
        HybridElectricActive = 135,
        HybridElectricLocked = 136,
        HybridBoostInactive = 137,
        HybridBoostUnavailable = 138,
        HybridBoostEngaging = 139,
        HybridBoostActive = 140,
        HybridBoostLocked = 141,
        HybridDieselInactive = 142,
        HybridDieselUnavailable = 143,
        HybridDieselEngaging = 144,
        HybridDieselActive = 145,
        HybridDieselLocked = 146,
        HybridGenerationInactive = 147,
        HybridGenerationUnavailable = 148,
        HybridGenerationEngaging = 149,
        HybridGenerationActive = 150,
        HybridGenerationLocked = 151,
        // Hybrid Information States (Engineering SDU)
        HybridVesselInformation = 152,
        HybridElectricMachineInformation = 153,
        HybridBatteryInformation = 154,
        HybridTemperatureInformation = 155,
        HybridSafetyInformation = 156,
        HybridElectricMachineTemperatureInformation = 157,
        HybridBatteryTemperatureInformation = 158,
    };

    // PENDING - Must be kept aligned with SDUQTGUI/Types.h
    enum class ShaftBrakeStatus : uint32_t
    {
        Active = 0,
        Inhibited,
        Failed,
        Inactive,
        Error = 6,
        NotFitted,
    };

    using SoftkeyLabelState = HamJet::RTE::Collections::FixedSizeArray<SoftkeyState, MaximumSoftkeyLabels>;

    /// Construct a Soft-key ViewModel
    ///
    SoftkeyViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the Soft-key attribute
    ///
    bool SetSoftkey( uint32_t softkeyIndex, SoftkeyLabelState displayState, bool highlighted, ShaftBrakeStatus shaftBrakeStatus );

private:
    const char* _name = "softkey";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    // Each Soft-key has one or more label values. For Hybrid Soft-keys, the label values in the array
    // correspond to the state of each propulsion line, indexed by PropulsionLineLocation.
    // For all other Soft-keys, the first value is used, and other values are set to NotFitted and unused.
    using SoftkeyGUIAttributes = GUIAttributeList<uint32_t, SoftkeyCount>;
    HamJet::RTE::Collections::FixedSizeArray<SoftkeyGUIAttributes, MaximumSoftkeyLabels> _softkeys;

    GUIAttributeList<bool, SoftkeyCount> _highlighted;
    GUIAttributeList<ShaftBrakeStatus, SoftkeyCount> _shaftBrakeStatus;
};
}
