/// A collection of enums for the GUI.
/// Not code-gen yet (but should be)
///

#pragma once

#include <QObject>
#include <QQmlApplicationEngine>
#include <qnamespace.h>
#include <stdint.h>

/// These all must be kept aligned with the enums in the SDUDisplay
namespace SDUGUITypes
{
    Q_NAMESPACE
    Q_CLASSINFO( "RegisterEnumClassesUnscoped", "false" )

    // On-wire enums that are also exposed to QML:
    enum class Screen : int32_t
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
        Selection = 55,
        ShoreCharging = 56,
        PropulsionLineDiagnosticMenu = 57,
        PropulsionLineDiagnosticSubMenu = 58,
        PropulsionLineDiagnosticList = 59,
        Count
    };
    Q_ENUM_NS( Screen )

    enum class AlignmentMode : int32_t
    {
        Normal = 0,
        AutopilotAlign = 1,
        ControlSetAlign = 2,
        ThrottleIdle = 3,
        Count
    };
    Q_ENUM_NS( AlignmentMode )

    enum class Alignment : int32_t
    {
        NotAligned = 0,
        AlignedWithTarget = 1,
        AlignedWithDefault = 2,
        AlignmentNotNecessary = 2,
        Count
    };
    Q_ENUM_NS( Alignment )

    enum class SettingState : int32_t
    {
        NotSelected = 0,
        Selected = 1,
        Editing = 2,
        Count
    };
    Q_ENUM_NS( SettingState )

    enum class WifiState : int32_t
    {
        Disabled = 0,
        EnabledHere = 1,
        EnabledElsewhere = 2,
        Count
    };
    Q_ENUM_NS( WifiState )

    enum class CANTerminationState : int32_t
    {
        Off = 0,
        On = 1,
        Count
    };
    Q_ENUM_NS( CANTerminationState  )

    // PENDING - Must be kept aligned with SDUDisplay/GUI SoftkeyViewModel.h
    // Gearbox State with no qualifier is as given
    // <State>To<State> means it is changing to the next gear
    enum class SoftkeyState : int32_t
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

        // Hybrid States (Split Soft-key)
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

        // Don't miss adding new states to SoftkeyViewModel::StateIsValid!
    };
    Q_ENUM_NS( SoftkeyState )

    enum class MenuBackground : int32_t
    {
        Red,
        Blue,
        DarkBlue,
        LightBlue,
        HJBlue,
        DarkPurpleBlue,
    };
    Q_ENUM_NS( MenuBackground )

    enum class NotificationLayout : int32_t
    {
        SingleText = 0,
        DoubleText = 1,
        TextAndIcon = 2,
        DoubleIcon = 3,
        TextAndDoubleIcon = 4,
        SingleIcon = 5,
        DoubleTextAndIcon = 6,
        Count,
        // This is never sent on the wire but it's a nicer state to initialise to:
        None = Count
    };
    Q_ENUM_NS( NotificationLayout )

    enum class NotificationLevel : int32_t
    {
        None = 0,
        AlertWarning = 1,
        AlertAlarm = 2,
        InfoConfirmation = 1,
        InfoGuidance = 2,
        Count
    };
    Q_ENUM_NS( NotificationLevel )

    enum class GPSState : int32_t
    {
        NoFix = 0,
        OKFix = 1,
        GoodFix = 2,
        NotRelevant = 3,
        Count
    };
    Q_ENUM_NS( GPSState )

    enum class LockState : int32_t
    {
        NotLockable = 0,
        Unlocked = 1,
        Locked = 2,
        Count
    };
    Q_ENUM_NS( LockState )

    enum class ControlModeAndAction : int32_t
    {
        ThrustManoeuvring,
        ThrustHold,
        Velocity,
        VelocityHold,
        StationKeepingHold,
        StationKeepingManoeuvring,
        VirtualAnchorHold,
        VirtualAnchorManoeuvring,
        AdvancedControlExternalManoeuvring,
        AdvancedControlExternalHold,
        ThrustExternalManoeuvring,
        ThrustExternalHold,
        HeadingAndVelocityManoeuvring,
        // This is a Zero / Null Thrust "Limbo" State
        HeadingAndVelocityHold,
        Count
    };
    Q_ENUM_NS( ControlModeAndAction )

    /// QML only enums:
    enum class ControlType : int32_t
    {
        InControl = 0,
        Target = 1,
        Input = 2,
        Count
    };
    Q_ENUM_NS( ControlType )

    enum class InputType : int32_t
    {
        Unknown = 0,
        Wheel = 1,
        ApEngaged = 2,
        ApDisengaged = 3,
        Boat = 4,
        BoatWithPulse = 5,
        BoatWithArrow = 6,
        Anchor = 7,
        BoatWithForwardArrow = 8,
        Count
    };
    Q_ENUM_NS( InputType )

    enum class LeverType : int32_t
    {
        Unknown = 0,
        Separate = 1,
        Combined = 2,
        Mixed = 3,
        Count
    };
    Q_ENUM_NS( LeverType )

    enum class MixedLeverOrientation : int32_t
    {
        Unknown = 0,
        ThrottleRight = 1,
        ThrottleLeft = 2,
        ThrottleOuter = 3,
        ThrottleInner = 4,
        DualThrottleRight = 5,
        DualThrottleLeft = 6,
        Count
    };
    Q_ENUM_NS( MixedLeverOrientation )

    enum class AdjustmentType : int32_t
    {
        Unknown = 0,
        Vertical = 1,
        BipolarVertical = 2,
        BipolarHorizontal = 3,
        EnableDisable = 4,
        Integer = 5,
        VirtualAnchorThrowLength = 6,
        PropulsionLinePowerModeLock = 7,
        Count
    };
    Q_ENUM_NS( AdjustmentType )

    // Not the same as AVX3Types!
    enum class PropulsionLineMode : int32_t
    {
        Unknown = 0,
        NotFitted = 1,
        Initial = 2,
        ThrottleShutdown = 3,
        Local = 4,
        Backup = 5,
        Remote = 6,
        Direct1 = 7,
        Direct2 = 8,
        Direct3 = 9,
        Count
    };
    Q_ENUM_NS( PropulsionLineMode )

    enum class RegistrationStatus : int32_t
    {
        Unknown = 0,
        Exempt = 1,
        UpToDate = 2,
        Required = 3,
        Mismatch = 4,
        RequiredWithUpdateData = 5,
        Count
    };
    Q_ENUM_NS( RegistrationStatus )

    enum class SupportProcedureState : int32_t
    {
        Starting = 0,
        InProgress = 1,
        Succeeded = 2,
        Failed = 3,
        SucceededWithErrors = 4,
        Count
    };
    Q_ENUM_NS( SupportProcedureState )

    enum class SoftwareCompatibilityResult : int32_t
    {
        Checking = 0,
        AutomaticUpdateRequired = 1,
        AutomaticUpdateNotAllowed = 2,
        Count
    };
    Q_ENUM_NS( SoftwareCompatibilityResult )

    enum class JetSetupStageState : int32_t
    {
        EnteringSetup = 0,
        Ready = 1,
        RequestDrive = 2,
        MeasuringIDeadband = 3,
        MeasuringEndStops = 4,
        Finish = 5,
        Count
    };
    Q_ENUM_NS( JetSetupStageState )

    // Must be kept aligned with the AVX3Type which is used to Display text on the LCU
    enum class JetSetupResult : int32_t
    {
        Measuring = 0,
        Succeed = 1,
        WrongDirection = 2,
        InvalidMeasurement = 3,
        TooFarFromMiddle = 4,
        FailedCommanding = 5,
        MaximumCurrentReached = 6,
        Count
    };
    Q_ENUM_NS( JetSetupResult )

    // This enum refers to the Navigation control button function during Remote Backup
    enum class ReverseThrustControlOption: int32_t
    {
        Unknown = 0,
        ReverseControl = 1,
        ThrottleControl = 2,
        Count
    };
    Q_ENUM_NS( ReverseThrustControlOption )

    // Must be kept aligned with the HJTypes::IncDec
    // A demand/output to an Increment/Decrement controller.
    enum class IncDec: int32_t
    {
        None = 0,
        Increment = 1,
        Decrement = 2,
        Invalid = 3,
        Count
    };
    Q_ENUM_NS( IncDec )

    enum class BackupLocation
    {
        NoneInBackup = 0,
        Port = 1,
        Starboard = 2,
        All = 3,
        Count
    };
    Q_ENUM_NS( BackupLocation )


    enum class BatteryCharge : int32_t
    {
        Unknown = 0,
        High = 1,
        Medium = 2,
        Low = 3,
        Count
    };
    Q_ENUM_NS( BatteryCharge )

    enum class BatteryStatus : uint8_t
    {
        Unknown = 0,
        Disconnected,
        Discharging,
        Charging,
        Count
    };
    Q_ENUM_NS( BatteryStatus )

    enum class PowerSupplyStatus : uint8_t
    {
        None = 0,
        GensetCharging,
        EngineCharging,
        ShoreCharging,
        Count
    };
    Q_ENUM_NS( PowerSupplyStatus )

    enum class ShoreChargingLockState : uint8_t
    {
        NotFitted = 0,
        Unlocked,
        LockOrUnlockInProgress,
        Locked,
        Fault,
        Count
    };
    Q_ENUM_NS( ShoreChargingLockState )

    enum class ShoreChargingPlugState : uint8_t
    {
        NotFitted = 0,
        NotConnected,
        Connected,
        Count
    };
    Q_ENUM_NS( ShoreChargingPlugState )

    enum class ShoreChargingState : uint8_t
    {
        NotFitted = 0,
        PlugNotConnected,
        SignalToConnectPlug,
        ConnectedWithPermissionToCharge,
        StartCharging,
        Charging,
        StopCharging,
        SignalToRemovePlug,
        ChargingWarning,
        ChargingFault,
        Count
    };
    Q_ENUM_NS( ShoreChargingState )

    // Must be kept aligned with CommonFeedbackViewModel::HybridColourID in SDUDisplay.
    enum class HybridColourID : int32_t
    {
        Fault = 0,
        Green,
        Blue,
        Orange,
        DarkGreen,
        Brown,
        FlashingFault,
        FlashingGreen,
        FlashingBlue,
        FlashingOrange,
        FlashingDarkGreen,
        FlashingBrown,
        Count
    };
    Q_ENUM_NS( HybridColourID )

    enum class ShaftBrakeStatus : int32_t
    {
        Active = 0,
        Inhibited,
        Failed,
        Inactive,
        Error = 6,
        NotFitted,
    };
    Q_ENUM_NS( ShaftBrakeStatus )

    // Role of the waterjet. Also defines its physical configuration.
    enum class JetRole : int32_t
    {
        Normal = 0,
        SteeringBoost = 1,
        Boost = 2,
        Unknown = 3,
        Count
    };
    Q_ENUM_NS( JetRole )

    enum class JETfighterStatus : int32_t
    {
        NotFitted = 0,
        Active = 1,
        Inactive = 2,
        Priming = 3,
        Count
    };
    Q_ENUM_NS( JETfighterStatus )


    enum class RPMContext : int32_t
    {
        EngineStopped = 0,
        Engine = 1,
        EngineEquivalent = 2,
        JetShaft = 3,
        ZeroThrustElectricStop = 4,
        Count
    };
    Q_ENUM_NS( RPMContext )

    class QMLWrapper : public QObject
    {
        // Force the build system to run moc on this file
        Q_GADGET
    public:
        static void Register()
        {
            qmlRegisterUncreatableMetaObject( SDUGUITypes::staticMetaObject,
                                              "SDUGUITypes", 1, 0,
                                              "SDUGUITypes",
                                              "Error: a namespace is not creatable (SDUGUITypes)"
            );
        }
    };

    // On-wire only enums (not exposed to QML):
    enum class NotificationIcon : int32_t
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
        Count
    };

    enum class SetPointTrackingZoom : int32_t
    {
        Coarse = 0,
        Fine = 1,
        Count
    };

}
