/// Protocol level HJTypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/HJTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::HJTypes
{
    // Enums

    // Boot message
    enum class BootMessageID : uint8_t
    {
        // 0x0: DEPRECATED - Uses old 48-bit GUIDs - use new 'Find Nodes' with 32-bit GUIDs instead
        DEPRECATEDCommandFindNodes = 0,
        // 0x1: DEPRECATED - Uses old 48-bit GUIDs - use new 'Find Nodes' with 32-bit GUIDs instead
        DEPRECATEDResponseNode,
        // 0x2
        CommandSelect,
        // 0x3
        ResponseSelected,
        // 0x4
        CommandStartWrite,
        // 0x5
        ResponseStarted,
        // 0x6
        CommandWrite,
        // 0x7
        ResponseWrittenUNUSED,
        // 0x8
        CommandGetCRC,
        // 0x9
        ResponseCRC,
        // 0xa
        CommandGo,
        // 0xb
        ResponseDone,
        // 0xc
        CommandExit,
        // 0xd
        ResponseExiting,
        // 0xe
        CommandDeselect,
        // 0xf
        ResponseDeselected,
        // 0x10
        CommandPingBoot,
        // 0x11
        ResponseBootPong,
        // 0x12
        CommandGetBootStatus,
        // 0x13
        ResponseBootStatus,
        // 0x14
        CommandFindNodes,
        // 0x15
        ResponseNodeFound,
        // 0x1a
        CommandGetPackageVersion = 26,
        // 0x1b
        ResponsePackageVersion,
        // 0x1c
        CommandGetAppVersion,
        // 0x1d
        ResponseAppVersion,
        // 0x1e
        CommandGetBootVersion,
        // 0x1f
        ResponseBootVersion,
        // 0x20
        CommandUnlockReset,
        // 0x21
        ResponseUnlockedUNUSED,
        // 0x22
        CommandResetProcessor,
        // 0x23
        ResponseResetUNUSED,
    };

    const char* ToString(BootMessageID myBootMessageID, bool abbreviated = false);
    BootMessageID StringTo(const char* pinput, HamJet::Types::HJTypes::BootMessageID fallback);
    static constexpr uint8_t BootMessageIDWidth = 8;

    // Codes for special warm-reset instructions from App => Boot-Loader.
    // Format is effectively IIII~IIII
    // Where IIII = Instruction Code.
    // The NOT-check-nybble limits the number of these to a maximum of 16.
    enum class BootInstructionCode : uint8_t
    {
        // 0xf
        NoOp = 15,
        // 0x1e
        WritePin = 30,
    };

    const char* ToString(BootInstructionCode myBootInstructionCode, bool abbreviated = false);
    BootInstructionCode StringTo(const char* pinput, HamJet::Types::HJTypes::BootInstructionCode fallback);
    static constexpr uint8_t BootInstructionCodeWidth = 8;

    // Specifies a Node F/W type AND its current H/W-S/W interface for the
    // HJ-Generic Product Family.
    // Whenever a H/W change is made that is incompatible with existing S/W a new
    // number is allocated.
    // There is no partitioning of this number space into Node types - you just
    // allocate the next available number.
    enum class EnvironmentDescriptor : uint16_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        // 0x1
        E1_F3DiscoveryF303,
        // 0x2
        E2_F4DiscoveryF407,
        // 0x3
        E3_PLEmainF303,
        // 0x4
        E4_PLEmainF303_v1,
        // 0x5
        E5_DMIUmainF405,
        // 0x6
        E6_DMIUmainF405_v1,
        // 0x7
        E7_DMIUsecF303,
        // 0x8
        E8_DMIUsecF303_v1,
        // 0x9
        E9_PLEmainF405,
        // 0xa
        E10_PLEmainF405_v2,
        // 0xb
        E11_PLEethF469,
        // 0xc
        E12_PLEethF469_v2,
        // 0xd
        E13_ESCUmainF303,
        // 0xe
        E14_ESCUethF469,
        // 0xf
        E15_ESCUmainF303_v1,
        // 0x10
        E16_ESCUethF469_v1,
        // 0xffff: Probably unprogrammed Flash
        Unknown = 65535,
    };

    const char* ToString(EnvironmentDescriptor myEnvironmentDescriptor, bool abbreviated = false);
    EnvironmentDescriptor StringTo(const char* pinput, HamJet::Types::HJTypes::EnvironmentDescriptor fallback);
    static constexpr uint8_t EnvironmentDescriptorWidth = 16;

    // Associates an application name with an ID for the HJ-Generic Product Family.
    // Applications are specific to a Unit Micro but can support multiple
    // EnvironmentDescriptors.
    enum class AppType : uint16_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        // 0x1
        F3DiscoveryBootloader,
        // 0x2
        F4DiscoveryBootloader,
        // 0x3: Part No. 327337 (F3) or 327339 (F4)
        PLEmainBootloader,
        // 0x4: Part No. 327336 (F3) or 327343 (F4)
        PLEmainHWV,
        // 0x5: Part No. 327338 (F3) or 327341 (F4)
        PropulsionLineEmulator,
        // 0x6: Part No. 348121
        DMIUmainBootloader,
        // 0x7: Part No. 348122
        DMIUsecBootloader,
        // 0x8: Part No. 348120
        DMIUApplicationFirmware,
        // 0x9: Part No. 327340
        PLEethBootloader,
        // 0xa: Part No. 327345
        PLEethHWV,
        // 0xb: Part No. 327342
        PLEEthernetExtension,
        // 0xc: Part No. TBA
        DMIUmainHWV,
        // 0xd: Part No. TBA
        DMIUsecHWV,
        // 0xe: Part No. TBA
        ESCUControlNode,
        // 0xf: Part No. TBA
        ESCUBusGuardianNode,
        // 0x10: Part No. TBA
        ESCUmainHWV,
        // 0x11: Part No. TBA
        ESCUethHWV,
        // 0xfe
        Experiment = 254,
        // 0xffff: Probably unprogrammed Flash
        Unknown = 65535,
    };

    const char* ToString(AppType myAppType, bool abbreviated = false);
    AppType StringTo(const char* pinput, HamJet::Types::HJTypes::AppType fallback);
    static constexpr uint8_t AppTypeWidth = 16;

    // Associates a Unit Type name with an ID for the HJ-Generic Product Family.
    enum class UnitType : uint8_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        // 0x1
        PLE,
        // 0x2
        DMIU,
        // 0x3
        ESCU,
        // 0xff: Probably unprogrammed Flash
        Unknown = 255,
    };

    const char* ToString(UnitType myUnitType, bool abbreviated = false);
    UnitType StringTo(const char* pinput, HamJet::Types::HJTypes::UnitType fallback);
    static constexpr uint8_t UnitTypeWidth = 8;

    // Version Stages.
    enum class VersionStage : uint8_t
    {
        // 0x0: Release - Final Release and stable (never changes). Preferred deployment to customers.
        Release = 0,
        // 0x1: Release Candidate - Intended Release and quite stable. Allows bug-fixes but doesn't allow additional features or changes to the interface. Permitted but not recommended deployment to customers.
        ReleaseCandidate,
        // 0x2: Beta - Frozen and somewhat stable. Allows bug-fixes but doesn't allow additional features or changes to the interface. Permitted but not recommended deployment to customers
        Beta,
        // 0x3: In Development - Most volatile and unstable. Allows any change to occur. Must not be deployed to external customers.
        InDevelopment,
    };

    const char* ToString(VersionStage myVersionStage, bool abbreviated = false);
    VersionStage StringTo(const char* pinput, HamJet::Types::HJTypes::VersionStage fallback);
    static constexpr uint8_t VersionStageWidth = 4;

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect
    // Parameter Number) in SAE-J1939.
    enum class DiagnosticCode : uint16_t
    {
        // 0x0
        None = 0,
        // 0x1
        HJFirstSPN,
        // 0xb000
        FirstElectricalSystemDiagnosticCode = 45056,
        // 0xb0ff
        LastElectricalSystemDiagnosticCode = 45311,
        // 0xffff
        Invalid = 65535,
    };

    const char* ToString(DiagnosticCode myDiagnosticCode, bool abbreviated = false);
    DiagnosticCode StringTo(const char* pinput, HamJet::Types::HJTypes::DiagnosticCode fallback);
    static constexpr uint8_t DiagnosticCodeWidth = 16;

    // Error Code - Identifies the status of a diagnostic entry. Analogous to FMI
    // (Failure Mode Indicator) in SAE-J1939.
    enum class FailureCode : uint8_t
    {
        NoFailure = 0,
        Failure,
        AboveHighThresholdFailure,
        BelowLowThresholdFailure,
        LostFunctionalityFailure,
        LostRedundancyFailure,
        NeverRedundantFailure,
        NeverFunctionalFailure,
        // 0xf
        NotAvailable = 15,
    };

    const char* ToString(FailureCode myFailureCode, bool abbreviated = false);
    FailureCode StringTo(const char* pinput, HamJet::Types::HJTypes::FailureCode fallback);
    static constexpr uint8_t FailureCodeWidth = 4;

    // Non-volatile file-system directory names. This is the base type that all specific
    // systems should emulate to define their specific list of directories.
    enum class DirectoryID : uint8_t
    {
        // 0x0
        Root = 0,
        // 0xf
        Last = 15,
    };

    const char* ToString(DirectoryID myDirectoryID, bool abbreviated = false);
    DirectoryID StringTo(const char* pinput, HamJet::Types::HJTypes::DirectoryID fallback);
    static constexpr uint8_t DirectoryIDWidth = 4;

    // Types of processor resets that can occur.
    enum class ResetType : uint8_t
    {
        // 0x0: Cause of Reset could not be determined
        Unknown = 0,
        // Started up normally from cold
        Normal,
        // The watchdog fired
        Watchdog,
        // The power browned out
        Brownout,
        // Software forced a reset
        SoftwareReset,
        // Entering a Low-Power Mode (e.g. Standby; Stop) triggered a reset
        LowPowerManagement,
        // The RESET pin of the device triggered a reset
        ResetPin,
        // The device reset was triggered by an on-chip temperature sensor
        OverTemperature,
        // 0x10: Cause a Software Reset with a longer than normal boot time-out. '16' makes '@' when added to 0x30.
        ToBoot = 16,
        // 0x11: First uP Exception reset - start at 0x11 ('A' when added to 0x30)
        HardFault,
        // Access Violation error - may be Data or Instruction
        MemManageFault,
        // Bus error - may be due to Instruction Fetch, Vector Table Load, or Data Access
        BusFault,
        // Undefined Instruction error
        UsageFault,
        SoftwareInterrupt,
        NonMaskableInterrupt,
        // 0x20: The application aborted abnormally - i.e. due to a failed Trace::Assert(). '32' makes 'P' when added to 0x30.
        ProgramAbort = 32,
        // 0xff
        Invalid = 255,
    };

    const char* ToString(ResetType myResetType, bool abbreviated = false);
    ResetType StringTo(const char* pinput, HamJet::Types::HJTypes::ResetType fallback);
    static constexpr uint8_t ResetTypeWidth = 8;

    // Defines a group of products such as a Control System.
    // Used to indicate how to interpret other Identity elements (such as
    // HWDescriptor and ApplicationID).
    enum class ProductFamily : uint8_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        blueArrow,
        bA2,
        AVX3,
        // 0xfe
        HJGeneric = 254,
        // 0xff: Probably un-programmed Flash
        Unknown,
    };

    const char* ToString(ProductFamily myProductFamily, bool abbreviated = false);
    ProductFamily StringTo(const char* pinput, HamJet::Types::HJTypes::ProductFamily fallback);
    static constexpr uint8_t ProductFamilyWidth = 8;

    // Describes the type of target processor.
    // Used to check software compatibility with the actual platform.
    enum class uPType : uint8_t
    {
        // 0x0: An invalid value
        Invalid = 0,
        STM32F10x,
        STM32F2xx,
        OMAP3,
        imx6,
        // 0x3f
        STM32F3xx = 63,
        // 0x4f
        STM32F4xx = 79,
        // 0xff: Probably un-programmed Flash
        Unknown = 255,
    };

    const char* ToString(uPType myuPType, bool abbreviated = false);
    uPType StringTo(const char* pinput, HamJet::Types::HJTypes::uPType fallback);
    static constexpr uint8_t uPTypeWidth = 8;

    enum class LabelType : uint8_t
    {
        // 0x0
        Invalid = 0,
        IdentityUnitPartNumber,
        IdentityUnitSerialNumber,
        IdentityUnitRevision,
        IdentitySubAssemblyPartNumber,
        IdentitySubAssemblySerialNumber,
        IdentitySubAssemblyRevision,
    };

    const char* ToString(LabelType myLabelType, bool abbreviated = false);
    LabelType StringTo(const char* pinput, HamJet::Types::HJTypes::LabelType fallback);
    static constexpr uint8_t LabelTypeWidth = 8;

    // Defines the 'maturity' of a produced Unit.
    // Used to indicate if a Unit is OK to go on a real live vessel and actively
    // participate in vessel control.
    // Values were chosen so that 'OK' is around mid-range, and are designed as [nybble][~nybble].
    // This may or may not prove to be a useful convention to continue with. Feel free to abandon it if it becomes a pain.
    enum class UnitMaturity : uint8_t
    {
        // 0x0
        Invalid = 0,
        // 0xf
        Virgin = 15,
        // 0x69
        ReturnedFromField = 105,
        // 0x87: Good to go out in the big wide world!.
        FieldReady = 135,
        // 0xff: Probably unprogrammed Flash
        Unknown = 255,
    };

    const char* ToString(UnitMaturity myUnitMaturity, bool abbreviated = false);
    UnitMaturity StringTo(const char* pinput, HamJet::Types::HJTypes::UnitMaturity fallback);
    static constexpr uint8_t UnitMaturityWidth = 8;

    // State of a button
    enum class ButtonState : uint8_t
    {
        // 0x0
        IsUnknown = 0,
        IsUp,
        IsPressed,
        IsHeld,
        IsStuck,
        // 0x7
        IsNotFitted = 7,
    };

    const char* ToString(ButtonState myButtonState, bool abbreviated = false);
    ButtonState StringTo(const char* pinput, HamJet::Types::HJTypes::ButtonState fallback);
    static constexpr uint8_t ButtonStateWidth = 3;

    // Event caused by interpretation of received ButtonStates
    enum class ButtonEvent : uint8_t
    {
        // 0x0: The Button state did not change since last time
        None = 0,
        // The Button state just changed to Is Pressed
        Pressed,
        // The Button state just changed to Is Held
        Held,
        // The Button state just changed to Is Stuck
        Stuck,
        // The Button state just changed to Is Up from Is Pressed
        ShortPress,
        // The Button state just changed to Is Up from Is Held
        LongPress,
        // The Button state just changed to Is Up from Is Stuck
        Unstuck,
        // The Button state just changed to NotFitted
        Invalid,
    };

    const char* ToString(ButtonEvent myButtonEvent, bool abbreviated = false);
    ButtonEvent StringTo(const char* pinput, HamJet::Types::HJTypes::ButtonEvent fallback);
    static constexpr uint8_t ButtonEventWidth = 3;

    // The language used when displaying information to the user.
    enum class LanguageCode : uint8_t
    {
        // 0x0
        English = 0,
    };

    const char* ToString(LanguageCode myLanguageCode, bool abbreviated = false);
    LanguageCode StringTo(const char* pinput, HamJet::Types::HJTypes::LanguageCode fallback);
    static constexpr uint8_t LanguageCodeWidth = 7;

    enum class VesselImage : uint8_t
    {
        GenericFlatBow = 0,
        GenericPointyBow,
        // 0x3f
        Unknown = 63,
    };

    const char* ToString(VesselImage myVesselImage, bool abbreviated = false);
    VesselImage StringTo(const char* pinput, HamJet::Types::HJTypes::VesselImage fallback);
    static constexpr uint8_t VesselImageWidth = 6;

    // State of an LED
    enum class LEDState : uint8_t
    {
        // 0x0
        Off = 0,
        On,
    };

    const char* ToString(LEDState myLEDState, bool abbreviated = false);
    LEDState StringTo(const char* pinput, HamJet::Types::HJTypes::LEDState fallback);
    static constexpr uint8_t LEDStateWidth = 1;

    // State of a basic switch
    enum class SwitchState : uint8_t
    {
        // 0x0
        Invalid = 0,
        Open,
        Closed,
        NotFitted,
    };

    const char* ToString(SwitchState mySwitchState, bool abbreviated = false);
    SwitchState StringTo(const char* pinput, HamJet::Types::HJTypes::SwitchState fallback);
    static constexpr uint8_t SwitchStateWidth = 2;

    // The PCU system shall allow each Aux. relay and Throttle Idle Switch to enable different functions.
    enum class RelayFunction : uint8_t
    {
        // 0x0: Relay switch can be set to closed to enable a 24V 100mA power supply for engine related features.
        Output24V = 0,
        // Relay switch can be set to indicate when the trim tabs should be parked.
        TrimTabPark,
        // Relay switch can be set to supply (or remove) power from the Engine Ignition
        EngineIgnition,
        // Relay switch can be set to start the Engine
        EngineStart,
        // Relay switch can be set to indicate when the propulsion line has a fault.
        PropulsionLineFault,
        // Relay switch can be set to indicate when the AVX System has a fault.
        SystemFault,
        // Relay switch can be set to indicate when the Jet Control Unit has a fault.
        JetFault,
        // Relay switch can be set to run a lubrication pump.
        RunLubricationPump,
        // Relay switch can be set to indicate when the PCU is in Local Control Mode.
        LocalControl,
        // Relay switch can be set to indicate when the Start interlock is active.
        StartInterlock,
        // Relay switch can be set to indicate when the throttle lever is at idle.
        IdleSwitch,
        // Relay switch can be set to indicate when the throttle demand has exceeded a configurable threshold.
        HighThrottleSwitch,
        // The Aux. Relay switch can be set to enable bow thruster activation.
        BowThrusterEnable,
        NotFitted,
        // Relay switch can be set to indicate when the PCU is in Backup or Local Control Mode.
        BackupOrLocalControl,
    };

    const char* ToString(RelayFunction myRelayFunction, bool abbreviated = false);
    RelayFunction StringTo(const char* pinput, HamJet::Types::HJTypes::RelayFunction fallback);
    static constexpr uint8_t RelayFunctionWidth = 4;

    // Generalised Output Functions. Each Function may be assigned to none, one, or multiple Output(s).
    // Which Outputs and Functions are available depends on the Node App and the Hardware it is running on.
    enum class OutputFunction : uint8_t
    {
        // 0x0: On some Outputs will enable a 24V 100mA power supply for engine related features.
        AlwaysActive = 0,
        // Indicate when the trim tabs should be parked.
        TrimTabPark,
        // Supply (or remove) power from the Engine Ignition
        EngineIgnition,
        // Start the Engine
        EngineStart,
        // Indicate when there is a Fault with Propulsion-Line Control.
        PropulsionLineFault,
        // Indicate when the AVX System has a fault.
        SystemFault,
        // Indicate when there is a Fault with Jet Control.
        JetFault,
        // Run a lubrication pump when the Jet Shaft is expected to be spinning.
        RunLubricationPump,
        // Indicate when the Propulsion-Line is in Local Control Mode.
        PropulsionLineInLocalControl,
        // Indicate when the Start interlock is active.
        EngineStartInterlock,
        // Indicate when the throttle lever is at idle.
        IdleSwitch,
        // Indicate when the throttle demand has exceeded a configurable threshold.
        HighThrottleSwitch,
        // Enable bow thruster activation.
        BowThrusterEnable,
        // Drive the Gearbox's Drive Solenoid
        DriveGearboxSolenoid,
        // Drive the Gearbox's Neutral Solenoid
        NeutralGearboxSolenoid,
        // Drive the Gearbox's Backflush Solenoid
        BackflushGearboxSolenoid,
        // Inc/Dec Throttle Increment Output
        IncrementThrottle,
        // Inc/Dec Throttle Decrement Output
        DecrementThrottle,
        // Primary/Secondary Throttle Select Output. Active means Primary.
        ThrottleSelect,
        // Indicate when the Propulsion-Line is in Backup Control Mode.
        PropulsionLineInBackupControl,
        // Indicate when the Propulsion-Line is in Backup or Local Control Mode.
        PropulsionLineInBackupOrLocalControl,
        // Indicate when the engine is in Running State.
        EngineRunning,
        // Drive the Engage solenoid for the Auxiliary Clutch
        AuxiliaryClutchEngage,
        // Drive the Disengage solenoid for the Auxiliary Clutch
        AuxiliaryClutchDisengage,
        // JETfighter is available for fire fighting.
        FiFiAvailable,
        // JETfighter is active.
        FiFiActive,
        // JETfighter is active in pump station mode.
        FiFiPumpStationActive,
        // JETfighter is activated and priming.
        FiFiPriming,
        // An interlock from JETfighter to the Fire-Fighting System pump clutch to control clutch engagement.
        FFSPumpClutchInterlock,
        // JETfighter is requesting the high gearbox ratio. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
        HighRatioGearbox,
        // JETfighter is requesting the low gearbox ratio. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
        LowRatioGearbox,
        // This signal is a mirror of the High Ratio Gearbox Feedback signal input.
        HighRatioGearboxFeedbackMirror,
        // Drive the Shaft Brake's Engagement
        DriveShaftBrake,
        // JETfighter is activated (Priming or Active).
        FiFiActivated,
        // The Fire-Fighting System pump clutch alarm is present. The fire pump clutch is erroneously engaged when not requested.
        FFSPumpClutchAlarm,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(OutputFunction myOutputFunction, bool abbreviated = false);
    OutputFunction StringTo(const char* pinput, HamJet::Types::HJTypes::OutputFunction fallback);
    static constexpr uint8_t OutputFunctionWidth = 8;

    // Generalised Input Functions. Each Function is assignable to a single Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    enum class InputFunction : uint8_t
    {
        // When active, will inhibit Gearbox Shifts
        GearboxShiftInhibit1 = 0,
        // A second Function with identical behaviour to Gearbox Shift Inhibit 1
        GearboxShiftInhibit2,
        // Whether the Gearbox has engaged Drive
        DriveGearboxFeedback,
        // Whether the Gearbox has engaged Neutral
        NeutralGearboxFeedback,
        // Whether the Gearbox has engaged Backflush
        BackflushGearboxFeedback,
        // Whether the Gearbox has engaged the Auxiliary Clutch
        AuxiliaryClutchFeedback,
        // When active, will inhibit Auxiliary Clutch Engagement
        AuxiliaryClutchEngageInhibit,
        // The fire fighting system is primed and ready for fire fighting.
        FFSSystemReady,
        // The fire pump clutch is engaged.
        FFSPumpClutchEngaged,
        // JETfighter pump station mode request. Only used by fire fighting systems which require pump station mode.
        FiFiPumpStationRequest,
        // The fire fighting system is requesting JETfighter active mode. This is used for systems with no FFCU.
        FiFiRequest,
        // The fire fighting system has a fault which renders the system inoperable.
        FFSSystemFault,
        // Feedback from the gearbox that the high gearbox ratio is engaged. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
        HighRatioGearboxFeedback,
        // Whether the Shaft Brake has engaged
        ShaftBrakeEngaged,
        // Whether the shaft Brake has Failed
        ShaftBrakeFailed,
        // When active, will inhibit Shaft Brake
        ShaftBrakeInhibit,
        // The fire fighting system allows fire fighting.
        FFSSystemAllowed,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(InputFunction myInputFunction, bool abbreviated = false);
    InputFunction StringTo(const char* pinput, HamJet::Types::HJTypes::InputFunction fallback);
    static constexpr uint8_t InputFunctionWidth = 8;

    // Generalised Analog Output Functions. Each Function may be assigned to none, one, or multiple Analog Output(s).
    // Which Outputs and Functions are available depends on the Node App and the Hardware it is running on.
    enum class AnalogOutputFunction : uint8_t
    {
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(AnalogOutputFunction myAnalogOutputFunction, bool abbreviated = false);
    AnalogOutputFunction StringTo(const char* pinput, HamJet::Types::HJTypes::AnalogOutputFunction fallback);
    static constexpr uint8_t AnalogOutputFunctionWidth = 8;

    // Generalised Analog Input Functions. Each Function is assignable to a single Analog Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    enum class AnalogInputFunction : uint8_t
    {
        // The Throttle Demand supplied by the external FFS when in JETfighter Pump Station Mode.
        PumpStationThrottleDemand = 0,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(AnalogInputFunction myAnalogInputFunction, bool abbreviated = false);
    AnalogInputFunction StringTo(const char* pinput, HamJet::Types::HJTypes::AnalogInputFunction fallback);
    static constexpr uint8_t AnalogInputFunctionWidth = 8;

    // A discrete value. Discrete values are used to represent parameters that may
    // be in error or may not be installed, and to represent commands that may be omitted.
    enum class Discrete : uint8_t
    {
        // 0x0: Disabled/Off/Passive/Unavailable/Disengaged
        Off = 0,
        // Enabled/On/Active/Available/Engaged
        On,
        // Error indicator
        Error,
        // Not able to be read/set, not installed, or not relevant
        NotFitted,
    };

    const char* ToString(Discrete myDiscrete, bool abbreviated = false);
    Discrete StringTo(const char* pinput, HamJet::Types::HJTypes::Discrete fallback);
    static constexpr uint8_t DiscreteWidth = 2;

    enum class ThrottleSurface : uint8_t
    {
        // 0x0
        Invalid = 0,
        Primary,
        Secondary,
        IncrementDecrement,
    };

    const char* ToString(ThrottleSurface myThrottleSurface, bool abbreviated = false);
    ThrottleSurface StringTo(const char* pinput, HamJet::Types::HJTypes::ThrottleSurface fallback);
    static constexpr uint8_t ThrottleSurfaceWidth = 2;

    enum class ThrottleType : uint8_t
    {
        // 0x0
        Invalid = 0,
        Unset,
        Voltage,
        Current,
        Frequency,
        PWM,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(ThrottleType myThrottleType, bool abbreviated = false);
    ThrottleType StringTo(const char* pinput, HamJet::Types::HJTypes::ThrottleType fallback);
    static constexpr uint8_t ThrottleTypeWidth = 4;

    enum class AnalogIOType : uint8_t
    {
        Voltage = 0,
        Current,
        Frequency,
        PWM,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(AnalogIOType myAnalogIOType, bool abbreviated = false);
    AnalogIOType StringTo(const char* pinput, HamJet::Types::HJTypes::AnalogIOType fallback);
    static constexpr uint8_t AnalogIOTypeWidth = 4;

    // The method used to detect whether the propulsion-line has hydraulic power.
    enum class HydraulicPowerDetectionMethod : uint8_t
    {
        // 0x0
        Invalid = 0,
        GearboxFeedback,
        JetShaftRPMInput,
        EngineRunningInput,
        EngineRPMInput,
        HydraulicPressureInput,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(HydraulicPowerDetectionMethod myHydraulicPowerDetectionMethod, bool abbreviated = false);
    HydraulicPowerDetectionMethod StringTo(const char* pinput, HamJet::Types::HJTypes::HydraulicPowerDetectionMethod fallback);
    static constexpr uint8_t HydraulicPowerDetectionMethodWidth = 3;

    // The method used to detect whether the propulsion-line has thrust.
    enum class ThrustDetectionMethod : uint8_t
    {
        // 0x0
        Invalid = 0,
        GearboxFeedback,
        JetShaftRPMInput,
        EngineRunningInput,
        EngineRPMInput,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(ThrustDetectionMethod myThrustDetectionMethod, bool abbreviated = false);
    ThrustDetectionMethod StringTo(const char* pinput, HamJet::Types::HJTypes::ThrustDetectionMethod fallback);
    static constexpr uint8_t ThrustDetectionMethodWidth = 3;

    // Types of protocol used to communicate with external systems such
    // as Integrated Bridge Systems.
    enum class ExternalProtocolType : uint8_t
    {
        // 0x0
        Invalid = 0,
        // 0x1
        HJXCP,
    };

    const char* ToString(ExternalProtocolType myExternalProtocolType, bool abbreviated = false);
    ExternalProtocolType StringTo(const char* pinput, HamJet::Types::HJTypes::ExternalProtocolType fallback);
    static constexpr uint8_t ExternalProtocolTypeWidth = 7;

    enum class AutopilotInputType : uint8_t
    {
        // 0x0
        Invalid = 0,
        BangBang,
        Analog,
        // 0x3
        NotFitted,
    };

    const char* ToString(AutopilotInputType myAutopilotInputType, bool abbreviated = false);
    AutopilotInputType StringTo(const char* pinput, HamJet::Types::HJTypes::AutopilotInputType fallback);
    static constexpr uint8_t AutopilotInputTypeWidth = 2;

    enum class DEPRECATEDAutopilotFeedbackType : uint8_t
    {
        // 0x0
        Invalid = 0,
        Voltage,
        Frequency,
        // 0x3
        NotFitted,
    };

    const char* ToString(DEPRECATEDAutopilotFeedbackType myDEPRECATEDAutopilotFeedbackType, bool abbreviated = false);
    DEPRECATEDAutopilotFeedbackType StringTo(const char* pinput, HamJet::Types::HJTypes::DEPRECATEDAutopilotFeedbackType fallback);
    static constexpr uint8_t DEPRECATEDAutopilotFeedbackTypeWidth = 2;

    enum class AutopilotFeedbackType : uint8_t
    {
        // 0x0
        Invalid = 0,
        Voltage,
        Frequency,
        PWM,
        Current,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(AutopilotFeedbackType myAutopilotFeedbackType, bool abbreviated = false);
    AutopilotFeedbackType StringTo(const char* pinput, HamJet::Types::HJTypes::AutopilotFeedbackType fallback);
    static constexpr uint8_t AutopilotFeedbackTypeWidth = 4;

    enum class AnalogOutputSource : uint8_t
    {
        // 0x0
        Invalid = 0,
        SteeringFeedback,
        RemoteSteeringInput,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(AnalogOutputSource myAnalogOutputSource, bool abbreviated = false);
    AnalogOutputSource StringTo(const char* pinput, HamJet::Types::HJTypes::AnalogOutputSource fallback);
    static constexpr uint8_t AnalogOutputSourceWidth = 4;

    enum class AutopilotState : uint8_t
    {
        // 0x0
        NoRequest = 0,
        Error,
        Engaged,
        Disengaged,
    };

    const char* ToString(AutopilotState myAutopilotState, bool abbreviated = false);
    AutopilotState StringTo(const char* pinput, HamJet::Types::HJTypes::AutopilotState fallback);
    static constexpr uint8_t AutopilotStateWidth = 2;

    // State of a Gearbox. Abbreviations should be one character only.
    enum class GearboxState : uint8_t
    {
        // 0x0
        Unknown = 0,
        Backflush,
        Neutral,
        Drive,
        AutoNeutral,
        AutoDrive,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(GearboxState myGearboxState, bool abbreviated = false);
    GearboxState StringTo(const char* pinput, HamJet::Types::HJTypes::GearboxState fallback);
    static constexpr uint8_t GearboxStateWidth = 3;

    // The method for controlling the connected gearbox.
    enum class GearboxOutputType : uint8_t
    {
        // Drive and neutral gears only, controlled by a single drive solenoid
        OneSolenoid = 0,
        // Drive, neutral, and backflush gears. One solenoid controls drive and the other controls backflush.
        TwoSolenoid,
        // Drive, neutral, and backflush. One solenoid for each position.
        ThreeSolenoid,
        // No transmission
        NotFitted,
    };

    const char* ToString(GearboxOutputType myGearboxOutputType, bool abbreviated = false);
    GearboxOutputType StringTo(const char* pinput, HamJet::Types::HJTypes::GearboxOutputType fallback);
    static constexpr uint8_t GearboxOutputTypeWidth = 2;

    // Describes the feedback wired from the gearbox to PCU.
    enum class GearboxFeedbackType : uint8_t
    {
        // Simulates the feedback based on the demand
        Simulated = 0,
        // A single line asserted when in neutral. When 'Not in Neutral' (NiN) we are in drive or backflush
        OneSignal,
        // Two lines, one asserted in drive and one in backflush.
        TwoSignal,
        // Simulates the feedback based on the demand (same as Simulated)
        NotFitted,
    };

    const char* ToString(GearboxFeedbackType myGearboxFeedbackType, bool abbreviated = false);
    GearboxFeedbackType StringTo(const char* pinput, HamJet::Types::HJTypes::GearboxFeedbackType fallback);
    static constexpr uint8_t GearboxFeedbackTypeWidth = 2;

    // Shaft Direction. Represents the direction of a shaft referenced to the waterjet.
    enum class ShaftDirection : uint8_t
    {
        // 0x0: The sensor is not designed to detect shaft direction
        Unknown = 0,
        // 0x1: The shaft is spinning in reverse. The waterjet is not developing thrust.
        Reverse,
        // 0x2: The shaft is currently stopped. The corresponding shaft speed
        Stopped,
        // 0x3: The shaft is spinning in the forward direction. The waterjet may be developing thrust.
        Forward,
        // 0xe: Error
        Error = 14,
        // 0xf: No sensor is fitted to this shaft
        NotFitted,
    };

    const char* ToString(ShaftDirection myShaftDirection, bool abbreviated = false);
    ShaftDirection StringTo(const char* pinput, HamJet::Types::HJTypes::ShaftDirection fallback);
    static constexpr uint8_t ShaftDirectionWidth = 4;

    // A demand/output to (or feedback from) an Increment/Decrement controller.
    enum class IncDec : uint8_t
    {
        // 0x0
        None = 0,
        Increment,
        Decrement,
        Invalid,
    };

    const char* ToString(IncDec myIncDec, bool abbreviated = false);
    IncDec StringTo(const char* pinput, HamJet::Types::HJTypes::IncDec fallback);
    static constexpr uint8_t IncDecWidth = 2;

    // The location of the propulsion-line on the vessel. The maximum length for abbreviated Propulsion-Line Locations is 8 chars.
    // Caution: some code assumes that the valid Propulsion-Line Locations are contiguous from 0 to (Count-1)
    // in order to loop over all possible Propulsion-Lines.
    enum class PropulsionLineLocation : uint8_t
    {
        // 0x0
        PortOuter = 0,
        StarboardOuter,
        PortInner,
        StarboardInner,
        Centre,
        CentrePort,
        CentreStarboard,
        // 0x7
        Unknown,
        // 0x7
        Count = 7,
    };

    const char* ToString(PropulsionLineLocation myPropulsionLineLocation, bool abbreviated = false);
    PropulsionLineLocation StringTo(const char* pinput, HamJet::Types::HJTypes::PropulsionLineLocation fallback);
    static constexpr uint8_t PropulsionLineLocationWidth = 3;

    // Role of the waterjet. Also defines its physical configuration.
    enum class JetRole : uint8_t
    {
        // 0x0: Normal Jet - has both steering nozzle and reverse duct.
        Normal = 0,
        // 0x1: Boost Jet with steering nozzle but no reverse duct.
        SteeringBoost,
        // 0x2: Boost Jet with neither steering nozzle or reverse duct.
        Boost,
        // 0x3
        Unknown,
        // 0x3
        Count = 3,
    };

    const char* ToString(JetRole myJetRole, bool abbreviated = false);
    JetRole StringTo(const char* pinput, HamJet::Types::HJTypes::JetRole fallback);
    static constexpr uint8_t JetRoleWidth = 2;

    // Location of the control set.
    enum class ControlSetLocation : uint8_t
    {
        // 0x0: Control set is on the console.
        Console = 0,
        // 0x1: Control set is on a seat.
        Seat,
    };

    const char* ToString(ControlSetLocation myControlSetLocation, bool abbreviated = false);
    ControlSetLocation StringTo(const char* pinput, HamJet::Types::HJTypes::ControlSetLocation fallback);
    static constexpr uint8_t ControlSetLocationWidth = 1;

    // DEPRECATED - Not to be used for new messages.
    // Type of control set.
    enum class DEPRECATEDControlSetType : uint8_t
    {
        // 0x0: Control set is Standard (Helm + Levers).
        Standard = 0,
        // 0x1: Control set is a ThreeAxis controller.
        ThreeAxis,
        // 0x2: Control set is individual per-Propulsion-Line S/R/T.
        Targeted,
        // 0x3
        None,
    };

    const char* ToString(DEPRECATEDControlSetType myDEPRECATEDControlSetType, bool abbreviated = false);
    DEPRECATEDControlSetType StringTo(const char* pinput, HamJet::Types::HJTypes::DEPRECATEDControlSetType fallback);
    static constexpr uint8_t DEPRECATEDControlSetTypeWidth = 2;

    // Type of control set.
    enum class ControlSetType : uint8_t
    {
        // 0x0: Control set is Standard (Helm + Levers).
        Standard = 0,
        // Control set is a ThreeAxis controller.
        ThreeAxis,
        // Control set is individual per-Propulsion-Line S/R/T.
        Targeted,
        // Control set uses Advanced Navigation-based Control Modes such as Heading and Velocity, etc.
        Navigation,
        // Control set specifically for Throttle control (e.g. Boost Lever or Throttle portion of XCIU Standard Control)
        Throttle,
        // 0x7
        None = 7,
    };

    const char* ToString(ControlSetType myControlSetType, bool abbreviated = false);
    ControlSetType StringTo(const char* pinput, HamJet::Types::HJTypes::ControlSetType fallback);
    static constexpr uint8_t ControlSetTypeWidth = 3;

    // Type of control mode. The maximum length for abbreviated Control Mode is 8 chars
    enum class ControlMode : uint8_t
    {
        // 0x0
        Thrust = 0,
        Velocity,
        VirtualAnchor,
        StationKeeping,
        AdvancedControlExternal,
        ThreeAxisExternal,
        StabilisedHelm,
        HeadingAndVelocity,
        HeadingAndSurgeThrust,
        YawThrustAndVelocity,
        Number,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(ControlMode myControlMode, bool abbreviated = false);
    ControlMode StringTo(const char* pinput, HamJet::Types::HJTypes::ControlMode fallback);
    static constexpr uint8_t ControlModeWidth = 4;

    // Type of Control Action in each control mode
    enum class ControlAction : uint8_t
    {
        // 0x0
        Manoeuvring = 0,
        Holding,
        Transiting,
        // 0x3
        Invalid,
    };

    const char* ToString(ControlAction myControlAction, bool abbreviated = false);
    ControlAction StringTo(const char* pinput, HamJet::Types::HJTypes::ControlAction fallback);
    static constexpr uint8_t ControlActionWidth = 2;

    // Specifies if demands and feedback are represented as Vectored X/Y ('Thrust Vector'), or Steering, Reverse and Throttle ('Direct Surface')
    enum class ControlMethod : uint8_t
    {
        // 0x0
        DirectSurface = 0,
        ThrustVector,
    };

    const char* ToString(ControlMethod myControlMethod, bool abbreviated = false);
    ControlMethod StringTo(const char* pinput, HamJet::Types::HJTypes::ControlMethod fallback);
    static constexpr uint8_t ControlMethodWidth = 2;

    // Type of set-point.
    enum class SetpointType : uint8_t
    {
        Tracking = 0,
        PositionAndHeading,
        Mooring,
        HeadingOnly,
        // 0xf
        None = 15,
    };

    const char* ToString(SetpointType mySetpointType, bool abbreviated = false);
    SetpointType StringTo(const char* pinput, HamJet::Types::HJTypes::SetpointType fallback);
    static constexpr uint8_t SetpointTypeWidth = 4;

    // PropulsionLine target for a control input
    enum class InputTarget : uint8_t
    {
        // 0x0
        Centre = 0,
        Port,
        Starboard,
        All,
        // 0x7
        None = 7,
    };

    const char* ToString(InputTarget myInputTarget, bool abbreviated = false);
    InputTarget StringTo(const char* pinput, HamJet::Types::HJTypes::InputTarget fallback);
    static constexpr uint8_t InputTargetWidth = 3;

    // PropulsionLine target for a control input
    enum class MixedLeverOrientation : uint8_t
    {
        // 0x0
        ThrottleRight = 0,
        ThrottleLeft,
        ThrottleOuter,
        ThrottleInner,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(MixedLeverOrientation myMixedLeverOrientation, bool abbreviated = false);
    MixedLeverOrientation StringTo(const char* pinput, HamJet::Types::HJTypes::MixedLeverOrientation fallback);
    static constexpr uint8_t MixedLeverOrientationWidth = 3;

    // The Type of a Helm control input.
    // Deprecated as it is unused in favour of inferring from the Unit Type in System Code.
    // In Field Support and Project Designer, an extended version is used to properly support
    // the extended set of Helm Types, such as Tiller and SteeringJoystick.
    enum class DEPRECATEDHelmType : uint8_t
    {
        // 0x0
        Wheel = 0,
        Joystick,
    };

    const char* ToString(DEPRECATEDHelmType myDEPRECATEDHelmType, bool abbreviated = false);
    DEPRECATEDHelmType StringTo(const char* pinput, HamJet::Types::HJTypes::DEPRECATEDHelmType fallback);
    static constexpr uint8_t DEPRECATEDHelmTypeWidth = 1;

    // The Type of a Helm control input.
    // Has a 1:1 mapping to a Helm Unit Type.
    enum class HelmType : uint8_t
    {
        // 0x0: HWU
        Wheel = 0,
        // HJU
        Joystick,
        // HTU
        Tiller,
        // SJU
        SteeringJoystick,
    };

    const char* ToString(HelmType myHelmType, bool abbreviated = false);
    HelmType StringTo(const char* pinput, HamJet::Types::HJTypes::HelmType fallback);
    static constexpr uint8_t HelmTypeWidth = 4;

    // Approved names for Control Stations for AVX3
    // Station naming rules:
    // 1) Maximum length, including spaces, is 17 characters
    // 2) Maximum length of single word is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    //
    // Abbreviation naming rules:
    // 1) Maximum length, including spaces, is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    enum class ControlStationName : uint8_t
    {
        // 0x0
        Unknown = 0,
        Aft,
        AftBridge,
        AftCabin,
        AftDeck,
        AftFacing,
        AftFly,
        AftMain,
        AftPosition,
        AftSteering,
        AftStrPos,
        Bow,
        BowCabin,
        BowDeck,
        BowPosition,
        BowSteering,
        BowStrPos,
        Bridge,
        Cabin,
        Deck,
        Fly,
        FlyBridge,
        FlyWing,
        Fore,
        ForeCabin,
        ForeDeck,
        ForeFly,
        ForeStrPos,
        LowerBridge,
        LowerCabin,
        LowerDeck,
        LowerMain,
        LowerStrPos,
        Main,
        MainCabin,
        MOBPos,
        PilotHouse,
        Port,
        PortBridge,
        PortCabin,
        PortDeck,
        PortFly,
        PortMain,
        PortStrPos,
        Stbd,
        StbdBridge,
        StbdCabin,
        StbdDeck,
        StbdFly,
        StbdMain,
        StbdStrPos,
        Stern,
        SternCabin,
        SternDeck,
        UpperBridge,
        UpperCabin,
        UpperDeck,
        UpperMain,
        UpperStrPos,
        WheelHouse,
        Wing,
        JETlink,
        JETlink1,
        JETlink2,
        // Sea Machines Robotics / HJ JETsense Product.
        JETsense,
        // Transfluid Hybrid Control Lever.
        TFLever,
        // 0xff: Special value only used in Errors and Alerts.
        Multiple = 255,
    };

    const char* ToString(ControlStationName myControlStationName, bool abbreviated = false);
    ControlStationName StringTo(const char* pinput, HamJet::Types::HJTypes::ControlStationName fallback);
    static constexpr uint8_t ControlStationNameWidth = 8;

    // Approved roles for Engineering Stations for AVX3
    // There can be 1 per Propulsion-Line Engineering space, plus one of each of the other Roles.
    // There are 9 roles but a maximum of 8 as it's not possible to have both Centre (1, 3, 5 jets) and Centre Port/Starboard (6 jets).
    // Follows the Control Station naming rules:
    // 1) Maximum length, including spaces, is 17 characters
    // 2) Maximum length of single word is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    //
    // Abbreviation naming rules:
    // 1) Maximum length, including spaces, is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    enum class EngineeringStationRole : uint8_t
    {
        // 0x0
        Unknown = 0,
        PortOuter,
        StarboardOuter,
        PortInner,
        StarboardInner,
        Centre,
        CentrePort,
        CentreStarboard,
        Vessel,
    };

    const char* ToString(EngineeringStationRole myEngineeringStationRole, bool abbreviated = false);
    EngineeringStationRole StringTo(const char* pinput, HamJet::Types::HJTypes::EngineeringStationRole fallback);
    static constexpr uint8_t EngineeringStationRoleWidth = 4;

    enum class JetAxis : uint8_t
    {
        // 0x0
        Steering = 0,
        // 0x1
        Reverse,
    };

    const char* ToString(JetAxis myJetAxis, bool abbreviated = false);
    JetAxis StringTo(const char* pinput, HamJet::Types::HJTypes::JetAxis fallback);
    static constexpr uint8_t JetAxisWidth = 2;

    enum class ControlSurface : uint8_t
    {
        // 0x0
        Steering = 0,
        // 0x1
        Reverse,
        // 0x2
        Throttle,
        // 0x3
        Combined,
    };

    const char* ToString(ControlSurface myControlSurface, bool abbreviated = false);
    ControlSurface StringTo(const char* pinput, HamJet::Types::HJTypes::ControlSurface fallback);
    static constexpr uint8_t ControlSurfaceWidth = 4;

    enum class ControlAllocationMethod : uint8_t
    {
        Reverse = 0,
        Steering,
        Both,
        // 0x3
        Invalid,
        // 0x3
        Count = 3,
    };

    const char* ToString(ControlAllocationMethod myControlAllocationMethod, bool abbreviated = false);
    ControlAllocationMethod StringTo(const char* pinput, HamJet::Types::HJTypes::ControlAllocationMethod fallback);
    static constexpr uint8_t ControlAllocationMethodWidth = 2;

    enum class SwayAllocationMethod : uint8_t
    {
        JetOnly = 0,
        JetAndBowThruster,
        // 0x2
        Invalid,
        // 0x2
        Count = 2,
        // 0x3
        NotFitted,
    };

    const char* ToString(SwayAllocationMethod mySwayAllocationMethod, bool abbreviated = false);
    SwayAllocationMethod StringTo(const char* pinput, HamJet::Types::HJTypes::SwayAllocationMethod fallback);
    static constexpr uint8_t SwayAllocationMethodWidth = 2;

    enum class GPSType : uint8_t
    {
        // 0x0
        Invalid = 0,
        // 0x1
        VectorV104,
        // 0x2
        VShip,
        // 0x3
        VectorV200,
        // 0x4
        VectorV123,
        // 0x5
        Generic,
    };

    const char* ToString(GPSType myGPSType, bool abbreviated = false);
    GPSType StringTo(const char* pinput, HamJet::Types::HJTypes::GPSType fallback);
    static constexpr uint8_t GPSTypeWidth = 4;

    // Defines the fix that the GNSS System has obtained.
    // Note that Unknown is valid here: with a missing or poorly configured GPS
    // the Fix Status really can be Unknown through no fault of our System,
    // therefore we do not wish to raise Source Faults on it.
    enum class PositionFixStatus : uint8_t
    {
        // 0x0
        NoFix = 0,
        // 0x1
        Fix2D,
        // 0x2
        Fix2DDifferential,
        // 0x3
        Fix3D,
        // 0x4
        Fix3DDifferential,
        // 0xd
        Unknown = 13,
        // 0xe
        Error,
        // 0xf
        NotFitted,
    };

    const char* ToString(PositionFixStatus myPositionFixStatus, bool abbreviated = false);
    PositionFixStatus StringTo(const char* pinput, HamJet::Types::HJTypes::PositionFixStatus fallback);
    static constexpr uint8_t PositionFixStatusWidth = 4;

    enum class HeadingMode : uint8_t
    {
        // 0x0
        Gyro = 0,
        // 0x1
        GPS,
        // 0xd
        Unknown = 13,
        // 0xe
        Error,
        // 0xf
        NotFitted,
    };

    const char* ToString(HeadingMode myHeadingMode, bool abbreviated = false);
    HeadingMode StringTo(const char* pinput, HamJet::Types::HJTypes::HeadingMode fallback);
    static constexpr uint8_t HeadingModeWidth = 4;

    // Defines movements around or along three perpendicular axes of the Vessel according
    // to the "Ship Motions", which are defined by the "Six degrees of freedom (6DoF)" -
    // which refer to the freedom of movement of a rigid body in three-dimensional space.
    // Specifically, the body is free to change position as forward/backward translation
    // along the longitudinal axis (surge), left/right translation along the lateral axis
    // (sway), and up/down translation along the vertical axis (heave); combined with
    // changes in orientation through rotation about the longitudinal axis
    // (roll), rotation about the lateral axis (pitch), and rotation about the vertical
    // axis (yaw).
    enum class VesselAxis : uint8_t
    {
        Surge = 0,
        Sway,
        Heave,
        Roll,
        Pitch,
        Yaw,
        // 0x6
        Count,
        // 0x6
        Invalid = 6,
    };

    const char* ToString(VesselAxis myVesselAxis, bool abbreviated = false);
    VesselAxis StringTo(const char* pinput, HamJet::Types::HJTypes::VesselAxis fallback);
    static constexpr uint8_t VesselAxisWidth = 3;

    enum class ThreeAxisInput : uint8_t
    {
        Surge = 0,
        Sway,
        Yaw,
    };

    const char* ToString(ThreeAxisInput myThreeAxisInput, bool abbreviated = false);
    ThreeAxisInput StringTo(const char* pinput, HamJet::Types::HJTypes::ThreeAxisInput fallback);
    static constexpr uint8_t ThreeAxisInputWidth = 8;

    // See specification BA2-0058 "AVX Jet Sensor Requirements Spec.xls".
    enum class SignalType : uint8_t
    {
        ResistanceHigh = 0,
        ResistanceVeryLow,
        Ratio,
        Voltage,
        Current,
        SwitchNormallyOpen,
        SwitchNormallyClosed,
        HJ3PoleShaftEncoder,
        Invalid,
        NotFitted,
        TTLSwitchNormallyHigh,
        TTLSwitchNormallyLow,
    };

    const char* ToString(SignalType mySignalType, bool abbreviated = false);
    SignalType StringTo(const char* pinput, HamJet::Types::HJTypes::SignalType fallback);
    static constexpr uint8_t SignalTypeWidth = 4;

    enum class IlluminationStep : uint8_t
    {
        // 0x0
        Off = 0,
        Minimum,
        Dark,
        Dim,
        Normal,
        Bright,
        Maximum,
        Unbalanced,
        Count,
        Invalid,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(IlluminationStep myIlluminationStep, bool abbreviated = false);
    IlluminationStep StringTo(const char* pinput, HamJet::Types::HJTypes::IlluminationStep fallback);
    static constexpr uint8_t IlluminationStepWidth = 4;

    enum class DuplexMode : uint8_t
    {
        // 0x0
        Half = 0,
        Full,
        Invalid,
        NotFitted,
    };

    const char* ToString(DuplexMode myDuplexMode, bool abbreviated = false);
    DuplexMode StringTo(const char* pinput, HamJet::Types::HJTypes::DuplexMode fallback);
    static constexpr uint8_t DuplexModeWidth = 2;

    enum class EthernetSpeed : uint8_t
    {
        // 0x0
        Speed10M = 0,
        Speed100M,
        Invalid,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(EthernetSpeed myEthernetSpeed, bool abbreviated = false);
    EthernetSpeed StringTo(const char* pinput, HamJet::Types::HJTypes::EthernetSpeed fallback);
    static constexpr uint8_t EthernetSpeedWidth = 3;

    enum class GearboxFeedbackSource : uint8_t
    {
        Drive = 0,
        Neutral,
        Backflush,
        // 0x6
        Invalid = 6,
        // 0x7
        NotFitted,
    };

    const char* ToString(GearboxFeedbackSource myGearboxFeedbackSource, bool abbreviated = false);
    GearboxFeedbackSource StringTo(const char* pinput, HamJet::Types::HJTypes::GearboxFeedbackSource fallback);
    static constexpr uint8_t GearboxFeedbackSourceWidth = 4;

    enum class GenericStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        PendingOnline,
        Online,
        PendingOffline,
        Fault,
        InLocal,
        // 0x6
        Invalid,
        // 0x7
        NotFitted,
    };

    const char* ToString(GenericStatus myGenericStatus, bool abbreviated = false);
    GenericStatus StringTo(const char* pinput, HamJet::Types::HJTypes::GenericStatus fallback);
    static constexpr uint8_t GenericStatusWidth = 3;

    enum class OperationalStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        PendingOnline,
        Online,
        PendingOffline,
        // 0xe
        Invalid = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(OperationalStatus myOperationalStatus, bool abbreviated = false);
    OperationalStatus StringTo(const char* pinput, HamJet::Types::HJTypes::OperationalStatus fallback);
    static constexpr uint8_t OperationalStatusWidth = 4;

    enum class ElectricMachineMode : uint8_t
    {
        Unknown = 0,
        Off,
        RPM,
        Power,
        Torque,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(ElectricMachineMode myElectricMachineMode, bool abbreviated = false);
    ElectricMachineMode StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricMachineMode fallback);
    static constexpr uint8_t ElectricMachineModeWidth = 3;

    enum class VesselPropulsionType : uint8_t
    {
        InternalCombustion = 0,
        ParallelHybrid,
        SeriesHybrid,
        Electric,
        ExternalHybrid,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(VesselPropulsionType myVesselPropulsionType, bool abbreviated = false);
    VesselPropulsionType StringTo(const char* pinput, HamJet::Types::HJTypes::VesselPropulsionType fallback);
    static constexpr uint8_t VesselPropulsionTypeWidth = 4;

    enum class ElectricalSystemInterfaceType : uint8_t
    {
        DanfossEditronControlSystem = 0,
        XCP,
        XCPFlagBased,
        HJECS,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ElectricalSystemInterfaceType myElectricalSystemInterfaceType, bool abbreviated = false);
    ElectricalSystemInterfaceType StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricalSystemInterfaceType fallback);
    static constexpr uint8_t ElectricalSystemInterfaceTypeWidth = 4;

    enum class EnergyStorageSystemInterfaceType : uint8_t
    {
        Corvus = 0,
        XCP,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(EnergyStorageSystemInterfaceType myEnergyStorageSystemInterfaceType, bool abbreviated = false);
    EnergyStorageSystemInterfaceType StringTo(const char* pinput, HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType fallback);
    static constexpr uint8_t EnergyStorageSystemInterfaceTypeWidth = 4;

    // Model type for Diagnostic retrieval purposes. XCP not included as that uses a different model for diagnostics.
    enum class ElectricalSystemModelType : uint8_t
    {
        DanfossECS = 0,
        CorvusESS,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(ElectricalSystemModelType myElectricalSystemModelType, bool abbreviated = false);
    ElectricalSystemModelType StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricalSystemModelType fallback);
    static constexpr uint8_t ElectricalSystemModelTypeWidth = 3;

    enum class ChargeControllerInterfaceType : uint8_t
    {
        InTechCCL = 0,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ChargeControllerInterfaceType myChargeControllerInterfaceType, bool abbreviated = false);
    ChargeControllerInterfaceType StringTo(const char* pinput, HamJet::Types::HJTypes::ChargeControllerInterfaceType fallback);
    static constexpr uint8_t ChargeControllerInterfaceTypeWidth = 4;

    // A top level system function in an Electrical System Model
    enum class ElectricalSystemFunction : uint8_t
    {
        // 0x0
        Invalid = 0,
        ElectricPropulsionLine,
        BatteryStringGroup,
        DCHouseLoad,
        ACHouseLoad,
        Genset,
        // 0xf
        None = 15,
    };

    const char* ToString(ElectricalSystemFunction myElectricalSystemFunction, bool abbreviated = false);
    ElectricalSystemFunction StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricalSystemFunction fallback);
    static constexpr uint8_t ElectricalSystemFunctionWidth = 3;

    // A component of an Electrical System. Note that some components are supersets of other components
    enum class ElectricalSystemComponent : uint8_t
    {
        // 0x0
        Invalid = 0,
        ElectricalSystem,
        ElectricalSystemInterface,
        ElectricalControlSystem,
        ElectricPropulsionLine,
        PropulsionInverter,
        EnergyStorageSystem,
        // A Battery String Group consists of a Battery Converter and an Array of Battery Strings
        BatteryStringGroup,
        BatteryConverter,
        // One or more Battery Strings connected to a common bus
        BatteryStringArray,
        BatteryString,
        DCHouseLoad,
        DCHouseLoadConverter,
        ACHouseLoad,
        ACHouseLoadInverter,
        Genset,
        GensetInverter,
        // The physical layout of Battery Modules, independent to the electrical String layout
        BatteryStack,
        // May contain multiple Inlets connected to the same Energy Storage System
        ShoreChargingSystem,
        // An individual Inlet, and associated Charge Controller, contactors, etc
        ShoreChargingInlet,
        ElectricMachine,
        // 0x1f
        None = 31,
    };

    const char* ToString(ElectricalSystemComponent myElectricalSystemComponent, bool abbreviated = false);
    ElectricalSystemComponent StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricalSystemComponent fallback);
    static constexpr uint8_t ElectricalSystemComponentWidth = 5;

    enum class BatteryConnectionMode : uint8_t
    {
        // 0x0
        Unknown = 0,
        Discharge,
        Charge,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(BatteryConnectionMode myBatteryConnectionMode, bool abbreviated = false);
    BatteryConnectionMode StringTo(const char* pinput, HamJet::Types::HJTypes::BatteryConnectionMode fallback);
    static constexpr uint8_t BatteryConnectionModeWidth = 3;

    enum class ParameterInstance : uint8_t
    {
        // 0x0
        None = 0,
        Steering,
        Reverse,
        YawUsingSteeringSwayUsingJetOnly,
        YawUsingDifferentialSwayUsingJetOnly,
        YawUsingDifferentialAndSteeringSwayUsingJetOnly,
        YawUsingSteeringSwayUsingJetAndBowThruster,
        YawUsingDifferentialSwayUsingJetAndBowThruster,
        YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster,
        Surge,
        Sway,
        Yaw,
        Primary,
        Secondary,
        Generation,
        AllSpeedBoost,
        HighSpeedBoost,
    };

    const char* ToString(ParameterInstance myParameterInstance, bool abbreviated = false);
    ParameterInstance StringTo(const char* pinput, HamJet::Types::HJTypes::ParameterInstance fallback);
    static constexpr uint8_t ParameterInstanceWidth = 6;

    enum class ElectricalSystemScope : uint8_t
    {
        // 0x0
        Vessel = 0,
        Port,
        Starboard,
        PortOuter,
        StarboardOuter,
        PortInner,
        StarboardInner,
        Centre,
        CentrePort,
        CentreStarboard,
        // 0xa
        Count,
        // 0xe
        None = 14,
        // 0xf
        Unknown,
    };

    const char* ToString(ElectricalSystemScope myElectricalSystemScope, bool abbreviated = false);
    ElectricalSystemScope StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricalSystemScope fallback);
    static constexpr uint8_t ElectricalSystemScopeWidth = 4;

    // Charge / discharge status for an energy storage or battery system.
    enum class EnergyStorageSystemStatus : uint8_t
    {
        // The energy storage system status is unknown
        Unknown = 0,
        // The energy storage system is not connected to the system
        Disconnected,
        // The energy storage system is discharging
        Discharging,
        // The energy storage system is charging from a vessel based power supply
        VesselCharging,
        // The energy storage system is charging from a shore based power supply
        ShoreCharging,
        // 0xf: An energy storage system is not installed
        NotFitted = 15,
    };

    const char* ToString(EnergyStorageSystemStatus myEnergyStorageSystemStatus, bool abbreviated = false);
    EnergyStorageSystemStatus StringTo(const char* pinput, HamJet::Types::HJTypes::EnergyStorageSystemStatus fallback);
    static constexpr uint8_t EnergyStorageSystemStatusWidth = 4;

    enum class ElectricMachineCoupling : uint8_t
    {
        Direct = 0,
        AuxiliaryClutch,
        Gearbox,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(ElectricMachineCoupling myElectricMachineCoupling, bool abbreviated = false);
    ElectricMachineCoupling StringTo(const char* pinput, HamJet::Types::HJTypes::ElectricMachineCoupling fallback);
    static constexpr uint8_t ElectricMachineCouplingWidth = 4;

    // Status flags representing the status of a shore charging inlet Plug and Lock.
    // The actual Charging State is reflected in the Shore Charging Charge State enum.
    // Each entry corresponds to a bit position in a 12-bit Flags collection (determined by the type of the field in AVX3Protocol).
    // No bits being set at all represents NotFitted.
    // These flags are selected so that they can be sensibly aggregated by a simple bit-field union across multiple inlets,
    // so Plug Not Present and Plug Locked may both be true simultaneously, despite it not being possible for a single inlet
    // to have both flags set at the same time.
    enum class ShoreChargingInletStatusFlagID : uint8_t
    {
        // No plug is connected to the inlet
        PlugNotPresent = 0,
        // A plug is connected to the inlet
        PlugConnected,
        // The lock is either Moving (locking OR unlocking) or Unclear
        PlugLockInProgress,
        // The lock is engaged
        PlugLocked,
        // No/missing data from the charge controller
        CommsFault,
        // A plug or the inlet is defective
        PlugFault,
        // The lock is defective
        LockFault,
        // The charge controller is reporting Unknown (or equivalent) for the plug
        PlugUnknown,
        // The charge controller is reporting Unknown (or equivalent) for the lock
        LockUnknown,
    };

    const char* ToString(ShoreChargingInletStatusFlagID myShoreChargingInletStatusFlagID, bool abbreviated = false);
    ShoreChargingInletStatusFlagID StringTo(const char* pinput, HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID fallback);
    static constexpr uint8_t ShoreChargingInletStatusFlagIDWidth = 4;

    // The charging state of a shore charging inlet.
    // Designed to be convertible to the XCTypes enum of the same name, most values are numerically identical,
    // although there are some extensions that aren't currently present in XCTypes.
    enum class ShoreChargingChargeState : uint8_t
    {
        IdlePreCharge = 0,
        SignalToConnectPlug,
        ConnectedWithPermissionToCharge,
        ConnectedAwaitingPermissionToCharge,
        LockedAndStartCharging,
        LockedAndCharging,
        LockedAndChargingComplete,
        LockedAndStopCharging,
        SignalToRemovePlugAndChargingComplete,
        SignalToRemovePlugAndChargingStopped,
        ChargingFault,
        IdlePostCharge,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ShoreChargingChargeState myShoreChargingChargeState, bool abbreviated = false);
    ShoreChargingChargeState StringTo(const char* pinput, HamJet::Types::HJTypes::ShoreChargingChargeState fallback);
    static constexpr uint8_t ShoreChargingChargeStateWidth = 4;

    enum class MonitoredStatus : uint8_t
    {
        // 0x1
        Warning = 1,
        // 0x2
        Alarm,
        // 0x3: May also represent Not Fitted
        OK,
    };

    const char* ToString(MonitoredStatus myMonitoredStatus, bool abbreviated = false);
    MonitoredStatus StringTo(const char* pinput, HamJet::Types::HJTypes::MonitoredStatus fallback);
    static constexpr uint8_t MonitoredStatusWidth = 2;

    enum class BatteryChargeLevel : uint8_t
    {
        Full = 0,
        High,
        Medium,
        Low,
        Flat,
        // 0xf
        Unknown = 15,
    };

    const char* ToString(BatteryChargeLevel myBatteryChargeLevel, bool abbreviated = false);
    BatteryChargeLevel StringTo(const char* pinput, HamJet::Types::HJTypes::BatteryChargeLevel fallback);
    static constexpr uint8_t BatteryChargeLevelWidth = 3;

    // State of a single Bow Thruster.
    enum class BowThrusterState : uint8_t
    {
        // 0x0
        Unknown = 0,
        Fault,
        Available,
        Deploying,
        Active,
        Recovering,
        ContinuousUseRecovery,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(BowThrusterState myBowThrusterState, bool abbreviated = false);
    BowThrusterState StringTo(const char* pinput, HamJet::Types::HJTypes::BowThrusterState fallback);
    static constexpr uint8_t BowThrusterStateWidth = 4;

    // State of the FFS Interface for a single Propulsion-Line.
    enum class JETfighterState : uint8_t
    {
        // 0x0
        Unknown = 0,
        Unavailable,
        Available,
        Priming,
        Active,
        PumpStationMode,
        ThrottleShutdown,
        // 0xf
        NotFitted = 15,
    };

    const char* ToString(JETfighterState myJETfighterState, bool abbreviated = false);
    JETfighterState StringTo(const char* pinput, HamJet::Types::HJTypes::JETfighterState fallback);
    static constexpr uint8_t JETfighterStateWidth = 4;

    // Enum of reasons that request to enter JETfighter is denied.
    enum class JETfighterRequestDeniedReason : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        NotSupportedOperatingPosition,
        // 0x2
        ThrottleTooHigh,
        // 0x3
        GearboxEngaged,
        // 0x4
        ThreeAxisInControl,
        // 0x5
        OtherCriteriaNotMet,
        // 0xf
        Error = 15,
    };

    const char* ToString(JETfighterRequestDeniedReason myJETfighterRequestDeniedReason, bool abbreviated = false);
    JETfighterRequestDeniedReason StringTo(const char* pinput, HamJet::Types::HJTypes::JETfighterRequestDeniedReason fallback);
    static constexpr uint8_t JETfighterRequestDeniedReasonWidth = 4;

    // Value used for defining the Priority level for Direct Propulsion Control.
    // Designed for easy use with Flags.
    enum class DirectPropulsionControlPriority : uint8_t
    {
        // 0x0
        One = 0,
        Two,
        Three,
        None,
    };

    const char* ToString(DirectPropulsionControlPriority myDirectPropulsionControlPriority, bool abbreviated = false);
    DirectPropulsionControlPriority StringTo(const char* pinput, HamJet::Types::HJTypes::DirectPropulsionControlPriority fallback);
    static constexpr uint8_t DirectPropulsionControlPriorityWidth = 2;

    enum class TriggeringType : uint8_t
    {
        EdgeTriggered = 0,
        LevelTriggered,
        // 0x3
        Invalid = 3,
    };

    const char* ToString(TriggeringType myTriggeringType, bool abbreviated = false);
    TriggeringType StringTo(const char* pinput, HamJet::Types::HJTypes::TriggeringType fallback);
    static constexpr uint8_t TriggeringTypeWidth = 2;

    enum class ShaftBrakeConfiguration : uint8_t
    {
        Manual = 0,
        Auto,
        EmergencyDisengage,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(ShaftBrakeConfiguration myShaftBrakeConfiguration, bool abbreviated = false);
    ShaftBrakeConfiguration StringTo(const char* pinput, HamJet::Types::HJTypes::ShaftBrakeConfiguration fallback);
    static constexpr uint8_t ShaftBrakeConfigurationWidth = 3;

    enum class ShaftBrakeStatus : uint8_t
    {
        Active = 0,
        Inhibited,
        Failed,
        Inactive,
        // 0x6
        Error = 6,
        // 0x7
        NotFitted,
    };

    const char* ToString(ShaftBrakeStatus myShaftBrakeStatus, bool abbreviated = false);
    ShaftBrakeStatus StringTo(const char* pinput, HamJet::Types::HJTypes::ShaftBrakeStatus fallback);
    static constexpr uint8_t ShaftBrakeStatusWidth = 3;

    enum class PreChargingState : uint8_t
    {
        Off = 0,
        InProgress,
        Done,
    };

    const char* ToString(PreChargingState myPreChargingState, bool abbreviated = false);
    PreChargingState StringTo(const char* pinput, HamJet::Types::HJTypes::PreChargingState fallback);
    static constexpr uint8_t PreChargingStateWidth = 2;


    // Types

    // ****************GUID32******************

    class GUID32
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
            // 0xffffffff
            Invalid = 4294967295,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4294967294u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4294967294u };

        static constexpr auto Span = 4294967293u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GUID32 myGUID32);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GUID32 FromConstant( T value )
        {
            return GUID32{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr GUID32() : _value( GUID32::Values::Invalid ) { }

        explicit GUID32( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GUID32(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GUID32::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GUID28******************

    class GUID28
    {
    public:
        static constexpr uint8_t Width = 28;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
            // 0xfffffff
            Invalid = 268435455,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 268435454u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 268435454u };

        static constexpr auto Span = 268435453u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GUID28 myGUID28);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GUID28 FromConstant( T value )
        {
            return GUID28{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr GUID28() : _value( GUID28::Values::Invalid ) { }

        explicit GUID28( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GUID28(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GUID28::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************KEY32******************

    class Key32
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4294967295u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4294967295u };

        static constexpr auto Span = 4294967294u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Key32 myKey32);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Key32 FromConstant( T value )
        {
            return Key32{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr Key32() : _value( Key32::Values::None ) { }

        explicit Key32( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Key32(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************NODE NUMBER******************

    class NodeNumber
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            Invalid = 15,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 14u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(NodeNumber myNodeNumber);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr NodeNumber FromConstant( T value )
        {
            return NodeNumber{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr NodeNumber() : _value( NodeNumber::Values::Invalid ) { }

        explicit NodeNumber( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr NodeNumber(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FIELD VALUE******************

    // Field Value from 0 to 65535 with single resolution
    class FieldValue
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x1ffff
            NotFitted = 131071,
            // 0x1fffe
            Error = 131070,
            // 0x1fffd
            OutOfRange = 131069,
            // 0x1fffc
            OutOfRangeHigh = 131068,
            // 0x1fffb
            OutOfRangeLow = 131067,
            // 0x1fffa
            InvalidCalibration = 131066,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65535u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65535u };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FieldValue myFieldValue);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FieldValue FromConstant( T value )
        {
            return FieldValue{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FieldValue() : _value( FieldValue::Values::Error ) { }

        explicit FieldValue( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FieldValue(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FieldValue::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RPM******************

    // Revolutions Per Minute from 0 to 8100 with single resolution
    class RPM
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x1fff
            NotFitted = 8191,
            // 0x1ffe
            Error = 8190,
            // 0x1ffd
            OutOfRange = 8189,
            // 0x1ffc
            OutOfRangeHigh = 8188,
            // 0x1ffb
            OutOfRangeLow = 8187,
            // 0x1ffa
            InvalidCalibration = 8186,
            // 0x1ff9
            Stopped = 8185,
            // 0x1ff8
            Running = 8184,
            // 0x1ff7
            Unknown = 8183,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 8100u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 8100u };

        static constexpr auto Span = 8100u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RPM myRPM);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPM FromConstant( T value )
        {
            return RPM{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RPM() : _value( RPM::Values::Error ) { }

        explicit RPM( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPM(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPM::Running:
                case RPM::Stopped:
                case RPM::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RPM, BIPOLAR******************

    // Revolutions Per Minute from -8100 to 8100 with single resolution
    class RPMBipolar
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x1fff
            NotFitted = 8191,
            // 0x1ffe
            Error = 8190,
            // 0x1ffd
            OutOfRange = 8189,
            // 0x1ffc
            OutOfRangeHigh = 8188,
            // 0x1ffb
            OutOfRangeLow = 8187,
            // 0x1ffa
            InvalidCalibration = 8186,
            // 0x1ff9
            Stopped = 8185,
            // 0x1ff8
            Running = 8184,
            // 0x1ff7
            Unknown = 8183,
        };

        static constexpr Values Minimum{ -8100 };
        static constexpr Values Maximum{ 8100 };
        static constexpr Values NominalMinimum{ -8100 };
        static constexpr Values NominalMaximum{ 8100 };

        static constexpr auto Span = 16200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RPMBipolar myRPMBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPMBipolar FromConstant( T value )
        {
            return RPMBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RPMBipolar() : _value( RPMBipolar::Values::Error ) { }

        explicit RPMBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPMBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPMBipolar::Running:
                case RPMBipolar::Stopped:
                case RPMBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RPM, UNIPOLAR, COARSE******************

    // Revolutions Per Minute from 0 to 8100 with 2 RPM resolution
    class RPMUnipolarCoarse
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4050u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4050u };

        static constexpr auto Span = 4050u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 2u;

        static const char* ToString(RPMUnipolarCoarse myRPMUnipolarCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPMUnipolarCoarse FromConstant( T value )
        {
            return RPMUnipolarCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RPMUnipolarCoarse() : _value( RPMUnipolarCoarse::Values::Error ) { }

        explicit RPMUnipolarCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPMUnipolarCoarse(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPMUnipolarCoarse::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RPM, BIPOLAR, COARSE******************

    // Revolutions Per Minute from -8100 to 8100 with 2 RPM resolution
    class RPMBipolarCoarse
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ -4050 };
        static constexpr Values Maximum{ 4050 };
        static constexpr Values NominalMinimum{ -4050 };
        static constexpr Values NominalMaximum{ 4050 };

        static constexpr auto Span = 8100u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 2;

        static const char* ToString(RPMBipolarCoarse myRPMBipolarCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPMBipolarCoarse FromConstant( T value )
        {
            return RPMBipolarCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RPMBipolarCoarse() : _value( RPMBipolarCoarse::Values::Error ) { }

        explicit RPMBipolarCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPMBipolarCoarse(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPMBipolarCoarse::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TEMPERATURE, BIPOLAR******************

    // Temperature from -327.0 to 327.0 degrees-Celsius with centi-degrees resolution.
    class TemperatureBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8"\u00B0C";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TemperatureBipolar myTemperatureBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureBipolar FromConstant( T value )
        {
            return TemperatureBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TemperatureBipolar() : _value( TemperatureBipolar::Values::Error ) { }

        explicit TemperatureBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TemperatureBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TEMPERATURE, BIPOLAR, SHORTISH******************

    // Temperature from -256 to 250 degrees-Celsius with single degree-Celsius resolution
    class TemperatureBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 9;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8"\u00B0C";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        static constexpr Values Minimum{ -256 };
        static constexpr Values Maximum{ 250 };
        static constexpr Values NominalMinimum{ -256 };
        static constexpr Values NominalMaximum{ 250 };

        static constexpr auto Span = 506u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TemperatureBipolarShortish myTemperatureBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureBipolarShortish FromConstant( T value )
        {
            return TemperatureBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TemperatureBipolarShortish() : _value( TemperatureBipolarShortish::Values::Error ) { }

        explicit TemperatureBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TemperatureBipolarShortish::OutOfLimit:
                case TemperatureBipolarShortish::OK:
                case TemperatureBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TEMPERATURE, BIPOLAR, SHORT******************

    // Temperature from -128 to 120 degrees-Celsius with single degree-Celsius resolution
    class TemperatureBipolarShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8"\u00B0C";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
            // 0x7d
            OK = 125,
            // 0x7c
            OutOfLimit = 124,
        };

        static constexpr Values Minimum{ -128 };
        static constexpr Values Maximum{ 120 };
        static constexpr Values NominalMinimum{ -128 };
        static constexpr Values NominalMaximum{ 120 };

        static constexpr auto Span = 248u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TemperatureBipolarShort myTemperatureBipolarShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureBipolarShort FromConstant( T value )
        {
            return TemperatureBipolarShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TemperatureBipolarShort() : _value( TemperatureBipolarShort::Values::Error ) { }

        explicit TemperatureBipolarShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureBipolarShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TemperatureBipolarShort::OutOfLimit:
                case TemperatureBipolarShort::OK:
                case TemperatureBipolarShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TORQUE, BIPOLAR******************

    // Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution.
    class TorqueBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " N m";
        static constexpr auto& Units = u8" N m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TorqueBipolar myTorqueBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TorqueBipolar FromConstant( T value )
        {
            return TorqueBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TorqueBipolar() : _value( TorqueBipolar::Values::Error ) { }

        explicit TorqueBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TorqueBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TorqueBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TORQUE, TREMENDOUSLY HIGH, LONGER******************

    // Torque from 0 to 280,000,000,000  Newton-metres with 1 mN m resolution.
    class TorqueTremendouslyHighLonger
    {
    public:
        static constexpr uint8_t Width = 48;
        static constexpr auto& UnitsASCII = " N m";
        static constexpr auto& Units = u8" N m";

        using BaseT = uint64_t;
        enum Values : BaseT
        {
            // 0xffffffffffff
            NotFitted = 281474976710655,
            // 0xfffffffffffe
            Error = 281474976710654,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 280000000000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 280000000000000u };

        static constexpr auto Span = 280000000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TorqueTremendouslyHighLonger myTorqueTremendouslyHighLonger);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TorqueTremendouslyHighLonger FromConstant( T value )
        {
            return TorqueTremendouslyHighLonger{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TorqueTremendouslyHighLonger() : _value( TorqueTremendouslyHighLonger::Values::Error ) { }

        explicit TorqueTremendouslyHighLonger( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TorqueTremendouslyHighLonger( BaseT value ) : _value( value ) { }
        constexpr TorqueTremendouslyHighLonger( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TorqueTremendouslyHighLonger operator+( const TorqueTremendouslyHighLonger& other ) const
        {
            return TorqueTremendouslyHighLonger( _value + other._value );
        }

        TorqueTremendouslyHighLonger operator-( const TorqueTremendouslyHighLonger& other ) const
        {
            return TorqueTremendouslyHighLonger( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint64_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TorqueTremendouslyHighLonger::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, LOW, SHORTISH******************

    // Voltage from 0 to 5 V with deci-V resolution
    class VoltageLowShortish
    {
    public:
        static constexpr uint8_t Width = 9;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x1ff
            NotFitted = 511,
            // 0x1fe
            Error = 510,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 500u };

        static constexpr auto Span = 500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageLowShortish myVoltageLowShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageLowShortish FromConstant( T value )
        {
            return VoltageLowShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageLowShortish() : _value( VoltageLowShortish::Values::Error ) { }

        explicit VoltageLowShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit VoltageLowShortish( BaseT value ) : _value( value ) { }
        constexpr VoltageLowShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        VoltageLowShortish operator+( const VoltageLowShortish& other ) const
        {
            return VoltageLowShortish( _value + other._value );
        }

        VoltageLowShortish operator-( const VoltageLowShortish& other ) const
        {
            return VoltageLowShortish( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageLowShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE******************

    // Voltage from 0 to 65.5 V with milli-V resolution
    class Voltage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Floating = 65533,
            // 0xfffc: Special-use value that was added for #6298; but then not required.
            MidRange = 65532,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Voltage myVoltage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Voltage() : _value( Voltage::Values::Error ) { }

        explicit Voltage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Voltage(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Voltage::MidRange:
                case Voltage::Floating:
                case Voltage::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, BIPOLAR******************

    // Bipolar voltage from -32.7 V to 32.7 V with milli-V resolution
    class VoltageBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Floating = 32765,
            // 0x7ffc: Special-use value that was added for #6298; but then not required.
            MidRange = 32764,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(VoltageBipolar myVoltageBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageBipolar FromConstant( T value )
        {
            return VoltageBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageBipolar() : _value( VoltageBipolar::Values::Error ) { }

        explicit VoltageBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageBipolar::MidRange:
                case VoltageBipolar::Floating:
                case VoltageBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, BIPOLAR, LONG******************

    // Bipolar voltage from -2000.0 V to 2000 V with micro-V resolution.
    // Generally intended for internal use more than on-the-wire and designed to span all potential uses of Voltage.
    class VoltageBipolarLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
            // 0x7ffffffd
            Floating = 2147483645,
        };

        static constexpr Values Minimum{ -2000000000 };
        static constexpr Values Maximum{ 2000000000 };
        static constexpr Values NominalMinimum{ -2000000000 };
        static constexpr Values NominalMaximum{ 2000000000 };

        static constexpr auto Span = 4000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000000;
        static constexpr auto ScaleMul = 1000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(VoltageBipolarLong myVoltageBipolarLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageBipolarLong FromConstant( T value )
        {
            return VoltageBipolarLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageBipolarLong() : _value( VoltageBipolarLong::Values::Error ) { }

        explicit VoltageBipolarLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageBipolarLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageBipolarLong::Floating:
                case VoltageBipolarLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, VERY HIGH******************

    // Voltage from 0 to 6,550 V with 0.1 V resolution
    class VoltageVeryHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Floating = 65533,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageVeryHigh myVoltageVeryHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageVeryHigh FromConstant( T value )
        {
            return VoltageVeryHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageVeryHigh() : _value( VoltageVeryHigh::Values::Error ) { }

        explicit VoltageVeryHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageVeryHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageVeryHigh::Floating:
                case VoltageVeryHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE SLEW RATE, VERY HIGH, SHORT******************

    // Voltage Slew Rate from 1 to 250 V/s with 1 V/s resolution.
    // Designed to interoperate nicely with Voltage, Very High at a 100ms tick rate.
    class VoltageSlewRateVeryHighShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " V/s";
        static constexpr auto& Units = u8" V/s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: Numerically, a slew rate of 0 means the value can never move at all. This needs special treatment in code, so has been assigned an OOR value.
            None = 0,
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 249u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageSlewRateVeryHighShort myVoltageSlewRateVeryHighShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageSlewRateVeryHighShort FromConstant( T value )
        {
            return VoltageSlewRateVeryHighShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageSlewRateVeryHighShort() : _value( VoltageSlewRateVeryHighShort::Values::Error ) { }

        explicit VoltageSlewRateVeryHighShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit VoltageSlewRateVeryHighShort( BaseT value ) : _value( value ) { }
        constexpr VoltageSlewRateVeryHighShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        VoltageSlewRateVeryHighShort operator+( const VoltageSlewRateVeryHighShort& other ) const
        {
            return VoltageSlewRateVeryHighShort( _value + other._value );
        }

        VoltageSlewRateVeryHighShort operator-( const VoltageSlewRateVeryHighShort& other ) const
        {
            return VoltageSlewRateVeryHighShort( _value - other._value );
        }

        // Pre-increment
        VoltageSlewRateVeryHighShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        VoltageSlewRateVeryHighShort operator++(int)
        {
            VoltageSlewRateVeryHighShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        VoltageSlewRateVeryHighShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        VoltageSlewRateVeryHighShort operator--(int)
        {
            VoltageSlewRateVeryHighShort original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageSlewRateVeryHighShort::None:
                case VoltageSlewRateVeryHighShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, UNIPOLAR******************

    // Percentage from 0 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand type.
    class PercentageUnipolar
    {
    public:
        static constexpr uint8_t Width = 15;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Unknown = 32765,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 20000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 20000u };

        static constexpr auto Span = 20000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200u;
        static constexpr auto ScaleMul = 200u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageUnipolar myPercentageUnipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageUnipolar FromConstant( T value )
        {
            return PercentageUnipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageUnipolar() : _value( PercentageUnipolar::Values::Error ) { }

        explicit PercentageUnipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PercentageUnipolar( BaseT value ) : _value( value ) { }
        constexpr PercentageUnipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PercentageUnipolar operator+( const PercentageUnipolar& other ) const
        {
            return PercentageUnipolar( _value + other._value );
        }

        PercentageUnipolar operator-( const PercentageUnipolar& other ) const
        {
            return PercentageUnipolar( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageUnipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, BIPOLAR******************

    // Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type.
    class PercentageBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Unknown = 32765,
        };

        static constexpr Values Minimum{ -20000 };
        static constexpr Values Maximum{ 20000 };
        static constexpr Values NominalMinimum{ -20000 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 40000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PercentageBipolar myPercentageBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageBipolar FromConstant( T value )
        {
            return PercentageBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageBipolar() : _value( PercentageBipolar::Values::Error ) { }

        explicit PercentageBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, LOW, SHORT******************

    // Percentage from 0 to 25.0 percent with centi-percent resolution
    class PercentageLowShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            Unknown = 253,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageLowShort myPercentageLowShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageLowShort FromConstant( T value )
        {
            return PercentageLowShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageLowShort() : _value( PercentageLowShort::Values::Error ) { }

        explicit PercentageLowShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageLowShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageLowShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, LOW, SHORTER******************

    // Percentage from 0 to 60 percent with single percent resolution
    class PercentageLowShorter
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x3f
            NotFitted = 63,
            // 0x3e
            Error = 62,
            // 0x3d
            Unknown = 61,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 60u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 60u };

        static constexpr auto Span = 60u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageLowShorter myPercentageLowShorter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageLowShorter FromConstant( T value )
        {
            return PercentageLowShorter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageLowShorter() : _value( PercentageLowShorter::Values::Error ) { }

        explicit PercentageLowShorter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageLowShorter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageLowShorter::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORTER******************

    // Percentage from 0 to 100 percent with single percent resolution
    class PercentageShorter
    {
    public:
        static constexpr uint8_t Width = 7;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
            // 0x7d
            Unknown = 125,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 100u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 100u };

        static constexpr auto Span = 100u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShorter myPercentageShorter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShorter FromConstant( T value )
        {
            return PercentageShorter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShorter() : _value( PercentageShorter::Values::Error ) { }

        explicit PercentageShorter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShorter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShorter::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORT******************

    // Percentage from 0 to 100 percent with single percent resolution
    class PercentageShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 100u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 100u };

        static constexpr auto Span = 100u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShort myPercentageShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShort FromConstant( T value )
        {
            return PercentageShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShort() : _value( PercentageShort::Values::Error ) { }

        explicit PercentageShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShort::OutOfLimit:
                case PercentageShort::OK:
                case PercentageShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORT, BIPOLAR******************

    // Percentage from -100 to 100 percent with single percent resolution
    class PercentageShortBipolar
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        static constexpr Values Minimum{ -100 };
        static constexpr Values Maximum{ 100 };
        static constexpr Values NominalMinimum{ -100 };
        static constexpr Values NominalMaximum{ 100 };

        static constexpr auto Span = 200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PercentageShortBipolar myPercentageShortBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortBipolar FromConstant( T value )
        {
            return PercentageShortBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShortBipolar() : _value( PercentageShortBipolar::Values::Error ) { }

        explicit PercentageShortBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShortBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORT, FINE******************

    // Percentage from 0 to 100 % with 0.5% resolution.
    class PercentageShortFine
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            Unknown = 253,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 200u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 200u };

        static constexpr auto Span = 200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 2u;
        static constexpr auto ScaleMul = 2u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShortFine myPercentageShortFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortFine FromConstant( T value )
        {
            return PercentageShortFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShortFine() : _value( PercentageShortFine::Values::Error ) { }

        explicit PercentageShortFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PercentageShortFine( BaseT value ) : _value( value ) { }
        constexpr PercentageShortFine( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PercentageShortFine operator+( const PercentageShortFine& other ) const
        {
            return PercentageShortFine( _value + other._value );
        }

        PercentageShortFine operator-( const PercentageShortFine& other ) const
        {
            return PercentageShortFine( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortFine::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORTISH******************

    // Percentage from 0 to 100 percent with 1/10th of a percent resolution
    class PercentageShortish
    {
    public:
        static constexpr uint8_t Width = 10;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3ff
            NotFitted = 1023,
            // 0x3fe
            Error = 1022,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 1000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 1000u };

        static constexpr auto Span = 1000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShortish myPercentageShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortish FromConstant( T value )
        {
            return PercentageShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShortish() : _value( PercentageShortish::Values::Error ) { }

        explicit PercentageShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORTISHISHER******************

    // Percentage from 0 to 100 percent with 0.05% resolution
    class PercentageShortishisher
    {
    public:
        static constexpr uint8_t Width = 11;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7ff
            NotFitted = 2047,
            // 0x7fe
            Error = 2046,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2000u };

        static constexpr auto Span = 2000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20u;
        static constexpr auto ScaleMul = 20u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShortishisher myPercentageShortishisher);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortishisher FromConstant( T value )
        {
            return PercentageShortishisher{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShortishisher() : _value( PercentageShortishisher::Values::Error ) { }

        explicit PercentageShortishisher( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShortishisher(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortishisher::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORTISHISH******************

    // Percentage from 0 to 100 percent with 25-milli-% (1/40th) resolution
    class PercentageShortishish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4000u };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 40u;
        static constexpr auto ScaleMul = 40u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShortishish myPercentageShortishish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortishish FromConstant( T value )
        {
            return PercentageShortishish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShortishish() : _value( PercentageShortishish::Values::Error ) { }

        explicit PercentageShortishish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShortishish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortishish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, BIPOLAR, SHORTISH******************

    // Percentage from -100 to 100 percent with 0.05 percent resolution
    class PercentageBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ff
            NotFitted = 2047,
            // 0x7fe
            Error = 2046,
            // 0x7fd
            Unknown = 2045,
        };

        static constexpr Values Minimum{ -2000 };
        static constexpr Values Maximum{ 2000 };
        static constexpr Values NominalMinimum{ -2000 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PercentageBipolarShortish myPercentageBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageBipolarShortish FromConstant( T value )
        {
            return PercentageBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageBipolarShortish() : _value( PercentageBipolarShortish::Values::Error ) { }

        explicit PercentageBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RATIO******************

    // Ratio from 0 to 1 with 20-micro resolution
    class Ratio
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            ReferenceMissing = 65533,
            // 0xfffc
            ReferenceLow = 65532,
            // 0xfffb
            ReferenceHigh = 65531,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 50000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 50000u };

        static constexpr auto Span = 50000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50000u;
        static constexpr auto ScaleMul = 50000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Ratio myRatio);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Ratio FromConstant( T value )
        {
            return Ratio{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Ratio() : _value( Ratio::Values::Error ) { }

        explicit Ratio( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Ratio(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Ratio::ReferenceHigh:
                case Ratio::ReferenceLow:
                case Ratio::ReferenceMissing:
                case Ratio::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RATIO, HIGH, SHORT******************

    // Ratio from 0 to 10 with 0.05 resolution
    class RatioHighShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 200u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 200u };

        static constexpr auto Span = 200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20u;
        static constexpr auto ScaleMul = 20u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RatioHighShort myRatioHighShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RatioHighShort FromConstant( T value )
        {
            return RatioHighShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RatioHighShort() : _value( RatioHighShort::Values::Error ) { }

        explicit RatioHighShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RatioHighShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RatioHighShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RATIO, HIGH******************

    // Ratio from 0 to 65.000 with 0.001 resolution
    class RatioHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65000u };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RatioHigh myRatioHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RatioHigh FromConstant( T value )
        {
            return RatioHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RatioHigh() : _value( RatioHigh::Values::Error ) { }

        explicit RatioHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RatioHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RatioHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RATIO, VERY HIGH, BIPOLAR, SHORTISH******************

    // Ratio from -200.0 to +200.0 with 0.1 resolution.
    class RatioVeryHighBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ff
            NotFitted = 2047,
            // 0x7fe
            Error = 2046,
        };

        static constexpr Values Minimum{ -2000 };
        static constexpr Values Maximum{ 2000 };
        static constexpr Values NominalMinimum{ -2000 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RatioVeryHighBipolarShortish myRatioVeryHighBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RatioVeryHighBipolarShortish FromConstant( T value )
        {
            return RatioVeryHighBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RatioVeryHighBipolarShortish() : _value( RatioVeryHighBipolarShortish::Values::Error ) { }

        explicit RatioVeryHighBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RatioVeryHighBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RatioVeryHighBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RATIO, ULTRA HIGH, BIPOLAR******************

    // Ratio from -3000.0 to +3000.0 with 0.1 resolution.
    class RatioUltraHighBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -30000 };
        static constexpr Values Maximum{ 30000 };
        static constexpr Values NominalMinimum{ -30000 };
        static constexpr Values NominalMaximum{ 30000 };

        static constexpr auto Span = 60000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RatioUltraHighBipolar myRatioUltraHighBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RatioUltraHighBipolar FromConstant( T value )
        {
            return RatioUltraHighBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RatioUltraHighBipolar() : _value( RatioUltraHighBipolar::Values::Error ) { }

        explicit RatioUltraHighBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit RatioUltraHighBipolar( BaseT value ) : _value( value ) { }
        constexpr RatioUltraHighBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        RatioUltraHighBipolar operator+( const RatioUltraHighBipolar& other ) const
        {
            return RatioUltraHighBipolar( _value + other._value );
        }

        RatioUltraHighBipolar operator-( const RatioUltraHighBipolar& other ) const
        {
            return RatioUltraHighBipolar( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RatioUltraHighBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RESISTANCE******************

    // Resistance from 0 to 65500  (65.5 kΩ) with Ω resolution
    class Resistance
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" \u03A9";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Futile = 65533,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Resistance myResistance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Resistance FromConstant( T value )
        {
            return Resistance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Resistance() : _value( Resistance::Values::Error ) { }

        explicit Resistance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Resistance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Resistance::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RESISTANCE, HIGH******************

    // Resistance from 0 to 655000 ohm (655 kilo-ohm) with deca-ohm resolution
    class ResistanceHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(ResistanceHigh myResistanceHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ResistanceHigh FromConstant( T value )
        {
            return ResistanceHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ResistanceHigh() : _value( ResistanceHigh::Values::Error ) { }

        explicit ResistanceHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ResistanceHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ResistanceHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RESISTANCE, VERY LOW******************

    // Resistance from 0 to 655.00 ohm with centi-ohm resolution
    class ResistanceVeryLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ResistanceVeryLow myResistanceVeryLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ResistanceVeryLow FromConstant( T value )
        {
            return ResistanceVeryLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ResistanceVeryLow() : _value( ResistanceVeryLow::Values::Error ) { }

        explicit ResistanceVeryLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ResistanceVeryLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ResistanceVeryLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RESISTANCE, SUPER LOW******************

    // Resistance from 0 to 6.5500 ohm with 100-micro-ohm resolution
    class ResistanceSuperLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ResistanceSuperLow myResistanceSuperLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ResistanceSuperLow FromConstant( T value )
        {
            return ResistanceSuperLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ResistanceSuperLow() : _value( ResistanceSuperLow::Values::Error ) { }

        explicit ResistanceSuperLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ResistanceSuperLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ResistanceSuperLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT******************

    // Current from 0 to 65.500 amp with milli-amp resolution
    class Current
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Current myCurrent);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Current FromConstant( T value )
        {
            return Current{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Current() : _value( Current::Values::Error ) { }

        explicit Current( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Current(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Current::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT, ULTRA LOW******************

    // Current from 0 to 0.0655 amp (65.5 mA) with micro-amp (0.001 mA) resolution
    class CurrentUltraLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000000u;
        static constexpr auto ScaleMul = 1000000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CurrentUltraLow myCurrentUltraLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentUltraLow FromConstant( T value )
        {
            return CurrentUltraLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentUltraLow() : _value( CurrentUltraLow::Values::Error ) { }

        explicit CurrentUltraLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CurrentUltraLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentUltraLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT, BIPOLAR******************

    // Current from -32.500 to +32.500 Amp with milli-Amp resolution
    class CurrentBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolar myCurrentBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolar FromConstant( T value )
        {
            return CurrentBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolar() : _value( CurrentBipolar::Values::Error ) { }

        explicit CurrentBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CurrentBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT, BIPOLAR, ULTRA HIGH******************

    // Current from -32500 to +32500 Amp (+/-32.5kA) with single-Amp resolution.
    // This is designed for high power applications like Electric charging.
    class CurrentBipolarUltraHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolarUltraHigh myCurrentBipolarUltraHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolarUltraHigh FromConstant( T value )
        {
            return CurrentBipolarUltraHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolarUltraHigh() : _value( CurrentBipolarUltraHigh::Values::Error ) { }

        explicit CurrentBipolarUltraHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentBipolarUltraHigh( BaseT value ) : _value( value ) { }
        constexpr CurrentBipolarUltraHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentBipolarUltraHigh operator+( const CurrentBipolarUltraHigh& other ) const
        {
            return CurrentBipolarUltraHigh( _value + other._value );
        }

        CurrentBipolarUltraHigh operator-( const CurrentBipolarUltraHigh& other ) const
        {
            return CurrentBipolarUltraHigh( _value - other._value );
        }

        // Pre-increment
        CurrentBipolarUltraHigh& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        CurrentBipolarUltraHigh operator++(int)
        {
            CurrentBipolarUltraHigh original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        CurrentBipolarUltraHigh& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        CurrentBipolarUltraHigh operator--(int)
        {
            CurrentBipolarUltraHigh original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolarUltraHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT SLEW RATE, ULTRA HIGH, SHORT******************

    // Current Slew Rate from 10 to 2500 A/s with 10 A/s resolution.
    // Designed to interoperate nicely with Current, Bipolar, Ultra High at a 100ms tick rate.
    class CurrentSlewRateUltraHighShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " A/s";
        static constexpr auto& Units = u8" A/s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: Numerically, a slew rate of 0 means the value can never move at all. This needs special treatment in code, so has been assigned an OOR value.
            None = 0,
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 249u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(CurrentSlewRateUltraHighShort myCurrentSlewRateUltraHighShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentSlewRateUltraHighShort FromConstant( T value )
        {
            return CurrentSlewRateUltraHighShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentSlewRateUltraHighShort() : _value( CurrentSlewRateUltraHighShort::Values::Error ) { }

        explicit CurrentSlewRateUltraHighShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentSlewRateUltraHighShort( BaseT value ) : _value( value ) { }
        constexpr CurrentSlewRateUltraHighShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentSlewRateUltraHighShort operator+( const CurrentSlewRateUltraHighShort& other ) const
        {
            return CurrentSlewRateUltraHighShort( _value + other._value );
        }

        CurrentSlewRateUltraHighShort operator-( const CurrentSlewRateUltraHighShort& other ) const
        {
            return CurrentSlewRateUltraHighShort( _value - other._value );
        }

        // Pre-increment
        CurrentSlewRateUltraHighShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        CurrentSlewRateUltraHighShort operator++(int)
        {
            CurrentSlewRateUltraHighShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        CurrentSlewRateUltraHighShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        CurrentSlewRateUltraHighShort operator--(int)
        {
            CurrentSlewRateUltraHighShort original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentSlewRateUltraHighShort::None:
                case CurrentSlewRateUltraHighShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN******************

    // Gain from 0 to 65.500 with milli resolution
    class Gain
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Gain myGain);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Gain FromConstant( T value )
        {
            return Gain{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Gain() : _value( Gain::Values::Error ) { }

        explicit Gain( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Gain(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Gain::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN, BIPOLAR******************

    // Gain from -32.700 to 32.700 with milli resolution
    class GainBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GainBipolar myGainBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainBipolar FromConstant( T value )
        {
            return GainBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GainBipolar() : _value( GainBipolar::Values::Error ) { }

        explicit GainBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GainBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GainBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN, LOW******************

    // Gain from 0 to 6.5500 with 100 micro resolution
    class GainLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GainLow myGainLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainLow FromConstant( T value )
        {
            return GainLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GainLow() : _value( GainLow::Values::Error ) { }

        explicit GainLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GainLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GainLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN, SUPER HIGH, LONG******************

    // Gain from 0 to 4,200,000 with milli resolution
    class GainSuperHighLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4200000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4200000000u };

        static constexpr auto Span = 4200000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GainSuperHighLong myGainSuperHighLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainSuperHighLong FromConstant( T value )
        {
            return GainSuperHighLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GainSuperHighLong() : _value( GainSuperHighLong::Values::Error ) { }

        explicit GainSuperHighLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GainSuperHighLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GainSuperHighLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN, TREMENDOUSLY HIGH, LONGER******************

    // Gain from 0 to 280,000,000,000 with milli resolution
    class GainTremendouslyHighLonger
    {
    public:
        static constexpr uint8_t Width = 48;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint64_t;
        enum Values : BaseT
        {
            // 0xffffffffffff
            NotFitted = 281474976710655,
            // 0xfffffffffffe
            Error = 281474976710654,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 280000000000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 280000000000000u };

        static constexpr auto Span = 280000000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GainTremendouslyHighLonger myGainTremendouslyHighLonger);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainTremendouslyHighLonger FromConstant( T value )
        {
            return GainTremendouslyHighLonger{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GainTremendouslyHighLonger() : _value( GainTremendouslyHighLonger::Values::Error ) { }

        explicit GainTremendouslyHighLonger( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit GainTremendouslyHighLonger( BaseT value ) : _value( value ) { }
        constexpr GainTremendouslyHighLonger( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        GainTremendouslyHighLonger operator+( const GainTremendouslyHighLonger& other ) const
        {
            return GainTremendouslyHighLonger( _value + other._value );
        }

        GainTremendouslyHighLonger operator-( const GainTremendouslyHighLonger& other ) const
        {
            return GainTremendouslyHighLonger( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint64_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GainTremendouslyHighLonger::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************GAIN, BIPOLAR, HIGH******************

    // Gain from -327.00 to 327.00 with centi resolution
    class GainBipolarHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GainBipolarHigh myGainBipolarHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainBipolarHigh FromConstant( T value )
        {
            return GainBipolarHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GainBipolarHigh() : _value( GainBipolarHigh::Values::Error ) { }

        explicit GainBipolarHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GainBipolarHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GainBipolarHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************POSITION******************

    // Axis position from -0.2 to 1.2 with 20-micro resolution. Nominal range is 0 to 1 but PV can exceed by +/-20%
    class Position
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            OutOfRange = 65533,
            // 0xfffc
            OutOfRangeHigh = 65532,
            // 0xfffb
            OutOfRangeLow = 65531,
            // 0xfffa
            InvalidCalibration = 65530,
        };

        static constexpr Values Minimum{ -10000 };
        static constexpr Values Maximum{ 60000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 50000 };

        static constexpr auto Span = 70000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50000;
        static constexpr auto ScaleMul = 50000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Position myPosition);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Position FromConstant( T value )
        {
            return Position{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Position() : _value( Position::Values::Error ) { }

        explicit Position( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Position(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Position::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PRESSURE, BIPOLAR******************

    // Pressure from -32500 to +32500 kilo-Pascal with kilo-Pascal resolution (-325.00 to +325.00 bar with centi-bar resolution)
    class PressureBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kPa";
        static constexpr auto& Units = u8" kPa";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PressureBipolar myPressureBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PressureBipolar FromConstant( T value )
        {
            return PressureBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PressureBipolar() : _value( PressureBipolar::Values::Error ) { }

        explicit PressureBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PressureBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PressureBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PRESSURE, SHORT******************

    // Pressure from 0 to 25000 kilo-Pascal with hecto-kilo-Pascal resolution (0 to 250 bar with bar resolution)
    class PressureShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " kPa";
        static constexpr auto& Units = u8" kPa";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(PressureShort myPressureShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PressureShort FromConstant( T value )
        {
            return PressureShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PressureShort() : _value( PressureShort::Values::Error ) { }

        explicit PressureShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PressureShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PressureShort::OutOfLimit:
                case PressureShort::OK:
                case PressureShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PRESSURE, BIPOLAR, SHORT******************

    // Pressure from -12500 to +12500 kilo-Pascal with hecto-kilo-Pascal resolution (-125 to +125 bar with bar resolution)
    class PressureBipolarShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " kPa";
        static constexpr auto& Units = u8" kPa";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        static constexpr Values Minimum{ -125 };
        static constexpr Values Maximum{ 125 };
        static constexpr Values NominalMinimum{ -125 };
        static constexpr Values NominalMaximum{ 125 };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 100;

        static const char* ToString(PressureBipolarShort myPressureBipolarShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PressureBipolarShort FromConstant( T value )
        {
            return PressureBipolarShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PressureBipolarShort() : _value( PressureBipolarShort::Values::Error ) { }

        explicit PressureBipolarShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PressureBipolarShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PressureBipolarShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL******************

    // Time interval from 0 to 65.5 s with milli-second resolution
    class TimeInterval
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeInterval myTimeInterval);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeInterval FromConstant( T value )
        {
            return TimeInterval{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeInterval() : _value( TimeInterval::Values::Error ) { }

        explicit TimeInterval( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeInterval(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeInterval::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, SHORT******************

    // Time interval from 0 to 25.0 s with deci-second resolution
    class TimeIntervalShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalShort myTimeIntervalShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalShort FromConstant( T value )
        {
            return TimeIntervalShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalShort() : _value( TimeIntervalShort::Values::Error ) { }

        explicit TimeIntervalShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, SHORTER******************

    // Time interval from 0 to 60 s with second resolution. Values higher than 60 seconds can be represented by Out of Range High
    class TimeIntervalShorter
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x3d
            OutOfRangeHigh = 61,
            // 0x3f
            NotFitted = 63,
            // 0x3e
            Error = 62,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 60u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 60u };

        static constexpr auto Span = 60u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalShorter myTimeIntervalShorter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalShorter FromConstant( T value )
        {
            return TimeIntervalShorter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalShorter() : _value( TimeIntervalShorter::Values::Error ) { }

        explicit TimeIntervalShorter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalShorter( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalShorter( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalShorter operator+( const TimeIntervalShorter& other ) const
        {
            return TimeIntervalShorter( _value + other._value );
        }

        TimeIntervalShorter operator-( const TimeIntervalShorter& other ) const
        {
            return TimeIntervalShorter( _value - other._value );
        }

        // Pre-increment
        TimeIntervalShorter& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeIntervalShorter operator++(int)
        {
            TimeIntervalShorter original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeIntervalShorter& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeIntervalShorter operator--(int)
        {
            TimeIntervalShorter original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalShorter::OutOfRangeHigh:
                case TimeIntervalShorter::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, ULTRA LOW******************

    // Time interval from 0 to 65.5 ms with micro-second resolution
    // WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Very Low).
    // Use with caution!!
    class TimeIntervalUltraLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " ms";
        static constexpr auto& Units = u8" ms";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalUltraLow myTimeIntervalUltraLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalUltraLow FromConstant( T value )
        {
            return TimeIntervalUltraLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalUltraLow() : _value( TimeIntervalUltraLow::Values::Error ) { }

        explicit TimeIntervalUltraLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalUltraLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalUltraLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, VERY LOW******************

    // Time interval from 0 to 655 ms with 10 micro-second resolution.
    // WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Ultra Low).
    // Use with caution!!
    class TimeIntervalVeryLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " ms";
        static constexpr auto& Units = u8" ms";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalVeryLow myTimeIntervalVeryLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalVeryLow FromConstant( T value )
        {
            return TimeIntervalVeryLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalVeryLow() : _value( TimeIntervalVeryLow::Values::Error ) { }

        explicit TimeIntervalVeryLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalVeryLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalVeryLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, LOW, SHORT******************

    // Time interval from 0 to 2.50 s with centi-second resolution
    class TimeIntervalLowShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalLowShort myTimeIntervalLowShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalLowShort FromConstant( T value )
        {
            return TimeIntervalLowShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalLowShort() : _value( TimeIntervalLowShort::Values::Error ) { }

        explicit TimeIntervalLowShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalLowShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalLowShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, HIGH******************

    // Time interval from 0 to 655 s (10 minutes 55 seconds) with centi-second resolution.
    class TimeIntervalHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalHigh myTimeIntervalHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalHigh FromConstant( T value )
        {
            return TimeIntervalHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalHigh() : _value( TimeIntervalHigh::Values::Error ) { }

        explicit TimeIntervalHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalHigh( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalHigh operator+( const TimeIntervalHigh& other ) const
        {
            return TimeIntervalHigh( _value + other._value );
        }

        TimeIntervalHigh operator-( const TimeIntervalHigh& other ) const
        {
            return TimeIntervalHigh( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, HIGH, SHORT, FINE******************

    // Time interval from 0 to 250 s (4 minutes, 10 seconds) with second resolution.
    class TimeIntervalHighShortFine
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalHighShortFine myTimeIntervalHighShortFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalHighShortFine FromConstant( T value )
        {
            return TimeIntervalHighShortFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalHighShortFine() : _value( TimeIntervalHighShortFine::Values::Error ) { }

        explicit TimeIntervalHighShortFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalHighShortFine(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalHighShortFine::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, VERY HIGH******************

    // Time interval from 0 to 6550 s (1hr 49 minutes 10 seconds) with deci-second resolution.
    // Values higher than 6550 seconds can be represented by Out of Range High
    class TimeIntervalVeryHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            OutOfRangeHigh = 65533,
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalVeryHigh myTimeIntervalVeryHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalVeryHigh FromConstant( T value )
        {
            return TimeIntervalVeryHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalVeryHigh() : _value( TimeIntervalVeryHigh::Values::Error ) { }

        explicit TimeIntervalVeryHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalVeryHigh( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalVeryHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalVeryHigh operator+( const TimeIntervalVeryHigh& other ) const
        {
            return TimeIntervalVeryHigh( _value + other._value );
        }

        TimeIntervalVeryHigh operator-( const TimeIntervalVeryHigh& other ) const
        {
            return TimeIntervalVeryHigh( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalVeryHigh::OutOfRangeHigh:
                case TimeIntervalVeryHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, VERY HIGH, SHORT, FINE******************

    // Time interval from 0 to 2,500 s (41 minutes, 40 s) with ten-second resolution.
    class TimeIntervalVeryHighShortFine
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(TimeIntervalVeryHighShortFine myTimeIntervalVeryHighShortFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalVeryHighShortFine FromConstant( T value )
        {
            return TimeIntervalVeryHighShortFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalVeryHighShortFine() : _value( TimeIntervalVeryHighShortFine::Values::Error ) { }

        explicit TimeIntervalVeryHighShortFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalVeryHighShortFine(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalVeryHighShortFine::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, ULTRA HIGH******************

    // Time interval from 0 to 65500 s (18 hours 11 minutes 40 seconds) with second resolution
    class TimeIntervalUltraHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalUltraHigh myTimeIntervalUltraHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalUltraHigh FromConstant( T value )
        {
            return TimeIntervalUltraHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalUltraHigh() : _value( TimeIntervalUltraHigh::Values::Error ) { }

        explicit TimeIntervalUltraHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalUltraHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalUltraHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, SUPER HIGH******************

    // Time from 0 to 393,300 s (=6,550 minutes, ~4.5 days) with 6 second (0.1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    class TimeIntervalSuperHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            OutOfRangeHigh = 65533,
            // 0xfffe
            Error,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 6u;

        static const char* ToString(TimeIntervalSuperHigh myTimeIntervalSuperHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalSuperHigh FromConstant( T value )
        {
            return TimeIntervalSuperHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalSuperHigh() : _value( TimeIntervalSuperHigh::Values::Error ) { }

        explicit TimeIntervalSuperHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalSuperHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalSuperHigh::OutOfRangeHigh:
                case TimeIntervalSuperHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, SUPER HIGH, SHORTISH******************

    // Time from 0 to 240,000 s (=4,000 minutes, ~2.7 days) with 60 second (1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    class TimeIntervalSuperHighShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffd
            OutOfRangeHigh = 4093,
            // 0xffe
            Error,
            // 0xfff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4000u };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 60u;

        static const char* ToString(TimeIntervalSuperHighShortish myTimeIntervalSuperHighShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalSuperHighShortish FromConstant( T value )
        {
            return TimeIntervalSuperHighShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalSuperHighShortish() : _value( TimeIntervalSuperHighShortish::Values::Error ) { }

        explicit TimeIntervalSuperHighShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalSuperHighShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalSuperHighShortish::OutOfRangeHigh:
                case TimeIntervalSuperHighShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, SUPER HIGH, SHORTISHER******************

    // Time from 0 to 120,000 s (=2,000 minutes, ~1.38 days) with 60 second (1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    class TimeIntervalSuperHighShortisher
    {
    public:
        static constexpr uint8_t Width = 11;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7fd
            OutOfRangeHigh = 2045,
            // 0x7fe
            Error,
            // 0x7ff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2000u };

        static constexpr auto Span = 2000u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 60u;

        static const char* ToString(TimeIntervalSuperHighShortisher myTimeIntervalSuperHighShortisher);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalSuperHighShortisher FromConstant( T value )
        {
            return TimeIntervalSuperHighShortisher{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalSuperHighShortisher() : _value( TimeIntervalSuperHighShortisher::Values::Error ) { }

        explicit TimeIntervalSuperHighShortisher( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalSuperHighShortisher(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalSuperHighShortisher::OutOfRangeHigh:
                case TimeIntervalSuperHighShortisher::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME INTERVAL, TREMENDOUSLY HIGH, LONG******************

    // Time interval from 0 to 4,294,967,280 s (~136 years) with second resolution
    class TimeIntervalTremendouslyHighLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967280u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967280u };

        static constexpr auto Span = 4294967280u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalTremendouslyHighLong myTimeIntervalTremendouslyHighLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalTremendouslyHighLong FromConstant( T value )
        {
            return TimeIntervalTremendouslyHighLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalTremendouslyHighLong() : _value( TimeIntervalTremendouslyHighLong::Values::Error ) { }

        explicit TimeIntervalTremendouslyHighLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalTremendouslyHighLong( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalTremendouslyHighLong( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalTremendouslyHighLong operator+( const TimeIntervalTremendouslyHighLong& other ) const
        {
            return TimeIntervalTremendouslyHighLong( _value + other._value );
        }

        TimeIntervalTremendouslyHighLong operator-( const TimeIntervalTremendouslyHighLong& other ) const
        {
            return TimeIntervalTremendouslyHighLong( _value - other._value );
        }

        // Pre-increment
        TimeIntervalTremendouslyHighLong& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeIntervalTremendouslyHighLong operator++(int)
        {
            TimeIntervalTremendouslyHighLong original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeIntervalTremendouslyHighLong& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeIntervalTremendouslyHighLong operator--(int)
        {
            TimeIntervalTremendouslyHighLong original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalTremendouslyHighLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************AREA INDEX******************

    // Area Index (maximum of 6 Areas)
    class AreaIndex
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            None = 7,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 5u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 5u };

        static constexpr auto Span = 5u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AreaIndex myAreaIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AreaIndex FromConstant( T value )
        {
            return AreaIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr AreaIndex() : _value( AreaIndex::Values::None ) { }

        explicit AreaIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AreaIndex(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ENGINEERING STATION INDEX******************

    // Engineering Station Index (maximum of 8 Engineering Stations per Area (and total))
    // This is one per Propulsion-Line Location, plus one for the Vessel Status, plus one for Hybrid Status
    // This may be increased to up to 14 in future if there are more specific and complementary Roles created
    // See Engineering Station Role
    class EngineeringStationIndex
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            None = 15,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 8u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 8u };

        static constexpr auto Span = 8u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(EngineeringStationIndex myEngineeringStationIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr EngineeringStationIndex FromConstant( T value )
        {
            return EngineeringStationIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr EngineeringStationIndex() : _value( EngineeringStationIndex::Values::None ) { }

        explicit EngineeringStationIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr EngineeringStationIndex(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CONTROL STATION INDEX******************

    // Control Station Index (maximum of 6 Control Stations per Area (and total))
    class ControlStationIndex
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            None = 7,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 5u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 5u };

        static constexpr auto Span = 5u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ControlStationIndex myControlStationIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ControlStationIndex FromConstant( T value )
        {
            return ControlStationIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr ControlStationIndex() : _value( ControlStationIndex::Values::None ) { }

        explicit ControlStationIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ControlStationIndex(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************OPERATING POSITION INDEX******************

    // Operating Position Index (maximum of 4 Operating Positions per Control Station)
    class OperatingPositionIndex
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            None = 7,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 3u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 3u };

        static constexpr auto Span = 3u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(OperatingPositionIndex myOperatingPositionIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr OperatingPositionIndex FromConstant( T value )
        {
            return OperatingPositionIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr OperatingPositionIndex() : _value( OperatingPositionIndex::Values::None ) { }

        explicit OperatingPositionIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr OperatingPositionIndex(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CONTROL SET INDEX******************

    // Control Set Index (maximum of 4 Control Sets (of any one type) per Operating Position)
    class ControlSetIndex
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            None = 7,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 3u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 3u };

        static constexpr auto Span = 3u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ControlSetIndex myControlSetIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ControlSetIndex FromConstant( T value )
        {
            return ControlSetIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr ControlSetIndex() : _value( ControlSetIndex::Values::None ) { }

        explicit ControlSetIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ControlSetIndex(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************INSTANCE******************

    // Generic Instance (maximum of 31 instances)
    class Instance
    {
    public:
        static constexpr uint8_t Width = 5;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x1f
            None = 31,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 30u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 30u };

        static constexpr auto Span = 30u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Instance myInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Instance FromConstant( T value )
        {
            return Instance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr Instance() : _value( Instance::Values::None ) { }

        explicit Instance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Instance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Instance::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************INSTANCE, LONGER******************

    // Generic Instance (maximum of 127 instances)
    class InstanceLonger
    {
    public:
        static constexpr uint8_t Width = 7;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7f
            None = 127,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 126u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 126u };

        static constexpr auto Span = 126u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(InstanceLonger myInstanceLonger);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr InstanceLonger FromConstant( T value )
        {
            return InstanceLonger{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr InstanceLonger() : _value( InstanceLonger::Values::None ) { }

        explicit InstanceLonger( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit InstanceLonger( BaseT value ) : _value( value ) { }
        constexpr InstanceLonger( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        InstanceLonger operator+( const InstanceLonger& other ) const
        {
            return InstanceLonger( _value + other._value );
        }

        InstanceLonger operator-( const InstanceLonger& other ) const
        {
            return InstanceLonger( _value - other._value );
        }

        // Pre-increment
        InstanceLonger& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        InstanceLonger operator++(int)
        {
            InstanceLonger original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        InstanceLonger& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        InstanceLonger operator--(int)
        {
            InstanceLonger original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case InstanceLonger::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SYSTEM INSTANCE******************

    // System Instance (maximum of 7 Systems)
    class SystemInstance
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7
            None = 7,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 6u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 6u };

        static constexpr auto Span = 6u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SystemInstance mySystemInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SystemInstance FromConstant( T value )
        {
            return SystemInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr SystemInstance() : _value( SystemInstance::Values::None ) { }

        explicit SystemInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit SystemInstance( BaseT value ) : _value( value ) { }
        constexpr SystemInstance( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        SystemInstance operator+( const SystemInstance& other ) const
        {
            return SystemInstance( _value + other._value );
        }

        SystemInstance operator-( const SystemInstance& other ) const
        {
            return SystemInstance( _value - other._value );
        }

        // Pre-increment
        SystemInstance& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        SystemInstance operator++(int)
        {
            SystemInstance original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        SystemInstance& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        SystemInstance operator--(int)
        {
            SystemInstance original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SystemInstance::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SUB-SYSTEM INSTANCE******************

    // Sub-System Instance (maximum of 15 Sub-Systems)
    class SubSystemInstance
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            None = 15,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 14u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SubSystemInstance mySubSystemInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SubSystemInstance FromConstant( T value )
        {
            return SubSystemInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr SubSystemInstance() : _value( SubSystemInstance::Values::None ) { }

        explicit SubSystemInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit SubSystemInstance( BaseT value ) : _value( value ) { }
        constexpr SubSystemInstance( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        SubSystemInstance operator+( const SubSystemInstance& other ) const
        {
            return SubSystemInstance( _value + other._value );
        }

        SubSystemInstance operator-( const SubSystemInstance& other ) const
        {
            return SubSystemInstance( _value - other._value );
        }

        // Pre-increment
        SubSystemInstance& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        SubSystemInstance operator++(int)
        {
            SubSystemInstance original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        SubSystemInstance& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        SubSystemInstance operator--(int)
        {
            SubSystemInstance original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SubSystemInstance::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DIAGNOSTIC INSTANCE******************

    // Diagnostic system instance (maximum of 15 instances).
    class DiagnosticInstance
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            NotFitted = 15,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 14u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DiagnosticInstance myDiagnosticInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DiagnosticInstance FromConstant( T value )
        {
            return DiagnosticInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr DiagnosticInstance() : _value( DiagnosticInstance::Values::NotFitted ) { }

        explicit DiagnosticInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DiagnosticInstance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ILLUMINATION LEVEL******************

    // Illumination level
    class IlluminationLevel
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            Dazzling = 253,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(IlluminationLevel myIlluminationLevel);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr IlluminationLevel FromConstant( T value )
        {
            return IlluminationLevel{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr IlluminationLevel() : _value( IlluminationLevel::Values::Error ) { }

        explicit IlluminationLevel( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr IlluminationLevel(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case IlluminationLevel::Dazzling:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES******************

    // Angle from 0 to 360 degrees with centi-degree resolution
    class AngleDegrees
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 36000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 36000u };

        static constexpr auto Span = 36000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngleDegrees myAngleDegrees);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegrees FromConstant( T value )
        {
            return AngleDegrees{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegrees() : _value( AngleDegrees::Values::Error ) { }

        explicit AngleDegrees( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegrees(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegrees::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, SHORTISH******************

    // Angle from 0 to 360 degrees with deci-degree resolution
    class AngleDegreesShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 3600u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 3600u };

        static constexpr auto Span = 3600u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngleDegreesShortish myAngleDegreesShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesShortish FromConstant( T value )
        {
            return AngleDegreesShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesShortish() : _value( AngleDegreesShortish::Values::Error ) { }

        explicit AngleDegreesShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, BIPOLAR, SHORTISHER******************

    // Angle from -180.00 to +180.00 degrees with half-degree (0.5) resolution
    class AngleDegreesBipolarShortisher
    {
    public:
        static constexpr uint8_t Width = 10;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x1ff
            NotFitted = 511,
            // 0x1fe
            Error = 510,
        };

        static constexpr Values Minimum{ -360 };
        static constexpr Values Maximum{ 360 };
        static constexpr Values NominalMinimum{ -360 };
        static constexpr Values NominalMaximum{ 360 };

        static constexpr auto Span = 720u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 2;
        static constexpr auto ScaleMul = 2;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolarShortisher myAngleDegreesBipolarShortisher);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolarShortisher FromConstant( T value )
        {
            return AngleDegreesBipolarShortisher{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolarShortisher() : _value( AngleDegreesBipolarShortisher::Values::Error ) { }

        explicit AngleDegreesBipolarShortisher( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolarShortisher(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolarShortisher::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, BIPOLAR, SHORTISH******************

    // Angle from -180.00 to +180.00 degrees with 20th degree resolution
    class AngleDegreesBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ -3600 };
        static constexpr Values Maximum{ 3600 };
        static constexpr Values NominalMinimum{ -3600 };
        static constexpr Values NominalMaximum{ 3600 };

        static constexpr auto Span = 7200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolarShortish myAngleDegreesBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolarShortish FromConstant( T value )
        {
            return AngleDegreesBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolarShortish() : _value( AngleDegreesBipolarShortish::Values::Error ) { }

        explicit AngleDegreesBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, BIPOLAR******************

    // Angle from -180 to 180 degrees with centi-degree resolution
    class AngleDegreesBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -18000 };
        static constexpr Values Maximum{ 18000 };
        static constexpr Values NominalMinimum{ -18000 };
        static constexpr Values NominalMaximum{ 18000 };

        static constexpr auto Span = 36000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolar myAngleDegreesBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolar FromConstant( T value )
        {
            return AngleDegreesBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolar() : _value( AngleDegreesBipolar::Values::Error ) { }

        explicit AngleDegreesBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, LONG******************

    // Angle from 0 to 360 degrees with extremely fine resolution.
    class AngleDegreesLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 3600000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 3600000000u };

        static constexpr auto Span = 3600000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000000u;
        static constexpr auto ScaleMul = 10000000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngleDegreesLong myAngleDegreesLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesLong FromConstant( T value )
        {
            return AngleDegreesLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesLong() : _value( AngleDegreesLong::Values::Error ) { }

        explicit AngleDegreesLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE DEGREES, BIPOLAR, LONG******************

    // Angle from -180 to 180 degrees with extremely fine resolution (7 DP). Suitable for Lat/Long.
    // Google Maps works to 6 DP. E.g. -43.539036, 172.582886 is the location of my favourite table at my favourite cafe.
    // In UTM this is Easting 627885.74, Northing 5178106.32 (Zone = 59G).
    // According to https://www.gizmodo.com.au/2014/09/how-precise-is-one-degree-of-longitude-or-latitude/:
    // - The units digit (one decimal degree) gives a position up to 111 kilometers (60 nautical miles, about 69 miles).
    // It can tell us roughly what large state or country we are in.
    // - The first decimal place is worth up to 11.1 km:
    // - it can distinguish the position of one large city from a neighbouring large city.
    // - The second decimal place is worth up to 1.1 km:
    // - it can separate one village from the next.
    // - The third decimal place is worth up to 110 m:
    // - it can identify a large agricultural field or institutional campus.
    // - The fourth decimal place is worth up to 11 m:
    // - it can identify a parcel of land.
    // It is comparable to the typical accuracy of an uncorrected GPS unit with no interference.
    // - The fifth decimal place is worth up to 1.1 m:
    // - it distinguish trees from each other.
    // Accuracy to this level with commercial GPS units can only be achieved with differential correction.
    // - The sixth decimal place is worth up to 0.11 m:
    // - you can use this for laying out structures in detail, for designing landscapes, building roads.
    // It should be more than good enough for tracking movements of glaciers and rivers.
    // This can be achieved by taking painstaking measures with GPS, such as differentially corrected GPS.
    class AngleDegreesBipolarLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
        };

        static constexpr Values Minimum{ -1800000000 };
        static constexpr Values Maximum{ 1800000000 };
        static constexpr Values NominalMinimum{ -1800000000 };
        static constexpr Values NominalMaximum{ 1800000000 };

        static constexpr auto Span = 3600000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000000;
        static constexpr auto ScaleMul = 10000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolarLong myAngleDegreesBipolarLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolarLong FromConstant( T value )
        {
            return AngleDegreesBipolarLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolarLong() : _value( AngleDegreesBipolarLong::Values::Error ) { }

        explicit AngleDegreesBipolarLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolarLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolarLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE RADIANS******************

    // Angle from 0 rad to 6.2832 rad (~360 deg) with 0.0001 rad (~0.006 deg) resolution.
    class AngleRadians
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " rad";
        static constexpr auto& Units = u8" rad";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62832u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62832u };

        static constexpr auto Span = 62832u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngleRadians myAngleRadians);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleRadians FromConstant( T value )
        {
            return AngleRadians{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleRadians() : _value( AngleRadians::Values::Error ) { }

        explicit AngleRadians( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleRadians(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleRadians::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE RADIANS, BIPOLAR, SHORTISH******************

    // Angle from -3.141 rad to +3.141 rad (~180 deg) with 0.001 rad (~0.06 deg) resolution.
    class AngleRadiansBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = " rad";
        static constexpr auto& Units = u8" rad";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ -3141 };
        static constexpr Values Maximum{ 3141 };
        static constexpr Values NominalMinimum{ -3141 };
        static constexpr Values NominalMaximum{ 3141 };

        static constexpr auto Span = 6282u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleRadiansBipolarShortish myAngleRadiansBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleRadiansBipolarShortish FromConstant( T value )
        {
            return AngleRadiansBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleRadiansBipolarShortish() : _value( AngleRadiansBipolarShortish::Values::Error ) { }

        explicit AngleRadiansBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleRadiansBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleRadiansBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGLE RADIANS, BIPOLAR******************

    // Angle from -3.1416 rad to +3.1416 rad (~180 deg) with 0.0001 rad (~0.006 deg) resolution.
    class AngleRadiansBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " rad";
        static constexpr auto& Units = u8" rad";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -31416 };
        static constexpr Values Maximum{ 31416 };
        static constexpr Values NominalMinimum{ -31416 };
        static constexpr Values NominalMaximum{ 31416 };

        static constexpr auto Span = 62832u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000;
        static constexpr auto ScaleMul = 10000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleRadiansBipolar myAngleRadiansBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleRadiansBipolar FromConstant( T value )
        {
            return AngleRadiansBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleRadiansBipolar() : _value( AngleRadiansBipolar::Values::Error ) { }

        explicit AngleRadiansBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleRadiansBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleRadiansBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL******************

    // Signal from -20 to 120 % with 5-milli-% resolution
    class Signal
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            OutOfRange = 32765,
            // 0x7ffc
            OutOfRangeHigh = 32764,
            // 0x7ffb
            OutOfRangeLow = 32763,
            // 0x7ffa
            InvalidCalibration = 32762,
        };

        static constexpr Values Minimum{ -4000 };
        static constexpr Values Maximum{ 24000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 28000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Signal mySignal);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Signal FromConstant( T value )
        {
            return Signal{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Signal() : _value( Signal::Values::Error ) { }

        explicit Signal( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Signal( BaseT value ) : _value( value ) { }
        constexpr Signal( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Signal operator+( const Signal& other ) const
        {
            return Signal( _value + other._value );
        }

        Signal operator-( const Signal& other ) const
        {
            return Signal( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Signal::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, SHORTISHISHISH******************

    // Signal from -20 to 120 % with 10-milli-% (0.01 %) resolution
    class SignalShortishishish
    {
    public:
        static constexpr uint8_t Width = 15;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x3fff
            NotFitted = 16383,
            // 0x3ffe
            Error = 16382,
            // 0x3ffd
            OutOfRange = 16381,
            // 0x3ffc
            OutOfRangeHigh = 16380,
            // 0x3ffb
            OutOfRangeLow = 16379,
            // 0x3ffa
            InvalidCalibration = 16378,
        };

        static constexpr Values Minimum{ -2000 };
        static constexpr Values Maximum{ 12000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 10000 };

        static constexpr auto Span = 14000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalShortishishish mySignalShortishishish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalShortishishish FromConstant( T value )
        {
            return SignalShortishishish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalShortishishish() : _value( SignalShortishishish::Values::Error ) { }

        explicit SignalShortishishish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit SignalShortishishish( BaseT value ) : _value( value ) { }
        constexpr SignalShortishishish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        SignalShortishishish operator+( const SignalShortishishish& other ) const
        {
            return SignalShortishishish( _value + other._value );
        }

        SignalShortishishish operator-( const SignalShortishishish& other ) const
        {
            return SignalShortishishish( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalShortishishish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, SHORTISHISH******************

    // Signal from -20 to 120 % with 20-milli-% (0.02 %) resolution
    class SignalShortishish
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x1fff
            NotFitted = 8191,
            // 0x1ffe
            Error = 8190,
            // 0x1ffd
            OutOfRange = 8189,
            // 0x1ffc
            OutOfRangeHigh = 8188,
            // 0x1ffb
            OutOfRangeLow = 8187,
            // 0x1ffa
            InvalidCalibration = 8186,
        };

        static constexpr Values Minimum{ -1000 };
        static constexpr Values Maximum{ 6000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 5000 };

        static constexpr auto Span = 7000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50;
        static constexpr auto ScaleMul = 50;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalShortishish mySignalShortishish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalShortishish FromConstant( T value )
        {
            return SignalShortishish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalShortishish() : _value( SignalShortishish::Values::Error ) { }

        explicit SignalShortishish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit SignalShortishish( BaseT value ) : _value( value ) { }
        constexpr SignalShortishish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        SignalShortishish operator+( const SignalShortishish& other ) const
        {
            return SignalShortishish( _value + other._value );
        }

        SignalShortishish operator-( const SignalShortishish& other ) const
        {
            return SignalShortishish( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalShortishish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, SHORTISH******************

    // Signal from -20 to 120 % with 50-milli-% resolution
    class SignalShortish
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
            // 0xffd
            OutOfRange = 4093,
            // 0xffc
            OutOfRangeHigh = 4092,
            // 0xffb
            OutOfRangeLow = 4091,
            // 0xffa
            InvalidCalibration = 4090,
        };

        static constexpr Values Minimum{ -400 };
        static constexpr Values Maximum{ 2400 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 2800u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalShortish mySignalShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalShortish FromConstant( T value )
        {
            return SignalShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalShortish() : _value( SignalShortish::Values::Error ) { }

        explicit SignalShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit SignalShortish( BaseT value ) : _value( value ) { }
        constexpr SignalShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        SignalShortish operator+( const SignalShortish& other ) const
        {
            return SignalShortish( _value + other._value );
        }

        SignalShortish operator-( const SignalShortish& other ) const
        {
            return SignalShortish( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR******************

    // Signal from -120 to 120 % with 5-milli-% resolution. Corresponds to bA2 signal
    class SignalBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            OutOfRange = 32765,
            // 0x7ffc
            OutOfRangeHigh = 32764,
            // 0x7ffb
            OutOfRangeLow = 32763,
            // 0x7ffa
            InvalidCalibration = 32762,
        };

        static constexpr Values Minimum{ -24000 };
        static constexpr Values Maximum{ 24000 };
        static constexpr Values NominalMinimum{ -20000 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 48000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalBipolar mySignalBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolar FromConstant( T value )
        {
            return SignalBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalBipolar() : _value( SignalBipolar::Values::Error ) { }

        explicit SignalBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SignalBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR, SHORT******************

    // Signal from -120 to 120 % with single-% resolution
    class SignalBipolarShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
            // 0x7d
            OutOfRange = 125,
            // 0x7c
            OutOfRangeHigh = 124,
            // 0x7b
            OutOfRangeLow = 123,
            // 0x7a
            InvalidCalibration = 122,
        };

        static constexpr Values Minimum{ -120 };
        static constexpr Values Maximum{ 120 };
        static constexpr Values NominalMinimum{ -100 };
        static constexpr Values NominalMaximum{ 100 };

        static constexpr auto Span = 240u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalBipolarShort mySignalBipolarShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolarShort FromConstant( T value )
        {
            return SignalBipolarShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalBipolarShort() : _value( SignalBipolarShort::Values::Error ) { }

        explicit SignalBipolarShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SignalBipolarShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalBipolarShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR, SHORTISH******************

    // Signal from -400 to 400 % with 50-milli-% resolution. Used for signals that can go way out of nominal range.
    class SignalBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x1fff
            NotFitted = 8191,
            // 0x1ffe
            Error = 8190,
        };

        static constexpr Values Minimum{ -8000 };
        static constexpr Values Maximum{ 8000 };
        static constexpr Values NominalMinimum{ -2000 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 16000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalBipolarShortish mySignalBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolarShortish FromConstant( T value )
        {
            return SignalBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalBipolarShortish() : _value( SignalBipolarShortish::Values::Error ) { }

        explicit SignalBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SignalBipolarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalBipolarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR, SHORTISHER******************

    // Signal from -120 to 120 % with 0.05 % resolution
    class SignalBipolarShortisher
    {
    public:
        static constexpr uint8_t Width = 13;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
            // 0xffd
            OutOfRange = 4093,
            // 0xffc
            OutOfRangeHigh = 4092,
            // 0xffb
            OutOfRangeLow = 4091,
            // 0xffa
            InvalidCalibration = 4090,
        };

        static constexpr Values Minimum{ -2400 };
        static constexpr Values Maximum{ 2400 };
        static constexpr Values NominalMinimum{ -2000 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 4800u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalBipolarShortisher mySignalBipolarShortisher);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolarShortisher FromConstant( T value )
        {
            return SignalBipolarShortisher{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalBipolarShortisher() : _value( SignalBipolarShortisher::Values::Error ) { }

        explicit SignalBipolarShortisher( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SignalBipolarShortisher(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalBipolarShortisher::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR, LONGISH******************

    // Signal from -300 to 300 % with 5-milli-% resolution. Used for signals that can go way out of nominal range.
    class SignalBipolarLongish
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ -60000 };
        static constexpr Values Maximum{ 60000 };
        static constexpr Values NominalMinimum{ -20000 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 120000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(SignalBipolarLongish mySignalBipolarLongish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolarLongish FromConstant( T value )
        {
            return SignalBipolarLongish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SignalBipolarLongish() : _value( SignalBipolarLongish::Values::Error ) { }

        explicit SignalBipolarLongish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SignalBipolarLongish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SignalBipolarLongish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED UINT4******************

    // A 4 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt4
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            NotFitted = 15,
            // 0xe
            Error = 14,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 13u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 13u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt4 myValidatedUInt4);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt4 FromConstant( T value )
        {
            return ValidatedUInt4{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt4() : _value( ValidatedUInt4::Values::Error ) { }

        explicit ValidatedUInt4( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedUInt4(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt4::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED UINT6******************

    // A 6 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt6
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x3f
            NotFitted = 63,
            // 0x3e
            Error = 62,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62u };

        static constexpr auto Span = 62u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt6 myValidatedUInt6);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt6 FromConstant( T value )
        {
            return ValidatedUInt6{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt6() : _value( ValidatedUInt6::Values::Error ) { }

        explicit ValidatedUInt6( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedUInt6(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt6::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED UINT8******************

    // An 8 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt8
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 253u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 253u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt8 myValidatedUInt8);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt8 FromConstant( T value )
        {
            return ValidatedUInt8{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt8() : _value( ValidatedUInt8::Values::Error ) { }

        explicit ValidatedUInt8( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedUInt8(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt8::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED INT8******************

    // An 8 bit signed integer, slightly truncated to allow for error values.
    class ValidatedInt8
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        static constexpr Values Minimum{ -128 };
        static constexpr Values Maximum{ 125 };
        static constexpr Values NominalMinimum{ -128 };
        static constexpr Values NominalMaximum{ 125 };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(ValidatedInt8 myValidatedInt8);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedInt8 FromConstant( T value )
        {
            return ValidatedInt8{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedInt8() : _value( ValidatedInt8::Values::Error ) { }

        explicit ValidatedInt8( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedInt8(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedInt8::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED UINT16******************

    // A 16 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt16
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65533u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65533u };

        static constexpr auto Span = 65533u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt16 myValidatedUInt16);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt16 FromConstant( T value )
        {
            return ValidatedUInt16{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt16() : _value( ValidatedUInt16::Values::Error ) { }

        explicit ValidatedUInt16( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ValidatedUInt16( BaseT value ) : _value( value ) { }
        constexpr ValidatedUInt16( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ValidatedUInt16 operator+( const ValidatedUInt16& other ) const
        {
            return ValidatedUInt16( _value + other._value );
        }

        ValidatedUInt16 operator-( const ValidatedUInt16& other ) const
        {
            return ValidatedUInt16( _value - other._value );
        }

        // Pre-increment
        ValidatedUInt16& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ValidatedUInt16 operator++(int)
        {
            ValidatedUInt16 original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ValidatedUInt16& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ValidatedUInt16 operator--(int)
        {
            ValidatedUInt16 original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt16::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED INT16******************

    // A 16 bit signed integer, slightly truncated to allow for error values.
    class ValidatedInt16
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32765 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32765 };

        static constexpr auto Span = 65533u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(ValidatedInt16 myValidatedInt16);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedInt16 FromConstant( T value )
        {
            return ValidatedInt16{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedInt16() : _value( ValidatedInt16::Values::Error ) { }

        explicit ValidatedInt16( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedInt16(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedInt16::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VALIDATED UINT32******************

    // A 32 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt32
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967293u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967293u };

        static constexpr auto Span = 4294967293u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt32 myValidatedUInt32);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt32 FromConstant( T value )
        {
            return ValidatedUInt32{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt32() : _value( ValidatedUInt32::Values::Error ) { }

        explicit ValidatedUInt32( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ValidatedUInt32(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt32::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FOUR DIGIT PIN******************

    // A four digit PIN.
    class FourDigitPIN
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3fff
            NotFitted = 16383,
            // 0x3ffe
            Error = 16382,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 9999u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 9999u };

        static constexpr auto Span = 9999u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FourDigitPIN myFourDigitPIN);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FourDigitPIN FromConstant( T value )
        {
            return FourDigitPIN{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FourDigitPIN() : _value( FourDigitPIN::Values::Error ) { }

        explicit FourDigitPIN( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FourDigitPIN(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FourDigitPIN::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FIVE DIGIT PIN******************

    class FiveDigitPIN
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x1ffff
            NotFitted = 131071,
            // 0x1fffe
            Error = 131070,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 99999u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 99999u };

        static constexpr auto Span = 99999u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FiveDigitPIN myFiveDigitPIN);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FiveDigitPIN FromConstant( T value )
        {
            return FiveDigitPIN{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FiveDigitPIN() : _value( FiveDigitPIN::Values::Error ) { }

        explicit FiveDigitPIN( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FiveDigitPIN(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FiveDigitPIN::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FREQUENCY******************

    // Frequency from 0 to 65500 Hz with 1 Hz resolution.
    class Frequency
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Hz";
        static constexpr auto& Units = u8" Hz";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Frequency myFrequency);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Frequency FromConstant( T value )
        {
            return Frequency{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Frequency() : _value( Frequency::Values::Error ) { }

        explicit Frequency( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Frequency(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Frequency::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FREQUENCY, HIGH******************

    // Frequency from 0 to 655000 Hz with 10 Hz resolution.
    class FrequencyHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Hz";
        static constexpr auto& Units = u8" Hz";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(FrequencyHigh myFrequencyHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FrequencyHigh FromConstant( T value )
        {
            return FrequencyHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FrequencyHigh() : _value( FrequencyHigh::Values::Error ) { }

        explicit FrequencyHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FrequencyHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FrequencyHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LENGTH******************

    // Length from 0 to 64 metres with 1 mm resolution
    class Length
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64000u };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Length myLength);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Length FromConstant( T value )
        {
            return Length{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Length() : _value( Length::Values::Error ) { }

        explicit Length( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Length(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Length::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LENGTH, HIGH******************

    // Length from 0 to 640 metres with 10 mm (1 cm) resolution
    class LengthHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64000u };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LengthHigh myLengthHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LengthHigh FromConstant( T value )
        {
            return LengthHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr LengthHigh() : _value( LengthHigh::Values::Error ) { }

        explicit LengthHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LengthHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case LengthHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LENGTH, LOW******************

    // Length from 0 to 6.4 metres with 0.1 mm (100 um) resolution
    class LengthLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64000u };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LengthLow myLengthLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LengthLow FromConstant( T value )
        {
            return LengthLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr LengthLow() : _value( LengthLow::Values::Error ) { }

        explicit LengthLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LengthLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case LengthLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LENGTH, BIPOLAR******************

    // Length from -32 to 32 metres with milli-metre resolution
    class LengthBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32000 };
        static constexpr Values Maximum{ 32000 };
        static constexpr Values NominalMinimum{ -32000 };
        static constexpr Values NominalMaximum{ 32000 };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(LengthBipolar myLengthBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LengthBipolar FromConstant( T value )
        {
            return LengthBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr LengthBipolar() : _value( LengthBipolar::Values::Error ) { }

        explicit LengthBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LengthBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case LengthBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLUME******************

    // Volume from 0 to 65500 cm^3 (0.0655 m^3) with 1 cubic centimeter resolution. This is also the same as milli litre (ml)
    class Volume
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " cm^3";
        static constexpr auto& Units = u8" cm^3";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Volume myVolume);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Volume FromConstant( T value )
        {
            return Volume{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Volume() : _value( Volume::Values::Error ) { }

        explicit Volume( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Volume(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Volume::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************UNITY SCALAR******************

    // Unity Scalar from 0 to 1 with 20 micro resolution.
    class UnityScalar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 50000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 50000u };

        static constexpr auto Span = 50000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50000u;
        static constexpr auto ScaleMul = 50000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(UnityScalar myUnityScalar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnityScalar FromConstant( T value )
        {
            return UnityScalar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr UnityScalar() : _value( UnityScalar::Values::Error ) { }

        explicit UnityScalar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnityScalar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnityScalar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************UNITY SCALAR, SHORTISH******************

    // Unity Scalar from 0 to 1 with 250 micro resolution.
    class UnityScalarShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            NotFitted = 4095,
            // 0xffe
            Error = 4094,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4000u };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4000u;
        static constexpr auto ScaleMul = 4000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(UnityScalarShortish myUnityScalarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnityScalarShortish FromConstant( T value )
        {
            return UnityScalarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr UnityScalarShortish() : _value( UnityScalarShortish::Values::Error ) { }

        explicit UnityScalarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnityScalarShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnityScalarShortish::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************UNITY SCALAR, BIPOLAR, LONG******************

    // Unity Scalar from -1 to 1 with 500 pico resolution.
    class UnityScalarBipolarLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
        };

        static constexpr Values Minimum{ -2000000000 };
        static constexpr Values Maximum{ 2000000000 };
        static constexpr Values NominalMinimum{ -2000000000 };
        static constexpr Values NominalMaximum{ 2000000000 };

        static constexpr auto Span = 4000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 2000000000;
        static constexpr auto ScaleMul = 2000000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(UnityScalarBipolarLong myUnityScalarBipolarLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnityScalarBipolarLong FromConstant( T value )
        {
            return UnityScalarBipolarLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr UnityScalarBipolarLong() : _value( UnityScalarBipolarLong::Values::Error ) { }

        explicit UnityScalarBipolarLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnityScalarBipolarLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnityScalarBipolarLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VELOCITY******************

    // Velocity from 0 to 65.500 m/s with 0.001 m/s resolution.
    class Velocity
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m/s";
        static constexpr auto& Units = u8" m/s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Velocity myVelocity);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Velocity FromConstant( T value )
        {
            return Velocity{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Velocity() : _value( Velocity::Values::Error ) { }

        explicit Velocity( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Velocity(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Velocity::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VELOCITY, BIPOLAR******************

    // Velocity from -65.50m/s to 65.50 m/s with 0.002 m/s resolution.
    class VelocityBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m/s";
        static constexpr auto& Units = u8" m/s";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 500;
        static constexpr auto ScaleMul = 500;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(VelocityBipolar myVelocityBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VelocityBipolar FromConstant( T value )
        {
            return VelocityBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VelocityBipolar() : _value( VelocityBipolar::Values::Error ) { }

        explicit VelocityBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VelocityBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VelocityBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGULAR VELOCITY, COARSE******************

    // Velocity from 0 rad/s to +6.55 rad/s (~375 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution.
    class AngularVelocityCoarse
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " rad/s";
        static constexpr auto& Units = u8" rad/s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngularVelocityCoarse myAngularVelocityCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngularVelocityCoarse FromConstant( T value )
        {
            return AngularVelocityCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngularVelocityCoarse() : _value( AngularVelocityCoarse::Values::Error ) { }

        explicit AngularVelocityCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngularVelocityCoarse(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngularVelocityCoarse::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGULAR VELOCITY******************

    // Velocity from 0 rad/s to +3.275 rad/s (~188 deg/s) with 0.00005 rad/s (~0.003 deg/s) resolution.
    class AngularVelocity
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " rad/s";
        static constexpr auto& Units = u8" rad/s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20000u;
        static constexpr auto ScaleMul = 20000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AngularVelocity myAngularVelocity);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngularVelocity FromConstant( T value )
        {
            return AngularVelocity{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngularVelocity() : _value( AngularVelocity::Values::Error ) { }

        explicit AngularVelocity( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngularVelocity(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngularVelocity::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ANGULAR VELOCITY, BIPOLAR******************

    // Velocity from -3.275 rad/s to +3.275 rad/s (~188 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution.
    class AngularVelocityBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " rad/s";
        static constexpr auto& Units = u8" rad/s";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000;
        static constexpr auto ScaleMul = 10000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngularVelocityBipolar myAngularVelocityBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngularVelocityBipolar FromConstant( T value )
        {
            return AngularVelocityBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngularVelocityBipolar() : _value( AngularVelocityBipolar::Values::Error ) { }

        explicit AngularVelocityBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngularVelocityBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngularVelocityBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ACCELERATION, BIPOLAR******************

    // Acceleration from -65.50m/s2 to 65.50 m/s2 with 0.002 m/s2 resolution.
    class AccelerationBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m/s2";
        static constexpr auto& Units = u8" m/s2";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 500;
        static constexpr auto ScaleMul = 500;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AccelerationBipolar myAccelerationBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AccelerationBipolar FromConstant( T value )
        {
            return AccelerationBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AccelerationBipolar() : _value( AccelerationBipolar::Values::Error ) { }

        explicit AccelerationBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AccelerationBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AccelerationBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DISTANCE, VERY LOW, BIPOLAR******************

    // Distance from -320.00 to 320.00 m with 0.01 m resolution.
    class DistanceVeryLowBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32000 };
        static constexpr Values Maximum{ 32000 };
        static constexpr Values NominalMinimum{ -32000 };
        static constexpr Values NominalMaximum{ 32000 };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(DistanceVeryLowBipolar myDistanceVeryLowBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceVeryLowBipolar FromConstant( T value )
        {
            return DistanceVeryLowBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DistanceVeryLowBipolar() : _value( DistanceVeryLowBipolar::Values::Error ) { }

        explicit DistanceVeryLowBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DistanceVeryLowBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DistanceVeryLowBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DISTANCE, LOW, BIPOLAR******************

    // Distance from -3200.0 to 3200.0 m with 0.1 m resolution.
    class DistanceLowBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32000 };
        static constexpr Values Maximum{ 32000 };
        static constexpr Values NominalMinimum{ -32000 };
        static constexpr Values NominalMaximum{ 32000 };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(DistanceLowBipolar myDistanceLowBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceLowBipolar FromConstant( T value )
        {
            return DistanceLowBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DistanceLowBipolar() : _value( DistanceLowBipolar::Values::Error ) { }

        explicit DistanceLowBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DistanceLowBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DistanceLowBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DISTANCE, SUPER HIGH, BIPOLAR, LONG******************

    // Distance from -214748300.0 to 214748300.0 m with 0.1 m resolution.
    class DistanceSuperHighBipolarLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
        };

        static constexpr Values Minimum{ -2147483000 };
        static constexpr Values Maximum{ 2147483000 };
        static constexpr Values NominalMinimum{ -2147483000 };
        static constexpr Values NominalMaximum{ 2147483000 };

        static constexpr auto Span = 4294966000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(DistanceSuperHighBipolarLong myDistanceSuperHighBipolarLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceSuperHighBipolarLong FromConstant( T value )
        {
            return DistanceSuperHighBipolarLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DistanceSuperHighBipolarLong() : _value( DistanceSuperHighBipolarLong::Values::Error ) { }

        explicit DistanceSuperHighBipolarLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DistanceSuperHighBipolarLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DistanceSuperHighBipolarLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************THRUST, LONG******************

    // Thrust from 0 to 4,200,000 N with 1 mN resolution.
    class ThrustLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " N";
        static constexpr auto& Units = u8" N";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4200000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4200000000u };

        static constexpr auto Span = 4200000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ThrustLong myThrustLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ThrustLong FromConstant( T value )
        {
            return ThrustLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ThrustLong() : _value( ThrustLong::Values::Error ) { }

        explicit ThrustLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ThrustLong(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ThrustLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************THRUST, TREMENDOUSLY HIGH, LONGER******************

    // Thrust from 0 to 280,000,000,000 N with 1 mN resolution.
    class ThrustTremendouslyHighLonger
    {
    public:
        static constexpr uint8_t Width = 48;
        static constexpr auto& UnitsASCII = " N";
        static constexpr auto& Units = u8" N";

        using BaseT = uint64_t;
        enum Values : BaseT
        {
            // 0xffffffffffff
            NotFitted = 281474976710655,
            // 0xfffffffffffe
            Error = 281474976710654,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 280000000000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 280000000000000u };

        static constexpr auto Span = 280000000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ThrustTremendouslyHighLonger myThrustTremendouslyHighLonger);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ThrustTremendouslyHighLonger FromConstant( T value )
        {
            return ThrustTremendouslyHighLonger{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ThrustTremendouslyHighLonger() : _value( ThrustTremendouslyHighLonger::Values::Error ) { }

        explicit ThrustTremendouslyHighLonger( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ThrustTremendouslyHighLonger( BaseT value ) : _value( value ) { }
        constexpr ThrustTremendouslyHighLonger( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ThrustTremendouslyHighLonger operator+( const ThrustTremendouslyHighLonger& other ) const
        {
            return ThrustTremendouslyHighLonger( _value + other._value );
        }

        ThrustTremendouslyHighLonger operator-( const ThrustTremendouslyHighLonger& other ) const
        {
            return ThrustTremendouslyHighLonger( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint64_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ThrustTremendouslyHighLonger::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DENSITY******************

    // Density from 0 to 6550.0 kg/m^3 with 0.1 kg/m^3 resolution.
    class Density
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kg/m^3";
        static constexpr auto& Units = u8" kg/m^3";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Density myDensity);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Density FromConstant( T value )
        {
            return Density{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Density() : _value( Density::Values::Error ) { }

        explicit Density( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Density(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Density::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLUME FLOW RATE******************

    // Volume Flow Rate from 0 to 655 l/min with 0.01 l/min ( or 10 ml/min ) resolution
    class VolumeFlowRate
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " l/min";
        static constexpr auto& Units = u8" l/min";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VolumeFlowRate myVolumeFlowRate);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VolumeFlowRate FromConstant( T value )
        {
            return VolumeFlowRate{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VolumeFlowRate() : _value( VolumeFlowRate::Values::Error ) { }

        explicit VolumeFlowRate( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VolumeFlowRate(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VolumeFlowRate::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************POWER, ULTRA HIGH******************

    // Power from 0 to 65500000 Watts (65.5 MW) with 1000 W (1 kW) resolution.
    class PowerUltraHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1000u;

        static const char* ToString(PowerUltraHigh myPowerUltraHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerUltraHigh FromConstant( T value )
        {
            return PowerUltraHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PowerUltraHigh() : _value( PowerUltraHigh::Values::Error ) { }

        explicit PowerUltraHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerUltraHigh( BaseT value ) : _value( value ) { }
        constexpr PowerUltraHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerUltraHigh operator+( const PowerUltraHigh& other ) const
        {
            return PowerUltraHigh( _value + other._value );
        }

        PowerUltraHigh operator-( const PowerUltraHigh& other ) const
        {
            return PowerUltraHigh( _value - other._value );
        }

        // Pre-increment
        PowerUltraHigh& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerUltraHigh operator++(int)
        {
            PowerUltraHigh original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerUltraHigh& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerUltraHigh operator--(int)
        {
            PowerUltraHigh original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PowerUltraHigh::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************POWER, ULTRA HIGH, BIPOLAR******************

    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    class PowerUltraHighBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1000;

        static const char* ToString(PowerUltraHighBipolar myPowerUltraHighBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerUltraHighBipolar FromConstant( T value )
        {
            return PowerUltraHighBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PowerUltraHighBipolar() : _value( PowerUltraHighBipolar::Values::Error ) { }

        explicit PowerUltraHighBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerUltraHighBipolar( BaseT value ) : _value( value ) { }
        constexpr PowerUltraHighBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerUltraHighBipolar operator+( const PowerUltraHighBipolar& other ) const
        {
            return PowerUltraHighBipolar( _value + other._value );
        }

        PowerUltraHighBipolar operator-( const PowerUltraHighBipolar& other ) const
        {
            return PowerUltraHighBipolar( _value - other._value );
        }

        // Pre-increment
        PowerUltraHighBipolar& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerUltraHighBipolar operator++(int)
        {
            PowerUltraHighBipolar original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerUltraHighBipolar& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerUltraHighBipolar operator--(int)
        {
            PowerUltraHighBipolar original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PowerUltraHighBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************POWER, TREMENDOUSLY HIGH, LONG******************

    // Power from 0 to 42,000,000,000.00 Watts (42 TW) with 10 W (0.01 kW) resolution.
    // An HJ212 has an impeller rating of 1.86 kW.
    // An HT1000 has an impeller rating of 10.5 MW
    class PowerTremendouslyHighLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4200000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4200000000u };

        static constexpr auto Span = 4200000000u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(PowerTremendouslyHighLong myPowerTremendouslyHighLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerTremendouslyHighLong FromConstant( T value )
        {
            return PowerTremendouslyHighLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PowerTremendouslyHighLong() : _value( PowerTremendouslyHighLong::Values::Error ) { }

        explicit PowerTremendouslyHighLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerTremendouslyHighLong( BaseT value ) : _value( value ) { }
        constexpr PowerTremendouslyHighLong( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerTremendouslyHighLong operator+( const PowerTremendouslyHighLong& other ) const
        {
            return PowerTremendouslyHighLong( _value + other._value );
        }

        PowerTremendouslyHighLong operator-( const PowerTremendouslyHighLong& other ) const
        {
            return PowerTremendouslyHighLong( _value - other._value );
        }

        // Pre-increment
        PowerTremendouslyHighLong& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerTremendouslyHighLong operator++(int)
        {
            PowerTremendouslyHighLong original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerTremendouslyHighLong& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerTremendouslyHighLong operator--(int)
        {
            PowerTremendouslyHighLong original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PowerTremendouslyHighLong::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************COUNT, SHORTER******************

    class CountShorter
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x3f
            NotFitted = 63,
            // 0x3e
            Error = 62,
            // 0x3d
            Unknown = 61,
            // 0x38
            OutOfRangeHigh = 56,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 55u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 55u };

        static constexpr auto Span = 55u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CountShorter myCountShorter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CountShorter FromConstant( T value )
        {
            return CountShorter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CountShorter() : _value( CountShorter::Values::Error ) { }

        explicit CountShorter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CountShorter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CountShorter::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SEQUENCE NUMBER, SHORTER******************

    // Sequence number that goes 0,1, .. 13,14,0,1, ..
    // 15 (0x0F) represents no sequence number
    class SequenceNumberShorter
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf
            None = 15,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 14u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SequenceNumberShorter mySequenceNumberShorter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SequenceNumberShorter FromConstant( T value )
        {
            return SequenceNumberShorter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr SequenceNumberShorter() : _value( SequenceNumberShorter::Values::None ) { }

        explicit SequenceNumberShorter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SequenceNumberShorter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SequenceNumberShorter::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DISPLACEMENT, LOW******************

    // Displacement from 0 to 6550.0 t with 0.1 t resolution.
    class DisplacementLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " t";
        static constexpr auto& Units = u8" t";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DisplacementLow myDisplacementLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DisplacementLow FromConstant( T value )
        {
            return DisplacementLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DisplacementLow() : _value( DisplacementLow::Values::Error ) { }

        explicit DisplacementLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DisplacementLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DisplacementLow::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PATCH NUMBER, SHORT******************

    class PatchNumberShort
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xe: The Patch Number is valid, but a greater number than this type allows.
            OutOfRange = 14,
            // 0xf
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 13u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 13u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PatchNumberShort myPatchNumberShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PatchNumberShort FromConstant( T value )
        {
            return PatchNumberShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr PatchNumberShort() : _value( PatchNumberShort::Values::NotFitted ) { }

        explicit PatchNumberShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PatchNumberShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PatchNumberShort::OutOfRange:
                case PatchNumberShort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PATCH NUMBER******************

    class PatchNumber
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PatchNumber myPatchNumber);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PatchNumber FromConstant( T value )
        {
            return PatchNumber{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr PatchNumber() : _value( PatchNumber::Values::NotFitted ) { }

        explicit PatchNumber( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PatchNumber(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PatchNumber::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************UNIX TIME******************

    // Point in time expressed as number of seconds since 00:00:00 Thursday, 1 January 1970,
    // Coordinated Universal Time (UTC), minus leap seconds. Also known as POSIX Time or
    // Unix Epoch time. This type can represent points in time between 1/1/1970 00:00:00 and
    // 07/02/2106 06:28:13.
    class UnixTime
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967293u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967293u };

        static constexpr auto Span = 4294967293u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(UnixTime myUnixTime);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnixTime FromConstant( T value )
        {
            return UnixTime{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr UnixTime() : _value( UnixTime::Values::Error ) { }

        explicit UnixTime( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnixTime(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnixTime::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CENTI-SECONDS******************

    // Hundredths of a second. This type is not a time-interval because this one is restricted
    // to represent a proper fraction of a second, rather than any arbitrary time interval.
    class CentiSeconds
    {
    public:
        static constexpr uint8_t Width = 7;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 99u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 99u };

        static constexpr auto Span = 99u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CentiSeconds myCentiSeconds);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CentiSeconds FromConstant( T value )
        {
            return CentiSeconds{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CentiSeconds() : _value( CentiSeconds::Values::Error ) { }

        explicit CentiSeconds( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CentiSeconds(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CentiSeconds::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME SOURCE ORDER******************

    // Relative Order of the Time Sources. The LOWER the number, the HIGHER the Order.
    class TimeSourceOrder
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Highest = 0,
            // 0x1
            HighestGPS,
            // 0x4
            LowestGPS = 4,
            // 0x5
            HighestExternal,
            // 0x8
            LowestExternal = 8,
            // 0x9
            SupportTool,
            // 0xa: Time Sources of this Order and below can synchronise to other Time Sources - they are 'Sync-able'. Time Sources above this Order only synchronise to External Sources (GPS, PC, etc).
            HighestLocal,
            // 0x1f
            LowestLocal = 31,
            // 0x3e: Time Sources of the Lowest Order can never become Time Sources for the rest of the System.
            Lowest = 62,
            // 0x3f
            None,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62u };

        static constexpr auto Span = 62u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeSourceOrder myTimeSourceOrder);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeSourceOrder FromConstant( T value )
        {
            return TimeSourceOrder{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr TimeSourceOrder() : _value( TimeSourceOrder::Values::None ) { }

        explicit TimeSourceOrder( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeSourceOrder(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeSourceOrder::Highest:
                case TimeSourceOrder::HighestGPS:
                case TimeSourceOrder::LowestGPS:
                case TimeSourceOrder::HighestExternal:
                case TimeSourceOrder::LowestExternal:
                case TimeSourceOrder::SupportTool:
                case TimeSourceOrder::HighestLocal:
                case TimeSourceOrder::LowestLocal:
                case TimeSourceOrder::Lowest:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ENERGY******************

    // Energy from 0 to 6500 kWh with 0.1 kWh resolution.
    class Energy
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65000u };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Energy myEnergy);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Energy FromConstant( T value )
        {
            return Energy{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Energy() : _value( Energy::Values::Error ) { }

        explicit Energy( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Energy(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Energy::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FILE ID******************

    // Non-volatile file-system file names. This is the base type that all specific
    // systems should emulate to define their specific files.
    class FileID
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x0
            None = 0,
            // 0xffffffff
            Last = 4294967295,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4294967294u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4294967294u };

        static constexpr auto Span = 4294967293u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FileID myFileID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FileID FromConstant( T value )
        {
            return FileID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr FileID() : _value( FileID::Values::None ) { }

        explicit FileID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FileID(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FileID::None:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************INTERNET PORT******************

    // A port number is a 16-bit unsigned integer, thus ranging from 0 to 65535.
    // For TCP, port number 0 is reserved and cannot be used, while for UDP,
    // the source port is optional and a value of zero means no port.
    // Note that this is a 17 bit type only to encode special HJ Not Fitted/Error values.
    // Therefore IF (and ONLY IF) it Is In Range it can be safely cast to a uint16_t.
    class InternetPort
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x1ffff
            NotFitted = 131071,
            // 0x1fffe
            Error = 131070,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65535u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65535u };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(InternetPort myInternetPort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr InternetPort FromConstant( T value )
        {
            return InternetPort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr InternetPort() : _value( InternetPort::Values::Error ) { }

        explicit InternetPort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr InternetPort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case InternetPort::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************HOLDING REGISTER ADDRESS******************

    // A 16 bit unsigned integer representing a MODBUS address, slightly truncated to allow for a NotFitted value.
    // No Error value is supplied.
    class HoldingRegisterAddress
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(HoldingRegisterAddress myHoldingRegisterAddress);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr HoldingRegisterAddress FromConstant( T value )
        {
            return HoldingRegisterAddress{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr HoldingRegisterAddress() : _value( HoldingRegisterAddress::Values::NotFitted ) { }

        explicit HoldingRegisterAddress( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit HoldingRegisterAddress( BaseT value ) : _value( value ) { }
        constexpr HoldingRegisterAddress( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        HoldingRegisterAddress operator+( const HoldingRegisterAddress& other ) const
        {
            return HoldingRegisterAddress( _value + other._value );
        }

        HoldingRegisterAddress operator-( const HoldingRegisterAddress& other ) const
        {
            return HoldingRegisterAddress( _value - other._value );
        }

        // Pre-increment
        HoldingRegisterAddress& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        HoldingRegisterAddress operator++(int)
        {
            HoldingRegisterAddress original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        HoldingRegisterAddress& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        HoldingRegisterAddress operator--(int)
        {
            HoldingRegisterAddress original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case HoldingRegisterAddress::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************EXTERNAL ELECTRICAL SYSTEM FUNCTION INDEX******************

    // Global index for an external electrical system function
    class ExternalElectricalSystemFunctionIndex
    {
    public:
        static constexpr uint8_t Width = 10;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3ff
            NotFitted = 1023,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 1022u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 1022u };

        static constexpr auto Span = 1022u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ExternalElectricalSystemFunctionIndex myExternalElectricalSystemFunctionIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ExternalElectricalSystemFunctionIndex FromConstant( T value )
        {
            return ExternalElectricalSystemFunctionIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr ExternalElectricalSystemFunctionIndex() : _value( ExternalElectricalSystemFunctionIndex::Values::NotFitted ) { }

        explicit ExternalElectricalSystemFunctionIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ExternalElectricalSystemFunctionIndex( BaseT value ) : _value( value ) { }
        constexpr ExternalElectricalSystemFunctionIndex( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ExternalElectricalSystemFunctionIndex operator+( const ExternalElectricalSystemFunctionIndex& other ) const
        {
            return ExternalElectricalSystemFunctionIndex( _value + other._value );
        }

        ExternalElectricalSystemFunctionIndex operator-( const ExternalElectricalSystemFunctionIndex& other ) const
        {
            return ExternalElectricalSystemFunctionIndex( _value - other._value );
        }

        // Pre-increment
        ExternalElectricalSystemFunctionIndex& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ExternalElectricalSystemFunctionIndex operator++(int)
        {
            ExternalElectricalSystemFunctionIndex original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ExternalElectricalSystemFunctionIndex& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ExternalElectricalSystemFunctionIndex operator--(int)
        {
            ExternalElectricalSystemFunctionIndex original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ExternalElectricalSystemFunctionIndex::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************EXTERNAL ELECTRICAL SYSTEM FUNCTION SUB-SECTION******************

    // Index for a sub-section of an external electrical system function
    class ExternalElectricalSystemFunctionSubSection
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xc
            NotFitted = 12,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 7u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 7u };

        static constexpr auto Span = 7u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ExternalElectricalSystemFunctionSubSection myExternalElectricalSystemFunctionSubSection);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ExternalElectricalSystemFunctionSubSection FromConstant( T value )
        {
            return ExternalElectricalSystemFunctionSubSection{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr ExternalElectricalSystemFunctionSubSection() : _value( ExternalElectricalSystemFunctionSubSection::Values::NotFitted ) { }

        explicit ExternalElectricalSystemFunctionSubSection( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ExternalElectricalSystemFunctionSubSection( BaseT value ) : _value( value ) { }
        constexpr ExternalElectricalSystemFunctionSubSection( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ExternalElectricalSystemFunctionSubSection operator+( const ExternalElectricalSystemFunctionSubSection& other ) const
        {
            return ExternalElectricalSystemFunctionSubSection( _value + other._value );
        }

        ExternalElectricalSystemFunctionSubSection operator-( const ExternalElectricalSystemFunctionSubSection& other ) const
        {
            return ExternalElectricalSystemFunctionSubSection( _value - other._value );
        }

        // Pre-increment
        ExternalElectricalSystemFunctionSubSection& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ExternalElectricalSystemFunctionSubSection operator++(int)
        {
            ExternalElectricalSystemFunctionSubSection original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ExternalElectricalSystemFunctionSubSection& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ExternalElectricalSystemFunctionSubSection operator--(int)
        {
            ExternalElectricalSystemFunctionSubSection original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ExternalElectricalSystemFunctionSubSection::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************STRING GROUP ID******************

    // A "String Group" consists of one or more battery strings connected in parallel. Typically a String Group
    // would connect to the DC-Bus via a DC-DC Converter.
    class StringGroupID
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x3f
            NotFitted = 63,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62u };

        static constexpr auto Span = 62u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(StringGroupID myStringGroupID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr StringGroupID FromConstant( T value )
        {
            return StringGroupID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr StringGroupID() : _value( StringGroupID::Values::NotFitted ) { }

        explicit StringGroupID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit StringGroupID( BaseT value ) : _value( value ) { }
        constexpr StringGroupID( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        StringGroupID operator+( const StringGroupID& other ) const
        {
            return StringGroupID( _value + other._value );
        }

        StringGroupID operator-( const StringGroupID& other ) const
        {
            return StringGroupID( _value - other._value );
        }

        // Pre-increment
        StringGroupID& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        StringGroupID operator++(int)
        {
            StringGroupID original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        StringGroupID& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        StringGroupID operator--(int)
        {
            StringGroupID original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case StringGroupID::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************IPV4 SUBNET PREFIX******************

    // A 32-bit IPv4 Address is divided into a network prefix and a host identifier.
    // This type represents the number of bits used for the network prefix, which can range from 0 to 32.
    // The remainder are used for the host identifier. Common values are multiples of 8.
    // An IPv4 Address subnet mask based on this prefix can be created via HJTypes::Convert::ToSubnetMask.
    class IPv4SubnetPrefix
    {
    public:
        static constexpr uint8_t Width = 6;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: 0.0.0.0
            _0 = 0,
            // 0x1: 128.0.0.0
            _1,
            // 0x2: 192.0.0.0
            _2,
            // 0x3: 224.0.0.0
            _3,
            // 0x4: 240.0.0.0
            _4,
            // 0x5: 248.0.0.0
            _5,
            // 0x6: 252.0.0.0
            _6,
            // 0x7: 254.0.0.0
            _7,
            // 0x8: 255.0.0.0
            _8,
            // 0x9: 255.128.0.0
            _9,
            // 0xa: 255.192.0.0
            _10,
            // 0xb: 255.224.0.0
            _11,
            // 0xc: 255.240.0.0
            _12,
            // 0xd: 255.248.0.0
            _13,
            // 0xe: 255.252.0.0
            _14,
            // 0xf: 255.254.0.0
            _15,
            // 0x10: 255.255.0.0
            _16,
            // 0x11: 255.255.128.0
            _17,
            // 0x12: 255.255.192.0
            _18,
            // 0x13: 255.255.224.0
            _19,
            // 0x14: 255.255.240.0
            _20,
            // 0x15: 255.255.248.0
            _21,
            // 0x16: 255.255.252.0
            _22,
            // 0x17: 255.255.254.0
            _23,
            // 0x18: 255.255.255.0
            _24,
            // 0x19: 255.255.255.128
            _25,
            // 0x1a: 255.255.255.192
            _26,
            // 0x1b: 255.255.255.224
            _27,
            // 0x1c: 255.255.255.240
            _28,
            // 0x1d: 255.255.255.248
            _29,
            // 0x1e: 255.255.255.252
            _30,
            // 0x1f: 255.255.255.254
            _31,
            // 0x20: 255.255.255.255
            _32,
            // 0x3f
            NotFitted = 63,
            // 0x3e
            Error = 62,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32u };

        static constexpr auto Span = 32u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(IPv4SubnetPrefix myIPv4SubnetPrefix);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr IPv4SubnetPrefix FromConstant( T value )
        {
            return IPv4SubnetPrefix{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr IPv4SubnetPrefix() : _value( IPv4SubnetPrefix::Values::Error ) { }

        explicit IPv4SubnetPrefix( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit IPv4SubnetPrefix( BaseT value ) : _value( value ) { }
        constexpr IPv4SubnetPrefix( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        IPv4SubnetPrefix operator+( const IPv4SubnetPrefix& other ) const
        {
            return IPv4SubnetPrefix( _value + other._value );
        }

        IPv4SubnetPrefix operator-( const IPv4SubnetPrefix& other ) const
        {
            return IPv4SubnetPrefix( _value - other._value );
        }

        // Pre-increment
        IPv4SubnetPrefix& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        IPv4SubnetPrefix operator++(int)
        {
            IPv4SubnetPrefix original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        IPv4SubnetPrefix& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        IPv4SubnetPrefix operator--(int)
        {
            IPv4SubnetPrefix original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case IPv4SubnetPrefix::_0:
                case IPv4SubnetPrefix::_1:
                case IPv4SubnetPrefix::_2:
                case IPv4SubnetPrefix::_3:
                case IPv4SubnetPrefix::_4:
                case IPv4SubnetPrefix::_5:
                case IPv4SubnetPrefix::_6:
                case IPv4SubnetPrefix::_7:
                case IPv4SubnetPrefix::_8:
                case IPv4SubnetPrefix::_9:
                case IPv4SubnetPrefix::_10:
                case IPv4SubnetPrefix::_11:
                case IPv4SubnetPrefix::_12:
                case IPv4SubnetPrefix::_13:
                case IPv4SubnetPrefix::_14:
                case IPv4SubnetPrefix::_15:
                case IPv4SubnetPrefix::_16:
                case IPv4SubnetPrefix::_17:
                case IPv4SubnetPrefix::_18:
                case IPv4SubnetPrefix::_19:
                case IPv4SubnetPrefix::_20:
                case IPv4SubnetPrefix::_21:
                case IPv4SubnetPrefix::_22:
                case IPv4SubnetPrefix::_23:
                case IPv4SubnetPrefix::_24:
                case IPv4SubnetPrefix::_25:
                case IPv4SubnetPrefix::_26:
                case IPv4SubnetPrefix::_27:
                case IPv4SubnetPrefix::_28:
                case IPv4SubnetPrefix::_29:
                case IPv4SubnetPrefix::_30:
                case IPv4SubnetPrefix::_31:
                case IPv4SubnetPrefix::_32:
                case IPv4SubnetPrefix::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline HJTypes::BootMessageID Default<HJTypes::BootMessageID>()
    {
        return HJTypes::BootMessageID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::BootMessageID>()
    {
        return HJTypes::BootMessageIDWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::BootMessageID value )
    {
        switch ( value )
        {
        case HJTypes::BootMessageID::DEPRECATEDCommandFindNodes:
        case HJTypes::BootMessageID::DEPRECATEDResponseNode:
        case HJTypes::BootMessageID::CommandSelect:
        case HJTypes::BootMessageID::ResponseSelected:
        case HJTypes::BootMessageID::CommandStartWrite:
        case HJTypes::BootMessageID::ResponseStarted:
        case HJTypes::BootMessageID::CommandWrite:
        case HJTypes::BootMessageID::ResponseWrittenUNUSED:
        case HJTypes::BootMessageID::CommandGetCRC:
        case HJTypes::BootMessageID::ResponseCRC:
        case HJTypes::BootMessageID::CommandGo:
        case HJTypes::BootMessageID::ResponseDone:
        case HJTypes::BootMessageID::CommandExit:
        case HJTypes::BootMessageID::ResponseExiting:
        case HJTypes::BootMessageID::CommandDeselect:
        case HJTypes::BootMessageID::ResponseDeselected:
        case HJTypes::BootMessageID::CommandPingBoot:
        case HJTypes::BootMessageID::ResponseBootPong:
        case HJTypes::BootMessageID::CommandGetBootStatus:
        case HJTypes::BootMessageID::ResponseBootStatus:
        case HJTypes::BootMessageID::CommandFindNodes:
        case HJTypes::BootMessageID::ResponseNodeFound:
        case HJTypes::BootMessageID::CommandGetPackageVersion:
        case HJTypes::BootMessageID::ResponsePackageVersion:
        case HJTypes::BootMessageID::CommandGetAppVersion:
        case HJTypes::BootMessageID::ResponseAppVersion:
        case HJTypes::BootMessageID::CommandGetBootVersion:
        case HJTypes::BootMessageID::ResponseBootVersion:
        case HJTypes::BootMessageID::CommandUnlockReset:
        case HJTypes::BootMessageID::ResponseUnlockedUNUSED:
        case HJTypes::BootMessageID::CommandResetProcessor:
        case HJTypes::BootMessageID::ResponseResetUNUSED:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::BootInstructionCode Default<HJTypes::BootInstructionCode>()
    {
        return HJTypes::BootInstructionCode::NoOp;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::BootInstructionCode>()
    {
        return HJTypes::BootInstructionCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::BootInstructionCode value )
    {
        switch ( value )
        {
        case HJTypes::BootInstructionCode::NoOp:
        case HJTypes::BootInstructionCode::WritePin:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::EnvironmentDescriptor Default<HJTypes::EnvironmentDescriptor>()
    {
        return HJTypes::EnvironmentDescriptor::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::EnvironmentDescriptor>()
    {
        return HJTypes::EnvironmentDescriptorWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::EnvironmentDescriptor value )
    {
        switch ( value )
        {
        case HJTypes::EnvironmentDescriptor::E1_F3DiscoveryF303:
        case HJTypes::EnvironmentDescriptor::E2_F4DiscoveryF407:
        case HJTypes::EnvironmentDescriptor::E3_PLEmainF303:
        case HJTypes::EnvironmentDescriptor::E4_PLEmainF303_v1:
        case HJTypes::EnvironmentDescriptor::E5_DMIUmainF405:
        case HJTypes::EnvironmentDescriptor::E6_DMIUmainF405_v1:
        case HJTypes::EnvironmentDescriptor::E7_DMIUsecF303:
        case HJTypes::EnvironmentDescriptor::E8_DMIUsecF303_v1:
        case HJTypes::EnvironmentDescriptor::E9_PLEmainF405:
        case HJTypes::EnvironmentDescriptor::E10_PLEmainF405_v2:
        case HJTypes::EnvironmentDescriptor::E11_PLEethF469:
        case HJTypes::EnvironmentDescriptor::E12_PLEethF469_v2:
        case HJTypes::EnvironmentDescriptor::E13_ESCUmainF303:
        case HJTypes::EnvironmentDescriptor::E14_ESCUethF469:
        case HJTypes::EnvironmentDescriptor::E15_ESCUmainF303_v1:
        case HJTypes::EnvironmentDescriptor::E16_ESCUethF469_v1:
        case HJTypes::EnvironmentDescriptor::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AppType Default<HJTypes::AppType>()
    {
        return HJTypes::AppType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AppType>()
    {
        return HJTypes::AppTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AppType value )
    {
        switch ( value )
        {
        case HJTypes::AppType::F3DiscoveryBootloader:
        case HJTypes::AppType::F4DiscoveryBootloader:
        case HJTypes::AppType::PLEmainBootloader:
        case HJTypes::AppType::PLEmainHWV:
        case HJTypes::AppType::PropulsionLineEmulator:
        case HJTypes::AppType::DMIUmainBootloader:
        case HJTypes::AppType::DMIUsecBootloader:
        case HJTypes::AppType::DMIUApplicationFirmware:
        case HJTypes::AppType::PLEethBootloader:
        case HJTypes::AppType::PLEethHWV:
        case HJTypes::AppType::PLEEthernetExtension:
        case HJTypes::AppType::DMIUmainHWV:
        case HJTypes::AppType::DMIUsecHWV:
        case HJTypes::AppType::ESCUControlNode:
        case HJTypes::AppType::ESCUBusGuardianNode:
        case HJTypes::AppType::ESCUmainHWV:
        case HJTypes::AppType::ESCUethHWV:
        case HJTypes::AppType::Experiment:
        case HJTypes::AppType::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::UnitType Default<HJTypes::UnitType>()
    {
        return HJTypes::UnitType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::UnitType>()
    {
        return HJTypes::UnitTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::UnitType value )
    {
        switch ( value )
        {
        case HJTypes::UnitType::PLE:
        case HJTypes::UnitType::DMIU:
        case HJTypes::UnitType::ESCU:
        case HJTypes::UnitType::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::VersionStage Default<HJTypes::VersionStage>()
    {
        return HJTypes::VersionStage{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::VersionStage>()
    {
        return HJTypes::VersionStageWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::VersionStage value )
    {
        switch ( value )
        {
        case HJTypes::VersionStage::Release:
        case HJTypes::VersionStage::ReleaseCandidate:
        case HJTypes::VersionStage::Beta:
        case HJTypes::VersionStage::InDevelopment:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DiagnosticCode Default<HJTypes::DiagnosticCode>()
    {
        return HJTypes::DiagnosticCode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::DiagnosticCode>()
    {
        return HJTypes::DiagnosticCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DiagnosticCode value )
    {
        switch ( value )
        {
        case HJTypes::DiagnosticCode::None:
        case HJTypes::DiagnosticCode::HJFirstSPN:
        case HJTypes::DiagnosticCode::FirstElectricalSystemDiagnosticCode:
        case HJTypes::DiagnosticCode::LastElectricalSystemDiagnosticCode:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::FailureCode Default<HJTypes::FailureCode>()
    {
        return HJTypes::FailureCode::NotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::FailureCode>()
    {
        return HJTypes::FailureCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::FailureCode value )
    {
        switch ( value )
        {
        case HJTypes::FailureCode::NoFailure:
        case HJTypes::FailureCode::Failure:
        case HJTypes::FailureCode::AboveHighThresholdFailure:
        case HJTypes::FailureCode::BelowLowThresholdFailure:
        case HJTypes::FailureCode::LostFunctionalityFailure:
        case HJTypes::FailureCode::LostRedundancyFailure:
        case HJTypes::FailureCode::NeverRedundantFailure:
        case HJTypes::FailureCode::NeverFunctionalFailure:
        case HJTypes::FailureCode::NotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DirectoryID Default<HJTypes::DirectoryID>()
    {
        return HJTypes::DirectoryID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::DirectoryID>()
    {
        return HJTypes::DirectoryIDWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DirectoryID value )
    {
        switch ( value )
        {
        case HJTypes::DirectoryID::Root:
        case HJTypes::DirectoryID::Last:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ResetType Default<HJTypes::ResetType>()
    {
        return HJTypes::ResetType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ResetType>()
    {
        return HJTypes::ResetTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ResetType value )
    {
        switch ( value )
        {
        case HJTypes::ResetType::Unknown:
        case HJTypes::ResetType::Normal:
        case HJTypes::ResetType::Watchdog:
        case HJTypes::ResetType::Brownout:
        case HJTypes::ResetType::SoftwareReset:
        case HJTypes::ResetType::LowPowerManagement:
        case HJTypes::ResetType::ResetPin:
        case HJTypes::ResetType::OverTemperature:
        case HJTypes::ResetType::ToBoot:
        case HJTypes::ResetType::HardFault:
        case HJTypes::ResetType::MemManageFault:
        case HJTypes::ResetType::BusFault:
        case HJTypes::ResetType::UsageFault:
        case HJTypes::ResetType::SoftwareInterrupt:
        case HJTypes::ResetType::NonMaskableInterrupt:
        case HJTypes::ResetType::ProgramAbort:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ProductFamily Default<HJTypes::ProductFamily>()
    {
        return HJTypes::ProductFamily::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ProductFamily>()
    {
        return HJTypes::ProductFamilyWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ProductFamily value )
    {
        switch ( value )
        {
        case HJTypes::ProductFamily::blueArrow:
        case HJTypes::ProductFamily::bA2:
        case HJTypes::ProductFamily::AVX3:
        case HJTypes::ProductFamily::HJGeneric:
        case HJTypes::ProductFamily::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::uPType Default<HJTypes::uPType>()
    {
        return HJTypes::uPType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::uPType>()
    {
        return HJTypes::uPTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::uPType value )
    {
        switch ( value )
        {
        case HJTypes::uPType::STM32F10x:
        case HJTypes::uPType::STM32F2xx:
        case HJTypes::uPType::OMAP3:
        case HJTypes::uPType::imx6:
        case HJTypes::uPType::STM32F3xx:
        case HJTypes::uPType::STM32F4xx:
        case HJTypes::uPType::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::LabelType Default<HJTypes::LabelType>()
    {
        return HJTypes::LabelType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::LabelType>()
    {
        return HJTypes::LabelTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::LabelType value )
    {
        switch ( value )
        {
        case HJTypes::LabelType::IdentityUnitPartNumber:
        case HJTypes::LabelType::IdentityUnitSerialNumber:
        case HJTypes::LabelType::IdentityUnitRevision:
        case HJTypes::LabelType::IdentitySubAssemblyPartNumber:
        case HJTypes::LabelType::IdentitySubAssemblySerialNumber:
        case HJTypes::LabelType::IdentitySubAssemblyRevision:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::UnitMaturity Default<HJTypes::UnitMaturity>()
    {
        return HJTypes::UnitMaturity::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::UnitMaturity>()
    {
        return HJTypes::UnitMaturityWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::UnitMaturity value )
    {
        switch ( value )
        {
        case HJTypes::UnitMaturity::Virgin:
        case HJTypes::UnitMaturity::ReturnedFromField:
        case HJTypes::UnitMaturity::FieldReady:
        case HJTypes::UnitMaturity::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ButtonState Default<HJTypes::ButtonState>()
    {
        return HJTypes::ButtonState::IsNotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ButtonState>()
    {
        return HJTypes::ButtonStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ButtonState value )
    {
        switch ( value )
        {
        case HJTypes::ButtonState::IsUnknown:
        case HJTypes::ButtonState::IsUp:
        case HJTypes::ButtonState::IsPressed:
        case HJTypes::ButtonState::IsHeld:
        case HJTypes::ButtonState::IsNotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ButtonEvent Default<HJTypes::ButtonEvent>()
    {
        return HJTypes::ButtonEvent::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ButtonEvent>()
    {
        return HJTypes::ButtonEventWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ButtonEvent value )
    {
        switch ( value )
        {
        case HJTypes::ButtonEvent::None:
        case HJTypes::ButtonEvent::Pressed:
        case HJTypes::ButtonEvent::Held:
        case HJTypes::ButtonEvent::Stuck:
        case HJTypes::ButtonEvent::ShortPress:
        case HJTypes::ButtonEvent::LongPress:
        case HJTypes::ButtonEvent::Unstuck:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::LanguageCode Default<HJTypes::LanguageCode>()
    {
        return HJTypes::LanguageCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::LanguageCode>()
    {
        return HJTypes::LanguageCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::LanguageCode value )
    {
        switch ( value )
        {
        case HJTypes::LanguageCode::English:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::VesselImage Default<HJTypes::VesselImage>()
    {
        return HJTypes::VesselImage::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::VesselImage>()
    {
        return HJTypes::VesselImageWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::VesselImage value )
    {
        switch ( value )
        {
        case HJTypes::VesselImage::GenericFlatBow:
        case HJTypes::VesselImage::GenericPointyBow:
        case HJTypes::VesselImage::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::LEDState Default<HJTypes::LEDState>()
    {
        return HJTypes::LEDState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::LEDState>()
    {
        return HJTypes::LEDStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::LEDState value )
    {
        switch ( value )
        {
        case HJTypes::LEDState::Off:
        case HJTypes::LEDState::On:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::SwitchState Default<HJTypes::SwitchState>()
    {
        return HJTypes::SwitchState::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::SwitchState>()
    {
        return HJTypes::SwitchStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::SwitchState value )
    {
        switch ( value )
        {
        case HJTypes::SwitchState::Open:
        case HJTypes::SwitchState::Closed:
        case HJTypes::SwitchState::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::RelayFunction Default<HJTypes::RelayFunction>()
    {
        return HJTypes::RelayFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::RelayFunction>()
    {
        return HJTypes::RelayFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::RelayFunction value )
    {
        switch ( value )
        {
        case HJTypes::RelayFunction::Output24V:
        case HJTypes::RelayFunction::TrimTabPark:
        case HJTypes::RelayFunction::EngineIgnition:
        case HJTypes::RelayFunction::EngineStart:
        case HJTypes::RelayFunction::PropulsionLineFault:
        case HJTypes::RelayFunction::SystemFault:
        case HJTypes::RelayFunction::JetFault:
        case HJTypes::RelayFunction::RunLubricationPump:
        case HJTypes::RelayFunction::LocalControl:
        case HJTypes::RelayFunction::StartInterlock:
        case HJTypes::RelayFunction::IdleSwitch:
        case HJTypes::RelayFunction::HighThrottleSwitch:
        case HJTypes::RelayFunction::BowThrusterEnable:
        case HJTypes::RelayFunction::NotFitted:
        case HJTypes::RelayFunction::BackupOrLocalControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::OutputFunction Default<HJTypes::OutputFunction>()
    {
        return HJTypes::OutputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::OutputFunction>()
    {
        return HJTypes::OutputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::OutputFunction value )
    {
        switch ( value )
        {
        case HJTypes::OutputFunction::AlwaysActive:
        case HJTypes::OutputFunction::TrimTabPark:
        case HJTypes::OutputFunction::EngineIgnition:
        case HJTypes::OutputFunction::EngineStart:
        case HJTypes::OutputFunction::PropulsionLineFault:
        case HJTypes::OutputFunction::SystemFault:
        case HJTypes::OutputFunction::JetFault:
        case HJTypes::OutputFunction::RunLubricationPump:
        case HJTypes::OutputFunction::PropulsionLineInLocalControl:
        case HJTypes::OutputFunction::EngineStartInterlock:
        case HJTypes::OutputFunction::IdleSwitch:
        case HJTypes::OutputFunction::HighThrottleSwitch:
        case HJTypes::OutputFunction::BowThrusterEnable:
        case HJTypes::OutputFunction::DriveGearboxSolenoid:
        case HJTypes::OutputFunction::NeutralGearboxSolenoid:
        case HJTypes::OutputFunction::BackflushGearboxSolenoid:
        case HJTypes::OutputFunction::IncrementThrottle:
        case HJTypes::OutputFunction::DecrementThrottle:
        case HJTypes::OutputFunction::ThrottleSelect:
        case HJTypes::OutputFunction::PropulsionLineInBackupControl:
        case HJTypes::OutputFunction::PropulsionLineInBackupOrLocalControl:
        case HJTypes::OutputFunction::EngineRunning:
        case HJTypes::OutputFunction::AuxiliaryClutchEngage:
        case HJTypes::OutputFunction::AuxiliaryClutchDisengage:
        case HJTypes::OutputFunction::FiFiAvailable:
        case HJTypes::OutputFunction::FiFiActive:
        case HJTypes::OutputFunction::FiFiPumpStationActive:
        case HJTypes::OutputFunction::FiFiPriming:
        case HJTypes::OutputFunction::FFSPumpClutchInterlock:
        case HJTypes::OutputFunction::HighRatioGearbox:
        case HJTypes::OutputFunction::LowRatioGearbox:
        case HJTypes::OutputFunction::HighRatioGearboxFeedbackMirror:
        case HJTypes::OutputFunction::DriveShaftBrake:
        case HJTypes::OutputFunction::FiFiActivated:
        case HJTypes::OutputFunction::FFSPumpClutchAlarm:
        case HJTypes::OutputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::InputFunction Default<HJTypes::InputFunction>()
    {
        return HJTypes::InputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::InputFunction>()
    {
        return HJTypes::InputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::InputFunction value )
    {
        switch ( value )
        {
        case HJTypes::InputFunction::GearboxShiftInhibit1:
        case HJTypes::InputFunction::GearboxShiftInhibit2:
        case HJTypes::InputFunction::DriveGearboxFeedback:
        case HJTypes::InputFunction::NeutralGearboxFeedback:
        case HJTypes::InputFunction::BackflushGearboxFeedback:
        case HJTypes::InputFunction::AuxiliaryClutchFeedback:
        case HJTypes::InputFunction::AuxiliaryClutchEngageInhibit:
        case HJTypes::InputFunction::FFSSystemReady:
        case HJTypes::InputFunction::FFSPumpClutchEngaged:
        case HJTypes::InputFunction::FiFiPumpStationRequest:
        case HJTypes::InputFunction::FiFiRequest:
        case HJTypes::InputFunction::FFSSystemFault:
        case HJTypes::InputFunction::HighRatioGearboxFeedback:
        case HJTypes::InputFunction::ShaftBrakeEngaged:
        case HJTypes::InputFunction::ShaftBrakeFailed:
        case HJTypes::InputFunction::ShaftBrakeInhibit:
        case HJTypes::InputFunction::FFSSystemAllowed:
        case HJTypes::InputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AnalogOutputFunction Default<HJTypes::AnalogOutputFunction>()
    {
        return HJTypes::AnalogOutputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AnalogOutputFunction>()
    {
        return HJTypes::AnalogOutputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AnalogOutputFunction value )
    {
        switch ( value )
        {
        case HJTypes::AnalogOutputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AnalogInputFunction Default<HJTypes::AnalogInputFunction>()
    {
        return HJTypes::AnalogInputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AnalogInputFunction>()
    {
        return HJTypes::AnalogInputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AnalogInputFunction value )
    {
        switch ( value )
        {
        case HJTypes::AnalogInputFunction::PumpStationThrottleDemand:
        case HJTypes::AnalogInputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::Discrete Default<HJTypes::Discrete>()
    {
        return HJTypes::Discrete::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::Discrete>()
    {
        return HJTypes::DiscreteWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::Discrete value )
    {
        switch ( value )
        {
        case HJTypes::Discrete::Off:
        case HJTypes::Discrete::On:
        case HJTypes::Discrete::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ThrottleSurface Default<HJTypes::ThrottleSurface>()
    {
        return HJTypes::ThrottleSurface::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ThrottleSurface>()
    {
        return HJTypes::ThrottleSurfaceWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ThrottleSurface value )
    {
        switch ( value )
        {
        case HJTypes::ThrottleSurface::Primary:
        case HJTypes::ThrottleSurface::Secondary:
        case HJTypes::ThrottleSurface::IncrementDecrement:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ThrottleType Default<HJTypes::ThrottleType>()
    {
        return HJTypes::ThrottleType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ThrottleType>()
    {
        return HJTypes::ThrottleTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ThrottleType value )
    {
        switch ( value )
        {
        case HJTypes::ThrottleType::Unset:
        case HJTypes::ThrottleType::Voltage:
        case HJTypes::ThrottleType::Current:
        case HJTypes::ThrottleType::Frequency:
        case HJTypes::ThrottleType::PWM:
        case HJTypes::ThrottleType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AnalogIOType Default<HJTypes::AnalogIOType>()
    {
        return HJTypes::AnalogIOType::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AnalogIOType>()
    {
        return HJTypes::AnalogIOTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AnalogIOType value )
    {
        switch ( value )
        {
        case HJTypes::AnalogIOType::Voltage:
        case HJTypes::AnalogIOType::Current:
        case HJTypes::AnalogIOType::Frequency:
        case HJTypes::AnalogIOType::PWM:
        case HJTypes::AnalogIOType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::HydraulicPowerDetectionMethod Default<HJTypes::HydraulicPowerDetectionMethod>()
    {
        return HJTypes::HydraulicPowerDetectionMethod::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::HydraulicPowerDetectionMethod>()
    {
        return HJTypes::HydraulicPowerDetectionMethodWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::HydraulicPowerDetectionMethod value )
    {
        switch ( value )
        {
        case HJTypes::HydraulicPowerDetectionMethod::GearboxFeedback:
        case HJTypes::HydraulicPowerDetectionMethod::JetShaftRPMInput:
        case HJTypes::HydraulicPowerDetectionMethod::EngineRunningInput:
        case HJTypes::HydraulicPowerDetectionMethod::EngineRPMInput:
        case HJTypes::HydraulicPowerDetectionMethod::HydraulicPressureInput:
        case HJTypes::HydraulicPowerDetectionMethod::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ThrustDetectionMethod Default<HJTypes::ThrustDetectionMethod>()
    {
        return HJTypes::ThrustDetectionMethod::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ThrustDetectionMethod>()
    {
        return HJTypes::ThrustDetectionMethodWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ThrustDetectionMethod value )
    {
        switch ( value )
        {
        case HJTypes::ThrustDetectionMethod::GearboxFeedback:
        case HJTypes::ThrustDetectionMethod::JetShaftRPMInput:
        case HJTypes::ThrustDetectionMethod::EngineRunningInput:
        case HJTypes::ThrustDetectionMethod::EngineRPMInput:
        case HJTypes::ThrustDetectionMethod::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ExternalProtocolType Default<HJTypes::ExternalProtocolType>()
    {
        return HJTypes::ExternalProtocolType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ExternalProtocolType>()
    {
        return HJTypes::ExternalProtocolTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ExternalProtocolType value )
    {
        switch ( value )
        {
        case HJTypes::ExternalProtocolType::HJXCP:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AutopilotInputType Default<HJTypes::AutopilotInputType>()
    {
        return HJTypes::AutopilotInputType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AutopilotInputType>()
    {
        return HJTypes::AutopilotInputTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AutopilotInputType value )
    {
        switch ( value )
        {
        case HJTypes::AutopilotInputType::BangBang:
        case HJTypes::AutopilotInputType::Analog:
        case HJTypes::AutopilotInputType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DEPRECATEDAutopilotFeedbackType Default<HJTypes::DEPRECATEDAutopilotFeedbackType>()
    {
        return HJTypes::DEPRECATEDAutopilotFeedbackType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::DEPRECATEDAutopilotFeedbackType>()
    {
        return HJTypes::DEPRECATEDAutopilotFeedbackTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DEPRECATEDAutopilotFeedbackType value )
    {
        switch ( value )
        {
        case HJTypes::DEPRECATEDAutopilotFeedbackType::Voltage:
        case HJTypes::DEPRECATEDAutopilotFeedbackType::Frequency:
        case HJTypes::DEPRECATEDAutopilotFeedbackType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AutopilotFeedbackType Default<HJTypes::AutopilotFeedbackType>()
    {
        return HJTypes::AutopilotFeedbackType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AutopilotFeedbackType>()
    {
        return HJTypes::AutopilotFeedbackTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AutopilotFeedbackType value )
    {
        switch ( value )
        {
        case HJTypes::AutopilotFeedbackType::Voltage:
        case HJTypes::AutopilotFeedbackType::Frequency:
        case HJTypes::AutopilotFeedbackType::PWM:
        case HJTypes::AutopilotFeedbackType::Current:
        case HJTypes::AutopilotFeedbackType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AnalogOutputSource Default<HJTypes::AnalogOutputSource>()
    {
        return HJTypes::AnalogOutputSource::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AnalogOutputSource>()
    {
        return HJTypes::AnalogOutputSourceWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AnalogOutputSource value )
    {
        switch ( value )
        {
        case HJTypes::AnalogOutputSource::SteeringFeedback:
        case HJTypes::AnalogOutputSource::RemoteSteeringInput:
        case HJTypes::AnalogOutputSource::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::AutopilotState Default<HJTypes::AutopilotState>()
    {
        return HJTypes::AutopilotState::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::AutopilotState>()
    {
        return HJTypes::AutopilotStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::AutopilotState value )
    {
        switch ( value )
        {
        case HJTypes::AutopilotState::NoRequest:
        case HJTypes::AutopilotState::Engaged:
        case HJTypes::AutopilotState::Disengaged:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GearboxState Default<HJTypes::GearboxState>()
    {
        return HJTypes::GearboxState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GearboxState>()
    {
        return HJTypes::GearboxStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GearboxState value )
    {
        switch ( value )
        {
        case HJTypes::GearboxState::Unknown:
        case HJTypes::GearboxState::Backflush:
        case HJTypes::GearboxState::Neutral:
        case HJTypes::GearboxState::Drive:
        case HJTypes::GearboxState::AutoNeutral:
        case HJTypes::GearboxState::AutoDrive:
        case HJTypes::GearboxState::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GearboxOutputType Default<HJTypes::GearboxOutputType>()
    {
        return HJTypes::GearboxOutputType::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GearboxOutputType>()
    {
        return HJTypes::GearboxOutputTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GearboxOutputType value )
    {
        switch ( value )
        {
        case HJTypes::GearboxOutputType::OneSolenoid:
        case HJTypes::GearboxOutputType::TwoSolenoid:
        case HJTypes::GearboxOutputType::ThreeSolenoid:
        case HJTypes::GearboxOutputType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GearboxFeedbackType Default<HJTypes::GearboxFeedbackType>()
    {
        return HJTypes::GearboxFeedbackType::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GearboxFeedbackType>()
    {
        return HJTypes::GearboxFeedbackTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GearboxFeedbackType value )
    {
        switch ( value )
        {
        case HJTypes::GearboxFeedbackType::Simulated:
        case HJTypes::GearboxFeedbackType::OneSignal:
        case HJTypes::GearboxFeedbackType::TwoSignal:
        case HJTypes::GearboxFeedbackType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ShaftDirection Default<HJTypes::ShaftDirection>()
    {
        return HJTypes::ShaftDirection::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ShaftDirection>()
    {
        return HJTypes::ShaftDirectionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ShaftDirection value )
    {
        switch ( value )
        {
        case HJTypes::ShaftDirection::Unknown:
        case HJTypes::ShaftDirection::Reverse:
        case HJTypes::ShaftDirection::Stopped:
        case HJTypes::ShaftDirection::Forward:
        case HJTypes::ShaftDirection::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::IncDec Default<HJTypes::IncDec>()
    {
        return HJTypes::IncDec::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::IncDec>()
    {
        return HJTypes::IncDecWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::IncDec value )
    {
        switch ( value )
        {
        case HJTypes::IncDec::None:
        case HJTypes::IncDec::Increment:
        case HJTypes::IncDec::Decrement:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::PropulsionLineLocation Default<HJTypes::PropulsionLineLocation>()
    {
        return HJTypes::PropulsionLineLocation::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::PropulsionLineLocation>()
    {
        return HJTypes::PropulsionLineLocationWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::PropulsionLineLocation value )
    {
        switch ( value )
        {
        case HJTypes::PropulsionLineLocation::PortOuter:
        case HJTypes::PropulsionLineLocation::StarboardOuter:
        case HJTypes::PropulsionLineLocation::PortInner:
        case HJTypes::PropulsionLineLocation::StarboardInner:
        case HJTypes::PropulsionLineLocation::Centre:
        case HJTypes::PropulsionLineLocation::CentrePort:
        case HJTypes::PropulsionLineLocation::CentreStarboard:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::JetRole Default<HJTypes::JetRole>()
    {
        return HJTypes::JetRole{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::JetRole>()
    {
        return HJTypes::JetRoleWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::JetRole value )
    {
        switch ( value )
        {
        case HJTypes::JetRole::Normal:
        case HJTypes::JetRole::SteeringBoost:
        case HJTypes::JetRole::Boost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlSetLocation Default<HJTypes::ControlSetLocation>()
    {
        return HJTypes::ControlSetLocation{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::ControlSetLocation>()
    {
        return HJTypes::ControlSetLocationWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlSetLocation value )
    {
        switch ( value )
        {
        case HJTypes::ControlSetLocation::Console:
        case HJTypes::ControlSetLocation::Seat:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DEPRECATEDControlSetType Default<HJTypes::DEPRECATEDControlSetType>()
    {
        return HJTypes::DEPRECATEDControlSetType::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::DEPRECATEDControlSetType>()
    {
        return HJTypes::DEPRECATEDControlSetTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DEPRECATEDControlSetType value )
    {
        switch ( value )
        {
        case HJTypes::DEPRECATEDControlSetType::Standard:
        case HJTypes::DEPRECATEDControlSetType::ThreeAxis:
        case HJTypes::DEPRECATEDControlSetType::Targeted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlSetType Default<HJTypes::ControlSetType>()
    {
        return HJTypes::ControlSetType::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlSetType>()
    {
        return HJTypes::ControlSetTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlSetType value )
    {
        switch ( value )
        {
        case HJTypes::ControlSetType::Standard:
        case HJTypes::ControlSetType::ThreeAxis:
        case HJTypes::ControlSetType::Targeted:
        case HJTypes::ControlSetType::Navigation:
        case HJTypes::ControlSetType::Throttle:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlMode Default<HJTypes::ControlMode>()
    {
        return HJTypes::ControlMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlMode>()
    {
        return HJTypes::ControlModeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlMode value )
    {
        switch ( value )
        {
        case HJTypes::ControlMode::Thrust:
        case HJTypes::ControlMode::Velocity:
        case HJTypes::ControlMode::VirtualAnchor:
        case HJTypes::ControlMode::StationKeeping:
        case HJTypes::ControlMode::AdvancedControlExternal:
        case HJTypes::ControlMode::ThreeAxisExternal:
        case HJTypes::ControlMode::StabilisedHelm:
        case HJTypes::ControlMode::HeadingAndVelocity:
        case HJTypes::ControlMode::HeadingAndSurgeThrust:
        case HJTypes::ControlMode::YawThrustAndVelocity:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlAction Default<HJTypes::ControlAction>()
    {
        return HJTypes::ControlAction::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlAction>()
    {
        return HJTypes::ControlActionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlAction value )
    {
        switch ( value )
        {
        case HJTypes::ControlAction::Manoeuvring:
        case HJTypes::ControlAction::Holding:
        case HJTypes::ControlAction::Transiting:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlMethod Default<HJTypes::ControlMethod>()
    {
        return HJTypes::ControlMethod::DirectSurface;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlMethod>()
    {
        return HJTypes::ControlMethodWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlMethod value )
    {
        switch ( value )
        {
        case HJTypes::ControlMethod::DirectSurface:
        case HJTypes::ControlMethod::ThrustVector:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::SetpointType Default<HJTypes::SetpointType>()
    {
        return HJTypes::SetpointType::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::SetpointType>()
    {
        return HJTypes::SetpointTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::SetpointType value )
    {
        switch ( value )
        {
        case HJTypes::SetpointType::Tracking:
        case HJTypes::SetpointType::PositionAndHeading:
        case HJTypes::SetpointType::Mooring:
        case HJTypes::SetpointType::HeadingOnly:
        case HJTypes::SetpointType::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::InputTarget Default<HJTypes::InputTarget>()
    {
        return HJTypes::InputTarget::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::InputTarget>()
    {
        return HJTypes::InputTargetWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::InputTarget value )
    {
        switch ( value )
        {
        case HJTypes::InputTarget::Centre:
        case HJTypes::InputTarget::Port:
        case HJTypes::InputTarget::Starboard:
        case HJTypes::InputTarget::All:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::MixedLeverOrientation Default<HJTypes::MixedLeverOrientation>()
    {
        return HJTypes::MixedLeverOrientation::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::MixedLeverOrientation>()
    {
        return HJTypes::MixedLeverOrientationWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::MixedLeverOrientation value )
    {
        switch ( value )
        {
        case HJTypes::MixedLeverOrientation::ThrottleRight:
        case HJTypes::MixedLeverOrientation::ThrottleLeft:
        case HJTypes::MixedLeverOrientation::ThrottleOuter:
        case HJTypes::MixedLeverOrientation::ThrottleInner:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DEPRECATEDHelmType Default<HJTypes::DEPRECATEDHelmType>()
    {
        return HJTypes::DEPRECATEDHelmType{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::DEPRECATEDHelmType>()
    {
        return HJTypes::DEPRECATEDHelmTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DEPRECATEDHelmType value )
    {
        switch ( value )
        {
        case HJTypes::DEPRECATEDHelmType::Wheel:
        case HJTypes::DEPRECATEDHelmType::Joystick:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::HelmType Default<HJTypes::HelmType>()
    {
        return HJTypes::HelmType{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::HelmType>()
    {
        return HJTypes::HelmTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::HelmType value )
    {
        switch ( value )
        {
        case HJTypes::HelmType::Wheel:
        case HJTypes::HelmType::Joystick:
        case HJTypes::HelmType::Tiller:
        case HJTypes::HelmType::SteeringJoystick:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlStationName Default<HJTypes::ControlStationName>()
    {
        return HJTypes::ControlStationName::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlStationName>()
    {
        return HJTypes::ControlStationNameWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlStationName value )
    {
        switch ( value )
        {
        case HJTypes::ControlStationName::Aft:
        case HJTypes::ControlStationName::AftBridge:
        case HJTypes::ControlStationName::AftCabin:
        case HJTypes::ControlStationName::AftDeck:
        case HJTypes::ControlStationName::AftFacing:
        case HJTypes::ControlStationName::AftFly:
        case HJTypes::ControlStationName::AftMain:
        case HJTypes::ControlStationName::AftPosition:
        case HJTypes::ControlStationName::AftSteering:
        case HJTypes::ControlStationName::AftStrPos:
        case HJTypes::ControlStationName::Bow:
        case HJTypes::ControlStationName::BowCabin:
        case HJTypes::ControlStationName::BowDeck:
        case HJTypes::ControlStationName::BowPosition:
        case HJTypes::ControlStationName::BowSteering:
        case HJTypes::ControlStationName::BowStrPos:
        case HJTypes::ControlStationName::Bridge:
        case HJTypes::ControlStationName::Cabin:
        case HJTypes::ControlStationName::Deck:
        case HJTypes::ControlStationName::Fly:
        case HJTypes::ControlStationName::FlyBridge:
        case HJTypes::ControlStationName::FlyWing:
        case HJTypes::ControlStationName::Fore:
        case HJTypes::ControlStationName::ForeCabin:
        case HJTypes::ControlStationName::ForeDeck:
        case HJTypes::ControlStationName::ForeFly:
        case HJTypes::ControlStationName::ForeStrPos:
        case HJTypes::ControlStationName::LowerBridge:
        case HJTypes::ControlStationName::LowerCabin:
        case HJTypes::ControlStationName::LowerDeck:
        case HJTypes::ControlStationName::LowerMain:
        case HJTypes::ControlStationName::LowerStrPos:
        case HJTypes::ControlStationName::Main:
        case HJTypes::ControlStationName::MainCabin:
        case HJTypes::ControlStationName::MOBPos:
        case HJTypes::ControlStationName::PilotHouse:
        case HJTypes::ControlStationName::Port:
        case HJTypes::ControlStationName::PortBridge:
        case HJTypes::ControlStationName::PortCabin:
        case HJTypes::ControlStationName::PortDeck:
        case HJTypes::ControlStationName::PortFly:
        case HJTypes::ControlStationName::PortMain:
        case HJTypes::ControlStationName::PortStrPos:
        case HJTypes::ControlStationName::Stbd:
        case HJTypes::ControlStationName::StbdBridge:
        case HJTypes::ControlStationName::StbdCabin:
        case HJTypes::ControlStationName::StbdDeck:
        case HJTypes::ControlStationName::StbdFly:
        case HJTypes::ControlStationName::StbdMain:
        case HJTypes::ControlStationName::StbdStrPos:
        case HJTypes::ControlStationName::Stern:
        case HJTypes::ControlStationName::SternCabin:
        case HJTypes::ControlStationName::SternDeck:
        case HJTypes::ControlStationName::UpperBridge:
        case HJTypes::ControlStationName::UpperCabin:
        case HJTypes::ControlStationName::UpperDeck:
        case HJTypes::ControlStationName::UpperMain:
        case HJTypes::ControlStationName::UpperStrPos:
        case HJTypes::ControlStationName::WheelHouse:
        case HJTypes::ControlStationName::Wing:
        case HJTypes::ControlStationName::JETlink:
        case HJTypes::ControlStationName::JETlink1:
        case HJTypes::ControlStationName::JETlink2:
        case HJTypes::ControlStationName::JETsense:
        case HJTypes::ControlStationName::TFLever:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::EngineeringStationRole Default<HJTypes::EngineeringStationRole>()
    {
        return HJTypes::EngineeringStationRole::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::EngineeringStationRole>()
    {
        return HJTypes::EngineeringStationRoleWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::EngineeringStationRole value )
    {
        switch ( value )
        {
        case HJTypes::EngineeringStationRole::PortOuter:
        case HJTypes::EngineeringStationRole::StarboardOuter:
        case HJTypes::EngineeringStationRole::PortInner:
        case HJTypes::EngineeringStationRole::StarboardInner:
        case HJTypes::EngineeringStationRole::Centre:
        case HJTypes::EngineeringStationRole::CentrePort:
        case HJTypes::EngineeringStationRole::CentreStarboard:
        case HJTypes::EngineeringStationRole::Vessel:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::JetAxis Default<HJTypes::JetAxis>()
    {
        return HJTypes::JetAxis{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::JetAxis>()
    {
        return HJTypes::JetAxisWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::JetAxis value )
    {
        switch ( value )
        {
        case HJTypes::JetAxis::Steering:
        case HJTypes::JetAxis::Reverse:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlSurface Default<HJTypes::ControlSurface>()
    {
        return HJTypes::ControlSurface{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::ControlSurface>()
    {
        return HJTypes::ControlSurfaceWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlSurface value )
    {
        switch ( value )
        {
        case HJTypes::ControlSurface::Steering:
        case HJTypes::ControlSurface::Reverse:
        case HJTypes::ControlSurface::Throttle:
        case HJTypes::ControlSurface::Combined:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ControlAllocationMethod Default<HJTypes::ControlAllocationMethod>()
    {
        return HJTypes::ControlAllocationMethod::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ControlAllocationMethod>()
    {
        return HJTypes::ControlAllocationMethodWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ControlAllocationMethod value )
    {
        switch ( value )
        {
        case HJTypes::ControlAllocationMethod::Reverse:
        case HJTypes::ControlAllocationMethod::Steering:
        case HJTypes::ControlAllocationMethod::Both:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::SwayAllocationMethod Default<HJTypes::SwayAllocationMethod>()
    {
        return HJTypes::SwayAllocationMethod::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::SwayAllocationMethod>()
    {
        return HJTypes::SwayAllocationMethodWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::SwayAllocationMethod value )
    {
        switch ( value )
        {
        case HJTypes::SwayAllocationMethod::JetOnly:
        case HJTypes::SwayAllocationMethod::JetAndBowThruster:
        case HJTypes::SwayAllocationMethod::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GPSType Default<HJTypes::GPSType>()
    {
        return HJTypes::GPSType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GPSType>()
    {
        return HJTypes::GPSTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GPSType value )
    {
        switch ( value )
        {
        case HJTypes::GPSType::VectorV104:
        case HJTypes::GPSType::VShip:
        case HJTypes::GPSType::VectorV200:
        case HJTypes::GPSType::VectorV123:
        case HJTypes::GPSType::Generic:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::PositionFixStatus Default<HJTypes::PositionFixStatus>()
    {
        return HJTypes::PositionFixStatus::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::PositionFixStatus>()
    {
        return HJTypes::PositionFixStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::PositionFixStatus value )
    {
        switch ( value )
        {
        case HJTypes::PositionFixStatus::NoFix:
        case HJTypes::PositionFixStatus::Fix2D:
        case HJTypes::PositionFixStatus::Fix2DDifferential:
        case HJTypes::PositionFixStatus::Fix3D:
        case HJTypes::PositionFixStatus::Fix3DDifferential:
        case HJTypes::PositionFixStatus::Unknown:
        case HJTypes::PositionFixStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::HeadingMode Default<HJTypes::HeadingMode>()
    {
        return HJTypes::HeadingMode::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::HeadingMode>()
    {
        return HJTypes::HeadingModeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::HeadingMode value )
    {
        switch ( value )
        {
        case HJTypes::HeadingMode::Gyro:
        case HJTypes::HeadingMode::GPS:
        case HJTypes::HeadingMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::VesselAxis Default<HJTypes::VesselAxis>()
    {
        return HJTypes::VesselAxis::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::VesselAxis>()
    {
        return HJTypes::VesselAxisWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::VesselAxis value )
    {
        switch ( value )
        {
        case HJTypes::VesselAxis::Surge:
        case HJTypes::VesselAxis::Sway:
        case HJTypes::VesselAxis::Heave:
        case HJTypes::VesselAxis::Roll:
        case HJTypes::VesselAxis::Pitch:
        case HJTypes::VesselAxis::Yaw:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ThreeAxisInput Default<HJTypes::ThreeAxisInput>()
    {
        return HJTypes::ThreeAxisInput{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::ThreeAxisInput>()
    {
        return HJTypes::ThreeAxisInputWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ThreeAxisInput value )
    {
        switch ( value )
        {
        case HJTypes::ThreeAxisInput::Surge:
        case HJTypes::ThreeAxisInput::Sway:
        case HJTypes::ThreeAxisInput::Yaw:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::SignalType Default<HJTypes::SignalType>()
    {
        return HJTypes::SignalType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::SignalType>()
    {
        return HJTypes::SignalTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::SignalType value )
    {
        switch ( value )
        {
        case HJTypes::SignalType::ResistanceHigh:
        case HJTypes::SignalType::ResistanceVeryLow:
        case HJTypes::SignalType::Ratio:
        case HJTypes::SignalType::Voltage:
        case HJTypes::SignalType::Current:
        case HJTypes::SignalType::SwitchNormallyOpen:
        case HJTypes::SignalType::SwitchNormallyClosed:
        case HJTypes::SignalType::HJ3PoleShaftEncoder:
        case HJTypes::SignalType::NotFitted:
        case HJTypes::SignalType::TTLSwitchNormallyHigh:
        case HJTypes::SignalType::TTLSwitchNormallyLow:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::IlluminationStep Default<HJTypes::IlluminationStep>()
    {
        return HJTypes::IlluminationStep::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::IlluminationStep>()
    {
        return HJTypes::IlluminationStepWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::IlluminationStep value )
    {
        switch ( value )
        {
        case HJTypes::IlluminationStep::Off:
        case HJTypes::IlluminationStep::Minimum:
        case HJTypes::IlluminationStep::Dark:
        case HJTypes::IlluminationStep::Dim:
        case HJTypes::IlluminationStep::Normal:
        case HJTypes::IlluminationStep::Bright:
        case HJTypes::IlluminationStep::Maximum:
        case HJTypes::IlluminationStep::Unbalanced:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DuplexMode Default<HJTypes::DuplexMode>()
    {
        return HJTypes::DuplexMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::DuplexMode>()
    {
        return HJTypes::DuplexModeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DuplexMode value )
    {
        switch ( value )
        {
        case HJTypes::DuplexMode::Half:
        case HJTypes::DuplexMode::Full:
        case HJTypes::DuplexMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::EthernetSpeed Default<HJTypes::EthernetSpeed>()
    {
        return HJTypes::EthernetSpeed::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::EthernetSpeed>()
    {
        return HJTypes::EthernetSpeedWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::EthernetSpeed value )
    {
        switch ( value )
        {
        case HJTypes::EthernetSpeed::Speed10M:
        case HJTypes::EthernetSpeed::Speed100M:
        case HJTypes::EthernetSpeed::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GearboxFeedbackSource Default<HJTypes::GearboxFeedbackSource>()
    {
        return HJTypes::GearboxFeedbackSource::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GearboxFeedbackSource>()
    {
        return HJTypes::GearboxFeedbackSourceWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GearboxFeedbackSource value )
    {
        switch ( value )
        {
        case HJTypes::GearboxFeedbackSource::Drive:
        case HJTypes::GearboxFeedbackSource::Neutral:
        case HJTypes::GearboxFeedbackSource::Backflush:
        case HJTypes::GearboxFeedbackSource::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::GenericStatus Default<HJTypes::GenericStatus>()
    {
        return HJTypes::GenericStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::GenericStatus>()
    {
        return HJTypes::GenericStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::GenericStatus value )
    {
        switch ( value )
        {
        case HJTypes::GenericStatus::Offline:
        case HJTypes::GenericStatus::PendingOnline:
        case HJTypes::GenericStatus::Online:
        case HJTypes::GenericStatus::PendingOffline:
        case HJTypes::GenericStatus::Fault:
        case HJTypes::GenericStatus::InLocal:
        case HJTypes::GenericStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::OperationalStatus Default<HJTypes::OperationalStatus>()
    {
        return HJTypes::OperationalStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::OperationalStatus>()
    {
        return HJTypes::OperationalStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::OperationalStatus value )
    {
        switch ( value )
        {
        case HJTypes::OperationalStatus::Offline:
        case HJTypes::OperationalStatus::PendingOnline:
        case HJTypes::OperationalStatus::Online:
        case HJTypes::OperationalStatus::PendingOffline:
        case HJTypes::OperationalStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricMachineMode Default<HJTypes::ElectricMachineMode>()
    {
        return HJTypes::ElectricMachineMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricMachineMode>()
    {
        return HJTypes::ElectricMachineModeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricMachineMode value )
    {
        switch ( value )
        {
        case HJTypes::ElectricMachineMode::Unknown:
        case HJTypes::ElectricMachineMode::Off:
        case HJTypes::ElectricMachineMode::RPM:
        case HJTypes::ElectricMachineMode::Power:
        case HJTypes::ElectricMachineMode::Torque:
        case HJTypes::ElectricMachineMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::VesselPropulsionType Default<HJTypes::VesselPropulsionType>()
    {
        return HJTypes::VesselPropulsionType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::VesselPropulsionType>()
    {
        return HJTypes::VesselPropulsionTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::VesselPropulsionType value )
    {
        switch ( value )
        {
        case HJTypes::VesselPropulsionType::InternalCombustion:
        case HJTypes::VesselPropulsionType::ParallelHybrid:
        case HJTypes::VesselPropulsionType::SeriesHybrid:
        case HJTypes::VesselPropulsionType::Electric:
        case HJTypes::VesselPropulsionType::ExternalHybrid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricalSystemInterfaceType Default<HJTypes::ElectricalSystemInterfaceType>()
    {
        return HJTypes::ElectricalSystemInterfaceType::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricalSystemInterfaceType>()
    {
        return HJTypes::ElectricalSystemInterfaceTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricalSystemInterfaceType value )
    {
        switch ( value )
        {
        case HJTypes::ElectricalSystemInterfaceType::DanfossEditronControlSystem:
        case HJTypes::ElectricalSystemInterfaceType::XCP:
        case HJTypes::ElectricalSystemInterfaceType::XCPFlagBased:
        case HJTypes::ElectricalSystemInterfaceType::HJECS:
        case HJTypes::ElectricalSystemInterfaceType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::EnergyStorageSystemInterfaceType Default<HJTypes::EnergyStorageSystemInterfaceType>()
    {
        return HJTypes::EnergyStorageSystemInterfaceType::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::EnergyStorageSystemInterfaceType>()
    {
        return HJTypes::EnergyStorageSystemInterfaceTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::EnergyStorageSystemInterfaceType value )
    {
        switch ( value )
        {
        case HJTypes::EnergyStorageSystemInterfaceType::Corvus:
        case HJTypes::EnergyStorageSystemInterfaceType::XCP:
        case HJTypes::EnergyStorageSystemInterfaceType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricalSystemModelType Default<HJTypes::ElectricalSystemModelType>()
    {
        return HJTypes::ElectricalSystemModelType::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricalSystemModelType>()
    {
        return HJTypes::ElectricalSystemModelTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricalSystemModelType value )
    {
        switch ( value )
        {
        case HJTypes::ElectricalSystemModelType::DanfossECS:
        case HJTypes::ElectricalSystemModelType::CorvusESS:
        case HJTypes::ElectricalSystemModelType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ChargeControllerInterfaceType Default<HJTypes::ChargeControllerInterfaceType>()
    {
        return HJTypes::ChargeControllerInterfaceType::Error;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ChargeControllerInterfaceType>()
    {
        return HJTypes::ChargeControllerInterfaceTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ChargeControllerInterfaceType value )
    {
        switch ( value )
        {
        case HJTypes::ChargeControllerInterfaceType::InTechCCL:
        case HJTypes::ChargeControllerInterfaceType::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricalSystemFunction Default<HJTypes::ElectricalSystemFunction>()
    {
        return HJTypes::ElectricalSystemFunction::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricalSystemFunction>()
    {
        return HJTypes::ElectricalSystemFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricalSystemFunction value )
    {
        switch ( value )
        {
        case HJTypes::ElectricalSystemFunction::ElectricPropulsionLine:
        case HJTypes::ElectricalSystemFunction::BatteryStringGroup:
        case HJTypes::ElectricalSystemFunction::DCHouseLoad:
        case HJTypes::ElectricalSystemFunction::ACHouseLoad:
        case HJTypes::ElectricalSystemFunction::Genset:
        case HJTypes::ElectricalSystemFunction::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricalSystemComponent Default<HJTypes::ElectricalSystemComponent>()
    {
        return HJTypes::ElectricalSystemComponent::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricalSystemComponent>()
    {
        return HJTypes::ElectricalSystemComponentWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricalSystemComponent value )
    {
        switch ( value )
        {
        case HJTypes::ElectricalSystemComponent::ElectricalSystem:
        case HJTypes::ElectricalSystemComponent::ElectricalSystemInterface:
        case HJTypes::ElectricalSystemComponent::ElectricalControlSystem:
        case HJTypes::ElectricalSystemComponent::ElectricPropulsionLine:
        case HJTypes::ElectricalSystemComponent::PropulsionInverter:
        case HJTypes::ElectricalSystemComponent::EnergyStorageSystem:
        case HJTypes::ElectricalSystemComponent::BatteryStringGroup:
        case HJTypes::ElectricalSystemComponent::BatteryConverter:
        case HJTypes::ElectricalSystemComponent::BatteryStringArray:
        case HJTypes::ElectricalSystemComponent::BatteryString:
        case HJTypes::ElectricalSystemComponent::DCHouseLoad:
        case HJTypes::ElectricalSystemComponent::DCHouseLoadConverter:
        case HJTypes::ElectricalSystemComponent::ACHouseLoad:
        case HJTypes::ElectricalSystemComponent::ACHouseLoadInverter:
        case HJTypes::ElectricalSystemComponent::Genset:
        case HJTypes::ElectricalSystemComponent::GensetInverter:
        case HJTypes::ElectricalSystemComponent::BatteryStack:
        case HJTypes::ElectricalSystemComponent::ShoreChargingSystem:
        case HJTypes::ElectricalSystemComponent::ShoreChargingInlet:
        case HJTypes::ElectricalSystemComponent::ElectricMachine:
        case HJTypes::ElectricalSystemComponent::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::BatteryConnectionMode Default<HJTypes::BatteryConnectionMode>()
    {
        return HJTypes::BatteryConnectionMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::BatteryConnectionMode>()
    {
        return HJTypes::BatteryConnectionModeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::BatteryConnectionMode value )
    {
        switch ( value )
        {
        case HJTypes::BatteryConnectionMode::Unknown:
        case HJTypes::BatteryConnectionMode::Discharge:
        case HJTypes::BatteryConnectionMode::Charge:
        case HJTypes::BatteryConnectionMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ParameterInstance Default<HJTypes::ParameterInstance>()
    {
        return HJTypes::ParameterInstance::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ParameterInstance>()
    {
        return HJTypes::ParameterInstanceWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ParameterInstance value )
    {
        switch ( value )
        {
        case HJTypes::ParameterInstance::None:
        case HJTypes::ParameterInstance::Steering:
        case HJTypes::ParameterInstance::Reverse:
        case HJTypes::ParameterInstance::YawUsingSteeringSwayUsingJetOnly:
        case HJTypes::ParameterInstance::YawUsingDifferentialSwayUsingJetOnly:
        case HJTypes::ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly:
        case HJTypes::ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster:
        case HJTypes::ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster:
        case HJTypes::ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster:
        case HJTypes::ParameterInstance::Surge:
        case HJTypes::ParameterInstance::Sway:
        case HJTypes::ParameterInstance::Yaw:
        case HJTypes::ParameterInstance::Primary:
        case HJTypes::ParameterInstance::Secondary:
        case HJTypes::ParameterInstance::Generation:
        case HJTypes::ParameterInstance::AllSpeedBoost:
        case HJTypes::ParameterInstance::HighSpeedBoost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricalSystemScope Default<HJTypes::ElectricalSystemScope>()
    {
        return HJTypes::ElectricalSystemScope::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricalSystemScope>()
    {
        return HJTypes::ElectricalSystemScopeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricalSystemScope value )
    {
        switch ( value )
        {
        case HJTypes::ElectricalSystemScope::Vessel:
        case HJTypes::ElectricalSystemScope::Port:
        case HJTypes::ElectricalSystemScope::Starboard:
        case HJTypes::ElectricalSystemScope::PortOuter:
        case HJTypes::ElectricalSystemScope::StarboardOuter:
        case HJTypes::ElectricalSystemScope::PortInner:
        case HJTypes::ElectricalSystemScope::StarboardInner:
        case HJTypes::ElectricalSystemScope::Centre:
        case HJTypes::ElectricalSystemScope::CentrePort:
        case HJTypes::ElectricalSystemScope::CentreStarboard:
        case HJTypes::ElectricalSystemScope::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::EnergyStorageSystemStatus Default<HJTypes::EnergyStorageSystemStatus>()
    {
        return HJTypes::EnergyStorageSystemStatus::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::EnergyStorageSystemStatus>()
    {
        return HJTypes::EnergyStorageSystemStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::EnergyStorageSystemStatus value )
    {
        switch ( value )
        {
        case HJTypes::EnergyStorageSystemStatus::Disconnected:
        case HJTypes::EnergyStorageSystemStatus::Discharging:
        case HJTypes::EnergyStorageSystemStatus::VesselCharging:
        case HJTypes::EnergyStorageSystemStatus::ShoreCharging:
        case HJTypes::EnergyStorageSystemStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ElectricMachineCoupling Default<HJTypes::ElectricMachineCoupling>()
    {
        return HJTypes::ElectricMachineCoupling::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ElectricMachineCoupling>()
    {
        return HJTypes::ElectricMachineCouplingWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ElectricMachineCoupling value )
    {
        switch ( value )
        {
        case HJTypes::ElectricMachineCoupling::Direct:
        case HJTypes::ElectricMachineCoupling::AuxiliaryClutch:
        case HJTypes::ElectricMachineCoupling::Gearbox:
        case HJTypes::ElectricMachineCoupling::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ShoreChargingInletStatusFlagID Default<HJTypes::ShoreChargingInletStatusFlagID>()
    {
        return HJTypes::ShoreChargingInletStatusFlagID::CommsFault;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ShoreChargingInletStatusFlagID>()
    {
        return HJTypes::ShoreChargingInletStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ShoreChargingInletStatusFlagID value )
    {
        switch ( value )
        {
        case HJTypes::ShoreChargingInletStatusFlagID::PlugNotPresent:
        case HJTypes::ShoreChargingInletStatusFlagID::PlugConnected:
        case HJTypes::ShoreChargingInletStatusFlagID::PlugLockInProgress:
        case HJTypes::ShoreChargingInletStatusFlagID::PlugLocked:
        case HJTypes::ShoreChargingInletStatusFlagID::CommsFault:
        case HJTypes::ShoreChargingInletStatusFlagID::PlugFault:
        case HJTypes::ShoreChargingInletStatusFlagID::LockFault:
        case HJTypes::ShoreChargingInletStatusFlagID::PlugUnknown:
        case HJTypes::ShoreChargingInletStatusFlagID::LockUnknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ShoreChargingChargeState Default<HJTypes::ShoreChargingChargeState>()
    {
        return HJTypes::ShoreChargingChargeState::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ShoreChargingChargeState>()
    {
        return HJTypes::ShoreChargingChargeStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ShoreChargingChargeState value )
    {
        switch ( value )
        {
        case HJTypes::ShoreChargingChargeState::IdlePreCharge:
        case HJTypes::ShoreChargingChargeState::SignalToConnectPlug:
        case HJTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge:
        case HJTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
        case HJTypes::ShoreChargingChargeState::LockedAndStartCharging:
        case HJTypes::ShoreChargingChargeState::LockedAndCharging:
        case HJTypes::ShoreChargingChargeState::LockedAndChargingComplete:
        case HJTypes::ShoreChargingChargeState::LockedAndStopCharging:
        case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
        case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
        case HJTypes::ShoreChargingChargeState::ChargingFault:
        case HJTypes::ShoreChargingChargeState::IdlePostCharge:
        case HJTypes::ShoreChargingChargeState::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::MonitoredStatus Default<HJTypes::MonitoredStatus>()
    {
        return HJTypes::MonitoredStatus::OK;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::MonitoredStatus>()
    {
        return HJTypes::MonitoredStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::MonitoredStatus value )
    {
        switch ( value )
        {
        case HJTypes::MonitoredStatus::Warning:
        case HJTypes::MonitoredStatus::Alarm:
        case HJTypes::MonitoredStatus::OK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::BatteryChargeLevel Default<HJTypes::BatteryChargeLevel>()
    {
        return HJTypes::BatteryChargeLevel::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::BatteryChargeLevel>()
    {
        return HJTypes::BatteryChargeLevelWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::BatteryChargeLevel value )
    {
        switch ( value )
        {
        case HJTypes::BatteryChargeLevel::Full:
        case HJTypes::BatteryChargeLevel::High:
        case HJTypes::BatteryChargeLevel::Medium:
        case HJTypes::BatteryChargeLevel::Low:
        case HJTypes::BatteryChargeLevel::Flat:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::BowThrusterState Default<HJTypes::BowThrusterState>()
    {
        return HJTypes::BowThrusterState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::BowThrusterState>()
    {
        return HJTypes::BowThrusterStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::BowThrusterState value )
    {
        switch ( value )
        {
        case HJTypes::BowThrusterState::Fault:
        case HJTypes::BowThrusterState::Available:
        case HJTypes::BowThrusterState::Deploying:
        case HJTypes::BowThrusterState::Active:
        case HJTypes::BowThrusterState::Recovering:
        case HJTypes::BowThrusterState::ContinuousUseRecovery:
        case HJTypes::BowThrusterState::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::JETfighterState Default<HJTypes::JETfighterState>()
    {
        return HJTypes::JETfighterState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::JETfighterState>()
    {
        return HJTypes::JETfighterStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::JETfighterState value )
    {
        switch ( value )
        {
        case HJTypes::JETfighterState::Unavailable:
        case HJTypes::JETfighterState::Available:
        case HJTypes::JETfighterState::Priming:
        case HJTypes::JETfighterState::Active:
        case HJTypes::JETfighterState::PumpStationMode:
        case HJTypes::JETfighterState::ThrottleShutdown:
        case HJTypes::JETfighterState::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::JETfighterRequestDeniedReason Default<HJTypes::JETfighterRequestDeniedReason>()
    {
        return HJTypes::JETfighterRequestDeniedReason::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::JETfighterRequestDeniedReason>()
    {
        return HJTypes::JETfighterRequestDeniedReasonWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::JETfighterRequestDeniedReason value )
    {
        switch ( value )
        {
        case HJTypes::JETfighterRequestDeniedReason::None:
        case HJTypes::JETfighterRequestDeniedReason::NotSupportedOperatingPosition:
        case HJTypes::JETfighterRequestDeniedReason::ThrottleTooHigh:
        case HJTypes::JETfighterRequestDeniedReason::GearboxEngaged:
        case HJTypes::JETfighterRequestDeniedReason::ThreeAxisInControl:
        case HJTypes::JETfighterRequestDeniedReason::OtherCriteriaNotMet:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::DirectPropulsionControlPriority Default<HJTypes::DirectPropulsionControlPriority>()
    {
        return HJTypes::DirectPropulsionControlPriority::None;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::DirectPropulsionControlPriority>()
    {
        return HJTypes::DirectPropulsionControlPriorityWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::DirectPropulsionControlPriority value )
    {
        switch ( value )
        {
        case HJTypes::DirectPropulsionControlPriority::One:
        case HJTypes::DirectPropulsionControlPriority::Two:
        case HJTypes::DirectPropulsionControlPriority::Three:
        case HJTypes::DirectPropulsionControlPriority::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::TriggeringType Default<HJTypes::TriggeringType>()
    {
        return HJTypes::TriggeringType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::TriggeringType>()
    {
        return HJTypes::TriggeringTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::TriggeringType value )
    {
        switch ( value )
        {
        case HJTypes::TriggeringType::EdgeTriggered:
        case HJTypes::TriggeringType::LevelTriggered:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ShaftBrakeConfiguration Default<HJTypes::ShaftBrakeConfiguration>()
    {
        return HJTypes::ShaftBrakeConfiguration::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ShaftBrakeConfiguration>()
    {
        return HJTypes::ShaftBrakeConfigurationWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ShaftBrakeConfiguration value )
    {
        switch ( value )
        {
        case HJTypes::ShaftBrakeConfiguration::Manual:
        case HJTypes::ShaftBrakeConfiguration::Auto:
        case HJTypes::ShaftBrakeConfiguration::EmergencyDisengage:
        case HJTypes::ShaftBrakeConfiguration::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::ShaftBrakeStatus Default<HJTypes::ShaftBrakeStatus>()
    {
        return HJTypes::ShaftBrakeStatus::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<HJTypes::ShaftBrakeStatus>()
    {
        return HJTypes::ShaftBrakeStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::ShaftBrakeStatus value )
    {
        switch ( value )
        {
        case HJTypes::ShaftBrakeStatus::Active:
        case HJTypes::ShaftBrakeStatus::Inhibited:
        case HJTypes::ShaftBrakeStatus::Failed:
        case HJTypes::ShaftBrakeStatus::Inactive:
        case HJTypes::ShaftBrakeStatus::Error:
        case HJTypes::ShaftBrakeStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline HJTypes::PreChargingState Default<HJTypes::PreChargingState>()
    {
        return HJTypes::PreChargingState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<HJTypes::PreChargingState>()
    {
        return HJTypes::PreChargingStateWidth;
    }

    template<>
    constexpr inline bool IsValid( HJTypes::PreChargingState value )
    {
        switch ( value )
        {
        case HJTypes::PreChargingState::Off:
        case HJTypes::PreChargingState::InProgress:
        case HJTypes::PreChargingState::Done:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::HJTypes
{
    // Structures

    //*****************STEERING ANGLE - STEERING OUTPUT PAIR******************

    struct SteeringAngleSteeringOutputPair
    {
        SteeringAngleSteeringOutputPair() = default;


        constexpr SteeringAngleSteeringOutputPair( HamJet::Types::HJTypes::AngleDegreesBipolar initialSteeringAngle,
                                                   HamJet::Types::HJTypes::PercentageBipolar initialSteeringOutput ) :
            SteeringAngle( initialSteeringAngle ),
            SteeringOutput( initialSteeringOutput )
        {}

        explicit SteeringAngleSteeringOutputPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            SteeringAngle( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::AngleDegreesBipolar>( unpacker ) ),
            SteeringOutput( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolar>( unpacker ) )
        {}

        HamJet::Types::HJTypes::AngleDegreesBipolar SteeringAngle = HamJet::Types::Default<HamJet::Types::HJTypes::AngleDegreesBipolar>();
        HamJet::Types::HJTypes::PercentageBipolar SteeringOutput = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageBipolar>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::AngleDegreesBipolar>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolar>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( SteeringAngle ) &&
                   HamJet::Types::IsValid( SteeringOutput );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( SteeringAngle ) &&
                   HamJet::Types::IsInRange( SteeringOutput );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( SteeringAngle, packer );
            HamJet::Types::PackInto( SteeringOutput, packer );
        }

    };

    bool operator==(const SteeringAngleSteeringOutputPair& a, const SteeringAngleSteeringOutputPair& b);
    bool operator!=(const SteeringAngleSteeringOutputPair& a, const SteeringAngleSteeringOutputPair& b);

    //*****************REVERSE CYLINDER - REVERSE OUTPUT PAIR******************

    struct ReverseCylinderReverseOutputPair
    {
        ReverseCylinderReverseOutputPair() = default;


        constexpr ReverseCylinderReverseOutputPair( HamJet::Types::HJTypes::LengthLow initialReverseCylinder,
                                                    HamJet::Types::HJTypes::PercentageBipolar initialReverseOutput ) :
            ReverseCylinder( initialReverseCylinder ),
            ReverseOutput( initialReverseOutput )
        {}

        explicit ReverseCylinderReverseOutputPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            ReverseCylinder( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthLow>( unpacker ) ),
            ReverseOutput( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageBipolar>( unpacker ) )
        {}

        HamJet::Types::HJTypes::LengthLow ReverseCylinder = HamJet::Types::Default<HamJet::Types::HJTypes::LengthLow>();
        HamJet::Types::HJTypes::PercentageBipolar ReverseOutput = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageBipolar>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::LengthLow>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PercentageBipolar>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( ReverseCylinder ) &&
                   HamJet::Types::IsValid( ReverseOutput );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( ReverseCylinder ) &&
                   HamJet::Types::IsInRange( ReverseOutput );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( ReverseCylinder, packer );
            HamJet::Types::PackInto( ReverseOutput, packer );
        }

    };

    bool operator==(const ReverseCylinderReverseOutputPair& a, const ReverseCylinderReverseOutputPair& b);
    bool operator!=(const ReverseCylinderReverseOutputPair& a, const ReverseCylinderReverseOutputPair& b);

    //*****************SHAFT SPEED - THROTTLE DEMAND PAIR******************

    struct ShaftSpeedThrottleDemandPair
    {
        ShaftSpeedThrottleDemandPair() = default;


        constexpr ShaftSpeedThrottleDemandPair( HamJet::Types::HJTypes::RPM initialShaftSpeed,
                                                HamJet::Types::HJTypes::PercentageUnipolar initialThrottleDemand ) :
            ShaftSpeed( initialShaftSpeed ),
            ThrottleDemand( initialThrottleDemand )
        {}

        explicit ShaftSpeedThrottleDemandPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            ShaftSpeed( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPM>( unpacker ) ),
            ThrottleDemand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker ) )
        {}

        HamJet::Types::HJTypes::RPM ShaftSpeed = HamJet::Types::Default<HamJet::Types::HJTypes::RPM>();
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleDemand = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageUnipolar>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::RPM>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( ShaftSpeed ) &&
                   HamJet::Types::IsValid( ThrottleDemand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( ShaftSpeed ) &&
                   HamJet::Types::IsInRange( ThrottleDemand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( ShaftSpeed, packer );
            HamJet::Types::PackInto( ThrottleDemand, packer );
        }

    };

    bool operator==(const ShaftSpeedThrottleDemandPair& a, const ShaftSpeedThrottleDemandPair& b);
    bool operator!=(const ShaftSpeedThrottleDemandPair& a, const ShaftSpeedThrottleDemandPair& b);

    //*****************SHAFT SPEED - POWER PAIR******************

    struct ShaftSpeedPowerPair
    {
        ShaftSpeedPowerPair() = default;


        constexpr ShaftSpeedPowerPair( HamJet::Types::HJTypes::RPMBipolar initialShaftSpeed,
                                       HamJet::Types::HJTypes::PowerUltraHigh initialPower ) :
            ShaftSpeed( initialShaftSpeed ),
            Power( initialPower )
        {}

        explicit ShaftSpeedPowerPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            ShaftSpeed( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::RPMBipolar>( unpacker ) ),
            Power( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker ) )
        {}

        HamJet::Types::HJTypes::RPMBipolar ShaftSpeed = HamJet::Types::Default<HamJet::Types::HJTypes::RPMBipolar>();
        HamJet::Types::HJTypes::PowerUltraHigh Power = HamJet::Types::Default<HamJet::Types::HJTypes::PowerUltraHigh>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::RPMBipolar>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( ShaftSpeed ) &&
                   HamJet::Types::IsValid( Power );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( ShaftSpeed ) &&
                   HamJet::Types::IsInRange( Power );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( ShaftSpeed, packer );
            HamJet::Types::PackInto( Power, packer );
        }

    };

    bool operator==(const ShaftSpeedPowerPair& a, const ShaftSpeedPowerPair& b);
    bool operator!=(const ShaftSpeedPowerPair& a, const ShaftSpeedPowerPair& b);

    //*****************DEPRECATED VESSEL THRUST ALLOCATION ENVELOPE******************

    struct DEPRECATEDVesselThrustAllocationEnvelope
    {
        DEPRECATEDVesselThrustAllocationEnvelope() = default;


        constexpr DEPRECATEDVesselThrustAllocationEnvelope( HamJet::Types::HJTypes::ThrustLong initialSurgeMax,
                                                            HamJet::Types::HJTypes::ThrustLong initialSwayMax,
                                                            HamJet::Types::HJTypes::ThrustLong initialYawMax ) :
            SurgeMax( initialSurgeMax ),
            SwayMax( initialSwayMax ),
            YawMax( initialYawMax )
        {}

        explicit DEPRECATEDVesselThrustAllocationEnvelope( HamJet::Data::Utilities::Unpacker& unpacker ) :
            SurgeMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustLong>( unpacker ) ),
            SwayMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustLong>( unpacker ) ),
            YawMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustLong>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ThrustLong SurgeMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustLong>();
        HamJet::Types::HJTypes::ThrustLong SwayMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustLong>();
        HamJet::Types::HJTypes::ThrustLong YawMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustLong>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ThrustLong>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::ThrustLong>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::ThrustLong>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( SurgeMax ) &&
                   HamJet::Types::IsValid( SwayMax ) &&
                   HamJet::Types::IsValid( YawMax );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( SurgeMax ) &&
                   HamJet::Types::IsInRange( SwayMax ) &&
                   HamJet::Types::IsInRange( YawMax );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( SurgeMax, packer );
            HamJet::Types::PackInto( SwayMax, packer );
            HamJet::Types::PackInto( YawMax, packer );
        }

    };

    bool operator==(const DEPRECATEDVesselThrustAllocationEnvelope& a, const DEPRECATEDVesselThrustAllocationEnvelope& b);
    bool operator!=(const DEPRECATEDVesselThrustAllocationEnvelope& a, const DEPRECATEDVesselThrustAllocationEnvelope& b);

    //*****************VESSEL THRUST ALLOCATION ENVELOPE******************

    struct VesselThrustAllocationEnvelope
    {
        VesselThrustAllocationEnvelope() = default;


        constexpr VesselThrustAllocationEnvelope( HamJet::Types::HJTypes::ThrustTremendouslyHighLonger initialSurgeAsternMax,
                                                  HamJet::Types::HJTypes::ThrustTremendouslyHighLonger initialSwayMax,
                                                  HamJet::Types::HJTypes::TorqueTremendouslyHighLonger initialYawMax,
                                                  HamJet::Types::HJTypes::ThrustTremendouslyHighLonger initialSurgeAheadMax ) :
            SurgeAsternMax( initialSurgeAsternMax ),
            SwayMax( initialSwayMax ),
            YawMax( initialYawMax ),
            SurgeAheadMax( initialSurgeAheadMax )
        {}

        explicit VesselThrustAllocationEnvelope( HamJet::Data::Utilities::Unpacker& unpacker ) :
            SurgeAsternMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>( unpacker ) ),
            SwayMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>( unpacker ) ),
            YawMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TorqueTremendouslyHighLonger>( unpacker ) ),
            SurgeAheadMax( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger SurgeAsternMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger SwayMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawMax = HamJet::Types::Default<HamJet::Types::HJTypes::TorqueTremendouslyHighLonger>();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger SurgeAheadMax = HamJet::Types::Default<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::TorqueTremendouslyHighLonger>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::ThrustTremendouslyHighLonger>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( SurgeAsternMax ) &&
                   HamJet::Types::IsValid( SwayMax ) &&
                   HamJet::Types::IsValid( YawMax ) &&
                   HamJet::Types::IsValid( SurgeAheadMax );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( SurgeAsternMax ) &&
                   HamJet::Types::IsInRange( SwayMax ) &&
                   HamJet::Types::IsInRange( YawMax ) &&
                   HamJet::Types::IsInRange( SurgeAheadMax );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( SurgeAsternMax, packer );
            HamJet::Types::PackInto( SwayMax, packer );
            HamJet::Types::PackInto( YawMax, packer );
            HamJet::Types::PackInto( SurgeAheadMax, packer );
        }

    };

    bool operator==(const VesselThrustAllocationEnvelope& a, const VesselThrustAllocationEnvelope& b);
    bool operator!=(const VesselThrustAllocationEnvelope& a, const VesselThrustAllocationEnvelope& b);

    //*****************VESSEL AXIS CONTROL GAINS******************

    struct VesselAxisControlGains
    {
        VesselAxisControlGains() = default;


        constexpr VesselAxisControlGains( HamJet::Types::HJTypes::GainSuperHighLong initialPositionKp,
                                          HamJet::Types::HJTypes::GainTremendouslyHighLonger initialRateKp,
                                          HamJet::Types::HJTypes::GainTremendouslyHighLonger initialRateKi,
                                          HamJet::Types::HJTypes::GainSuperHighLong initialRateKaw,
                                          HamJet::Types::HJTypes::Ratio initialRateKfftb,
                                          HamJet::Types::HJTypes::Ratio initialRateKff ) :
            PositionKp( initialPositionKp ),
            RateKp( initialRateKp ),
            RateKi( initialRateKi ),
            RateKaw( initialRateKaw ),
            RateKfftb( initialRateKfftb ),
            RateKff( initialRateKff )
        {}

        explicit VesselAxisControlGains( HamJet::Data::Utilities::Unpacker& unpacker ) :
            PositionKp( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker ) ),
            RateKp( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker ) ),
            RateKi( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainTremendouslyHighLonger>( unpacker ) ),
            RateKaw( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::GainSuperHighLong>( unpacker ) ),
            RateKfftb( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker ) ),
            RateKff( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker ) )
        {}

        HamJet::Types::HJTypes::GainSuperHighLong PositionKp = HamJet::Types::Default<HamJet::Types::HJTypes::GainSuperHighLong>();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKp = HamJet::Types::Default<HamJet::Types::HJTypes::GainTremendouslyHighLonger>();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger RateKi = HamJet::Types::Default<HamJet::Types::HJTypes::GainTremendouslyHighLonger>();
        HamJet::Types::HJTypes::GainSuperHighLong RateKaw = HamJet::Types::Default<HamJet::Types::HJTypes::GainSuperHighLong>();
        HamJet::Types::HJTypes::Ratio RateKfftb = HamJet::Types::Default<HamJet::Types::HJTypes::Ratio>();
        HamJet::Types::HJTypes::Ratio RateKff = HamJet::Types::Default<HamJet::Types::HJTypes::Ratio>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::GainTremendouslyHighLonger>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::GainSuperHighLong>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( PositionKp ) &&
                   HamJet::Types::IsValid( RateKp ) &&
                   HamJet::Types::IsValid( RateKi ) &&
                   HamJet::Types::IsValid( RateKaw ) &&
                   HamJet::Types::IsValid( RateKfftb ) &&
                   HamJet::Types::IsValid( RateKff );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( PositionKp ) &&
                   HamJet::Types::IsInRange( RateKp ) &&
                   HamJet::Types::IsInRange( RateKi ) &&
                   HamJet::Types::IsInRange( RateKaw ) &&
                   HamJet::Types::IsInRange( RateKfftb ) &&
                   HamJet::Types::IsInRange( RateKff );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( PositionKp, packer );
            HamJet::Types::PackInto( RateKp, packer );
            HamJet::Types::PackInto( RateKi, packer );
            HamJet::Types::PackInto( RateKaw, packer );
            HamJet::Types::PackInto( RateKfftb, packer );
            HamJet::Types::PackInto( RateKff, packer );
        }

    };

    bool operator==(const VesselAxisControlGains& a, const VesselAxisControlGains& b);
    bool operator!=(const VesselAxisControlGains& a, const VesselAxisControlGains& b);

    //*****************VESSEL AXIS TIME INTERVALS******************

    struct VesselAxisTimeIntervals
    {
        VesselAxisTimeIntervals() = default;


        constexpr VesselAxisTimeIntervals( HamJet::Types::HJTypes::TimeInterval initialSurge,
                                           HamJet::Types::HJTypes::TimeInterval initialSway,
                                           HamJet::Types::HJTypes::TimeInterval initialYaw ) :
            Surge( initialSurge ),
            Sway( initialSway ),
            Yaw( initialYaw )
        {}

        explicit VesselAxisTimeIntervals( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Surge( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker ) ),
            Sway( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker ) ),
            Yaw( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeInterval>( unpacker ) )
        {}

        HamJet::Types::HJTypes::TimeInterval Surge = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
        HamJet::Types::HJTypes::TimeInterval Sway = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();
        HamJet::Types::HJTypes::TimeInterval Yaw = HamJet::Types::Default<HamJet::Types::HJTypes::TimeInterval>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::TimeInterval>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Surge ) &&
                   HamJet::Types::IsValid( Sway ) &&
                   HamJet::Types::IsValid( Yaw );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Surge ) &&
                   HamJet::Types::IsInRange( Sway ) &&
                   HamJet::Types::IsInRange( Yaw );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Surge, packer );
            HamJet::Types::PackInto( Sway, packer );
            HamJet::Types::PackInto( Yaw, packer );
        }

    };

    bool operator==(const VesselAxisTimeIntervals& a, const VesselAxisTimeIntervals& b);
    bool operator!=(const VesselAxisTimeIntervals& a, const VesselAxisTimeIntervals& b);

    //*****************JET OFFSET******************

    struct JetOffset
    {
        JetOffset() = default;


        constexpr JetOffset( HamJet::Types::HJTypes::LengthHigh initialInX,
                             HamJet::Types::HJTypes::Length initialInY ) :
            InX( initialInX ),
            InY( initialInY )
        {}

        explicit JetOffset( HamJet::Data::Utilities::Unpacker& unpacker ) :
            InX( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LengthHigh>( unpacker ) ),
            InY( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Length>( unpacker ) )
        {}

        HamJet::Types::HJTypes::LengthHigh InX = HamJet::Types::Default<HamJet::Types::HJTypes::LengthHigh>();
        HamJet::Types::HJTypes::Length InY = HamJet::Types::Default<HamJet::Types::HJTypes::Length>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::LengthHigh>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::Length>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( InX ) &&
                   HamJet::Types::IsValid( InY );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( InX ) &&
                   HamJet::Types::IsInRange( InY );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( InX, packer );
            HamJet::Types::PackInto( InY, packer );
        }

    };

    bool operator==(const JetOffset& a, const JetOffset& b);
    bool operator!=(const JetOffset& a, const JetOffset& b);

    //*****************SENSOR RATIO - HYDRAULIC EXTENSION PAIR******************

    struct SensorRatioHydraulicExtensionPair
    {
        SensorRatioHydraulicExtensionPair() = default;


        constexpr SensorRatioHydraulicExtensionPair( HamJet::Types::HJTypes::Ratio initialSensorRatio,
                                                     HamJet::Types::HJTypes::Position initialHydraulicExtension ) :
            SensorRatio( initialSensorRatio ),
            HydraulicExtension( initialHydraulicExtension )
        {}

        explicit SensorRatioHydraulicExtensionPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            SensorRatio( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Ratio>( unpacker ) ),
            HydraulicExtension( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Position>( unpacker ) )
        {}

        HamJet::Types::HJTypes::Ratio SensorRatio = HamJet::Types::Default<HamJet::Types::HJTypes::Ratio>();
        HamJet::Types::HJTypes::Position HydraulicExtension = HamJet::Types::Default<HamJet::Types::HJTypes::Position>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::Ratio>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::Position>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( SensorRatio ) &&
                   HamJet::Types::IsValid( HydraulicExtension );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( SensorRatio ) &&
                   HamJet::Types::IsInRange( HydraulicExtension );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( SensorRatio, packer );
            HamJet::Types::PackInto( HydraulicExtension, packer );
        }

    };

    bool operator==(const SensorRatioHydraulicExtensionPair& a, const SensorRatioHydraulicExtensionPair& b);
    bool operator!=(const SensorRatioHydraulicExtensionPair& a, const SensorRatioHydraulicExtensionPair& b);

    //*****************IPV4 ADDRESS******************

    struct IPv4Address
    {
        IPv4Address() = default;


        constexpr IPv4Address( uint8_t initialAddress0,
                               uint8_t initialAddress1,
                               uint8_t initialAddress2,
                               uint8_t initialAddress3 ) :
            Address0( initialAddress0 ),
            Address1( initialAddress1 ),
            Address2( initialAddress2 ),
            Address3( initialAddress3 )
        {}

        explicit IPv4Address( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Address0( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) ),
            Address1( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) ),
            Address2( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) ),
            Address3( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) )
        {}

        uint8_t Address0 = HamJet::Types::Default<uint8_t>();
        uint8_t Address1 = HamJet::Types::Default<uint8_t>();
        uint8_t Address2 = HamJet::Types::Default<uint8_t>();
        uint8_t Address3 = HamJet::Types::Default<uint8_t>();

        static constexpr uint32_t Width = 8 +
                                          8 +
                                          8 +
                                          8;

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Address0 ) &&
                   HamJet::Types::IsValid( Address1 ) &&
                   HamJet::Types::IsValid( Address2 ) &&
                   HamJet::Types::IsValid( Address3 );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Address0 ) &&
                   HamJet::Types::IsInRange( Address1 ) &&
                   HamJet::Types::IsInRange( Address2 ) &&
                   HamJet::Types::IsInRange( Address3 );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<uint8_t, 8>( Address0, packer );
            HamJet::Types::PackInto<uint8_t, 8>( Address1, packer );
            HamJet::Types::PackInto<uint8_t, 8>( Address2, packer );
            HamJet::Types::PackInto<uint8_t, 8>( Address3, packer );
        }

        static const IPv4Address Invalid;
    };

    bool operator==(const IPv4Address& a, const IPv4Address& b);
    bool operator!=(const IPv4Address& a, const IPv4Address& b);

    //*****************INPUT - DEMAND PAIR******************

    struct InputDemandPair
    {
        InputDemandPair() = default;


        constexpr InputDemandPair( HamJet::Types::HJTypes::PercentageUnipolar initialInput,
                                   HamJet::Types::HJTypes::PercentageUnipolar initialDemand ) :
            Input( initialInput ),
            Demand( initialDemand )
        {}

        explicit InputDemandPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Input( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker ) ),
            Demand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PercentageUnipolar>( unpacker ) )
        {}

        HamJet::Types::HJTypes::PercentageUnipolar Input = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageUnipolar>();
        HamJet::Types::HJTypes::PercentageUnipolar Demand = HamJet::Types::Default<HamJet::Types::HJTypes::PercentageUnipolar>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PercentageUnipolar>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Input ) &&
                   HamJet::Types::IsValid( Demand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Input ) &&
                   HamJet::Types::IsInRange( Demand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Input, packer );
            HamJet::Types::PackInto( Demand, packer );
        }

    };

    bool operator==(const InputDemandPair& a, const InputDemandPair& b);
    bool operator!=(const InputDemandPair& a, const InputDemandPair& b);

    //*****************PROPULSION POWER - GENSET CONTRIBUTION PAIR******************

    struct PropulsionPowerGensetContributionPair
    {
        PropulsionPowerGensetContributionPair() = default;


        constexpr PropulsionPowerGensetContributionPair( HamJet::Types::HJTypes::PowerUltraHigh initialRequiredPropulsionPower,
                                                         HamJet::Types::HJTypes::PowerUltraHigh initialGensetContribution ) :
            RequiredPropulsionPower( initialRequiredPropulsionPower ),
            GensetContribution( initialGensetContribution )
        {}

        explicit PropulsionPowerGensetContributionPair( HamJet::Data::Utilities::Unpacker& unpacker ) :
            RequiredPropulsionPower( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker ) ),
            GensetContribution( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PowerUltraHigh>( unpacker ) )
        {}

        HamJet::Types::HJTypes::PowerUltraHigh RequiredPropulsionPower = HamJet::Types::Default<HamJet::Types::HJTypes::PowerUltraHigh>();
        HamJet::Types::HJTypes::PowerUltraHigh GensetContribution = HamJet::Types::Default<HamJet::Types::HJTypes::PowerUltraHigh>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::PowerUltraHigh>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( RequiredPropulsionPower ) &&
                   HamJet::Types::IsValid( GensetContribution );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( RequiredPropulsionPower ) &&
                   HamJet::Types::IsInRange( GensetContribution );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( RequiredPropulsionPower, packer );
            HamJet::Types::PackInto( GensetContribution, packer );
        }

    };

    bool operator==(const PropulsionPowerGensetContributionPair& a, const PropulsionPowerGensetContributionPair& b);
    bool operator!=(const PropulsionPowerGensetContributionPair& a, const PropulsionPowerGensetContributionPair& b);

    //*****************MODBUS SOURCE BINDING******************

    struct ModbusSourceBinding
    {
        ModbusSourceBinding() = default;


        constexpr ModbusSourceBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialAddress,
                                       uint16_t initialSourceID ) :
            Address( initialAddress ),
            SourceID( initialSourceID )
        {}

        explicit ModbusSourceBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Address( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SourceID( HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress Address = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        uint16_t SourceID = HamJet::Types::Default<uint16_t>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          16;

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Address ) &&
                   HamJet::Types::IsValid( SourceID );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Address ) &&
                   HamJet::Types::IsInRange( SourceID );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Address, packer );
            HamJet::Types::PackInto<uint16_t, 16>( SourceID, packer );
        }

    };

    bool operator==(const ModbusSourceBinding& a, const ModbusSourceBinding& b);
    bool operator!=(const ModbusSourceBinding& a, const ModbusSourceBinding& b);

    //*****************DIO CONFIGURATION******************

    struct DIOConfiguration
    {
        DIOConfiguration() = default;


        constexpr DIOConfiguration( HamJet::Types::HJTypes::OutputFunction initialOutput,
                                    HamJet::Types::HJTypes::InputFunction initialInput,
                                    HamJet::Types::HJTypes::SwitchState initialActiveState,
                                    HamJet::Types::HJTypes::TimeIntervalVeryHigh initialPulseTime ) :
            Output( initialOutput ),
            Input( initialInput ),
            ActiveState( initialActiveState ),
            PulseTime( initialPulseTime )
        {}

        explicit DIOConfiguration( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Output( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::OutputFunction>( unpacker ) ),
            Input( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InputFunction>( unpacker ) ),
            ActiveState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SwitchState>( unpacker ) ),
            PulseTime( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::TimeIntervalVeryHigh>( unpacker ) )
        {}

        HamJet::Types::HJTypes::OutputFunction Output = HamJet::Types::Default<HamJet::Types::HJTypes::OutputFunction>();
        HamJet::Types::HJTypes::InputFunction Input = HamJet::Types::Default<HamJet::Types::HJTypes::InputFunction>();
        HamJet::Types::HJTypes::SwitchState ActiveState = HamJet::Types::Default<HamJet::Types::HJTypes::SwitchState>();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh PulseTime = HamJet::Types::Default<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::OutputFunction>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::InputFunction>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::SwitchState>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::TimeIntervalVeryHigh>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Output ) &&
                   HamJet::Types::IsValid( Input ) &&
                   HamJet::Types::IsValid( ActiveState ) &&
                   HamJet::Types::IsValid( PulseTime );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Output ) &&
                   HamJet::Types::IsInRange( Input ) &&
                   HamJet::Types::IsInRange( ActiveState ) &&
                   HamJet::Types::IsInRange( PulseTime );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Output, packer );
            HamJet::Types::PackInto( Input, packer );
            HamJet::Types::PackInto( ActiveState, packer );
            HamJet::Types::PackInto( PulseTime, packer );
        }

    };

    bool operator==(const DIOConfiguration& a, const DIOConfiguration& b);
    bool operator!=(const DIOConfiguration& a, const DIOConfiguration& b);

    //*****************ELECTRICAL SYSTEM INTERFACE IDENTIFIER******************

    struct ElectricalSystemInterfaceIdentifier
    {
        ElectricalSystemInterfaceIdentifier() = default;


        constexpr ElectricalSystemInterfaceIdentifier( HamJet::Types::HJTypes::ElectricalSystemScope initialPosition,
                                                       HamJet::Types::HJTypes::SystemInstance initialInstance ) :
            Position( initialPosition ),
            Instance( initialInstance )
        {}

        explicit ElectricalSystemInterfaceIdentifier( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Position( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker ) ),
            Instance( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SystemInstance>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ElectricalSystemScope Position = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
        HamJet::Types::HJTypes::SystemInstance Instance = HamJet::Types::Default<HamJet::Types::HJTypes::SystemInstance>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::SystemInstance>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Position ) &&
                   HamJet::Types::IsValid( Instance );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Position ) &&
                   HamJet::Types::IsInRange( Instance );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Position, packer );
            HamJet::Types::PackInto( Instance, packer );
        }

    };

    bool operator==(const ElectricalSystemInterfaceIdentifier& a, const ElectricalSystemInterfaceIdentifier& b);
    bool operator!=(const ElectricalSystemInterfaceIdentifier& a, const ElectricalSystemInterfaceIdentifier& b);

    //*****************ELECTRICAL SYSTEM SUB-CODE INSTANCE BASED******************

    struct ElectricalSystemSubCodeInstanceBased
    {
        ElectricalSystemSubCodeInstanceBased() = default;


        constexpr ElectricalSystemSubCodeInstanceBased( HamJet::Types::HJTypes::ElectricalSystemScope initialScope,
                                                        HamJet::Types::HJTypes::InstanceLonger initialInstance ) :
            Scope( initialScope ),
            Instance( initialInstance )
        {}

        explicit ElectricalSystemSubCodeInstanceBased( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Scope( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker ) ),
            Instance( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::InstanceLonger>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
        HamJet::Types::HJTypes::InstanceLonger Instance = HamJet::Types::Default<HamJet::Types::HJTypes::InstanceLonger>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::InstanceLonger>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Scope ) &&
                   HamJet::Types::IsValid( Instance );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Scope ) &&
                   HamJet::Types::IsInRange( Instance );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Scope, packer );
            HamJet::Types::PackInto( Instance, packer );
        }

    };

    bool operator==(const ElectricalSystemSubCodeInstanceBased& a, const ElectricalSystemSubCodeInstanceBased& b);
    bool operator!=(const ElectricalSystemSubCodeInstanceBased& a, const ElectricalSystemSubCodeInstanceBased& b);

    //*****************ELECTRICAL SYSTEM SUB-CODE SYSTEM BASED******************

    struct ElectricalSystemSubCodeSystemBased
    {
        ElectricalSystemSubCodeSystemBased() = default;


        constexpr ElectricalSystemSubCodeSystemBased( HamJet::Types::HJTypes::ElectricalSystemScope initialScope,
                                                      HamJet::Types::HJTypes::SystemInstance initialSystem,
                                                      HamJet::Types::HJTypes::SubSystemInstance initialSubSystem ) :
            Scope( initialScope ),
            System( initialSystem ),
            SubSystem( initialSubSystem )
        {}

        explicit ElectricalSystemSubCodeSystemBased( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Scope( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ElectricalSystemScope>( unpacker ) ),
            System( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SystemInstance>( unpacker ) ),
            SubSystem( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::SubSystemInstance>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::Default<HamJet::Types::HJTypes::ElectricalSystemScope>();
        HamJet::Types::HJTypes::SystemInstance System = HamJet::Types::Default<HamJet::Types::HJTypes::SystemInstance>();
        HamJet::Types::HJTypes::SubSystemInstance SubSystem = HamJet::Types::Default<HamJet::Types::HJTypes::SubSystemInstance>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ElectricalSystemScope>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::SystemInstance>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::SubSystemInstance>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Scope ) &&
                   HamJet::Types::IsValid( System ) &&
                   HamJet::Types::IsValid( SubSystem );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Scope ) &&
                   HamJet::Types::IsInRange( System ) &&
                   HamJet::Types::IsInRange( SubSystem );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Scope, packer );
            HamJet::Types::PackInto( System, packer );
            HamJet::Types::PackInto( SubSystem, packer );
        }

    };

    bool operator==(const ElectricalSystemSubCodeSystemBased& a, const ElectricalSystemSubCodeSystemBased& b);
    bool operator!=(const ElectricalSystemSubCodeSystemBased& a, const ElectricalSystemSubCodeSystemBased& b);


}
