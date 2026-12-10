/// Protocol level InTechCCLTypes data-types definition, version 0.21
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/InTechCCLTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::InTechCCLTypes
{
    // Enums

    enum class Discrete : uint8_t
    {
        // 0x0
        False = 0,
        // 0x1
        True,
        // 0x3
        SignalNotAvailable = 3,
    };

    const char* ToString(Discrete myDiscrete, bool abbreviated = false);
    Discrete StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::Discrete fallback);
    static constexpr uint8_t DiscreteWidth = 2;

    enum class ButtonState : uint8_t
    {
        // 0x0
        NotPressed = 0,
        // 0x1
        Pressed,
        // 0x2
        Error,
        // 0x3
        SignalNotAvailable,
    };

    const char* ToString(ButtonState myButtonState, bool abbreviated = false);
    ButtonState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::ButtonState fallback);
    static constexpr uint8_t ButtonStateWidth = 2;

    enum class SleepRequest : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        PreventSleep,
        // 0x2
        ForceSleep,
        // 0x3
        SignalNotAvailable,
    };

    const char* ToString(SleepRequest mySleepRequest, bool abbreviated = false);
    SleepRequest StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::SleepRequest fallback);
    static constexpr uint8_t SleepRequestWidth = 2;

    enum class SilentRequest : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        ForceSilent,
        // 0x3
        SignalNotAvailable = 3,
    };

    const char* ToString(SilentRequest mySilentRequest, bool abbreviated = false);
    SilentRequest StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::SilentRequest fallback);
    static constexpr uint8_t SilentRequestWidth = 2;

    enum class SwitchStateDemand : uint8_t
    {
        // 0x0
        Open = 0,
        // 0x1
        Closed,
        // 0x3
        SignalNotAvailable = 3,
    };

    const char* ToString(SwitchStateDemand mySwitchStateDemand, bool abbreviated = false);
    SwitchStateDemand StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::SwitchStateDemand fallback);
    static constexpr uint8_t SwitchStateDemandWidth = 2;

    enum class RestartSignal : uint8_t
    {
        // 0x0
        False = 0,
        // 0x1
        True,
        // 0x2
        Abort,
    };

    const char* ToString(RestartSignal myRestartSignal, bool abbreviated = false);
    RestartSignal StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::RestartSignal fallback);
    static constexpr uint8_t RestartSignalWidth = 2;

    enum class SwitchStateFeedback : uint8_t
    {
        // 0x0
        Open = 0,
        // 0x1
        Closed,
        // 0x2
        Error,
        // 0x3
        SignalNotAvailable,
    };

    const char* ToString(SwitchStateFeedback mySwitchStateFeedback, bool abbreviated = false);
    SwitchStateFeedback StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::SwitchStateFeedback fallback);
    static constexpr uint8_t SwitchStateFeedbackWidth = 2;

    enum class AggregatedSwitchStateFeedback : uint8_t
    {
        // 0x0: Both 0b00 and 0b11 are defined in the dbc as SNA.
        SignalNotAvailable0b00 = 0,
        // 0x1
        Low,
        // 0x2
        High,
        // 0x3: Both 0b00 and 0b11 are defined in the dbc as SNA.
        SignalNotAvailable0b11,
    };

    const char* ToString(AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback, bool abbreviated = false);
    AggregatedSwitchStateFeedback StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback fallback);
    static constexpr uint8_t AggregatedSwitchStateFeedbackWidth = 2;

    enum class FakeDisconnectDemand : uint8_t
    {
        // 0x0
        SignalNotAvailable = 0,
        // 0x1
        Default,
        // 0x2
        Disconnect,
    };

    const char* ToString(FakeDisconnectDemand myFakeDisconnectDemand, bool abbreviated = false);
    FakeDisconnectDemand StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::FakeDisconnectDemand fallback);
    static constexpr uint8_t FakeDisconnectDemandWidth = 2;

    enum class AirConditioningPrecondition : uint8_t
    {
        // 0x0
        OnlyWarmWaterandVentilation = 0,
        // 0x1
        HotWaterandHeating,
        // 0x2
        NoHotWaterCoolingorVent,
        // 0x3
        SignalNotAvailable,
    };

    const char* ToString(AirConditioningPrecondition myAirConditioningPrecondition, bool abbreviated = false);
    AirConditioningPrecondition StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::AirConditioningPrecondition fallback);
    static constexpr uint8_t AirConditioningPreconditionWidth = 2;

    enum class LockState : uint8_t
    {
        // 0x0
        LockOpen = 0,
        // 0x1
        LockClosed,
        // 0x2
        Error,
        // 0x3
        Moving,
        // 0x4
        Unclear,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(LockState myLockState, bool abbreviated = false);
    LockState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::LockState fallback);
    static constexpr uint8_t LockStateWidth = 4;

    enum class CCSPlugType : uint8_t
    {
        // 0x0
        NotConnected = 0,
        // 0x1
        Type1NotLatched,
        // 0x2
        Type1Latched,
        // 0x3
        Type2Connected13A,
        // 0x4
        Type2Connected20A,
        // 0x5
        Type2Connected32A,
        // 0x6
        Type2Connected63A,
        // 0xe
        Invalid = 14,
        // 0xf
        SignalNotAvailable,
    };

    const char* ToString(CCSPlugType myCCSPlugType, bool abbreviated = false);
    CCSPlugType StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::CCSPlugType fallback);
    static constexpr uint8_t CCSPlugTypeWidth = 4;

    enum class EVSEIDSequenceNumber : uint8_t
    {
        // 0x0
        EVSEID1 = 0,
        // 0x1
        EVSEID2,
        // 0x2
        EVSEID3,
        // 0x3
        EVSEID4,
        // 0x4
        EVSEID5,
        // 0x5
        EVSEID6,
        // 0x6
        muxLen,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(EVSEIDSequenceNumber myEVSEIDSequenceNumber, bool abbreviated = false);
    EVSEIDSequenceNumber StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber fallback);
    static constexpr uint8_t EVSEIDSequenceNumberWidth = 4;

    enum class CCLState : uint8_t
    {
        // 0x0
        StartUp = 0,
        // 0x1
        StandBy,
        // 0x2
        Connected,
        // 0x3
        Charging,
        // 0x4
        SafeState,
        // 0x5
        DiagnosticCCL,
        // 0x6
        DiagnosticCMS,
        // 0x7
        ACSleep,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(CCLState myCCLState, bool abbreviated = false);
    CCLState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::CCLState fallback);
    static constexpr uint8_t CCLStateWidth = 4;

    enum class WakeupReason : uint8_t
    {
        // 0x0
        Unknown = 0,
        // 0x1
        WU_IN,
        // 0x2
        PlugConnectRelease,
        // 0x3
        VCU_CAN,
        // 0x4
        CHARGING_CAN,
        // 0x5
        PlugConnect,
        // 0x6
        PlugRelease,
        // 0x7
        EVSE,
        // 0x8
        MCUFaultPin,
        // 0x9
        AutoWakeUp,
        // 0xa
        LongDurationTimer,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(WakeupReason myWakeupReason, bool abbreviated = false);
    WakeupReason StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::WakeupReason fallback);
    static constexpr uint8_t WakeupReasonWidth = 4;

    enum class EVSEACDCParameterID : uint8_t
    {
        // 0x0
        DCMaxDischargeValues = 0,
        // 0x1
        DCMinDischargeValues,
        // 0x2
        ACDCMinChargePower,
        // 0x3
        ACMaxChargePower,
        // 0x4
        ACPresentActivePower,
        // 0x5
        ACTargetActivePower,
        // 0x6
        ACTargetReactivePower,
        // 0x7
        muxLen,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(EVSEACDCParameterID myEVSEACDCParameterID, bool abbreviated = false);
    EVSEACDCParameterID StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::EVSEACDCParameterID fallback);
    static constexpr uint8_t EVSEACDCParameterIDWidth = 4;

    enum class HighVoltageSwitchState : uint8_t
    {
        // 0x0
        Open = 0,
        // 0x1
        ReadyToClose,
        // 0x2
        Closed,
        // 0x3
        Error,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(HighVoltageSwitchState myHighVoltageSwitchState, bool abbreviated = false);
    HighVoltageSwitchState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::HighVoltageSwitchState fallback);
    static constexpr uint8_t HighVoltageSwitchStateWidth = 4;

    enum class EVSEStatus : uint8_t
    {
        // 0x0
        EVSENotReady = 0,
        // 0x1
        EVSEReady,
        // 0x2
        EVSEShutdown,
        // 0x3
        EVSEUtilityInterruptEvent,
        // 0x4
        EVSEIsolationMonitoringActive,
        // 0x5
        EVSEEmergencyShutdown,
        // 0x6
        EVSEMalfunction,
        // 0xe
        Invalid = 14,
        // 0xf
        SignalNotAvailable,
    };

    const char* ToString(EVSEStatus myEVSEStatus, bool abbreviated = false);
    EVSEStatus StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::EVSEStatus fallback);
    static constexpr uint8_t EVSEStatusWidth = 4;

    enum class ChargingProtocol : uint8_t
    {
        // 0x0
        NotDefined = 0,
        // 0x1
        DIN70121,
        // 0x2
        ISO15118,
        // 0x3
        NotSupported,
        // 0x4
        ISO1511820DC,
        // 0x5
        ISO1511820AC,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(ChargingProtocol myChargingProtocol, bool abbreviated = false);
    ChargingProtocol StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::ChargingProtocol fallback);
    static constexpr uint8_t ChargingProtocolWidth = 4;

    enum class ChargingMode : uint8_t
    {
        // 0x0
        None = 0,
        // 0x1
        NotSupported,
        // 0x2
        Mode1,
        // 0x3
        Mode2,
        // 0x4
        Mode3,
        // 0x5
        Mode4,
        // 0x7
        SignalNotAvailable = 7,
    };

    const char* ToString(ChargingMode myChargingMode, bool abbreviated = false);
    ChargingMode StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::ChargingMode fallback);
    static constexpr uint8_t ChargingModeWidth = 4;

    enum class PlugState : uint8_t
    {
        // 0x0
        NoPlug = 0,
        // 0x1
        PlugPresent,
        // 0x2
        ACPlugPresent,
        // 0x3
        Defect,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(PlugState myPlugState, bool abbreviated = false);
    PlugState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::PlugState fallback);
    static constexpr uint8_t PlugStateWidth = 4;

    enum class EVSEState : uint8_t
    {
        // 0x0
        Default = 0,
        // 0x1
        Init,
        // 0x2
        Authentification,
        // 0x3
        Parameter,
        // 0x4
        Isolation,
        // 0x5
        PreCharge,
        // 0x6
        Charge,
        // 0x7
        Welding,
        // 0x8
        StopCharge,
        // 0x9
        SessionStop,
        // 0xa
        ShutOff,
        // 0xb
        Paused,
        // 0xc
        Error,
        // 0xd
        Resume,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(EVSEState myEVSEState, bool abbreviated = false);
    EVSEState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::EVSEState fallback);
    static constexpr uint8_t EVSEStateWidth = 4;

    enum class VDV261VehicleConditioningParameterID : uint8_t
    {
        // 0x0
        MultiplexedMessageNo0 = 0,
        // 0x1
        MultiplexedMessageNo1,
        // 0x2
        MultiplexedMessageNo2,
        // 0x3
        MultiplexedMessageNo3,
        // 0x4
        MultiplexedMessageNo4,
        // 0xf
        SignalNotAvailable = 15,
    };

    const char* ToString(VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID, bool abbreviated = false);
    VDV261VehicleConditioningParameterID StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID fallback);
    static constexpr uint8_t VDV261VehicleConditioningParameterIDWidth = 4;

    enum class ControlPilotState : uint8_t
    {
        // 0x0
        A = 0,
        // 0x1
        B,
        // 0x2
        C,
        // 0x3
        D,
        // 0x4
        E,
        // 0x5
        F,
        // 0xe
        Invalid = 14,
        // 0xf
        SignalNotAvailable,
    };

    const char* ToString(ControlPilotState myControlPilotState, bool abbreviated = false);
    ControlPilotState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::ControlPilotState fallback);
    static constexpr uint8_t ControlPilotStateWidth = 4;

    enum class VCUErrorNumber : uint8_t
    {
        // 0x0
        NoError = 0,
        // 0x1
        FailedRESSTemperatureInhibit,
        // 0x2
        FailedEVShiftPosition,
        // 0x3
        FailedChargerConnectorLockFault,
        // 0x4
        FailedEVRESSMalfunction,
        // 0x5
        FailedChargingCurrentDiff,
        // 0x6
        FailedChargingVoltageOOR,
        // 0x7
        ReservedA,
        // 0x8
        ReservedB,
        // 0x9
        ReservedC,
        // 0xa: Incom-patible? -plete?
        FailedChargingSystemIncom,
        // 0xb
        NoData,
    };

    const char* ToString(VCUErrorNumber myVCUErrorNumber, bool abbreviated = false);
    VCUErrorNumber StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::VCUErrorNumber fallback);
    static constexpr uint8_t VCUErrorNumberWidth = 4;

    // Precondition here is in the sense of VDV261, where the EVSE supplies power to "precondition" the vehicle for passengers: i.e. Hotel for Air Con/Heating, etc.
    // It is not Precondition in the usual logical sense of "A is a precondition for B"
    enum class EVSEPrecondition : uint8_t
    {
        // 0x0
        No = 0,
        // 0x1
        Yes,
        // 0xff
        SignalNotAvailable = 255,
    };

    const char* ToString(EVSEPrecondition myEVSEPrecondition, bool abbreviated = false);
    EVSEPrecondition StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::EVSEPrecondition fallback);
    static constexpr uint8_t EVSEPreconditionWidth = 8;

    enum class CCLErrorNumber : uint16_t
    {
        // 0x0
        NoError = 0,
        // 0x1: [sic]
        CommnicationIncompatible,
        // 0x2
        CommunicationIntermitted,
        // 0x3
        PlugNotDetected,
        // 0x4: [sic]
        TemperatureToHigh,
        // 0x5
        IsolationError,
        // 0x6
        PaymentIncompatible,
        // 0x7
        PreChargeError,
        // 0x8
        UnknownDCTemperature,
        // 0x9
        LockingNotPossible,
        // 0xa
        SECCError,
        // 0xb
        HVReadyTimeout,
        // 0xc
        IsolationTimeout,
        // 0xd
        HVSWTimeout,
        // 0xe
        UnknownACTemperature,
        // 0xf
        UnknownSwitchState,
        // 0x10
        UnknownStatemachineState,
        // 0x11
        LockLost,
        // 0x12
        ReverseCurrentFlowOverLimit,
        // 0x13
        EmergencyDisconnectReceived,
        // 0x14
        CPValueOutOfRange,
        // 0x15
        HVSWStartupError,
        // 0x16
        S2OpenRequestReceived,
        // 0x17
        MinCurrentIncompatible,
        // 0x18
        MinVoltageIncompatible,
        // 0x19
        MaxVoltageIncompatible,
        // 0x1a
        StopReceivedByCommunication,
        // 0x1b
        ExternalSwitchFailure,
        // 0x1c
        MissingLockPermission,
        // 0x1d
        MissingEVMaxCurrent,
        // 0x1e
        MissingEVMaxVoltage,
        // 0x1f
        MissingDCHighLevelCommunication,
        // 0x20
        MissingEVSELimits,
        // 0x21
        UnknownVehicleVoltage,
        // 0x22
        UnknownInletVoltage,
        // 0x23
        UnknownChargingCurrent,
        // 0x24
        VCUCANComIntermitted,
        // 0x25
        CHARGINGCANComIntermitted,
        // 0x26
        PPMeasuringError,
        // 0x27: [sic]
        BCBNotSucessful,
        // 0x28
        NormalShutdownTimeout,
        // 0x29: Was Communication Stack Error
        EVErrorDetected,
        // 0x2a
        MissingCpSignal,
        // 0x2b
        EVSEIncompatible,
        // 0x2c
        MissingChargePermission,
        // 0x2d
        WeldingSequenceError,
        // 0x2e
        UnlockPermissionFailure,
        // 0x2f
        WeldingTimeout,
        // 0x30: [sic]
        LostOfHvReady,
        // 0x31
        ACUnintendedUnlockpermisson,
        // 0x32
        SwitchNotClosedWhileCharging,
        // 0x33
        LockError,
        // 0x34
        UnknownEVSOC,
        // 0x35
        EVSEBABNotSuccessful,
        // 0x36
        CMSCommunicationIntermitted,
        // 0x37
        HLCProtocolIssue,
        // 0x38
        SLACCommunicationError,
        // 0x39
        VDV261CommunicationIssue,
        // 0x3a
        DutyCycleStartUpIssue,
        // 0x3b
        CertificateIssue,
        // 0x63: Appl->Application?
        SafeStateApplStateError = 99,
        // 0x64
        SafeStateSwitchCtrl,
        // 0x65
        SafeStateInletCtrl,
        // 0x66
        SafeStateTempCtrl,
        // 0x67
        SafeStateCPPlugCtrl,
        // 0x68
        SafeStateNoLockWhileHV,
        // 0x69
        SafeStateNegativeCurrentWhileCharging,
        // 0x6a
        SafeStateOvertemp,
        // 0x6b
        SafeStateNoPlugWhileCharging,
        // 0x6c
        SafeStateOvervoltage,
        // 0x6d
        SafeStateUndervoltage,
        // 0x6e
        SafeStateOvercurrent,
        // 0x6f
        SafeStateE2EProtectionCRC,
        // 0x70
        SafeStateE2EProtectionSEQ,
        // 0x71
        SafeStatePlatformOvertemperature,
        // 0x72
        SafeStateEmergencyDisconnect,
        // 0x73
        SafeStateParamCheck,
        // 0x74
        SafeStateOutDatedBootloader,
        // 0x75
        SafeStateInterlockCtrl,
        // 0x76
        SafeStateSafetySupervisor,
        // 0x77
        SafeStateInternalSupply,
        // 0xffff
        SignalNotAvailable = 65535,
    };

    const char* ToString(CCLErrorNumber myCCLErrorNumber, bool abbreviated = false);
    CCLErrorNumber StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::CCLErrorNumber fallback);
    static constexpr uint8_t CCLErrorNumberWidth = 16;

    enum class VDV261ChargeState : uint16_t
    {
        // 0x0
        ReadyToCharge = 0,
        // 0x1
        Charging,
        // 0x2
        ChargingImpossible,
        // 0xff
        SignalNotAvailable = 255,
    };

    const char* ToString(VDV261ChargeState myVDV261ChargeState, bool abbreviated = false);
    VDV261ChargeState StringTo(const char* pinput, HamJet::Types::InTechCCLTypes::VDV261ChargeState fallback);
    static constexpr uint8_t VDV261ChargeStateWidth = 16;


    // Types

    // ****************ISO15118-20 LIMIT SETTINGS PARAMETER ID******************

    class ISO1511820LimitSettingsParameterID
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4u };

        static constexpr auto Span = 4u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ISO1511820LimitSettingsParameterID myISO1511820LimitSettingsParameterID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ISO1511820LimitSettingsParameterID FromConstant( T value )
        {
            return ISO1511820LimitSettingsParameterID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr ISO1511820LimitSettingsParameterID() : _value( FromConstant( 0 ) ) { }

        explicit ISO1511820LimitSettingsParameterID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ISO1511820LimitSettingsParameterID(BaseT value) : _value( value ) { }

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

    // ****************COUNTER, SHORT******************

    // A value from 0 to 15, usually as a wrapping sequence counter
    class CounterShort
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 15u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 15u };

        static constexpr auto Span = 15u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CounterShort myCounterShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CounterShort FromConstant( T value )
        {
            return CounterShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr CounterShort() : _value( FromConstant( 0 ) ) { }

        explicit CounterShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CounterShort( BaseT value ) : _value( value ) { }
        constexpr CounterShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CounterShort operator+( const CounterShort& other ) const
        {
            return CounterShort( _value + other._value );
        }

        CounterShort operator-( const CounterShort& other ) const
        {
            return CounterShort( _value - other._value );
        }

        // Pre-increment
        CounterShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        CounterShort operator++(int)
        {
            CounterShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        CounterShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        CounterShort operator--(int)
        {
            CounterShort original( _value );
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

    // ****************POWER SCHEDULE INDEX******************

    // Actually works like a bitmask, but the values aren't defined in the dbc.
    class PowerScheduleIndex
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x1: 0b01
            Scheduled = 1,
            // 0x2: 0b10
            Dynamic,
            // 0x3: 0b11
            Both,
            // 0xff: was: Description for the value '0x0'
            SignalNotAvailable = 255,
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

        static const char* ToString(PowerScheduleIndex myPowerScheduleIndex);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerScheduleIndex FromConstant( T value )
        {
            return PowerScheduleIndex{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr PowerScheduleIndex() : _value( PowerScheduleIndex::Values::SignalNotAvailable ) { }

        explicit PowerScheduleIndex( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerScheduleIndex( BaseT value ) : _value( value ) { }
        constexpr PowerScheduleIndex( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerScheduleIndex operator+( const PowerScheduleIndex& other ) const
        {
            return PowerScheduleIndex( _value + other._value );
        }

        PowerScheduleIndex operator-( const PowerScheduleIndex& other ) const
        {
            return PowerScheduleIndex( _value - other._value );
        }

        // Pre-increment
        PowerScheduleIndex& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerScheduleIndex operator++(int)
        {
            PowerScheduleIndex original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerScheduleIndex& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerScheduleIndex operator--(int)
        {
            PowerScheduleIndex original( _value );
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
                case PowerScheduleIndex::Scheduled:
                case PowerScheduleIndex::Dynamic:
                case PowerScheduleIndex::Both:
                case PowerScheduleIndex::SignalNotAvailable:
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

    // ****************EVSE FINAL ID SEGMENT, TRUNCATED******************

    class EVSEFinalIDSegmentTruncated
    {
    public:
        static constexpr uint8_t Width = 24;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 16777215u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 16777215u };

        static constexpr auto Span = 16777215u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(EVSEFinalIDSegmentTruncated myEVSEFinalIDSegmentTruncated);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr EVSEFinalIDSegmentTruncated FromConstant( T value )
        {
            return EVSEFinalIDSegmentTruncated{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr EVSEFinalIDSegmentTruncated() : _value( FromConstant( 0 ) ) { }

        explicit EVSEFinalIDSegmentTruncated( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit EVSEFinalIDSegmentTruncated( BaseT value ) : _value( value ) { }
        constexpr EVSEFinalIDSegmentTruncated( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        EVSEFinalIDSegmentTruncated operator+( const EVSEFinalIDSegmentTruncated& other ) const
        {
            return EVSEFinalIDSegmentTruncated( _value + other._value );
        }

        EVSEFinalIDSegmentTruncated operator-( const EVSEFinalIDSegmentTruncated& other ) const
        {
            return EVSEFinalIDSegmentTruncated( _value - other._value );
        }

        // Pre-increment
        EVSEFinalIDSegmentTruncated& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        EVSEFinalIDSegmentTruncated operator++(int)
        {
            EVSEFinalIDSegmentTruncated original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        EVSEFinalIDSegmentTruncated& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        EVSEFinalIDSegmentTruncated operator--(int)
        {
            EVSEFinalIDSegmentTruncated original( _value );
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

    // ****************VDC261 FINAL ID SEGMENT, TRUNCATED******************

    class VDC261FinalIDSegmentTruncated
    {
    public:
        static constexpr uint8_t Width = 24;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffff
            SignalNotAvailable = 16777215,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 16777215u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 16777215u };

        static constexpr auto Span = 16777215u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VDC261FinalIDSegmentTruncated myVDC261FinalIDSegmentTruncated);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VDC261FinalIDSegmentTruncated FromConstant( T value )
        {
            return VDC261FinalIDSegmentTruncated{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr VDC261FinalIDSegmentTruncated() : _value( FromConstant( 0 ) ) { }

        explicit VDC261FinalIDSegmentTruncated( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit VDC261FinalIDSegmentTruncated( BaseT value ) : _value( value ) { }
        constexpr VDC261FinalIDSegmentTruncated( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        VDC261FinalIDSegmentTruncated operator+( const VDC261FinalIDSegmentTruncated& other ) const
        {
            return VDC261FinalIDSegmentTruncated( _value + other._value );
        }

        VDC261FinalIDSegmentTruncated operator-( const VDC261FinalIDSegmentTruncated& other ) const
        {
            return VDC261FinalIDSegmentTruncated( _value - other._value );
        }

        // Pre-increment
        VDC261FinalIDSegmentTruncated& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        VDC261FinalIDSegmentTruncated operator++(int)
        {
            VDC261FinalIDSegmentTruncated original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        VDC261FinalIDSegmentTruncated& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        VDC261FinalIDSegmentTruncated operator--(int)
        {
            VDC261FinalIDSegmentTruncated original( _value );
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
                case VDC261FinalIDSegmentTruncated::SignalNotAvailable:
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

    // ****************CHECKSUM, 32******************

    class Checksum32
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967295u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967295u };

        static constexpr auto Span = 4294967295u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Checksum32 myChecksum32);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Checksum32 FromConstant( T value )
        {
            return Checksum32{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr Checksum32() : _value( Checksum32::Values::SignalNotAvailable ) { }

        explicit Checksum32( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Checksum32( BaseT value ) : _value( value ) { }
        constexpr Checksum32( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Checksum32 operator+( const Checksum32& other ) const
        {
            return Checksum32( _value + other._value );
        }

        Checksum32 operator-( const Checksum32& other ) const
        {
            return Checksum32( _value - other._value );
        }

        // Pre-increment
        Checksum32& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Checksum32 operator++(int)
        {
            Checksum32 original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Checksum32& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Checksum32 operator--(int)
        {
            Checksum32 original( _value );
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
                case Checksum32::SignalNotAvailable:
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

    class UnixTime
    {
    public:
        static constexpr uint8_t Width = 48;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint64_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 281474976710655u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 281474976710655u };

        static constexpr auto Span = 281474976710655u;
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

        // Well defined default: 0  s
        constexpr UnixTime() : _value( FromConstant( 0 ) ) { }

        explicit UnixTime( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit UnixTime( BaseT value ) : _value( value ) { }
        constexpr UnixTime( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        UnixTime operator+( const UnixTime& other ) const
        {
            return UnixTime( _value + other._value );
        }

        UnixTime operator-( const UnixTime& other ) const
        {
            return UnixTime( _value - other._value );
        }

        // Pre-increment
        UnixTime& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        UnixTime operator++(int)
        {
            UnixTime original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        UnixTime& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        UnixTime operator--(int)
        {
            UnixTime original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint64_t() const { return _value; }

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

    // ****************ID SEGMENT******************

    class IDSegment
    {
    public:
        static constexpr uint8_t Width = 56;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint64_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 72057594037927904u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 72057594037927904u };

        static constexpr auto Span = 72057594037927904u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(IDSegment myIDSegment);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr IDSegment FromConstant( T value )
        {
            return IDSegment{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr IDSegment() : _value( FromConstant( 0 ) ) { }

        explicit IDSegment( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit IDSegment( BaseT value ) : _value( value ) { }
        constexpr IDSegment( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        IDSegment operator+( const IDSegment& other ) const
        {
            return IDSegment( _value + other._value );
        }

        IDSegment operator-( const IDSegment& other ) const
        {
            return IDSegment( _value - other._value );
        }

        // Pre-increment
        IDSegment& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        IDSegment operator++(int)
        {
            IDSegment original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        IDSegment& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        IDSegment operator--(int)
        {
            IDSegment original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint64_t() const { return _value; }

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

    // ****************DUTY CYCLE******************

    // Duty Cycle from 0% to 100% with 1% resolution.
    class DutyCycle
    {
    public:
        static constexpr uint8_t Width = 7;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x7e
            Invalid = 126,
            // 0x7f
            SignalNotAvailable,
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

        static const char* ToString(DutyCycle myDutyCycle);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DutyCycle FromConstant( T value )
        {
            return DutyCycle{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr DutyCycle() : _value( DutyCycle::Values::SignalNotAvailable ) { }

        explicit DutyCycle( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit DutyCycle( BaseT value ) : _value( value ) { }
        constexpr DutyCycle( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        DutyCycle operator+( const DutyCycle& other ) const
        {
            return DutyCycle( _value + other._value );
        }

        DutyCycle operator-( const DutyCycle& other ) const
        {
            return DutyCycle( _value - other._value );
        }

        // Pre-increment
        DutyCycle& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        DutyCycle operator++(int)
        {
            DutyCycle original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        DutyCycle& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        DutyCycle operator--(int)
        {
            DutyCycle original( _value );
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
                case DutyCycle::Invalid:
                case DutyCycle::SignalNotAvailable:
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

    // ****************STATE OF CHARGE******************

    // Percentage of SoC from 0% to 100% with 0.5% resolution.
    class StateOfCharge
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            SignalNotAvailable = 255,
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

        static const char* ToString(StateOfCharge myStateOfCharge);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr StateOfCharge FromConstant( T value )
        {
            return StateOfCharge{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr StateOfCharge() : _value( StateOfCharge::Values::SignalNotAvailable ) { }

        explicit StateOfCharge( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit StateOfCharge( BaseT value ) : _value( value ) { }
        constexpr StateOfCharge( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        StateOfCharge operator+( const StateOfCharge& other ) const
        {
            return StateOfCharge( _value + other._value );
        }

        StateOfCharge operator-( const StateOfCharge& other ) const
        {
            return StateOfCharge( _value - other._value );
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
                case StateOfCharge::SignalNotAvailable:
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

    // ****************LED BRIGHTNESS******************

    // LED Brightness from 0% to 100% with 0.1% resolution.
    class LEDBrightness
    {
    public:
        static constexpr uint8_t Width = 10;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3ff
            SignalNotAvailable = 1023,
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

        static const char* ToString(LEDBrightness myLEDBrightness);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LEDBrightness FromConstant( T value )
        {
            return LEDBrightness{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr LEDBrightness() : _value( LEDBrightness::Values::SignalNotAvailable ) { }

        explicit LEDBrightness( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit LEDBrightness( BaseT value ) : _value( value ) { }
        constexpr LEDBrightness( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        LEDBrightness operator+( const LEDBrightness& other ) const
        {
            return LEDBrightness( _value + other._value );
        }

        LEDBrightness operator-( const LEDBrightness& other ) const
        {
            return LEDBrightness( _value - other._value );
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
                case LEDBrightness::SignalNotAvailable:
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

    // ****************RAMP RATE******************

    class RampRate
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %/min";
        static constexpr auto& Units = u8" %/min";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff: was: Description for the value '0x0'
            SignalNotAvailable = 255,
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

        static const char* ToString(RampRate myRampRate);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RampRate FromConstant( T value )
        {
            return RampRate{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 255  %/min
        constexpr RampRate() : _value( FromConstant( 255 ) ) { }

        explicit RampRate( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit RampRate( BaseT value ) : _value( value ) { }
        constexpr RampRate( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        RampRate operator+( const RampRate& other ) const
        {
            return RampRate( _value + other._value );
        }

        RampRate operator-( const RampRate& other ) const
        {
            return RampRate( _value - other._value );
        }

        // Pre-increment
        RampRate& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        RampRate operator++(int)
        {
            RampRate original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        RampRate& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        RampRate operator--(int)
        {
            RampRate original( _value );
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
                case RampRate::SignalNotAvailable:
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

    // ****************CURRENT, VERY LOW, SHORT******************

    // Current from 0A to 50A with 200mA resolution.
    class CurrentVeryLowShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 5u;
        static constexpr auto ScaleMul = 5u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CurrentVeryLowShort myCurrentVeryLowShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentVeryLowShort FromConstant( T value )
        {
            return CurrentVeryLowShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr CurrentVeryLowShort() : _value( CurrentVeryLowShort::Values::SignalNotAvailable ) { }

        explicit CurrentVeryLowShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentVeryLowShort( BaseT value ) : _value( value ) { }
        constexpr CurrentVeryLowShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentVeryLowShort operator+( const CurrentVeryLowShort& other ) const
        {
            return CurrentVeryLowShort( _value + other._value );
        }

        CurrentVeryLowShort operator-( const CurrentVeryLowShort& other ) const
        {
            return CurrentVeryLowShort( _value - other._value );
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
                case CurrentVeryLowShort::SignalNotAvailable:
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

    // Current from 0A to 3,276A with 100mA resolution.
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
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32760u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32760u };

        static constexpr auto Span = 32760u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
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

        // Well defined default: SignalNotAvailable
        constexpr Current() : _value( Current::Values::SignalNotAvailable ) { }

        explicit Current( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Current( BaseT value ) : _value( value ) { }
        constexpr Current( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Current operator+( const Current& other ) const
        {
            return Current( _value + other._value );
        }

        Current operator-( const Current& other ) const
        {
            return Current( _value - other._value );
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
                case Current::SignalNotAvailable:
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

    // Current from -3,250A to 3,250A with 100mA resolution.
    class CurrentBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65000u };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = -32500;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CurrentBipolar myCurrentBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolar FromConstant( T value )
        {
            constexpr auto offsetAbs = 32500u;
            return CurrentBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr CurrentBipolar() : _value( CurrentBipolar::Values::SignalNotAvailable ) { }

        explicit CurrentBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentBipolar( BaseT value ) : _value( value ) { }
        constexpr CurrentBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentBipolar operator+( const CurrentBipolar& other ) const
        {
            return CurrentBipolar( _value + other._value );
        }

        CurrentBipolar operator-( const CurrentBipolar& other ) const
        {
            return CurrentBipolar( _value - other._value );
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
                case CurrentBipolar::SignalNotAvailable:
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

    // ****************CURRENT, HIGH******************

    // Current from 0A to 6,500A with 100mA resolution.
    class CurrentHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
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

        static const char* ToString(CurrentHigh myCurrentHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentHigh FromConstant( T value )
        {
            return CurrentHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr CurrentHigh() : _value( CurrentHigh::Values::SignalNotAvailable ) { }

        explicit CurrentHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentHigh( BaseT value ) : _value( value ) { }
        constexpr CurrentHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentHigh operator+( const CurrentHigh& other ) const
        {
            return CurrentHigh( _value + other._value );
        }

        CurrentHigh operator-( const CurrentHigh& other ) const
        {
            return CurrentHigh( _value - other._value );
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
                case CurrentHigh::SignalNotAvailable:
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

    // ****************CURRENT, DISCHARGE******************

    // Current from 0 to 3,250A with 100mA resolution.
    //
    // Not standard HJ convention naming, but this has the same range as the negative values as Current, Bipolar, and is only used for Discharge.
    // It seems like this type has been deliberately chosen to be convenient like this, so this naming reflects that.
    class CurrentDischarge
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32500u };

        static constexpr auto Span = 32500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CurrentDischarge myCurrentDischarge);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentDischarge FromConstant( T value )
        {
            return CurrentDischarge{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr CurrentDischarge() : _value( CurrentDischarge::Values::SignalNotAvailable ) { }

        explicit CurrentDischarge( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentDischarge( BaseT value ) : _value( value ) { }
        constexpr CurrentDischarge( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentDischarge operator+( const CurrentDischarge& other ) const
        {
            return CurrentDischarge( _value + other._value );
        }

        CurrentDischarge operator-( const CurrentDischarge& other ) const
        {
            return CurrentDischarge( _value - other._value );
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
                case CurrentDischarge::SignalNotAvailable:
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

    // ****************TEMPERATURE, AMBIENT******************

    class TemperatureAmbient
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "  C";
        static constexpr auto& Units = u8" \u00B0C";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = -50;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TemperatureAmbient myTemperatureAmbient);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureAmbient FromConstant( T value )
        {
            constexpr auto offsetAbs = 50u;
            return TemperatureAmbient{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr TemperatureAmbient() : _value( TemperatureAmbient::Values::SignalNotAvailable ) { }

        explicit TemperatureAmbient( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TemperatureAmbient( BaseT value ) : _value( value ) { }
        constexpr TemperatureAmbient( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TemperatureAmbient operator+( const TemperatureAmbient& other ) const
        {
            return TemperatureAmbient( _value + other._value );
        }

        TemperatureAmbient operator-( const TemperatureAmbient& other ) const
        {
            return TemperatureAmbient( _value - other._value );
        }

        // Pre-increment
        TemperatureAmbient& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TemperatureAmbient operator++(int)
        {
            TemperatureAmbient original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TemperatureAmbient& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TemperatureAmbient operator--(int)
        {
            TemperatureAmbient original( _value );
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
                case TemperatureAmbient::SignalNotAvailable:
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

    // ****************TEMPERATURE******************

    // Temperature from -50 degrees-Celsius to 150 degrees-Celsius with 0.1 degrees-Celsius resolution.
    class Temperature
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "  C";
        static constexpr auto& Units = u8" \u00B0C";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffe1
            High = 65505,
            // 0xfff0
            Low = 65520,
            // 0xfffe
            Error = 65534,
            // 0xffff
            SignalNotAvailable,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2000u };

        static constexpr auto Span = 2000u;
        static constexpr auto Offset = -500;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Temperature myTemperature);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Temperature FromConstant( T value )
        {
            constexpr auto offsetAbs = 500u;
            return Temperature{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr Temperature() : _value( Temperature::Values::SignalNotAvailable ) { }

        explicit Temperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Temperature( BaseT value ) : _value( value ) { }
        constexpr Temperature( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Temperature operator+( const Temperature& other ) const
        {
            return Temperature( _value + other._value );
        }

        Temperature operator-( const Temperature& other ) const
        {
            return Temperature( _value - other._value );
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
                case Temperature::High:
                case Temperature::Low:
                case Temperature::Error:
                case Temperature::SignalNotAvailable:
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

    class Frequency
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " Hz";
        static constexpr auto& Units = u8" Hz";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            SignalNotAvailable = 4095,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4094u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4094u };

        static constexpr auto Span = 4094u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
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

        // Well defined default: SignalNotAvailable
        constexpr Frequency() : _value( Frequency::Values::SignalNotAvailable ) { }

        explicit Frequency( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Frequency( BaseT value ) : _value( value ) { }
        constexpr Frequency( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Frequency operator+( const Frequency& other ) const
        {
            return Frequency( _value + other._value );
        }

        Frequency operator-( const Frequency& other ) const
        {
            return Frequency( _value - other._value );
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
                case Frequency::SignalNotAvailable:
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

    // ****************RESISTANCE, SHORT******************

    class ResistanceShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 20u;

        static const char* ToString(ResistanceShort myResistanceShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ResistanceShort FromConstant( T value )
        {
            return ResistanceShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr ResistanceShort() : _value( ResistanceShort::Values::SignalNotAvailable ) { }

        explicit ResistanceShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit ResistanceShort( BaseT value ) : _value( value ) { }
        constexpr ResistanceShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        ResistanceShort operator+( const ResistanceShort& other ) const
        {
            return ResistanceShort( _value + other._value );
        }

        ResistanceShort operator-( const ResistanceShort& other ) const
        {
            return ResistanceShort( _value - other._value );
        }

        // Pre-increment
        ResistanceShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        ResistanceShort operator++(int)
        {
            ResistanceShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        ResistanceShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        ResistanceShort operator--(int)
        {
            ResistanceShort original( _value );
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
                case ResistanceShort::SignalNotAvailable:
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

    // ****************RESISTANCE******************

    class Resistance
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            VALIDHIGH = 65533,
            // 0xfffe
            Error,
            // 0xffff
            SignalNotAvailable,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 1600u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 1600u };

        static constexpr auto Span = 1600u;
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

        // Well defined default: SignalNotAvailable
        constexpr Resistance() : _value( Resistance::Values::SignalNotAvailable ) { }

        explicit Resistance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Resistance( BaseT value ) : _value( value ) { }
        constexpr Resistance( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Resistance operator+( const Resistance& other ) const
        {
            return Resistance( _value + other._value );
        }

        Resistance operator-( const Resistance& other ) const
        {
            return Resistance( _value - other._value );
        }

        // Pre-increment
        Resistance& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Resistance operator++(int)
        {
            Resistance original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Resistance& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Resistance operator--(int)
        {
            Resistance original( _value );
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
                case Resistance::VALIDHIGH:
                case Resistance::Error:
                case Resistance::SignalNotAvailable:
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

    // Voltage from 0A to 6,500V with 100mV resolution.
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
            SignalNotAvailable = 65535,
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

        static const char* ToString(Voltage myVoltage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr Voltage() : _value( Voltage::Values::SignalNotAvailable ) { }

        explicit Voltage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Voltage( BaseT value ) : _value( value ) { }
        constexpr Voltage( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Voltage operator+( const Voltage& other ) const
        {
            return Voltage( _value + other._value );
        }

        Voltage operator-( const Voltage& other ) const
        {
            return Voltage( _value - other._value );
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
                case Voltage::SignalNotAvailable:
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

    // ****************VOLTAGE, REDUCED RANGE******************

    class VoltageReducedRange
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32760u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32760u };

        static constexpr auto Span = 32760u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageReducedRange myVoltageReducedRange);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageReducedRange FromConstant( T value )
        {
            return VoltageReducedRange{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr VoltageReducedRange() : _value( VoltageReducedRange::Values::SignalNotAvailable ) { }

        explicit VoltageReducedRange( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit VoltageReducedRange( BaseT value ) : _value( value ) { }
        constexpr VoltageReducedRange( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        VoltageReducedRange operator+( const VoltageReducedRange& other ) const
        {
            return VoltageReducedRange( _value + other._value );
        }

        VoltageReducedRange operator-( const VoltageReducedRange& other ) const
        {
            return VoltageReducedRange( _value - other._value );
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
                case VoltageReducedRange::SignalNotAvailable:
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

    // ****************POWER, SHORTISH******************

    class PowerShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfff
            SignalNotAvailable = 4095,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4094u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4094u };

        static constexpr auto Span = 4094u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(PowerShortish myPowerShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerShortish FromConstant( T value )
        {
            return PowerShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr PowerShortish() : _value( PowerShortish::Values::SignalNotAvailable ) { }

        explicit PowerShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerShortish( BaseT value ) : _value( value ) { }
        constexpr PowerShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerShortish operator+( const PowerShortish& other ) const
        {
            return PowerShortish( _value + other._value );
        }

        PowerShortish operator-( const PowerShortish& other ) const
        {
            return PowerShortish( _value - other._value );
        }

        // Pre-increment
        PowerShortish& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerShortish operator++(int)
        {
            PowerShortish original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerShortish& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerShortish operator--(int)
        {
            PowerShortish original( _value );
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
                case PowerShortish::SignalNotAvailable:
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

    // ****************POWER, HIGH******************

    // Power from 0W to 3,276,700W with 100W resolution.
    class PowerHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32768u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32768u };

        static constexpr auto Span = 32768u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(PowerHigh myPowerHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerHigh FromConstant( T value )
        {
            return PowerHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr PowerHigh() : _value( PowerHigh::Values::SignalNotAvailable ) { }

        explicit PowerHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerHigh( BaseT value ) : _value( value ) { }
        constexpr PowerHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerHigh operator+( const PowerHigh& other ) const
        {
            return PowerHigh( _value + other._value );
        }

        PowerHigh operator-( const PowerHigh& other ) const
        {
            return PowerHigh( _value - other._value );
        }

        // Pre-increment
        PowerHigh& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerHigh operator++(int)
        {
            PowerHigh original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerHigh& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerHigh operator--(int)
        {
            PowerHigh original( _value );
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
                case PowerHigh::SignalNotAvailable:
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

    // ****************POWER, BIPOLAR******************

    // Power from -3,276,700W to 3,276,700W with 100W resolution.
    class PowerBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(PowerBipolar myPowerBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerBipolar FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return PowerBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr PowerBipolar() : _value( PowerBipolar::Values::SignalNotAvailable ) { }

        explicit PowerBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit PowerBipolar( BaseT value ) : _value( value ) { }
        constexpr PowerBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        PowerBipolar operator+( const PowerBipolar& other ) const
        {
            return PowerBipolar( _value + other._value );
        }

        PowerBipolar operator-( const PowerBipolar& other ) const
        {
            return PowerBipolar( _value - other._value );
        }

        // Pre-increment
        PowerBipolar& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        PowerBipolar operator++(int)
        {
            PowerBipolar original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        PowerBipolar& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        PowerBipolar operator--(int)
        {
            PowerBipolar original( _value );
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
                case PowerBipolar::SignalNotAvailable:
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

    // ****************BATTERY ENERGY, BIPOLAR, SHORTISH******************

    // Energy from -1,638.3kWh to 1,638.3kWh with 100Wh resolution.
    class BatteryEnergyBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 15;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7fff
            SignalNotAvailable = 32767,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32766u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32766u };

        static constexpr auto Span = 32766u;
        static constexpr auto Offset = -16383;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryEnergyBipolarShortish myBatteryEnergyBipolarShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryEnergyBipolarShortish FromConstant( T value )
        {
            constexpr auto offsetAbs = 16383u;
            return BatteryEnergyBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr BatteryEnergyBipolarShortish() : _value( BatteryEnergyBipolarShortish::Values::SignalNotAvailable ) { }

        explicit BatteryEnergyBipolarShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit BatteryEnergyBipolarShortish( BaseT value ) : _value( value ) { }
        constexpr BatteryEnergyBipolarShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        BatteryEnergyBipolarShortish operator+( const BatteryEnergyBipolarShortish& other ) const
        {
            return BatteryEnergyBipolarShortish( _value + other._value );
        }

        BatteryEnergyBipolarShortish operator-( const BatteryEnergyBipolarShortish& other ) const
        {
            return BatteryEnergyBipolarShortish( _value - other._value );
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
                case BatteryEnergyBipolarShortish::SignalNotAvailable:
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

    // ****************BATTERY ENERGY******************

    // Energy from 0kWh to 3,276.7kWh with 100Wh resolution.
    class BatteryEnergy
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 32767u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 32767u };

        static constexpr auto Span = 32767u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryEnergy myBatteryEnergy);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryEnergy FromConstant( T value )
        {
            return BatteryEnergy{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr BatteryEnergy() : _value( BatteryEnergy::Values::SignalNotAvailable ) { }

        explicit BatteryEnergy( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit BatteryEnergy( BaseT value ) : _value( value ) { }
        constexpr BatteryEnergy( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        BatteryEnergy operator+( const BatteryEnergy& other ) const
        {
            return BatteryEnergy( _value + other._value );
        }

        BatteryEnergy operator-( const BatteryEnergy& other ) const
        {
            return BatteryEnergy( _value - other._value );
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
                case BatteryEnergy::SignalNotAvailable:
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

    // ****************BATTERY ENERGY, BIPOLAR******************

    // Energy from -3,276.7kWh to 3,276.7kWh with 100Wh resolution.
    class BatteryEnergyBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryEnergyBipolar myBatteryEnergyBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryEnergyBipolar FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return BatteryEnergyBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr BatteryEnergyBipolar() : _value( BatteryEnergyBipolar::Values::SignalNotAvailable ) { }

        explicit BatteryEnergyBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit BatteryEnergyBipolar( BaseT value ) : _value( value ) { }
        constexpr BatteryEnergyBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        BatteryEnergyBipolar operator+( const BatteryEnergyBipolar& other ) const
        {
            return BatteryEnergyBipolar( _value + other._value );
        }

        BatteryEnergyBipolar operator-( const BatteryEnergyBipolar& other ) const
        {
            return BatteryEnergyBipolar( _value - other._value );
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
                case BatteryEnergyBipolar::SignalNotAvailable:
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

    // ****************BATTERY ENERGY, COARSE******************

    class BatteryEnergyCoarse
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            SignalNotAvailable = 65535,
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

        static const char* ToString(BatteryEnergyCoarse myBatteryEnergyCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryEnergyCoarse FromConstant( T value )
        {
            return BatteryEnergyCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr BatteryEnergyCoarse() : _value( BatteryEnergyCoarse::Values::SignalNotAvailable ) { }

        explicit BatteryEnergyCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit BatteryEnergyCoarse( BaseT value ) : _value( value ) { }
        constexpr BatteryEnergyCoarse( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        BatteryEnergyCoarse operator+( const BatteryEnergyCoarse& other ) const
        {
            return BatteryEnergyCoarse( _value + other._value );
        }

        BatteryEnergyCoarse operator-( const BatteryEnergyCoarse& other ) const
        {
            return BatteryEnergyCoarse( _value - other._value );
        }

        // Pre-increment
        BatteryEnergyCoarse& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        BatteryEnergyCoarse operator++(int)
        {
            BatteryEnergyCoarse original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        BatteryEnergyCoarse& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        BatteryEnergyCoarse operator--(int)
        {
            BatteryEnergyCoarse original( _value );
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
                case BatteryEnergyCoarse::SignalNotAvailable:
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

    // ****************DISTANCE, ODOMETER******************

    class DistanceOdometer
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " km";
        static constexpr auto& Units = u8" km";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967294u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967294u };

        static constexpr auto Span = 4294967294u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DistanceOdometer myDistanceOdometer);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceOdometer FromConstant( T value )
        {
            return DistanceOdometer{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr DistanceOdometer() : _value( DistanceOdometer::Values::SignalNotAvailable ) { }

        explicit DistanceOdometer( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit DistanceOdometer( BaseT value ) : _value( value ) { }
        constexpr DistanceOdometer( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        DistanceOdometer operator+( const DistanceOdometer& other ) const
        {
            return DistanceOdometer( _value + other._value );
        }

        DistanceOdometer operator-( const DistanceOdometer& other ) const
        {
            return DistanceOdometer( _value - other._value );
        }

        // Pre-increment
        DistanceOdometer& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        DistanceOdometer operator++(int)
        {
            DistanceOdometer original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        DistanceOdometer& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        DistanceOdometer operator--(int)
        {
            DistanceOdometer original( _value );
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
                case DistanceOdometer::SignalNotAvailable:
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
            SignalNotAvailable = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 60u;

        static const char* ToString(TimeIntervalShort myTimeIntervalShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalShort FromConstant( T value )
        {
            return TimeIntervalShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr TimeIntervalShort() : _value( TimeIntervalShort::Values::SignalNotAvailable ) { }

        explicit TimeIntervalShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalShort( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalShort operator+( const TimeIntervalShort& other ) const
        {
            return TimeIntervalShort( _value + other._value );
        }

        TimeIntervalShort operator-( const TimeIntervalShort& other ) const
        {
            return TimeIntervalShort( _value - other._value );
        }

        // Pre-increment
        TimeIntervalShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeIntervalShort operator++(int)
        {
            TimeIntervalShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeIntervalShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeIntervalShort operator--(int)
        {
            TimeIntervalShort original( _value );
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
                case TimeIntervalShort::SignalNotAvailable:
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

    // ****************TIME INTERVAL******************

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
            SignalNotAvailable = 65535,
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

        static const char* ToString(TimeInterval myTimeInterval);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeInterval FromConstant( T value )
        {
            return TimeInterval{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr TimeInterval() : _value( TimeInterval::Values::SignalNotAvailable ) { }

        explicit TimeInterval( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeInterval( BaseT value ) : _value( value ) { }
        constexpr TimeInterval( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeInterval operator+( const TimeInterval& other ) const
        {
            return TimeInterval( _value + other._value );
        }

        TimeInterval operator-( const TimeInterval& other ) const
        {
            return TimeInterval( _value - other._value );
        }

        // Pre-increment
        TimeInterval& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeInterval operator++(int)
        {
            TimeInterval original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeInterval& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeInterval operator--(int)
        {
            TimeInterval original( _value );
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
                case TimeInterval::SignalNotAvailable:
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

    // ****************TIME INTERVAL, LONGISH******************

    // Time from 0s to 48hrs with 1s resolution.
    class TimeIntervalLongish
    {
    public:
        static constexpr uint8_t Width = 18;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0x3ffff
            SignalNotAvailable = 262143,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 172800u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 172800u };

        static constexpr auto Span = 172800u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalLongish myTimeIntervalLongish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalLongish FromConstant( T value )
        {
            return TimeIntervalLongish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: SignalNotAvailable
        constexpr TimeIntervalLongish() : _value( TimeIntervalLongish::Values::SignalNotAvailable ) { }

        explicit TimeIntervalLongish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalLongish( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalLongish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalLongish operator+( const TimeIntervalLongish& other ) const
        {
            return TimeIntervalLongish( _value + other._value );
        }

        TimeIntervalLongish operator-( const TimeIntervalLongish& other ) const
        {
            return TimeIntervalLongish( _value - other._value );
        }

        // Pre-increment
        TimeIntervalLongish& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeIntervalLongish operator++(int)
        {
            TimeIntervalLongish original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeIntervalLongish& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeIntervalLongish operator--(int)
        {
            TimeIntervalLongish original( _value );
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
                case TimeIntervalLongish::SignalNotAvailable:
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

    // ****************TIME INTERVAL, LONG******************

    class TimeIntervalLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967294u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967294u };

        static constexpr auto Span = 4294967294u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalLong myTimeIntervalLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalLong FromConstant( T value )
        {
            return TimeIntervalLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  s
        constexpr TimeIntervalLong() : _value( FromConstant( 0 ) ) { }

        explicit TimeIntervalLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalLong( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalLong( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalLong operator+( const TimeIntervalLong& other ) const
        {
            return TimeIntervalLong( _value + other._value );
        }

        TimeIntervalLong operator-( const TimeIntervalLong& other ) const
        {
            return TimeIntervalLong( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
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
                case TimeIntervalLong::SignalNotAvailable:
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
    constexpr inline InTechCCLTypes::Discrete Default<InTechCCLTypes::Discrete>()
    {
        return InTechCCLTypes::Discrete::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::Discrete>()
    {
        return InTechCCLTypes::DiscreteWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::Discrete value )
    {
        switch ( value )
        {
        case InTechCCLTypes::Discrete::False:
        case InTechCCLTypes::Discrete::True:
        case InTechCCLTypes::Discrete::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::ButtonState Default<InTechCCLTypes::ButtonState>()
    {
        return InTechCCLTypes::ButtonState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::ButtonState>()
    {
        return InTechCCLTypes::ButtonStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::ButtonState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::ButtonState::NotPressed:
        case InTechCCLTypes::ButtonState::Pressed:
        case InTechCCLTypes::ButtonState::Error:
        case InTechCCLTypes::ButtonState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::SleepRequest Default<InTechCCLTypes::SleepRequest>()
    {
        return InTechCCLTypes::SleepRequest::None;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::SleepRequest>()
    {
        return InTechCCLTypes::SleepRequestWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::SleepRequest value )
    {
        switch ( value )
        {
        case InTechCCLTypes::SleepRequest::None:
        case InTechCCLTypes::SleepRequest::PreventSleep:
        case InTechCCLTypes::SleepRequest::ForceSleep:
        case InTechCCLTypes::SleepRequest::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::SilentRequest Default<InTechCCLTypes::SilentRequest>()
    {
        return InTechCCLTypes::SilentRequest::None;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::SilentRequest>()
    {
        return InTechCCLTypes::SilentRequestWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::SilentRequest value )
    {
        switch ( value )
        {
        case InTechCCLTypes::SilentRequest::None:
        case InTechCCLTypes::SilentRequest::ForceSilent:
        case InTechCCLTypes::SilentRequest::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::SwitchStateDemand Default<InTechCCLTypes::SwitchStateDemand>()
    {
        return InTechCCLTypes::SwitchStateDemand::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::SwitchStateDemand>()
    {
        return InTechCCLTypes::SwitchStateDemandWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::SwitchStateDemand value )
    {
        switch ( value )
        {
        case InTechCCLTypes::SwitchStateDemand::Open:
        case InTechCCLTypes::SwitchStateDemand::Closed:
        case InTechCCLTypes::SwitchStateDemand::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::RestartSignal Default<InTechCCLTypes::RestartSignal>()
    {
        return InTechCCLTypes::RestartSignal::False;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::RestartSignal>()
    {
        return InTechCCLTypes::RestartSignalWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::RestartSignal value )
    {
        switch ( value )
        {
        case InTechCCLTypes::RestartSignal::False:
        case InTechCCLTypes::RestartSignal::True:
        case InTechCCLTypes::RestartSignal::Abort:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::SwitchStateFeedback Default<InTechCCLTypes::SwitchStateFeedback>()
    {
        return InTechCCLTypes::SwitchStateFeedback::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::SwitchStateFeedback>()
    {
        return InTechCCLTypes::SwitchStateFeedbackWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::SwitchStateFeedback value )
    {
        switch ( value )
        {
        case InTechCCLTypes::SwitchStateFeedback::Open:
        case InTechCCLTypes::SwitchStateFeedback::Closed:
        case InTechCCLTypes::SwitchStateFeedback::Error:
        case InTechCCLTypes::SwitchStateFeedback::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::AggregatedSwitchStateFeedback Default<InTechCCLTypes::AggregatedSwitchStateFeedback>()
    {
        return InTechCCLTypes::AggregatedSwitchStateFeedback::SignalNotAvailable0b11;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::AggregatedSwitchStateFeedback>()
    {
        return InTechCCLTypes::AggregatedSwitchStateFeedbackWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::AggregatedSwitchStateFeedback value )
    {
        switch ( value )
        {
        case InTechCCLTypes::AggregatedSwitchStateFeedback::SignalNotAvailable0b00:
        case InTechCCLTypes::AggregatedSwitchStateFeedback::Low:
        case InTechCCLTypes::AggregatedSwitchStateFeedback::High:
        case InTechCCLTypes::AggregatedSwitchStateFeedback::SignalNotAvailable0b11:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::FakeDisconnectDemand Default<InTechCCLTypes::FakeDisconnectDemand>()
    {
        return InTechCCLTypes::FakeDisconnectDemand::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::FakeDisconnectDemand>()
    {
        return InTechCCLTypes::FakeDisconnectDemandWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::FakeDisconnectDemand value )
    {
        switch ( value )
        {
        case InTechCCLTypes::FakeDisconnectDemand::SignalNotAvailable:
        case InTechCCLTypes::FakeDisconnectDemand::Default:
        case InTechCCLTypes::FakeDisconnectDemand::Disconnect:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::AirConditioningPrecondition Default<InTechCCLTypes::AirConditioningPrecondition>()
    {
        return InTechCCLTypes::AirConditioningPrecondition::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::AirConditioningPrecondition>()
    {
        return InTechCCLTypes::AirConditioningPreconditionWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::AirConditioningPrecondition value )
    {
        switch ( value )
        {
        case InTechCCLTypes::AirConditioningPrecondition::OnlyWarmWaterandVentilation:
        case InTechCCLTypes::AirConditioningPrecondition::HotWaterandHeating:
        case InTechCCLTypes::AirConditioningPrecondition::NoHotWaterCoolingorVent:
        case InTechCCLTypes::AirConditioningPrecondition::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::LockState Default<InTechCCLTypes::LockState>()
    {
        return InTechCCLTypes::LockState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::LockState>()
    {
        return InTechCCLTypes::LockStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::LockState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::LockState::LockOpen:
        case InTechCCLTypes::LockState::LockClosed:
        case InTechCCLTypes::LockState::Error:
        case InTechCCLTypes::LockState::Moving:
        case InTechCCLTypes::LockState::Unclear:
        case InTechCCLTypes::LockState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::CCSPlugType Default<InTechCCLTypes::CCSPlugType>()
    {
        return InTechCCLTypes::CCSPlugType::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::CCSPlugType>()
    {
        return InTechCCLTypes::CCSPlugTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::CCSPlugType value )
    {
        switch ( value )
        {
        case InTechCCLTypes::CCSPlugType::NotConnected:
        case InTechCCLTypes::CCSPlugType::Type1NotLatched:
        case InTechCCLTypes::CCSPlugType::Type1Latched:
        case InTechCCLTypes::CCSPlugType::Type2Connected13A:
        case InTechCCLTypes::CCSPlugType::Type2Connected20A:
        case InTechCCLTypes::CCSPlugType::Type2Connected32A:
        case InTechCCLTypes::CCSPlugType::Type2Connected63A:
        case InTechCCLTypes::CCSPlugType::Invalid:
        case InTechCCLTypes::CCSPlugType::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::EVSEIDSequenceNumber Default<InTechCCLTypes::EVSEIDSequenceNumber>()
    {
        return InTechCCLTypes::EVSEIDSequenceNumber::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::EVSEIDSequenceNumber>()
    {
        return InTechCCLTypes::EVSEIDSequenceNumberWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::EVSEIDSequenceNumber value )
    {
        switch ( value )
        {
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID1:
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID2:
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID3:
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID4:
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID5:
        case InTechCCLTypes::EVSEIDSequenceNumber::EVSEID6:
        case InTechCCLTypes::EVSEIDSequenceNumber::muxLen:
        case InTechCCLTypes::EVSEIDSequenceNumber::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::CCLState Default<InTechCCLTypes::CCLState>()
    {
        return InTechCCLTypes::CCLState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::CCLState>()
    {
        return InTechCCLTypes::CCLStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::CCLState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::CCLState::StartUp:
        case InTechCCLTypes::CCLState::StandBy:
        case InTechCCLTypes::CCLState::Connected:
        case InTechCCLTypes::CCLState::Charging:
        case InTechCCLTypes::CCLState::SafeState:
        case InTechCCLTypes::CCLState::DiagnosticCCL:
        case InTechCCLTypes::CCLState::DiagnosticCMS:
        case InTechCCLTypes::CCLState::ACSleep:
        case InTechCCLTypes::CCLState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::WakeupReason Default<InTechCCLTypes::WakeupReason>()
    {
        return InTechCCLTypes::WakeupReason::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::WakeupReason>()
    {
        return InTechCCLTypes::WakeupReasonWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::WakeupReason value )
    {
        switch ( value )
        {
        case InTechCCLTypes::WakeupReason::Unknown:
        case InTechCCLTypes::WakeupReason::WU_IN:
        case InTechCCLTypes::WakeupReason::PlugConnectRelease:
        case InTechCCLTypes::WakeupReason::VCU_CAN:
        case InTechCCLTypes::WakeupReason::CHARGING_CAN:
        case InTechCCLTypes::WakeupReason::PlugConnect:
        case InTechCCLTypes::WakeupReason::PlugRelease:
        case InTechCCLTypes::WakeupReason::EVSE:
        case InTechCCLTypes::WakeupReason::MCUFaultPin:
        case InTechCCLTypes::WakeupReason::AutoWakeUp:
        case InTechCCLTypes::WakeupReason::LongDurationTimer:
        case InTechCCLTypes::WakeupReason::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::EVSEACDCParameterID Default<InTechCCLTypes::EVSEACDCParameterID>()
    {
        return InTechCCLTypes::EVSEACDCParameterID::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::EVSEACDCParameterID>()
    {
        return InTechCCLTypes::EVSEACDCParameterIDWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::EVSEACDCParameterID value )
    {
        switch ( value )
        {
        case InTechCCLTypes::EVSEACDCParameterID::DCMaxDischargeValues:
        case InTechCCLTypes::EVSEACDCParameterID::DCMinDischargeValues:
        case InTechCCLTypes::EVSEACDCParameterID::ACDCMinChargePower:
        case InTechCCLTypes::EVSEACDCParameterID::ACMaxChargePower:
        case InTechCCLTypes::EVSEACDCParameterID::ACPresentActivePower:
        case InTechCCLTypes::EVSEACDCParameterID::ACTargetActivePower:
        case InTechCCLTypes::EVSEACDCParameterID::ACTargetReactivePower:
        case InTechCCLTypes::EVSEACDCParameterID::muxLen:
        case InTechCCLTypes::EVSEACDCParameterID::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::HighVoltageSwitchState Default<InTechCCLTypes::HighVoltageSwitchState>()
    {
        return InTechCCLTypes::HighVoltageSwitchState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::HighVoltageSwitchState>()
    {
        return InTechCCLTypes::HighVoltageSwitchStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::HighVoltageSwitchState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::HighVoltageSwitchState::Open:
        case InTechCCLTypes::HighVoltageSwitchState::ReadyToClose:
        case InTechCCLTypes::HighVoltageSwitchState::Closed:
        case InTechCCLTypes::HighVoltageSwitchState::Error:
        case InTechCCLTypes::HighVoltageSwitchState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::EVSEStatus Default<InTechCCLTypes::EVSEStatus>()
    {
        return InTechCCLTypes::EVSEStatus::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::EVSEStatus>()
    {
        return InTechCCLTypes::EVSEStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::EVSEStatus value )
    {
        switch ( value )
        {
        case InTechCCLTypes::EVSEStatus::EVSENotReady:
        case InTechCCLTypes::EVSEStatus::EVSEReady:
        case InTechCCLTypes::EVSEStatus::EVSEShutdown:
        case InTechCCLTypes::EVSEStatus::EVSEUtilityInterruptEvent:
        case InTechCCLTypes::EVSEStatus::EVSEIsolationMonitoringActive:
        case InTechCCLTypes::EVSEStatus::EVSEEmergencyShutdown:
        case InTechCCLTypes::EVSEStatus::EVSEMalfunction:
        case InTechCCLTypes::EVSEStatus::Invalid:
        case InTechCCLTypes::EVSEStatus::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::ChargingProtocol Default<InTechCCLTypes::ChargingProtocol>()
    {
        return InTechCCLTypes::ChargingProtocol::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::ChargingProtocol>()
    {
        return InTechCCLTypes::ChargingProtocolWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::ChargingProtocol value )
    {
        switch ( value )
        {
        case InTechCCLTypes::ChargingProtocol::NotDefined:
        case InTechCCLTypes::ChargingProtocol::DIN70121:
        case InTechCCLTypes::ChargingProtocol::ISO15118:
        case InTechCCLTypes::ChargingProtocol::NotSupported:
        case InTechCCLTypes::ChargingProtocol::ISO1511820DC:
        case InTechCCLTypes::ChargingProtocol::ISO1511820AC:
        case InTechCCLTypes::ChargingProtocol::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::ChargingMode Default<InTechCCLTypes::ChargingMode>()
    {
        return InTechCCLTypes::ChargingMode::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::ChargingMode>()
    {
        return InTechCCLTypes::ChargingModeWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::ChargingMode value )
    {
        switch ( value )
        {
        case InTechCCLTypes::ChargingMode::None:
        case InTechCCLTypes::ChargingMode::NotSupported:
        case InTechCCLTypes::ChargingMode::Mode1:
        case InTechCCLTypes::ChargingMode::Mode2:
        case InTechCCLTypes::ChargingMode::Mode3:
        case InTechCCLTypes::ChargingMode::Mode4:
        case InTechCCLTypes::ChargingMode::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::PlugState Default<InTechCCLTypes::PlugState>()
    {
        return InTechCCLTypes::PlugState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::PlugState>()
    {
        return InTechCCLTypes::PlugStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::PlugState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::PlugState::NoPlug:
        case InTechCCLTypes::PlugState::PlugPresent:
        case InTechCCLTypes::PlugState::ACPlugPresent:
        case InTechCCLTypes::PlugState::Defect:
        case InTechCCLTypes::PlugState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::EVSEState Default<InTechCCLTypes::EVSEState>()
    {
        return InTechCCLTypes::EVSEState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::EVSEState>()
    {
        return InTechCCLTypes::EVSEStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::EVSEState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::EVSEState::Default:
        case InTechCCLTypes::EVSEState::Init:
        case InTechCCLTypes::EVSEState::Authentification:
        case InTechCCLTypes::EVSEState::Parameter:
        case InTechCCLTypes::EVSEState::Isolation:
        case InTechCCLTypes::EVSEState::PreCharge:
        case InTechCCLTypes::EVSEState::Charge:
        case InTechCCLTypes::EVSEState::Welding:
        case InTechCCLTypes::EVSEState::StopCharge:
        case InTechCCLTypes::EVSEState::SessionStop:
        case InTechCCLTypes::EVSEState::ShutOff:
        case InTechCCLTypes::EVSEState::Paused:
        case InTechCCLTypes::EVSEState::Error:
        case InTechCCLTypes::EVSEState::Resume:
        case InTechCCLTypes::EVSEState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::VDV261VehicleConditioningParameterID Default<InTechCCLTypes::VDV261VehicleConditioningParameterID>()
    {
        return InTechCCLTypes::VDV261VehicleConditioningParameterID::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::VDV261VehicleConditioningParameterID>()
    {
        return InTechCCLTypes::VDV261VehicleConditioningParameterIDWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::VDV261VehicleConditioningParameterID value )
    {
        switch ( value )
        {
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo0:
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo1:
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo2:
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo3:
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::MultiplexedMessageNo4:
        case InTechCCLTypes::VDV261VehicleConditioningParameterID::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::ControlPilotState Default<InTechCCLTypes::ControlPilotState>()
    {
        return InTechCCLTypes::ControlPilotState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::ControlPilotState>()
    {
        return InTechCCLTypes::ControlPilotStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::ControlPilotState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::ControlPilotState::A:
        case InTechCCLTypes::ControlPilotState::B:
        case InTechCCLTypes::ControlPilotState::C:
        case InTechCCLTypes::ControlPilotState::D:
        case InTechCCLTypes::ControlPilotState::E:
        case InTechCCLTypes::ControlPilotState::F:
        case InTechCCLTypes::ControlPilotState::Invalid:
        case InTechCCLTypes::ControlPilotState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::VCUErrorNumber Default<InTechCCLTypes::VCUErrorNumber>()
    {
        return InTechCCLTypes::VCUErrorNumber::NoData;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::VCUErrorNumber>()
    {
        return InTechCCLTypes::VCUErrorNumberWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::VCUErrorNumber value )
    {
        switch ( value )
        {
        case InTechCCLTypes::VCUErrorNumber::NoError:
        case InTechCCLTypes::VCUErrorNumber::FailedRESSTemperatureInhibit:
        case InTechCCLTypes::VCUErrorNumber::FailedEVShiftPosition:
        case InTechCCLTypes::VCUErrorNumber::FailedChargerConnectorLockFault:
        case InTechCCLTypes::VCUErrorNumber::FailedEVRESSMalfunction:
        case InTechCCLTypes::VCUErrorNumber::FailedChargingCurrentDiff:
        case InTechCCLTypes::VCUErrorNumber::FailedChargingVoltageOOR:
        case InTechCCLTypes::VCUErrorNumber::ReservedA:
        case InTechCCLTypes::VCUErrorNumber::ReservedB:
        case InTechCCLTypes::VCUErrorNumber::ReservedC:
        case InTechCCLTypes::VCUErrorNumber::FailedChargingSystemIncom:
        case InTechCCLTypes::VCUErrorNumber::NoData:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::EVSEPrecondition Default<InTechCCLTypes::EVSEPrecondition>()
    {
        return InTechCCLTypes::EVSEPrecondition::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::EVSEPrecondition>()
    {
        return InTechCCLTypes::EVSEPreconditionWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::EVSEPrecondition value )
    {
        switch ( value )
        {
        case InTechCCLTypes::EVSEPrecondition::No:
        case InTechCCLTypes::EVSEPrecondition::Yes:
        case InTechCCLTypes::EVSEPrecondition::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::CCLErrorNumber Default<InTechCCLTypes::CCLErrorNumber>()
    {
        return InTechCCLTypes::CCLErrorNumber::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::CCLErrorNumber>()
    {
        return InTechCCLTypes::CCLErrorNumberWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::CCLErrorNumber value )
    {
        switch ( value )
        {
        case InTechCCLTypes::CCLErrorNumber::NoError:
        case InTechCCLTypes::CCLErrorNumber::CommnicationIncompatible:
        case InTechCCLTypes::CCLErrorNumber::CommunicationIntermitted:
        case InTechCCLTypes::CCLErrorNumber::PlugNotDetected:
        case InTechCCLTypes::CCLErrorNumber::TemperatureToHigh:
        case InTechCCLTypes::CCLErrorNumber::IsolationError:
        case InTechCCLTypes::CCLErrorNumber::PaymentIncompatible:
        case InTechCCLTypes::CCLErrorNumber::PreChargeError:
        case InTechCCLTypes::CCLErrorNumber::UnknownDCTemperature:
        case InTechCCLTypes::CCLErrorNumber::LockingNotPossible:
        case InTechCCLTypes::CCLErrorNumber::SECCError:
        case InTechCCLTypes::CCLErrorNumber::HVReadyTimeout:
        case InTechCCLTypes::CCLErrorNumber::IsolationTimeout:
        case InTechCCLTypes::CCLErrorNumber::HVSWTimeout:
        case InTechCCLTypes::CCLErrorNumber::UnknownACTemperature:
        case InTechCCLTypes::CCLErrorNumber::UnknownSwitchState:
        case InTechCCLTypes::CCLErrorNumber::UnknownStatemachineState:
        case InTechCCLTypes::CCLErrorNumber::LockLost:
        case InTechCCLTypes::CCLErrorNumber::ReverseCurrentFlowOverLimit:
        case InTechCCLTypes::CCLErrorNumber::EmergencyDisconnectReceived:
        case InTechCCLTypes::CCLErrorNumber::CPValueOutOfRange:
        case InTechCCLTypes::CCLErrorNumber::HVSWStartupError:
        case InTechCCLTypes::CCLErrorNumber::S2OpenRequestReceived:
        case InTechCCLTypes::CCLErrorNumber::MinCurrentIncompatible:
        case InTechCCLTypes::CCLErrorNumber::MinVoltageIncompatible:
        case InTechCCLTypes::CCLErrorNumber::MaxVoltageIncompatible:
        case InTechCCLTypes::CCLErrorNumber::StopReceivedByCommunication:
        case InTechCCLTypes::CCLErrorNumber::ExternalSwitchFailure:
        case InTechCCLTypes::CCLErrorNumber::MissingLockPermission:
        case InTechCCLTypes::CCLErrorNumber::MissingEVMaxCurrent:
        case InTechCCLTypes::CCLErrorNumber::MissingEVMaxVoltage:
        case InTechCCLTypes::CCLErrorNumber::MissingDCHighLevelCommunication:
        case InTechCCLTypes::CCLErrorNumber::MissingEVSELimits:
        case InTechCCLTypes::CCLErrorNumber::UnknownVehicleVoltage:
        case InTechCCLTypes::CCLErrorNumber::UnknownInletVoltage:
        case InTechCCLTypes::CCLErrorNumber::UnknownChargingCurrent:
        case InTechCCLTypes::CCLErrorNumber::VCUCANComIntermitted:
        case InTechCCLTypes::CCLErrorNumber::CHARGINGCANComIntermitted:
        case InTechCCLTypes::CCLErrorNumber::PPMeasuringError:
        case InTechCCLTypes::CCLErrorNumber::BCBNotSucessful:
        case InTechCCLTypes::CCLErrorNumber::NormalShutdownTimeout:
        case InTechCCLTypes::CCLErrorNumber::EVErrorDetected:
        case InTechCCLTypes::CCLErrorNumber::MissingCpSignal:
        case InTechCCLTypes::CCLErrorNumber::EVSEIncompatible:
        case InTechCCLTypes::CCLErrorNumber::MissingChargePermission:
        case InTechCCLTypes::CCLErrorNumber::WeldingSequenceError:
        case InTechCCLTypes::CCLErrorNumber::UnlockPermissionFailure:
        case InTechCCLTypes::CCLErrorNumber::WeldingTimeout:
        case InTechCCLTypes::CCLErrorNumber::LostOfHvReady:
        case InTechCCLTypes::CCLErrorNumber::ACUnintendedUnlockpermisson:
        case InTechCCLTypes::CCLErrorNumber::SwitchNotClosedWhileCharging:
        case InTechCCLTypes::CCLErrorNumber::LockError:
        case InTechCCLTypes::CCLErrorNumber::UnknownEVSOC:
        case InTechCCLTypes::CCLErrorNumber::EVSEBABNotSuccessful:
        case InTechCCLTypes::CCLErrorNumber::CMSCommunicationIntermitted:
        case InTechCCLTypes::CCLErrorNumber::HLCProtocolIssue:
        case InTechCCLTypes::CCLErrorNumber::SLACCommunicationError:
        case InTechCCLTypes::CCLErrorNumber::VDV261CommunicationIssue:
        case InTechCCLTypes::CCLErrorNumber::DutyCycleStartUpIssue:
        case InTechCCLTypes::CCLErrorNumber::CertificateIssue:
        case InTechCCLTypes::CCLErrorNumber::SafeStateApplStateError:
        case InTechCCLTypes::CCLErrorNumber::SafeStateSwitchCtrl:
        case InTechCCLTypes::CCLErrorNumber::SafeStateInletCtrl:
        case InTechCCLTypes::CCLErrorNumber::SafeStateTempCtrl:
        case InTechCCLTypes::CCLErrorNumber::SafeStateCPPlugCtrl:
        case InTechCCLTypes::CCLErrorNumber::SafeStateNoLockWhileHV:
        case InTechCCLTypes::CCLErrorNumber::SafeStateNegativeCurrentWhileCharging:
        case InTechCCLTypes::CCLErrorNumber::SafeStateOvertemp:
        case InTechCCLTypes::CCLErrorNumber::SafeStateNoPlugWhileCharging:
        case InTechCCLTypes::CCLErrorNumber::SafeStateOvervoltage:
        case InTechCCLTypes::CCLErrorNumber::SafeStateUndervoltage:
        case InTechCCLTypes::CCLErrorNumber::SafeStateOvercurrent:
        case InTechCCLTypes::CCLErrorNumber::SafeStateE2EProtectionCRC:
        case InTechCCLTypes::CCLErrorNumber::SafeStateE2EProtectionSEQ:
        case InTechCCLTypes::CCLErrorNumber::SafeStatePlatformOvertemperature:
        case InTechCCLTypes::CCLErrorNumber::SafeStateEmergencyDisconnect:
        case InTechCCLTypes::CCLErrorNumber::SafeStateParamCheck:
        case InTechCCLTypes::CCLErrorNumber::SafeStateOutDatedBootloader:
        case InTechCCLTypes::CCLErrorNumber::SafeStateInterlockCtrl:
        case InTechCCLTypes::CCLErrorNumber::SafeStateSafetySupervisor:
        case InTechCCLTypes::CCLErrorNumber::SafeStateInternalSupply:
        case InTechCCLTypes::CCLErrorNumber::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline InTechCCLTypes::VDV261ChargeState Default<InTechCCLTypes::VDV261ChargeState>()
    {
        return InTechCCLTypes::VDV261ChargeState::SignalNotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<InTechCCLTypes::VDV261ChargeState>()
    {
        return InTechCCLTypes::VDV261ChargeStateWidth;
    }

    template<>
    constexpr inline bool IsValid( InTechCCLTypes::VDV261ChargeState value )
    {
        switch ( value )
        {
        case InTechCCLTypes::VDV261ChargeState::ReadyToCharge:
        case InTechCCLTypes::VDV261ChargeState::Charging:
        case InTechCCLTypes::VDV261ChargeState::ChargingImpossible:
        case InTechCCLTypes::VDV261ChargeState::SignalNotAvailable:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::InTechCCLTypes
{
    // Structures


}
