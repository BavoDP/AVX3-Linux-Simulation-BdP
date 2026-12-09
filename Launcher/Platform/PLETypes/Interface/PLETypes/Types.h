/// Protocol level PLETypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/PLETypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::PLETypes
{
    // Enums

    enum class ThrottleDemandType : uint8_t
    {
        Invalid = 0,
        Voltage,
        Current,
        Frequency,
        PWM,
        IncrementDecrement,
        Local,
    };

    const char* ToString(ThrottleDemandType myThrottleDemandType, bool abbreviated = false);
    ThrottleDemandType StringTo(const char* pinput, HamJet::Types::PLETypes::ThrottleDemandType fallback);
    static constexpr uint8_t ThrottleDemandTypeWidth = 4;

    enum class AxisLoadingType : uint8_t
    {
        None = 0,
        Constant,
        Linear,
        Bucket,
        Nozzle,
        TrimTab,
    };

    const char* ToString(AxisLoadingType myAxisLoadingType, bool abbreviated = false);
    AxisLoadingType StringTo(const char* pinput, HamJet::Types::PLETypes::AxisLoadingType fallback);
    static constexpr uint8_t AxisLoadingTypeWidth = 4;

    enum class GearboxFeedbackOverride : uint8_t
    {
        Normal = 0,
        Low,
        High,
        Loopback,
        SlowWiggly,
        FastWiggly,
    };

    const char* ToString(GearboxFeedbackOverride myGearboxFeedbackOverride, bool abbreviated = false);
    GearboxFeedbackOverride StringTo(const char* pinput, HamJet::Types::PLETypes::GearboxFeedbackOverride fallback);
    static constexpr uint8_t GearboxFeedbackOverrideWidth = 4;

    enum class PositionFeedbackOverride : uint8_t
    {
        Normal = 0,
        AStuck,
        AHigh,
        ALow,
        BStuck,
        BHigh,
        BLow,
        ABStuck,
        ABHigh,
        ABLow,
        AHighBStuck,
        AHighBLow,
        ALowBStuck,
        ALowBHigh,
        AStuckBHigh,
        AStuckBLow,
    };

    const char* ToString(PositionFeedbackOverride myPositionFeedbackOverride, bool abbreviated = false);
    PositionFeedbackOverride StringTo(const char* pinput, HamJet::Types::PLETypes::PositionFeedbackOverride fallback);
    static constexpr uint8_t PositionFeedbackOverrideWidth = 8;

    enum class FluidLevelSelect : uint8_t
    {
        Switch = 0,
        Analog,
        OverrideLevel,
        OverrideVoltage,
        Empty,
        Full,
    };

    const char* ToString(FluidLevelSelect myFluidLevelSelect, bool abbreviated = false);
    FluidLevelSelect StringTo(const char* pinput, HamJet::Types::PLETypes::FluidLevelSelect fallback);
    static constexpr uint8_t FluidLevelSelectWidth = 4;

    enum class HydraulicFluidPressureSelect : uint8_t
    {
        Analog = 0,
        OverridePressure,
        OverrideCurrent,
        ZeroMilliAmps,
        FourMilliAmps,
        TwentyMilliAmps,
        TwentyFiveMilliAmps,
    };

    const char* ToString(HydraulicFluidPressureSelect myHydraulicFluidPressureSelect, bool abbreviated = false);
    HydraulicFluidPressureSelect StringTo(const char* pinput, HamJet::Types::PLETypes::HydraulicFluidPressureSelect fallback);
    static constexpr uint8_t HydraulicFluidPressureSelectWidth = 4;

    enum class FluidTemperatureSelect : uint8_t
    {
        Analog = 0,
        OverrideTemperature,
        FortyDegC,
        EightyTwoDegC,
        OverrideVoltage,
        ZeroVolts,
        FiveVolts,
    };

    const char* ToString(FluidTemperatureSelect myFluidTemperatureSelect, bool abbreviated = false);
    FluidTemperatureSelect StringTo(const char* pinput, HamJet::Types::PLETypes::FluidTemperatureSelect fallback);
    static constexpr uint8_t FluidTemperatureSelectWidth = 4;

    enum class RPMSensorSelect : uint8_t
    {
        ThreeFeatureNormal = 0,
        ThreeFeatureEquiSpaced,
        ThreeFeatureReverse,
        ThreeFeatureNarrow,
        Low,
        High,
        FourFeatureEquiSpaced,
    };

    const char* ToString(RPMSensorSelect myRPMSensorSelect, bool abbreviated = false);
    RPMSensorSelect StringTo(const char* pinput, HamJet::Types::PLETypes::RPMSensorSelect fallback);
    static constexpr uint8_t RPMSensorSelectWidth = 4;

    enum class FluidPressureSelect : uint8_t
    {
        Analog = 0,
        OverridePressure,
        OverrideVoltage,
        ZeroVolts,
        FiveVolts,
    };

    const char* ToString(FluidPressureSelect myFluidPressureSelect, bool abbreviated = false);
    FluidPressureSelect StringTo(const char* pinput, HamJet::Types::PLETypes::FluidPressureSelect fallback);
    static constexpr uint8_t FluidPressureSelectWidth = 4;

    enum class AxisID : uint8_t
    {
        Invalid = 0,
        Steering,
        Reverse,
        Interceptor,
    };

    const char* ToString(AxisID myAxisID, bool abbreviated = false);
    AxisID StringTo(const char* pinput, HamJet::Types::PLETypes::AxisID fallback);
    static constexpr uint8_t AxisIDWidth = 8;

    enum class FlashType : uint8_t
    {
        Off = 0,
        On,
        Slow,
        Fast,
        _1Short,
        _2Short,
        _3Short,
        _1Long,
        _2Long,
        _3Long,
        SlowOccult,
        FastOccult,
        SlowOffOff,
        _1Continuous,
        Number,
    };

    const char* ToString(FlashType myFlashType, bool abbreviated = false);
    FlashType StringTo(const char* pinput, HamJet::Types::PLETypes::FlashType fallback);
    static constexpr uint8_t FlashTypeWidth = 4;

    // Represents the demanded gear and the current gear the transmission is
    // in.
    enum class TransmissionGear : uint8_t
    {
        Unknown = 0,
        Reverse,
        Reverse2,
        Neutral,
        Drive,
        Drive2,
        // 0xc
        Engaging = 12,
        // 0xd
        Disengaging,
        // 0xe
        Error,
        // 0xf
        NotFitted,
    };

    const char* ToString(TransmissionGear myTransmissionGear, bool abbreviated = false);
    TransmissionGear StringTo(const char* pinput, HamJet::Types::PLETypes::TransmissionGear fallback);
    static constexpr uint8_t TransmissionGearWidth = 4;

    enum class UnitType : uint8_t
    {
        // 0x0
        UnitInvalid = 0,
        // 0x1
        XTDEAU,
        // 0x39
        UnitPLEU = 57,
    };

    const char* ToString(UnitType myUnitType, bool abbreviated = false);
    UnitType StringTo(const char* pinput, HamJet::Types::PLETypes::UnitType fallback);
    static constexpr uint8_t UnitTypeWidth = 8;

    enum class NodeType : uint8_t
    {
        // 0x1
        XCPToDanfossECSAdapter = 1,
        // 0x39
        NodePLEUEmulator = 57,
    };

    const char* ToString(NodeType myNodeType, bool abbreviated = false);
    NodeType StringTo(const char* pinput, HamJet::Types::PLETypes::NodeType fallback);
    static constexpr uint8_t NodeTypeWidth = 8;

    enum class GroupID : uint8_t
    {
        // 0xe
        GroupIDNone = 14,
    };

    const char* ToString(GroupID myGroupID, bool abbreviated = false);
    GroupID StringTo(const char* pinput, HamJet::Types::PLETypes::GroupID fallback);
    static constexpr uint8_t GroupIDWidth = 4;

    enum class SystemRole : uint8_t
    {
        // 0x0
        SystemRoleInvalid = 0,
    };

    const char* ToString(SystemRole mySystemRole, bool abbreviated = false);
    SystemRole StringTo(const char* pinput, HamJet::Types::PLETypes::SystemRole fallback);
    static constexpr uint8_t SystemRoleWidth = 8;

    enum class JetSetBits : uint8_t
    {
        // 0x0
        JetSetBitsNone = 0,
    };

    const char* ToString(JetSetBits myJetSetBits, bool abbreviated = false);
    JetSetBits StringTo(const char* pinput, HamJet::Types::PLETypes::JetSetBits fallback);
    static constexpr uint8_t JetSetBitsWidth = 8;

    enum class Mode : uint8_t
    {
        // 0x5
        ModeOperational = 5,
    };

    const char* ToString(Mode myMode, bool abbreviated = false);
    Mode StringTo(const char* pinput, HamJet::Types::PLETypes::Mode fallback);
    static constexpr uint8_t ModeWidth = 4;

    enum class ElectricMachineControlMode : uint8_t
    {
        RPM = 0,
        Torque,
        Power,
        Off,
        // 0x7
        NotFitted = 7,
    };

    const char* ToString(ElectricMachineControlMode myElectricMachineControlMode, bool abbreviated = false);
    ElectricMachineControlMode StringTo(const char* pinput, HamJet::Types::PLETypes::ElectricMachineControlMode fallback);
    static constexpr uint8_t ElectricMachineControlModeWidth = 3;

    enum class InputShaftDevice : uint8_t
    {
        // 0x0
        Engine = 0,
        ElectricMachine,
    };

    const char* ToString(InputShaftDevice myInputShaftDevice, bool abbreviated = false);
    InputShaftDevice StringTo(const char* pinput, HamJet::Types::PLETypes::InputShaftDevice fallback);
    static constexpr uint8_t InputShaftDeviceWidth = 8;

    enum class AuxiliaryDevice : uint8_t
    {
        None = 0,
        ElectricMachine,
    };

    const char* ToString(AuxiliaryDevice myAuxiliaryDevice, bool abbreviated = false);
    AuxiliaryDevice StringTo(const char* pinput, HamJet::Types::PLETypes::AuxiliaryDevice fallback);
    static constexpr uint8_t AuxiliaryDeviceWidth = 8;

    // 0x00 to 0xFB (0 to 251) = Claimable NMEA 2000 network address space
    enum class DD176 : uint8_t
    {
        // 0xfc
        Reserved = 252,
        // 0xfd
        Reserved2,
        // 0xfe
        Nulladdress,
        // 0xff
        Globaladdress,
    };

    const char* ToString(DD176 myDD176, bool abbreviated = false);
    DD176 StringTo(const char* pinput, HamJet::Types::PLETypes::DD176 fallback);
    static constexpr uint8_t DD176Width = 8;

    enum class ShaftBrakeStateOverride : uint8_t
    {
        None = 0,
        Disengaged,
        Engaged,
        Failed,
    };

    const char* ToString(ShaftBrakeStateOverride myShaftBrakeStateOverride, bool abbreviated = false);
    ShaftBrakeStateOverride StringTo(const char* pinput, HamJet::Types::PLETypes::ShaftBrakeStateOverride fallback);
    static constexpr uint8_t ShaftBrakeStateOverrideWidth = 3;

    // PLE-specific Output Functions. Each Function may be assigned to none, one, or multiple Output(s).
    // Which Outputs and Functions are available may depend on the Hardware it is running on.
    enum class OutputFunction : uint8_t
    {
        // Gearbox emulation 'Drive Engaged' signal
        GearboxDriveFeedback = 0,
        // Gearbox emulation 'Neutral Engaged' signal
        GearboxNeutralFeedback,
        // Gearbox emulation 'Backflush Engaged' signal
        GearboxBackflushFeedback,
        // Gearbox emulation 'Shift Inhibited' signal
        GearboxShiftInhibit,
        // Gearbox emulation 'Aux Clutch Engaged' signal
        GearboxAuxiliaryClutchEngagedFeedback,
        // Shaft Brake emulation 'Is Engaged' feedback signal
        ShaftBrakeEngagedFeedback,
        // Shaft Brake emulation 'Failed' signal
        ShaftBrakeFailed,
        // Shaft Brake emulation 'Is Inhibited' signal
        ShaftBrakeInhibit,
        // Engine Emulation 'Is Running' signal. Indicate when the engine is in Running State.
        EngineRunning,
        // Engine Emulation 'In Local' signal. lIndicates when the engine is using Local Throttle control.
        EngineLocalThrottle,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(OutputFunction myOutputFunction, bool abbreviated = false);
    OutputFunction StringTo(const char* pinput, HamJet::Types::PLETypes::OutputFunction fallback);
    static constexpr uint8_t OutputFunctionWidth = 8;

    // PLE-specific Input Functions. Each Function is assignable to a single Input, or none.
    // Which Inputs and Functions are available may depend on the Hardware it is running on.
    enum class InputFunction : uint8_t
    {
        // Engine emulation Ignition Power input
        EngineIgnitionPower = 0,
        // Engine emulation Ignition Start input
        EngineIgnitionStarter,
        // Engine Emulation Inc/Dec-based Throttle input
        ThrottleIncrement,
        // Engine Emulation Inc/Dec-based Throttle input
        ThrottleDecrement,
        // Gearbox Emulation Auxiliary Oil Pump Start input
        GearboxAuxiliaryOilPumpStart,
        // Jet Emulation Bearing Oil Pump Start input
        JetBearingStart,
        // JHPU Emulation Auxiliary Hydraulic Oil Pump Start input
        JHPUAuxiliaryStart,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(InputFunction myInputFunction, bool abbreviated = false);
    InputFunction StringTo(const char* pinput, HamJet::Types::PLETypes::InputFunction fallback);
    static constexpr uint8_t InputFunctionWidth = 8;

    // PLE-specific Analog Output Functions. Each Function may be assigned to none, one, or multiple Analog Output(s).
    // Which Outputs and Functions are available may depend on the Hardware it is running on.
    enum class AnalogOutputFunction : uint8_t
    {
        // Jet Axis Emulation Steering Position Feedback
        SteeringPositionA = 0,
        // Jet Axis Emulation Steering Position Feedback
        SteeringPositionB,
        // Jet Axis Emulation Reverse Position Feedback
        ReversePositionA,
        // Jet Axis Emulation Reverse Position Feedback
        ReversePositionB,
        // Jet Emulation Bearing Oil Level output
        BearingOilLevel,
        // Jet Emulation Bearing Oil Pressure output
        BearingOilPressure,
        // Jet Emulation Bearing Oil Temperature output
        BearingOilTemperature,
        // JHPU Emulation Oil Level output
        HydraulicOilLevel,
        // JHPU Emulation Oil Pressure output
        HydraulicOilPressure,
        // JHPU Emulation Oil Temperature output
        HydraulicOilTemperature,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(AnalogOutputFunction myAnalogOutputFunction, bool abbreviated = false);
    AnalogOutputFunction StringTo(const char* pinput, HamJet::Types::PLETypes::AnalogOutputFunction fallback);
    static constexpr uint8_t AnalogOutputFunctionWidth = 8;

    // PLE-specific Analog Input Functions. Each Function is assignable to a single Analog Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    enum class AnalogInputFunction : uint8_t
    {
        // Jet Axis Emulation Steering Solenoid Current sense
        SteeringPortSolenoid = 0,
        // Jet Axis Emulation Steering Solenoid Current sense
        SteeringStarboardSolenoid,
        // Jet Axis Reverse Emulation Solenoid Current sense
        ReverseUpSolenoid,
        // Jet Axis Emulation Reverse Solenoid Current sense
        ReverseDownSolenoid,
        // Gearbox Emulation Drive Solenoid Current sense
        GearboxDriveSolenoid,
        // Gearbox Emulation Neutral Solenoid Current sense
        GearboxNeutralSolenoid,
        // Gearbox Emulation Backflush Solenoid Current sense
        GearboxBackflushSolenoid,
        // PTO/PTI Clutch Emulation Solenoid Current sense
        PTOEngageSolenoid,
        // PTO/PTI Clutch Emulation Solenoid Current sense
        PTODisengageSolenoid,
        // Shaft Brake Emulation Solenoid Current sense
        ShaftBrakeEngageSolenoid,
        // Engine Emulation Voltage-based Throttle input
        PrimaryThrottleV,
        // Engine Emulation Current-based Throttle input
        PrimaryThrottleI,
        // Engine Emulation PWM-based Throttle input
        PrimaryThrottlePWM,
        // 0xff
        NotFitted = 255,
    };

    const char* ToString(AnalogInputFunction myAnalogInputFunction, bool abbreviated = false);
    AnalogInputFunction StringTo(const char* pinput, HamJet::Types::PLETypes::AnalogInputFunction fallback);
    static constexpr uint8_t AnalogInputFunctionWidth = 8;

    // Digital Input Pins available for Input Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    enum class DigitalInputPin : uint8_t
    {
        // 0x0
        DIN1 = 0,
        DIN2,
        DIN3,
        DIN4,
        DIN5,
        DIN6,
        XDIN1,
        XDIN2,
        XDIN3,
        XDIN4,
        XDIN5,
        XDIN6,
        XDIN7,
        XDIN8,
        X2DIN1,
        X2DIN2,
        X2DIN3,
        X2DIN4,
        X2DIN5,
        X2DIN6,
        X2DIN7,
        X2DIN8,
        GPIO9,
        GPIO10,
        GPIO11,
        GPIO12,
        GPIO13,
        GPIO14,
        GPIO15,
        Count,
        // 0xff
        None = 255,
    };

    const char* ToString(DigitalInputPin myDigitalInputPin, bool abbreviated = false);
    DigitalInputPin StringTo(const char* pinput, HamJet::Types::PLETypes::DigitalInputPin fallback);
    static constexpr uint8_t DigitalInputPinWidth = 8;

    // Digital Output Pins available for Output Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    enum class DigitalOutputPin : uint8_t
    {
        // 0x0
        DOUT1 = 0,
        DOUT2,
        DOUT3,
        DOUT4,
        DOUT5,
        DOUT6,
        DOUT7,
        DOUT8,
        XDOUT1,
        XDOUT2,
        XDOUT3,
        XDOUT4,
        XDOUT5,
        XDOUT6,
        XDOUT7,
        XDOUT8,
        X2DOUT1,
        X2DOUT2,
        X2DOUT3,
        X2DOUT4,
        X2DOUT5,
        X2DOUT6,
        X2DOUT7,
        X2DOUT8,
        Count,
        // 0xff
        None = 255,
    };

    const char* ToString(DigitalOutputPin myDigitalOutputPin, bool abbreviated = false);
    DigitalOutputPin StringTo(const char* pinput, HamJet::Types::PLETypes::DigitalOutputPin fallback);
    static constexpr uint8_t DigitalOutputPinWidth = 8;

    // Analog Output Pins available for Analog Output Functions on the PLEv2.
    // We don't yet make the AAC channels available as Analog Outputs, but if we did they would be added here.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    enum class AnalogOutputPin : uint8_t
    {
        // 0x0
        DACOUT1 = 0,
        DACOUT2,
        DACOUT3,
        DACOUT4,
        DACOUT5,
        DACOUT6,
        DACOUT7,
        DACOUT8,
        DACOUT9,
        DACOUT10,
        DACOUT11,
        DACOUT12,
        Count,
        // 0xff
        None = 255,
    };

    const char* ToString(AnalogOutputPin myAnalogOutputPin, bool abbreviated = false);
    AnalogOutputPin StringTo(const char* pinput, HamJet::Types::PLETypes::AnalogOutputPin fallback);
    static constexpr uint8_t AnalogOutputPinWidth = 8;

    // Analog Input Pins available for Analog Output Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    enum class AnalogInputPin : uint8_t
    {
        // 0x0
        MON_IN1 = 0,
        MON_IN2,
        MON_IN3,
        MON_IN4,
        XMON_IN1,
        XMON_IN2,
        XMON_IN3,
        XMON_IN4,
        X2MON_IN1,
        X2MON_IN2,
        X2MON_IN3,
        X2MON_IN4,
        SOLENOID_CUR1,
        SOLENOID_CUR2,
        SOLENOID_CUR3,
        SOLENOID_CUR4,
        SOLENOID_CUR5,
        SOLENOID_CUR6,
        SOLENOID_CUR7,
        SOLENOID_CUR8,
        SOLENOID_CUR9,
        SOLENOID_CUR10,
        DIN7,
        DIN8,
        Count,
        // 0xff
        None = 255,
    };

    const char* ToString(AnalogInputPin myAnalogInputPin, bool abbreviated = false);
    AnalogInputPin StringTo(const char* pinput, HamJet::Types::PLETypes::AnalogInputPin fallback);
    static constexpr uint8_t AnalogInputPinWidth = 8;


    // Types

    // ****************UNIT NODE NUMBER******************

    class UnitNodeNumber
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Zero = 0,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2u };

        static constexpr auto Span = 2u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(UnitNodeNumber myUnitNodeNumber);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnitNodeNumber FromConstant( T value )
        {
            return UnitNodeNumber{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr UnitNodeNumber() : _value( FromConstant( 0 ) ) { }

        explicit UnitNodeNumber( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnitNodeNumber(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnitNodeNumber::Zero:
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

    // ****************DD009******************

    // 24-bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first
    class DD009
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
        static constexpr Values Maximum{ 4294967295u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967295u };

        static constexpr auto Span = 4294967295u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DD009 myDD009);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DD009 FromConstant( T value )
        {
            return DD009{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr DD009() : _value( FromConstant( 0 ) ) { }

        explicit DD009( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DD009(BaseT value) : _value( value ) { }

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

    // ****************DD128******************

    // For Engines:
    // 0 = Instance 0;          0 = Single Engine or Dual Engine Port
    // 1 = Instance 1;          1 = Dual Engine StarBoard
    // (for Multiple Engines,  Instances will start
    // thru                            from Bow, Port (0) to Stern, Starboard (n) )
    //
    // n = Instance n,  where n < 253
    // 253 = Reserve
    // 254 = Error;
    // 255 = Not available
    class DD128
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 252u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 252u };

        static constexpr auto Span = 252u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DD128 myDD128);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DD128 FromConstant( T value )
        {
            return DD128{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 254 
        constexpr DD128() : _value( FromConstant( 254 ) ) { }

        explicit DD128( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DD128(BaseT value) : _value( value ) { }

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

    // ****************RPM******************

    // Rotational velocity in revolutions per minute.
    class RPM
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffc
            Stopped = 65532,
            // 0xfffd
            Running,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 8u;
        static constexpr auto ScaleMul = 8u;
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
                case RPM::Stopped:
                case RPM::Running:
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

    // Rotational velocity in revolutions per minute.
    class RPMBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffc
            Stopped = 32764,
            // 0x7ffd
            Running,
        };

        static constexpr Values Minimum{ -32127 };
        static constexpr Values Maximum{ 32127 };
        static constexpr Values NominalMinimum{ -32127 };
        static constexpr Values NominalMaximum{ 32127 };

        static constexpr auto Span = 64254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 8;
        static constexpr auto ScaleMul = 8;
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
                case RPMBipolar::Stopped:
                case RPMBipolar::Running:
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

    // ****************RPM SLEW RATE******************

    // Engine slew rate
    class RPMSlewRate
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM/s";
        static constexpr auto& Units = u8" RPM/s";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32767 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32767 };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RPMSlewRate myRPMSlewRate);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPMSlewRate FromConstant( T value )
        {
            return RPMSlewRate{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  RPM/s
        constexpr RPMSlewRate() : _value( FromConstant( 0 ) ) { }

        explicit RPMSlewRate( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPMSlewRate(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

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

    // ****************GEAR RATIO******************

    // Gearbox reduction ratio between engine and jet-shaft.
    // Negative values indicate a reverse gear.
    class GearRatio
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " :1";
        static constexpr auto& Units = u8" :1";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32760 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32760 };

        static constexpr auto Span = 65528u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GearRatio myGearRatio);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GearRatio FromConstant( T value )
        {
            return GearRatio{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GearRatio() : _value( GearRatio::Values::Error ) { }

        explicit GearRatio( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GearRatio(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case GearRatio::NotFitted:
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

    // ****************STROKE LENGTH******************

    class StrokeLength
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mm";
        static constexpr auto& Units = u8" mm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65535u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65535u };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(StrokeLength myStrokeLength);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr StrokeLength FromConstant( T value )
        {
            return StrokeLength{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  mm
        constexpr StrokeLength() : _value( FromConstant( 0 ) ) { }

        explicit StrokeLength( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr StrokeLength(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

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

    // ****************AREA, SMALL******************

    class AreaSmall
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mm2";
        static constexpr auto& Units = u8" mm2";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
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

        static const char* ToString(AreaSmall myAreaSmall);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AreaSmall FromConstant( T value )
        {
            return AreaSmall{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  mm2
        constexpr AreaSmall() : _value( FromConstant( 0 ) ) { }

        explicit AreaSmall( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AreaSmall(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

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

    // ****************FLOW RATE******************

    class FlowRate
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " ml/min";
        static constexpr auto& Units = u8" ml/min";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65530u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65530u };

        static constexpr auto Span = 65530u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FlowRate myFlowRate);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FlowRate FromConstant( T value )
        {
            return FlowRate{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  ml/min
        constexpr FlowRate() : _value( FromConstant( 0 ) ) { }

        explicit FlowRate( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FlowRate(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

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

    // ****************PRESSURE******************

    // Pressure used for low pressure hydraulics. (Integer equivalent to kPa)
    class Pressure
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " bar";
        static constexpr auto& Units = u8" bar";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted,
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

        static const char* ToString(Pressure myPressure);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Pressure FromConstant( T value )
        {
            return Pressure{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Pressure() : _value( Pressure::Values::Error ) { }

        explicit Pressure( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Pressure(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Pressure::NotFitted:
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

    // ****************DISPLACEMENT, LOW******************

    class DisplacementLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mm";
        static constexpr auto& Units = u8" mm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65530u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65530u };

        static constexpr auto Span = 65530u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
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

        // Well defined default: 0  mm
        constexpr DisplacementLow() : _value( FromConstant( 0 ) ) { }

        explicit DisplacementLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DisplacementLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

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

    // ****************RATIO, SHORT******************

    // A ratio used
    class RatioShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " :1";
        static constexpr auto& Units = u8" :1";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Disabled = 0,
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

        static const char* ToString(RatioShort myRatioShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RatioShort FromConstant( T value )
        {
            return RatioShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Disabled
        constexpr RatioShort() : _value( RatioShort::Values::Disabled ) { }

        explicit RatioShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RatioShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RatioShort::Disabled:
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

    // ****************VOLUME******************

    // Volume in ml (aka cc)
    class Volume
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " ml";
        static constexpr auto& Units = u8" ml";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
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

    // ****************TEMPERATURE, LOW******************

    class TemperatureLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " K";
        static constexpr auto& Units = u8"\u00B0K";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TemperatureLow myTemperatureLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureLow FromConstant( T value )
        {
            return TemperatureLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TemperatureLow() : _value( TemperatureLow::Values::Error ) { }

        explicit TemperatureLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TemperatureLow::NotFitted:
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

    // ****************CURRENT, BIPOLAR, SHORT******************

    // Bipolar (+/-) DC current
    class CurrentBipolarShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7e
            Error = 126,
            // 0x7f
            NotFitted,
        };

        static constexpr Values Minimum{ -128 };
        static constexpr Values Maximum{ 124 };
        static constexpr Values NominalMinimum{ -128 };
        static constexpr Values NominalMaximum{ 124 };

        static constexpr auto Span = 252u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20;
        static constexpr auto ScaleMul = 20;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolarShort myCurrentBipolarShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolarShort FromConstant( T value )
        {
            return CurrentBipolarShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolarShort() : _value( CurrentBipolarShort::Values::Error ) { }

        explicit CurrentBipolarShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CurrentBipolarShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolarShort::NotFitted:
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

    // ****************CURRENT, 4 TO 20 MA, SHORT******************

    // Current in 4 to 20mA control loops
    class Current4to20mAShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " mA";
        static constexpr auto& Units = u8" mA";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 253u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 253u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Current4to20mAShort myCurrent4to20mAShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Current4to20mAShort FromConstant( T value )
        {
            return Current4to20mAShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Current4to20mAShort() : _value( Current4to20mAShort::Values::Error ) { }

        explicit Current4to20mAShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Current4to20mAShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Current4to20mAShort::NotFitted:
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

    // ****************VOLTAGE, SHORT******************

    // DC voltage
    class VoltageShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 63u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 63u };

        static constexpr auto Span = 63u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageShort myVoltageShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageShort FromConstant( T value )
        {
            return VoltageShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageShort() : _value( VoltageShort::Values::Error ) { }

        explicit VoltageShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageShort::NotFitted:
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

    // ****************VOLTAGE, LOW, SHORT******************

    // DC voltage
    class VoltageLowShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 252u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 252u };

        static constexpr auto Span = 252u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 40u;
        static constexpr auto ScaleMul = 40u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageLowShort myVoltageLowShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageLowShort FromConstant( T value )
        {
            return VoltageLowShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageLowShort() : _value( VoltageLowShort::Values::Error ) { }

        explicit VoltageLowShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageLowShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageLowShort::NotFitted:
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

    // ****************VOLTAGE, LOW******************

    // DC voltage
    class VoltageLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65000u };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageLow myVoltageLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageLow FromConstant( T value )
        {
            return VoltageLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageLow() : _value( VoltageLow::Values::Error ) { }

        explicit VoltageLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageLow::NotFitted:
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

    // ****************PERCENTAGE, FINE******************

    // Percentage (0 to 100 in 1/100ths of a percent)
    class PercentageFine
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 10000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 10000u };

        static constexpr auto Span = 10000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageFine myPercentageFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageFine FromConstant( T value )
        {
            return PercentageFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageFine() : _value( PercentageFine::Values::Error ) { }

        explicit PercentageFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageFine(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageFine::NotFitted:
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

    // ****************POWER, BIPOLAR, VERY HIGH******************

    // Power from -3,250,000 to 3,250,000 Watts (+/-3.25 MW) with 100 W (0.1kW) resolution.
    class PowerBipolarVeryHigh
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

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 100;

        static const char* ToString(PowerBipolarVeryHigh myPowerBipolarVeryHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerBipolarVeryHigh FromConstant( T value )
        {
            return PowerBipolarVeryHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PowerBipolarVeryHigh() : _value( PowerBipolarVeryHigh::Values::Error ) { }

        explicit PowerBipolarVeryHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PowerBipolarVeryHigh(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PowerBipolarVeryHigh::NotFitted:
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

        constexpr PowerTremendouslyHighLong(BaseT value) : _value( value ) { }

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

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline PLETypes::ThrottleDemandType Default<PLETypes::ThrottleDemandType>()
    {
        return PLETypes::ThrottleDemandType::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::ThrottleDemandType>()
    {
        return PLETypes::ThrottleDemandTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::ThrottleDemandType value )
    {
        switch ( value )
        {
        case PLETypes::ThrottleDemandType::Invalid:
        case PLETypes::ThrottleDemandType::Voltage:
        case PLETypes::ThrottleDemandType::Current:
        case PLETypes::ThrottleDemandType::Frequency:
        case PLETypes::ThrottleDemandType::PWM:
        case PLETypes::ThrottleDemandType::IncrementDecrement:
        case PLETypes::ThrottleDemandType::Local:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AxisLoadingType Default<PLETypes::AxisLoadingType>()
    {
        return PLETypes::AxisLoadingType::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AxisLoadingType>()
    {
        return PLETypes::AxisLoadingTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AxisLoadingType value )
    {
        switch ( value )
        {
        case PLETypes::AxisLoadingType::None:
        case PLETypes::AxisLoadingType::Constant:
        case PLETypes::AxisLoadingType::Linear:
        case PLETypes::AxisLoadingType::Bucket:
        case PLETypes::AxisLoadingType::Nozzle:
        case PLETypes::AxisLoadingType::TrimTab:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::GearboxFeedbackOverride Default<PLETypes::GearboxFeedbackOverride>()
    {
        return PLETypes::GearboxFeedbackOverride::Normal;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::GearboxFeedbackOverride>()
    {
        return PLETypes::GearboxFeedbackOverrideWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::GearboxFeedbackOverride value )
    {
        switch ( value )
        {
        case PLETypes::GearboxFeedbackOverride::Normal:
        case PLETypes::GearboxFeedbackOverride::Low:
        case PLETypes::GearboxFeedbackOverride::High:
        case PLETypes::GearboxFeedbackOverride::Loopback:
        case PLETypes::GearboxFeedbackOverride::SlowWiggly:
        case PLETypes::GearboxFeedbackOverride::FastWiggly:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::PositionFeedbackOverride Default<PLETypes::PositionFeedbackOverride>()
    {
        return PLETypes::PositionFeedbackOverride::Normal;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::PositionFeedbackOverride>()
    {
        return PLETypes::PositionFeedbackOverrideWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::PositionFeedbackOverride value )
    {
        switch ( value )
        {
        case PLETypes::PositionFeedbackOverride::Normal:
        case PLETypes::PositionFeedbackOverride::AStuck:
        case PLETypes::PositionFeedbackOverride::AHigh:
        case PLETypes::PositionFeedbackOverride::ALow:
        case PLETypes::PositionFeedbackOverride::BStuck:
        case PLETypes::PositionFeedbackOverride::BHigh:
        case PLETypes::PositionFeedbackOverride::BLow:
        case PLETypes::PositionFeedbackOverride::ABStuck:
        case PLETypes::PositionFeedbackOverride::ABHigh:
        case PLETypes::PositionFeedbackOverride::ABLow:
        case PLETypes::PositionFeedbackOverride::AHighBStuck:
        case PLETypes::PositionFeedbackOverride::AHighBLow:
        case PLETypes::PositionFeedbackOverride::ALowBStuck:
        case PLETypes::PositionFeedbackOverride::ALowBHigh:
        case PLETypes::PositionFeedbackOverride::AStuckBHigh:
        case PLETypes::PositionFeedbackOverride::AStuckBLow:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::FluidLevelSelect Default<PLETypes::FluidLevelSelect>()
    {
        return PLETypes::FluidLevelSelect::Switch;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::FluidLevelSelect>()
    {
        return PLETypes::FluidLevelSelectWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::FluidLevelSelect value )
    {
        switch ( value )
        {
        case PLETypes::FluidLevelSelect::Switch:
        case PLETypes::FluidLevelSelect::Analog:
        case PLETypes::FluidLevelSelect::OverrideLevel:
        case PLETypes::FluidLevelSelect::OverrideVoltage:
        case PLETypes::FluidLevelSelect::Empty:
        case PLETypes::FluidLevelSelect::Full:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::HydraulicFluidPressureSelect Default<PLETypes::HydraulicFluidPressureSelect>()
    {
        return PLETypes::HydraulicFluidPressureSelect::Analog;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::HydraulicFluidPressureSelect>()
    {
        return PLETypes::HydraulicFluidPressureSelectWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::HydraulicFluidPressureSelect value )
    {
        switch ( value )
        {
        case PLETypes::HydraulicFluidPressureSelect::Analog:
        case PLETypes::HydraulicFluidPressureSelect::OverridePressure:
        case PLETypes::HydraulicFluidPressureSelect::OverrideCurrent:
        case PLETypes::HydraulicFluidPressureSelect::ZeroMilliAmps:
        case PLETypes::HydraulicFluidPressureSelect::FourMilliAmps:
        case PLETypes::HydraulicFluidPressureSelect::TwentyMilliAmps:
        case PLETypes::HydraulicFluidPressureSelect::TwentyFiveMilliAmps:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::FluidTemperatureSelect Default<PLETypes::FluidTemperatureSelect>()
    {
        return PLETypes::FluidTemperatureSelect::Analog;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::FluidTemperatureSelect>()
    {
        return PLETypes::FluidTemperatureSelectWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::FluidTemperatureSelect value )
    {
        switch ( value )
        {
        case PLETypes::FluidTemperatureSelect::Analog:
        case PLETypes::FluidTemperatureSelect::OverrideTemperature:
        case PLETypes::FluidTemperatureSelect::FortyDegC:
        case PLETypes::FluidTemperatureSelect::EightyTwoDegC:
        case PLETypes::FluidTemperatureSelect::OverrideVoltage:
        case PLETypes::FluidTemperatureSelect::ZeroVolts:
        case PLETypes::FluidTemperatureSelect::FiveVolts:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::RPMSensorSelect Default<PLETypes::RPMSensorSelect>()
    {
        return PLETypes::RPMSensorSelect::ThreeFeatureNormal;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::RPMSensorSelect>()
    {
        return PLETypes::RPMSensorSelectWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::RPMSensorSelect value )
    {
        switch ( value )
        {
        case PLETypes::RPMSensorSelect::ThreeFeatureNormal:
        case PLETypes::RPMSensorSelect::ThreeFeatureEquiSpaced:
        case PLETypes::RPMSensorSelect::ThreeFeatureReverse:
        case PLETypes::RPMSensorSelect::ThreeFeatureNarrow:
        case PLETypes::RPMSensorSelect::Low:
        case PLETypes::RPMSensorSelect::High:
        case PLETypes::RPMSensorSelect::FourFeatureEquiSpaced:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::FluidPressureSelect Default<PLETypes::FluidPressureSelect>()
    {
        return PLETypes::FluidPressureSelect::Analog;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::FluidPressureSelect>()
    {
        return PLETypes::FluidPressureSelectWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::FluidPressureSelect value )
    {
        switch ( value )
        {
        case PLETypes::FluidPressureSelect::Analog:
        case PLETypes::FluidPressureSelect::OverridePressure:
        case PLETypes::FluidPressureSelect::OverrideVoltage:
        case PLETypes::FluidPressureSelect::ZeroVolts:
        case PLETypes::FluidPressureSelect::FiveVolts:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AxisID Default<PLETypes::AxisID>()
    {
        return PLETypes::AxisID::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AxisID>()
    {
        return PLETypes::AxisIDWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AxisID value )
    {
        switch ( value )
        {
        case PLETypes::AxisID::Invalid:
        case PLETypes::AxisID::Steering:
        case PLETypes::AxisID::Reverse:
        case PLETypes::AxisID::Interceptor:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::FlashType Default<PLETypes::FlashType>()
    {
        return PLETypes::FlashType::Off;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::FlashType>()
    {
        return PLETypes::FlashTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::FlashType value )
    {
        switch ( value )
        {
        case PLETypes::FlashType::Off:
        case PLETypes::FlashType::On:
        case PLETypes::FlashType::Slow:
        case PLETypes::FlashType::Fast:
        case PLETypes::FlashType::_1Short:
        case PLETypes::FlashType::_2Short:
        case PLETypes::FlashType::_3Short:
        case PLETypes::FlashType::_1Long:
        case PLETypes::FlashType::_2Long:
        case PLETypes::FlashType::_3Long:
        case PLETypes::FlashType::SlowOccult:
        case PLETypes::FlashType::FastOccult:
        case PLETypes::FlashType::SlowOffOff:
        case PLETypes::FlashType::_1Continuous:
        case PLETypes::FlashType::Number:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::TransmissionGear Default<PLETypes::TransmissionGear>()
    {
        return PLETypes::TransmissionGear::Error;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::TransmissionGear>()
    {
        return PLETypes::TransmissionGearWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::TransmissionGear value )
    {
        switch ( value )
        {
        case PLETypes::TransmissionGear::Unknown:
        case PLETypes::TransmissionGear::Reverse:
        case PLETypes::TransmissionGear::Reverse2:
        case PLETypes::TransmissionGear::Neutral:
        case PLETypes::TransmissionGear::Drive:
        case PLETypes::TransmissionGear::Drive2:
        case PLETypes::TransmissionGear::Engaging:
        case PLETypes::TransmissionGear::Disengaging:
        case PLETypes::TransmissionGear::Error:
        case PLETypes::TransmissionGear::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::UnitType Default<PLETypes::UnitType>()
    {
        return PLETypes::UnitType::UnitInvalid;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::UnitType>()
    {
        return PLETypes::UnitTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::UnitType value )
    {
        switch ( value )
        {
        case PLETypes::UnitType::UnitInvalid:
        case PLETypes::UnitType::XTDEAU:
        case PLETypes::UnitType::UnitPLEU:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::NodeType Default<PLETypes::NodeType>()
    {
        return PLETypes::NodeType{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<PLETypes::NodeType>()
    {
        return PLETypes::NodeTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::NodeType value )
    {
        switch ( value )
        {
        case PLETypes::NodeType::XCPToDanfossECSAdapter:
        case PLETypes::NodeType::NodePLEUEmulator:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::GroupID Default<PLETypes::GroupID>()
    {
        return PLETypes::GroupID::GroupIDNone;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::GroupID>()
    {
        return PLETypes::GroupIDWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::GroupID value )
    {
        switch ( value )
        {
        case PLETypes::GroupID::GroupIDNone:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::SystemRole Default<PLETypes::SystemRole>()
    {
        return PLETypes::SystemRole::SystemRoleInvalid;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::SystemRole>()
    {
        return PLETypes::SystemRoleWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::SystemRole value )
    {
        switch ( value )
        {
        case PLETypes::SystemRole::SystemRoleInvalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::JetSetBits Default<PLETypes::JetSetBits>()
    {
        return PLETypes::JetSetBits::JetSetBitsNone;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::JetSetBits>()
    {
        return PLETypes::JetSetBitsWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::JetSetBits value )
    {
        switch ( value )
        {
        case PLETypes::JetSetBits::JetSetBitsNone:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::Mode Default<PLETypes::Mode>()
    {
        return PLETypes::Mode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<PLETypes::Mode>()
    {
        return PLETypes::ModeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::Mode value )
    {
        switch ( value )
        {
        case PLETypes::Mode::ModeOperational:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::ElectricMachineControlMode Default<PLETypes::ElectricMachineControlMode>()
    {
        return PLETypes::ElectricMachineControlMode::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::ElectricMachineControlMode>()
    {
        return PLETypes::ElectricMachineControlModeWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::ElectricMachineControlMode value )
    {
        switch ( value )
        {
        case PLETypes::ElectricMachineControlMode::RPM:
        case PLETypes::ElectricMachineControlMode::Torque:
        case PLETypes::ElectricMachineControlMode::Power:
        case PLETypes::ElectricMachineControlMode::Off:
        case PLETypes::ElectricMachineControlMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::InputShaftDevice Default<PLETypes::InputShaftDevice>()
    {
        return PLETypes::InputShaftDevice{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<PLETypes::InputShaftDevice>()
    {
        return PLETypes::InputShaftDeviceWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::InputShaftDevice value )
    {
        switch ( value )
        {
        case PLETypes::InputShaftDevice::Engine:
        case PLETypes::InputShaftDevice::ElectricMachine:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AuxiliaryDevice Default<PLETypes::AuxiliaryDevice>()
    {
        return PLETypes::AuxiliaryDevice::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AuxiliaryDevice>()
    {
        return PLETypes::AuxiliaryDeviceWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AuxiliaryDevice value )
    {
        switch ( value )
        {
        case PLETypes::AuxiliaryDevice::None:
        case PLETypes::AuxiliaryDevice::ElectricMachine:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::DD176 Default<PLETypes::DD176>()
    {
        return PLETypes::DD176::Nulladdress;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::DD176>()
    {
        return PLETypes::DD176Width;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::DD176 value )
    {
        switch ( value )
        {
        case PLETypes::DD176::Reserved:
        case PLETypes::DD176::Reserved2:
        case PLETypes::DD176::Nulladdress:
        case PLETypes::DD176::Globaladdress:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::ShaftBrakeStateOverride Default<PLETypes::ShaftBrakeStateOverride>()
    {
        return PLETypes::ShaftBrakeStateOverride::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::ShaftBrakeStateOverride>()
    {
        return PLETypes::ShaftBrakeStateOverrideWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::ShaftBrakeStateOverride value )
    {
        switch ( value )
        {
        case PLETypes::ShaftBrakeStateOverride::None:
        case PLETypes::ShaftBrakeStateOverride::Disengaged:
        case PLETypes::ShaftBrakeStateOverride::Engaged:
        case PLETypes::ShaftBrakeStateOverride::Failed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::OutputFunction Default<PLETypes::OutputFunction>()
    {
        return PLETypes::OutputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::OutputFunction>()
    {
        return PLETypes::OutputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::OutputFunction value )
    {
        switch ( value )
        {
        case PLETypes::OutputFunction::GearboxDriveFeedback:
        case PLETypes::OutputFunction::GearboxNeutralFeedback:
        case PLETypes::OutputFunction::GearboxBackflushFeedback:
        case PLETypes::OutputFunction::GearboxShiftInhibit:
        case PLETypes::OutputFunction::GearboxAuxiliaryClutchEngagedFeedback:
        case PLETypes::OutputFunction::ShaftBrakeEngagedFeedback:
        case PLETypes::OutputFunction::ShaftBrakeFailed:
        case PLETypes::OutputFunction::ShaftBrakeInhibit:
        case PLETypes::OutputFunction::EngineRunning:
        case PLETypes::OutputFunction::EngineLocalThrottle:
        case PLETypes::OutputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::InputFunction Default<PLETypes::InputFunction>()
    {
        return PLETypes::InputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::InputFunction>()
    {
        return PLETypes::InputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::InputFunction value )
    {
        switch ( value )
        {
        case PLETypes::InputFunction::EngineIgnitionPower:
        case PLETypes::InputFunction::EngineIgnitionStarter:
        case PLETypes::InputFunction::ThrottleIncrement:
        case PLETypes::InputFunction::ThrottleDecrement:
        case PLETypes::InputFunction::GearboxAuxiliaryOilPumpStart:
        case PLETypes::InputFunction::JetBearingStart:
        case PLETypes::InputFunction::JHPUAuxiliaryStart:
        case PLETypes::InputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AnalogOutputFunction Default<PLETypes::AnalogOutputFunction>()
    {
        return PLETypes::AnalogOutputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AnalogOutputFunction>()
    {
        return PLETypes::AnalogOutputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AnalogOutputFunction value )
    {
        switch ( value )
        {
        case PLETypes::AnalogOutputFunction::SteeringPositionA:
        case PLETypes::AnalogOutputFunction::SteeringPositionB:
        case PLETypes::AnalogOutputFunction::ReversePositionA:
        case PLETypes::AnalogOutputFunction::ReversePositionB:
        case PLETypes::AnalogOutputFunction::BearingOilLevel:
        case PLETypes::AnalogOutputFunction::BearingOilPressure:
        case PLETypes::AnalogOutputFunction::BearingOilTemperature:
        case PLETypes::AnalogOutputFunction::HydraulicOilLevel:
        case PLETypes::AnalogOutputFunction::HydraulicOilPressure:
        case PLETypes::AnalogOutputFunction::HydraulicOilTemperature:
        case PLETypes::AnalogOutputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AnalogInputFunction Default<PLETypes::AnalogInputFunction>()
    {
        return PLETypes::AnalogInputFunction::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AnalogInputFunction>()
    {
        return PLETypes::AnalogInputFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AnalogInputFunction value )
    {
        switch ( value )
        {
        case PLETypes::AnalogInputFunction::SteeringPortSolenoid:
        case PLETypes::AnalogInputFunction::SteeringStarboardSolenoid:
        case PLETypes::AnalogInputFunction::ReverseUpSolenoid:
        case PLETypes::AnalogInputFunction::ReverseDownSolenoid:
        case PLETypes::AnalogInputFunction::GearboxDriveSolenoid:
        case PLETypes::AnalogInputFunction::GearboxNeutralSolenoid:
        case PLETypes::AnalogInputFunction::GearboxBackflushSolenoid:
        case PLETypes::AnalogInputFunction::PTOEngageSolenoid:
        case PLETypes::AnalogInputFunction::PTODisengageSolenoid:
        case PLETypes::AnalogInputFunction::ShaftBrakeEngageSolenoid:
        case PLETypes::AnalogInputFunction::PrimaryThrottleV:
        case PLETypes::AnalogInputFunction::PrimaryThrottleI:
        case PLETypes::AnalogInputFunction::PrimaryThrottlePWM:
        case PLETypes::AnalogInputFunction::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::DigitalInputPin Default<PLETypes::DigitalInputPin>()
    {
        return PLETypes::DigitalInputPin::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::DigitalInputPin>()
    {
        return PLETypes::DigitalInputPinWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::DigitalInputPin value )
    {
        switch ( value )
        {
        case PLETypes::DigitalInputPin::DIN1:
        case PLETypes::DigitalInputPin::DIN2:
        case PLETypes::DigitalInputPin::DIN3:
        case PLETypes::DigitalInputPin::DIN4:
        case PLETypes::DigitalInputPin::DIN5:
        case PLETypes::DigitalInputPin::DIN6:
        case PLETypes::DigitalInputPin::XDIN1:
        case PLETypes::DigitalInputPin::XDIN2:
        case PLETypes::DigitalInputPin::XDIN3:
        case PLETypes::DigitalInputPin::XDIN4:
        case PLETypes::DigitalInputPin::XDIN5:
        case PLETypes::DigitalInputPin::XDIN6:
        case PLETypes::DigitalInputPin::XDIN7:
        case PLETypes::DigitalInputPin::XDIN8:
        case PLETypes::DigitalInputPin::X2DIN1:
        case PLETypes::DigitalInputPin::X2DIN2:
        case PLETypes::DigitalInputPin::X2DIN3:
        case PLETypes::DigitalInputPin::X2DIN4:
        case PLETypes::DigitalInputPin::X2DIN5:
        case PLETypes::DigitalInputPin::X2DIN6:
        case PLETypes::DigitalInputPin::X2DIN7:
        case PLETypes::DigitalInputPin::X2DIN8:
        case PLETypes::DigitalInputPin::GPIO9:
        case PLETypes::DigitalInputPin::GPIO10:
        case PLETypes::DigitalInputPin::GPIO11:
        case PLETypes::DigitalInputPin::GPIO12:
        case PLETypes::DigitalInputPin::GPIO13:
        case PLETypes::DigitalInputPin::GPIO14:
        case PLETypes::DigitalInputPin::GPIO15:
        case PLETypes::DigitalInputPin::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::DigitalOutputPin Default<PLETypes::DigitalOutputPin>()
    {
        return PLETypes::DigitalOutputPin::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::DigitalOutputPin>()
    {
        return PLETypes::DigitalOutputPinWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::DigitalOutputPin value )
    {
        switch ( value )
        {
        case PLETypes::DigitalOutputPin::DOUT1:
        case PLETypes::DigitalOutputPin::DOUT2:
        case PLETypes::DigitalOutputPin::DOUT3:
        case PLETypes::DigitalOutputPin::DOUT4:
        case PLETypes::DigitalOutputPin::DOUT5:
        case PLETypes::DigitalOutputPin::DOUT6:
        case PLETypes::DigitalOutputPin::DOUT7:
        case PLETypes::DigitalOutputPin::DOUT8:
        case PLETypes::DigitalOutputPin::XDOUT1:
        case PLETypes::DigitalOutputPin::XDOUT2:
        case PLETypes::DigitalOutputPin::XDOUT3:
        case PLETypes::DigitalOutputPin::XDOUT4:
        case PLETypes::DigitalOutputPin::XDOUT5:
        case PLETypes::DigitalOutputPin::XDOUT6:
        case PLETypes::DigitalOutputPin::XDOUT7:
        case PLETypes::DigitalOutputPin::XDOUT8:
        case PLETypes::DigitalOutputPin::X2DOUT1:
        case PLETypes::DigitalOutputPin::X2DOUT2:
        case PLETypes::DigitalOutputPin::X2DOUT3:
        case PLETypes::DigitalOutputPin::X2DOUT4:
        case PLETypes::DigitalOutputPin::X2DOUT5:
        case PLETypes::DigitalOutputPin::X2DOUT6:
        case PLETypes::DigitalOutputPin::X2DOUT7:
        case PLETypes::DigitalOutputPin::X2DOUT8:
        case PLETypes::DigitalOutputPin::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AnalogOutputPin Default<PLETypes::AnalogOutputPin>()
    {
        return PLETypes::AnalogOutputPin::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AnalogOutputPin>()
    {
        return PLETypes::AnalogOutputPinWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AnalogOutputPin value )
    {
        switch ( value )
        {
        case PLETypes::AnalogOutputPin::DACOUT1:
        case PLETypes::AnalogOutputPin::DACOUT2:
        case PLETypes::AnalogOutputPin::DACOUT3:
        case PLETypes::AnalogOutputPin::DACOUT4:
        case PLETypes::AnalogOutputPin::DACOUT5:
        case PLETypes::AnalogOutputPin::DACOUT6:
        case PLETypes::AnalogOutputPin::DACOUT7:
        case PLETypes::AnalogOutputPin::DACOUT8:
        case PLETypes::AnalogOutputPin::DACOUT9:
        case PLETypes::AnalogOutputPin::DACOUT10:
        case PLETypes::AnalogOutputPin::DACOUT11:
        case PLETypes::AnalogOutputPin::DACOUT12:
        case PLETypes::AnalogOutputPin::None:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline PLETypes::AnalogInputPin Default<PLETypes::AnalogInputPin>()
    {
        return PLETypes::AnalogInputPin::None;
    }
    template<>
    constexpr inline uint32_t Width<PLETypes::AnalogInputPin>()
    {
        return PLETypes::AnalogInputPinWidth;
    }

    template<>
    constexpr inline bool IsValid( PLETypes::AnalogInputPin value )
    {
        switch ( value )
        {
        case PLETypes::AnalogInputPin::MON_IN1:
        case PLETypes::AnalogInputPin::MON_IN2:
        case PLETypes::AnalogInputPin::MON_IN3:
        case PLETypes::AnalogInputPin::MON_IN4:
        case PLETypes::AnalogInputPin::XMON_IN1:
        case PLETypes::AnalogInputPin::XMON_IN2:
        case PLETypes::AnalogInputPin::XMON_IN3:
        case PLETypes::AnalogInputPin::XMON_IN4:
        case PLETypes::AnalogInputPin::X2MON_IN1:
        case PLETypes::AnalogInputPin::X2MON_IN2:
        case PLETypes::AnalogInputPin::X2MON_IN3:
        case PLETypes::AnalogInputPin::X2MON_IN4:
        case PLETypes::AnalogInputPin::SOLENOID_CUR1:
        case PLETypes::AnalogInputPin::SOLENOID_CUR2:
        case PLETypes::AnalogInputPin::SOLENOID_CUR3:
        case PLETypes::AnalogInputPin::SOLENOID_CUR4:
        case PLETypes::AnalogInputPin::SOLENOID_CUR5:
        case PLETypes::AnalogInputPin::SOLENOID_CUR6:
        case PLETypes::AnalogInputPin::SOLENOID_CUR7:
        case PLETypes::AnalogInputPin::SOLENOID_CUR8:
        case PLETypes::AnalogInputPin::SOLENOID_CUR9:
        case PLETypes::AnalogInputPin::SOLENOID_CUR10:
        case PLETypes::AnalogInputPin::DIN7:
        case PLETypes::AnalogInputPin::DIN8:
        case PLETypes::AnalogInputPin::None:
            return true;
        default:
            return false;
        }
    }


}

namespace HamJet::Types::PLETypes
{
    // Structures


}
