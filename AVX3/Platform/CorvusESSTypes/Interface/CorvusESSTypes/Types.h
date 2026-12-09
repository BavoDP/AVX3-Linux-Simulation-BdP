/// Protocol level CorvusESSTypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/CorvusESSTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>
#include "HJTypes/Types.h"

// Defines

// Types

namespace HamJet::Types::CorvusESSTypes
{
    // Enums

    enum class Faults1FlagID : uint16_t
    {
        MaintChargeWarning = 0,
        xRedFlagLowVoltageSys,
        xRedFlagHighTempSys,
        xRedFlagHighCurrentSys,
        WarningDoorSwitchHVCabinet,
        WarningDoorSwitchBatterySpace,
        AlarmGroundFaultSystem,
        AlarmEmergencyStopActivated,
        xStringCurrentDeviation,
        xProtFlagUndervoltageSys,
        xProtFlagOvervoltageSys,
        xProtFlagOverheatSys,
        xProtFlagNoCommSys,
        xProtFlagHVILSys,
        xProtFlagDischrgOvercurrentSys,
        xProtFlagChrgOvercurrentSys,
    };

    const char* ToString(Faults1FlagID myFaults1FlagID, bool abbreviated = false);
    Faults1FlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Faults1FlagID fallback);
    static constexpr uint8_t Faults1FlagIDWidth = 16;

    enum class Faults2FlagID : uint16_t
    {
        AlarmDriveReadySystem = 0,
        AlarmHVILSystemHVCabinet,
        AlarmFireDetectionBatterySystem,
        AlarmExtractorFanBatterySystem,
        AlarmHighAmbientTemperature,
        AlarmStringServiceSwitchSystem,
        AlarmStringContactorFaultSystem,
        AlarmStringHVILConnectorSystem,
        AlarmChargeCurrentDeviation,
        xCanRxMonitorAlarm,
        WarningCO2HighLimitBatteryRoom,
        WarningHighCellVoltageSystem,
        WarningLowCellTemperatureSystem,
        AlarmMissingCurrentSensorSystem,
        GasAlarmBatteryRoom,
        AlarmCellOverheat,
    };

    const char* ToString(Faults2FlagID myFaults2FlagID, bool abbreviated = false);
    Faults2FlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Faults2FlagID fallback);
    static constexpr uint8_t Faults2FlagIDWidth = 16;

    enum class Faults3FlagID : uint16_t
    {
        AlarmModbusCommunicationLostWithIOUnitSystem = 0,
        LocalControlBatterySystemActivated,
        WarningAllStringsNotActiveReasonUnbalancedVoltages,
        WarningAllStringsNotConnected,
    };

    const char* ToString(Faults3FlagID myFaults3FlagID, bool abbreviated = false);
    Faults3FlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Faults3FlagID fallback);
    static constexpr uint8_t Faults3FlagIDWidth = 16;

    enum class StringStatus : uint16_t
    {
        Inactive = 0,
        Active,
    };

    const char* ToString(StringStatus myStringStatus, bool abbreviated = false);
    StringStatus StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::StringStatus fallback);
    static constexpr uint8_t StringStatusWidth = 16;

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Faults Flag ID, except aggregated over all Strings belonging to this Array.
    enum class Gen4FaultsFlagID : uint16_t
    {
        // 0x0
        SEOverVoltageFault = 0,
        // 0x1
        SEUnderVoltageFault,
        // 0x2
        CellOverTemperatureFault,
        // 0x4
        EstopActiveFault = 4,
        // 0x5
        StringSafetyShutdownFault,
        // 0x6
        StringGroundFault,
        // 0x7
        StringContactorMalfunctionFault,
        // 0x8
        StringLowTemperatureOvercurrentFault,
        // 0x9
        StringHighVoltageInterlockOpen,
    };

    const char* ToString(Gen4FaultsFlagID myGen4FaultsFlagID, bool abbreviated = false);
    Gen4FaultsFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Gen4FaultsFlagID fallback);
    static constexpr uint8_t Gen4FaultsFlagIDWidth = 16;

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    enum class Gen4StringFaultsFlagID : uint16_t
    {
        // 0x0
        SEOverVoltageFault = 0,
        // 0x1
        SEUnderVoltageFault,
        // 0x2
        CellOverTemperatureFault,
        // 0x4
        EstopActiveFault = 4,
        // 0x5
        StringSafetyShutdownFault,
        // 0x6
        StringGroundFault,
        // 0x7
        StringContactorMalfunctionFault,
        // 0x8
        StringLowTemperatureOvercurrentFault,
        // 0x9
        StringHighVoltageInterlockOpen,
        // 0xb
        PowerPathOverTemperatureFault = 11,
    };

    const char* ToString(Gen4StringFaultsFlagID myGen4StringFaultsFlagID, bool abbreviated = false);
    Gen4StringFaultsFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Gen4StringFaultsFlagID fallback);
    static constexpr uint8_t Gen4StringFaultsFlagIDWidth = 16;

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Warnings Flag ID, except aggregated over all Strings belonging to this Array.
    enum class Gen4WarningsFlagID : uint16_t
    {
        // 0x0
        SEOverVoltageWarning = 0,
        // 0x1
        SEUnderVoltageWarning,
        // 0x2
        CellOverTemperatureWarning,
        // 0x3
        InternalCommsWarning,
        // 0x4
        OverCurrentWarning,
    };

    const char* ToString(Gen4WarningsFlagID myGen4WarningsFlagID, bool abbreviated = false);
    Gen4WarningsFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Gen4WarningsFlagID fallback);
    static constexpr uint8_t Gen4WarningsFlagIDWidth = 16;

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    enum class Gen4StringWarningsFlagID : uint16_t
    {
        // 0x0
        SEOverVoltageWarning = 0,
        // 0x1
        SEUnderVoltageWarning,
        // 0x2
        CellOverTemperatureWarning,
        // 0x3
        InternalCommsWarning,
        // 0x4
        OverCurrentWarning,
        // 0x6
        PowerPathOverTemperatureWarning = 6,
    };

    const char* ToString(Gen4StringWarningsFlagID myGen4StringWarningsFlagID, bool abbreviated = false);
    Gen4StringWarningsFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Gen4StringWarningsFlagID fallback);
    static constexpr uint8_t Gen4StringWarningsFlagIDWidth = 16;

    enum class StringRedundancyStatusFlagID : uint16_t
    {
        LossOfRedundancyAtString = 0,
    };

    const char* ToString(StringRedundancyStatusFlagID myStringRedundancyStatusFlagID, bool abbreviated = false);
    StringRedundancyStatusFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::StringRedundancyStatusFlagID fallback);
    static constexpr uint8_t StringRedundancyStatusFlagIDWidth = 16;

    // Byte 1 (0:7) is String Pre-charge status flag, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.5.1 (Strings Detailed Status).
    enum class Gen4StringStatusFlagID : uint16_t
    {
        // 0x0
        Fault = 0,
        // 0x1
        Warning,
        // 0x2
        Connected,
        // 0x3
        Connecting,
        // 0x4
        ServiceRequired,
        // 0x5
        CellBalancingStatus,
        // 0x6
        CellsOutOfBalance,
    };

    const char* ToString(Gen4StringStatusFlagID myGen4StringStatusFlagID, bool abbreviated = false);
    Gen4StringStatusFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::Gen4StringStatusFlagID fallback);
    static constexpr uint8_t Gen4StringStatusFlagIDWidth = 16;

    enum class StringPreChargeStatusFlagID : uint8_t
    {
        // 0x0
        NoData = 0,
        // 0x1
        Ready,
        // 0x2
        PreCharging,
        // 0x3
        Finished,
        // 0x4
        TimedoutRetryReady,
        // 0x5
        TimedoutOverEnergyLimitTriggered,
        // 0x6
        OverTemperatureCoolingDown,
    };

    const char* ToString(StringPreChargeStatusFlagID myStringPreChargeStatusFlagID, bool abbreviated = false);
    StringPreChargeStatusFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::StringPreChargeStatusFlagID fallback);
    static constexpr uint8_t StringPreChargeStatusFlagIDWidth = 8;

    enum class PackControllerStatusFlagID : uint8_t
    {
        // 0x0
        PackControllerRedundancyLost = 0,
    };

    const char* ToString(PackControllerStatusFlagID myPackControllerStatusFlagID, bool abbreviated = false);
    PackControllerStatusFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::PackControllerStatusFlagID fallback);
    static constexpr uint8_t PackControllerStatusFlagIDWidth = 8;

    // Byte 1 (0:7) is Minimum Coolant Flow, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.10.
    enum class StackAlarmStatusFlagID : uint16_t
    {
        // 0x0
        PotentialCoolingLeakDetected = 0,
        // 0x1
        InletTemperatureHigh,
        // 0x2
        OutletTemperatureHigh,
        // 0x3
        CoolantSensorFailure,
    };

    const char* ToString(StackAlarmStatusFlagID myStackAlarmStatusFlagID, bool abbreviated = false);
    StackAlarmStatusFlagID StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::StackAlarmStatusFlagID fallback);
    static constexpr uint8_t StackAlarmStatusFlagIDWidth = 16;

    enum class ModbusInterfaceVersion : uint8_t
    {
        // 0x0
        Unknown = 0,
        // 0x1
        Gen1,
        // 0x2
        Gen4,
    };

    const char* ToString(ModbusInterfaceVersion myModbusInterfaceVersion, bool abbreviated = false);
    ModbusInterfaceVersion StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::ModbusInterfaceVersion fallback);
    static constexpr uint8_t ModbusInterfaceVersionWidth = 4;

    enum class BatterySystemControllerSubSections : uint16_t
    {
        // 0x0
        Layout = 0,
        Faults,
    };

    const char* ToString(BatterySystemControllerSubSections myBatterySystemControllerSubSections, bool abbreviated = false);
    BatterySystemControllerSubSections StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::BatterySystemControllerSubSections fallback);
    static constexpr uint8_t BatterySystemControllerSubSectionsWidth = 16;

    enum class BatteryStringSubSections : uint16_t
    {
        // 0x0
        Layout = 0,
        Faults,
    };

    const char* ToString(BatteryStringSubSections myBatteryStringSubSections, bool abbreviated = false);
    BatteryStringSubSections StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::BatteryStringSubSections fallback);
    static constexpr uint8_t BatteryStringSubSectionsWidth = 16;

    enum class BatteryStackSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        Layout,
    };

    const char* ToString(BatteryStackSubSections myBatteryStackSubSections, bool abbreviated = false);
    BatteryStackSubSections StringTo(const char* pinput, HamJet::Types::CorvusESSTypes::BatteryStackSubSections fallback);
    static constexpr uint8_t BatteryStackSubSectionsWidth = 16;


    // Types

    // ****************NUMERIC VALUE, BIPOLAR******************

    // Place-holder type for Modbus registers where the scaling is not known
    class NumericValueBipolar
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int32_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ -2147483647 };
        static constexpr Values Maximum{ 2147483647 };
        static constexpr Values NominalMinimum{ -2147483647 };
        static constexpr Values NominalMaximum{ 2147483647 };

        static constexpr auto Span = 4294967294u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(NumericValueBipolar myNumericValueBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr NumericValueBipolar FromConstant( T value )
        {
            return NumericValueBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr NumericValueBipolar() : _value( FromConstant( 0 ) ) { }

        explicit NumericValueBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr NumericValueBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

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

    // ****************PERCENTAGE******************

    // Percentage from 0 to 100% with 1% resolution
    class Percentage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 100 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 100 };

        static constexpr auto Span = 100u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Percentage myPercentage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Percentage FromConstant( T value )
        {
            return Percentage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  %
        constexpr Percentage() : _value( FromConstant( 0 ) ) { }

        explicit Percentage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Percentage(BaseT value) : _value( value ) { }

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

    // ****************PERCENTAGE, SHORT******************

    // Percentage from 0 to 100% with 1% resolution
    class PercentageShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = int8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 100 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 100 };

        static constexpr auto Span = 100u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PercentageShort myPercentageShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShort FromConstant( T value )
        {
            return PercentageShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  %
        constexpr PercentageShort() : _value( FromConstant( 0 ) ) { }

        explicit PercentageShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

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

    // ****************PERCENTAGE, FINE******************

    // Percentage from 0 to 100% with 0.1% resolution
    class PercentageFine
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 1000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 1000 };

        static constexpr auto Span = 1000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(PercentageFine myPercentageFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageFine FromConstant( T value )
        {
            return PercentageFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  %
        constexpr PercentageFine() : _value( FromConstant( 0 ) ) { }

        explicit PercentageFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageFine(BaseT value) : _value( value ) { }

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

    // ****************TEMPERATURE******************

    // Temperature from -100 to 154 degC with 0.1 degC resolution
    class Temperature
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " degC";
        static constexpr auto& Units = u8" degC";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ -1000 };
        static constexpr Values Maximum{ 1540 };
        static constexpr Values NominalMinimum{ -1000 };
        static constexpr Values NominalMaximum{ 1540 };

        static constexpr auto Span = 2540u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Temperature myTemperature);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Temperature FromConstant( T value )
        {
            return Temperature{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  degC
        constexpr Temperature() : _value( FromConstant( 0 ) ) { }

        explicit Temperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Temperature(BaseT value) : _value( value ) { }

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

    // ****************TEMPERATURE, COARSE******************

    // Temperature from -100 to 154 degC with 1 degC resolution
    class TemperatureCoarse
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " degC";
        static constexpr auto& Units = u8" degC";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ -100 };
        static constexpr Values Maximum{ 154 };
        static constexpr Values NominalMinimum{ -100 };
        static constexpr Values NominalMaximum{ 154 };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TemperatureCoarse myTemperatureCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureCoarse FromConstant( T value )
        {
            return TemperatureCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  degC
        constexpr TemperatureCoarse() : _value( FromConstant( 0 ) ) { }

        explicit TemperatureCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureCoarse(BaseT value) : _value( value ) { }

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

    // ****************VOLTAGE******************

    // Voltage from -32,768 to 32,767 V with 1 V resolution.
    // The range isn't actually specified by Corvus, we infer it from the range of int16
    class Voltage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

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

        static const char* ToString(Voltage myVoltage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  V
        constexpr Voltage() : _value( FromConstant( 0 ) ) { }

        explicit Voltage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Voltage(BaseT value) : _value( value ) { }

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

    // ****************VOLTAGE, LOW******************

    // Voltage from 0 to 4.55 V with 0.01 V resolution.
    class VoltageLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 455 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 455 };

        static constexpr auto Span = 455u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(VoltageLow myVoltageLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageLow FromConstant( T value )
        {
            return VoltageLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  V
        constexpr VoltageLow() : _value( FromConstant( 0 ) ) { }

        explicit VoltageLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageLow(BaseT value) : _value( value ) { }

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

    // ****************VOLTAGE, FINE******************

    // Voltage from 0 to 65.0 V with 0.001 V resolution.
    class VoltageFine
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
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

        static const char* ToString(VoltageFine myVoltageFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageFine FromConstant( T value )
        {
            return VoltageFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  V
        constexpr VoltageFine() : _value( FromConstant( 0 ) ) { }

        explicit VoltageFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageFine(BaseT value) : _value( value ) { }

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

    // ****************POWER******************

    // Power from -32,768,000 W (-32,768 kW) to 32,767,000 W (32,767 kW) with 1000 W (1 kW) resolution.
    // Positive is power in to the battery, negative is power out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    // Note that Corvus specify this in kW, but we convert to W as is the AVX convention
    class Power
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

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
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1000;

        static const char* ToString(Power myPower);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Power FromConstant( T value )
        {
            return Power{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  W
        constexpr Power() : _value( FromConstant( 0 ) ) { }

        explicit Power( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Power(BaseT value) : _value( value ) { }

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

    // ****************POWER, LOW******************

    // Power from -3,276,800 W (-3,267.8 kW) to 3,276,700 W (3,276.7 kW) with 100 W (0.1 kW) resolution.
    // Positive is power in to the battery, Negative is power out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    // Note that Corvus specify this in kW, but we convert to W as is the AVX convention
    class PowerLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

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
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 100;

        static const char* ToString(PowerLow myPowerLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerLow FromConstant( T value )
        {
            return PowerLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  W
        constexpr PowerLow() : _value( FromConstant( 0 ) ) { }

        explicit PowerLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PowerLow(BaseT value) : _value( value ) { }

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

    // ****************CURRENT******************

    // Current from -32,768 A to 32,767 A with 1 A resolution.
    // Positive is current in to the battery, negative is current out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    class Current
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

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

        static const char* ToString(Current myCurrent);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Current FromConstant( T value )
        {
            return Current{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  A
        constexpr Current() : _value( FromConstant( 0 ) ) { }

        explicit Current( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Current(BaseT value) : _value( value ) { }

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

    // ****************ENERGY******************

    // Energy from -32,768 kWh to 32,767 kWh with 1 kWh resolution.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    class Energy
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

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

        static const char* ToString(Energy myEnergy);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Energy FromConstant( T value )
        {
            return Energy{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  kWh
        constexpr Energy() : _value( FromConstant( 0 ) ) { }

        explicit Energy( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Energy(BaseT value) : _value( value ) { }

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

    // ****************TIME, FINE******************

    // Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
    // since the last restart of the pack controller module (or the last wrap, every ~55 minutes).
    class TimeFine
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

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
        static constexpr auto Scale = 20u;
        static constexpr auto ScaleMul = 20u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeFine myTimeFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeFine FromConstant( T value )
        {
            return TimeFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  s
        constexpr TimeFine() : _value( FromConstant( 0 ) ) { }

        explicit TimeFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeFine( BaseT value ) : _value( value ) { }
        constexpr TimeFine( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeFine operator+( const TimeFine& other ) const
        {
            return TimeFine( _value + other._value );
        }

        TimeFine operator-( const TimeFine& other ) const
        {
            return TimeFine( _value - other._value );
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

    // ****************TIME, LONG******************

    // Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
    // since the last restart of the pack controller module.
    // The range isn't actually specified by Corvus, we infer it from the range of uint32.
    class TimeLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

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

        static const char* ToString(TimeLong myTimeLong);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeLong FromConstant( T value )
        {
            return TimeLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  s
        constexpr TimeLong() : _value( FromConstant( 0 ) ) { }

        explicit TimeLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeLong( BaseT value ) : _value( value ) { }
        constexpr TimeLong( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeLong operator+( const TimeLong& other ) const
        {
            return TimeLong( _value + other._value );
        }

        TimeLong operator-( const TimeLong& other ) const
        {
            return TimeLong( _value - other._value );
        }

        // Pre-increment
        TimeLong& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeLong operator++(int)
        {
            TimeLong original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeLong& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeLong operator--(int)
        {
            TimeLong original( _value );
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

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline CorvusESSTypes::Faults1FlagID Default<CorvusESSTypes::Faults1FlagID>()
    {
        return CorvusESSTypes::Faults1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Faults1FlagID>()
    {
        return CorvusESSTypes::Faults1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Faults1FlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Faults1FlagID::MaintChargeWarning:
        case CorvusESSTypes::Faults1FlagID::xRedFlagLowVoltageSys:
        case CorvusESSTypes::Faults1FlagID::xRedFlagHighTempSys:
        case CorvusESSTypes::Faults1FlagID::xRedFlagHighCurrentSys:
        case CorvusESSTypes::Faults1FlagID::WarningDoorSwitchHVCabinet:
        case CorvusESSTypes::Faults1FlagID::WarningDoorSwitchBatterySpace:
        case CorvusESSTypes::Faults1FlagID::AlarmGroundFaultSystem:
        case CorvusESSTypes::Faults1FlagID::AlarmEmergencyStopActivated:
        case CorvusESSTypes::Faults1FlagID::xStringCurrentDeviation:
        case CorvusESSTypes::Faults1FlagID::xProtFlagUndervoltageSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagOvervoltageSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagOverheatSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagNoCommSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagHVILSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagDischrgOvercurrentSys:
        case CorvusESSTypes::Faults1FlagID::xProtFlagChrgOvercurrentSys:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Faults2FlagID Default<CorvusESSTypes::Faults2FlagID>()
    {
        return CorvusESSTypes::Faults2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Faults2FlagID>()
    {
        return CorvusESSTypes::Faults2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Faults2FlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Faults2FlagID::AlarmDriveReadySystem:
        case CorvusESSTypes::Faults2FlagID::AlarmHVILSystemHVCabinet:
        case CorvusESSTypes::Faults2FlagID::AlarmFireDetectionBatterySystem:
        case CorvusESSTypes::Faults2FlagID::AlarmExtractorFanBatterySystem:
        case CorvusESSTypes::Faults2FlagID::AlarmHighAmbientTemperature:
        case CorvusESSTypes::Faults2FlagID::AlarmStringServiceSwitchSystem:
        case CorvusESSTypes::Faults2FlagID::AlarmStringContactorFaultSystem:
        case CorvusESSTypes::Faults2FlagID::AlarmStringHVILConnectorSystem:
        case CorvusESSTypes::Faults2FlagID::AlarmChargeCurrentDeviation:
        case CorvusESSTypes::Faults2FlagID::xCanRxMonitorAlarm:
        case CorvusESSTypes::Faults2FlagID::WarningCO2HighLimitBatteryRoom:
        case CorvusESSTypes::Faults2FlagID::WarningHighCellVoltageSystem:
        case CorvusESSTypes::Faults2FlagID::WarningLowCellTemperatureSystem:
        case CorvusESSTypes::Faults2FlagID::AlarmMissingCurrentSensorSystem:
        case CorvusESSTypes::Faults2FlagID::GasAlarmBatteryRoom:
        case CorvusESSTypes::Faults2FlagID::AlarmCellOverheat:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Faults3FlagID Default<CorvusESSTypes::Faults3FlagID>()
    {
        return CorvusESSTypes::Faults3FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Faults3FlagID>()
    {
        return CorvusESSTypes::Faults3FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Faults3FlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Faults3FlagID::AlarmModbusCommunicationLostWithIOUnitSystem:
        case CorvusESSTypes::Faults3FlagID::LocalControlBatterySystemActivated:
        case CorvusESSTypes::Faults3FlagID::WarningAllStringsNotActiveReasonUnbalancedVoltages:
        case CorvusESSTypes::Faults3FlagID::WarningAllStringsNotConnected:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::StringStatus Default<CorvusESSTypes::StringStatus>()
    {
        return CorvusESSTypes::StringStatus{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::StringStatus>()
    {
        return CorvusESSTypes::StringStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::StringStatus value )
    {
        switch ( value )
        {
        case CorvusESSTypes::StringStatus::Inactive:
        case CorvusESSTypes::StringStatus::Active:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Gen4FaultsFlagID Default<CorvusESSTypes::Gen4FaultsFlagID>()
    {
        return CorvusESSTypes::Gen4FaultsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Gen4FaultsFlagID>()
    {
        return CorvusESSTypes::Gen4FaultsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Gen4FaultsFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Gen4FaultsFlagID::SEOverVoltageFault:
        case CorvusESSTypes::Gen4FaultsFlagID::SEUnderVoltageFault:
        case CorvusESSTypes::Gen4FaultsFlagID::CellOverTemperatureFault:
        case CorvusESSTypes::Gen4FaultsFlagID::EstopActiveFault:
        case CorvusESSTypes::Gen4FaultsFlagID::StringSafetyShutdownFault:
        case CorvusESSTypes::Gen4FaultsFlagID::StringGroundFault:
        case CorvusESSTypes::Gen4FaultsFlagID::StringContactorMalfunctionFault:
        case CorvusESSTypes::Gen4FaultsFlagID::StringLowTemperatureOvercurrentFault:
        case CorvusESSTypes::Gen4FaultsFlagID::StringHighVoltageInterlockOpen:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Gen4StringFaultsFlagID Default<CorvusESSTypes::Gen4StringFaultsFlagID>()
    {
        return CorvusESSTypes::Gen4StringFaultsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Gen4StringFaultsFlagID>()
    {
        return CorvusESSTypes::Gen4StringFaultsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Gen4StringFaultsFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Gen4StringFaultsFlagID::SEOverVoltageFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::SEUnderVoltageFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::CellOverTemperatureFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::EstopActiveFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::StringSafetyShutdownFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::StringGroundFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::StringContactorMalfunctionFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault:
        case CorvusESSTypes::Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen:
        case CorvusESSTypes::Gen4StringFaultsFlagID::PowerPathOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Gen4WarningsFlagID Default<CorvusESSTypes::Gen4WarningsFlagID>()
    {
        return CorvusESSTypes::Gen4WarningsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Gen4WarningsFlagID>()
    {
        return CorvusESSTypes::Gen4WarningsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Gen4WarningsFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Gen4WarningsFlagID::SEOverVoltageWarning:
        case CorvusESSTypes::Gen4WarningsFlagID::SEUnderVoltageWarning:
        case CorvusESSTypes::Gen4WarningsFlagID::CellOverTemperatureWarning:
        case CorvusESSTypes::Gen4WarningsFlagID::InternalCommsWarning:
        case CorvusESSTypes::Gen4WarningsFlagID::OverCurrentWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Gen4StringWarningsFlagID Default<CorvusESSTypes::Gen4StringWarningsFlagID>()
    {
        return CorvusESSTypes::Gen4StringWarningsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Gen4StringWarningsFlagID>()
    {
        return CorvusESSTypes::Gen4StringWarningsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Gen4StringWarningsFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Gen4StringWarningsFlagID::SEOverVoltageWarning:
        case CorvusESSTypes::Gen4StringWarningsFlagID::SEUnderVoltageWarning:
        case CorvusESSTypes::Gen4StringWarningsFlagID::CellOverTemperatureWarning:
        case CorvusESSTypes::Gen4StringWarningsFlagID::InternalCommsWarning:
        case CorvusESSTypes::Gen4StringWarningsFlagID::OverCurrentWarning:
        case CorvusESSTypes::Gen4StringWarningsFlagID::PowerPathOverTemperatureWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::StringRedundancyStatusFlagID Default<CorvusESSTypes::StringRedundancyStatusFlagID>()
    {
        return CorvusESSTypes::StringRedundancyStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::StringRedundancyStatusFlagID>()
    {
        return CorvusESSTypes::StringRedundancyStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::StringRedundancyStatusFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::StringRedundancyStatusFlagID::LossOfRedundancyAtString:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::Gen4StringStatusFlagID Default<CorvusESSTypes::Gen4StringStatusFlagID>()
    {
        return CorvusESSTypes::Gen4StringStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::Gen4StringStatusFlagID>()
    {
        return CorvusESSTypes::Gen4StringStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::Gen4StringStatusFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::Gen4StringStatusFlagID::Fault:
        case CorvusESSTypes::Gen4StringStatusFlagID::Warning:
        case CorvusESSTypes::Gen4StringStatusFlagID::Connected:
        case CorvusESSTypes::Gen4StringStatusFlagID::Connecting:
        case CorvusESSTypes::Gen4StringStatusFlagID::ServiceRequired:
        case CorvusESSTypes::Gen4StringStatusFlagID::CellBalancingStatus:
        case CorvusESSTypes::Gen4StringStatusFlagID::CellsOutOfBalance:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::StringPreChargeStatusFlagID Default<CorvusESSTypes::StringPreChargeStatusFlagID>()
    {
        return CorvusESSTypes::StringPreChargeStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::StringPreChargeStatusFlagID>()
    {
        return CorvusESSTypes::StringPreChargeStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::StringPreChargeStatusFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::StringPreChargeStatusFlagID::NoData:
        case CorvusESSTypes::StringPreChargeStatusFlagID::Ready:
        case CorvusESSTypes::StringPreChargeStatusFlagID::PreCharging:
        case CorvusESSTypes::StringPreChargeStatusFlagID::Finished:
        case CorvusESSTypes::StringPreChargeStatusFlagID::TimedoutRetryReady:
        case CorvusESSTypes::StringPreChargeStatusFlagID::TimedoutOverEnergyLimitTriggered:
        case CorvusESSTypes::StringPreChargeStatusFlagID::OverTemperatureCoolingDown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::PackControllerStatusFlagID Default<CorvusESSTypes::PackControllerStatusFlagID>()
    {
        return CorvusESSTypes::PackControllerStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::PackControllerStatusFlagID>()
    {
        return CorvusESSTypes::PackControllerStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::PackControllerStatusFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::PackControllerStatusFlagID::PackControllerRedundancyLost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::StackAlarmStatusFlagID Default<CorvusESSTypes::StackAlarmStatusFlagID>()
    {
        return CorvusESSTypes::StackAlarmStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::StackAlarmStatusFlagID>()
    {
        return CorvusESSTypes::StackAlarmStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::StackAlarmStatusFlagID value )
    {
        switch ( value )
        {
        case CorvusESSTypes::StackAlarmStatusFlagID::PotentialCoolingLeakDetected:
        case CorvusESSTypes::StackAlarmStatusFlagID::InletTemperatureHigh:
        case CorvusESSTypes::StackAlarmStatusFlagID::OutletTemperatureHigh:
        case CorvusESSTypes::StackAlarmStatusFlagID::CoolantSensorFailure:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::ModbusInterfaceVersion Default<CorvusESSTypes::ModbusInterfaceVersion>()
    {
        return CorvusESSTypes::ModbusInterfaceVersion::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::ModbusInterfaceVersion>()
    {
        return CorvusESSTypes::ModbusInterfaceVersionWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::ModbusInterfaceVersion value )
    {
        switch ( value )
        {
        case CorvusESSTypes::ModbusInterfaceVersion::Unknown:
        case CorvusESSTypes::ModbusInterfaceVersion::Gen1:
        case CorvusESSTypes::ModbusInterfaceVersion::Gen4:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::BatterySystemControllerSubSections Default<CorvusESSTypes::BatterySystemControllerSubSections>()
    {
        return CorvusESSTypes::BatterySystemControllerSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::BatterySystemControllerSubSections>()
    {
        return CorvusESSTypes::BatterySystemControllerSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::BatterySystemControllerSubSections value )
    {
        switch ( value )
        {
        case CorvusESSTypes::BatterySystemControllerSubSections::Layout:
        case CorvusESSTypes::BatterySystemControllerSubSections::Faults:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::BatteryStringSubSections Default<CorvusESSTypes::BatteryStringSubSections>()
    {
        return CorvusESSTypes::BatteryStringSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::BatteryStringSubSections>()
    {
        return CorvusESSTypes::BatteryStringSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::BatteryStringSubSections value )
    {
        switch ( value )
        {
        case CorvusESSTypes::BatteryStringSubSections::Layout:
        case CorvusESSTypes::BatteryStringSubSections::Faults:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline CorvusESSTypes::BatteryStackSubSections Default<CorvusESSTypes::BatteryStackSubSections>()
    {
        return CorvusESSTypes::BatteryStackSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<CorvusESSTypes::BatteryStackSubSections>()
    {
        return CorvusESSTypes::BatteryStackSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( CorvusESSTypes::BatteryStackSubSections value )
    {
        switch ( value )
        {
        case CorvusESSTypes::BatteryStackSubSections::Binding:
        case CorvusESSTypes::BatteryStackSubSections::Layout:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::CorvusESSTypes
{
    // Structures

    //*****************GEN1 BATTERY SYSTEM CONTROLLER LAYOUT BINDING******************

    struct Gen1BatterySystemControllerLayoutBinding
    {
        enum class Fields : uint16_t
        {
            Faults1Offset = 0,
            Faults2Offset,
            Faults3Offset,
            MinStateOfChargeConnectedStringsOffset,
            MinStateOfChargeVisibleStringsOffset,
            StateOfHealthOffset,
            AverageConnectedStringVoltageOffset,
            TotalPowerOffset,
            TotalCurrentOffset,
            MaximumCellTemperatureOffset,
            MinimumCellTemperatureOffset,
            AmbientBatteryTemperature1Offset,
            AmbientBatteryTemperature2Offset,
            AvailableChargeEnergyOffset,
            AvailableDischargeEnergyOffset,
            AvailableChargePowerOffset,
            AvailableDischargePowerOffset,
            NumberConnectedStringsOffset,
            BusVoltageOffset,
            HeartbeatOffset,
            Count,
        };

        Gen1BatterySystemControllerLayoutBinding() = default;


        constexpr Gen1BatterySystemControllerLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults1Offset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults2Offset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults3Offset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMinStateOfChargeConnectedStringsOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMinStateOfChargeVisibleStringsOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfHealthOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAverageConnectedStringVoltageOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialTotalPowerOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialTotalCurrentOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMaximumCellTemperatureOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMinimumCellTemperatureOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAmbientBatteryTemperature1Offset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAmbientBatteryTemperature2Offset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAvailableChargeEnergyOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAvailableDischargeEnergyOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAvailableChargePowerOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAvailableDischargePowerOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialNumberConnectedStringsOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBusVoltageOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialHeartbeatOffset ) :
            Faults1Offset( initialFaults1Offset ),
            Faults2Offset( initialFaults2Offset ),
            Faults3Offset( initialFaults3Offset ),
            MinStateOfChargeConnectedStringsOffset( initialMinStateOfChargeConnectedStringsOffset ),
            MinStateOfChargeVisibleStringsOffset( initialMinStateOfChargeVisibleStringsOffset ),
            StateOfHealthOffset( initialStateOfHealthOffset ),
            AverageConnectedStringVoltageOffset( initialAverageConnectedStringVoltageOffset ),
            TotalPowerOffset( initialTotalPowerOffset ),
            TotalCurrentOffset( initialTotalCurrentOffset ),
            MaximumCellTemperatureOffset( initialMaximumCellTemperatureOffset ),
            MinimumCellTemperatureOffset( initialMinimumCellTemperatureOffset ),
            AmbientBatteryTemperature1Offset( initialAmbientBatteryTemperature1Offset ),
            AmbientBatteryTemperature2Offset( initialAmbientBatteryTemperature2Offset ),
            AvailableChargeEnergyOffset( initialAvailableChargeEnergyOffset ),
            AvailableDischargeEnergyOffset( initialAvailableDischargeEnergyOffset ),
            AvailableChargePowerOffset( initialAvailableChargePowerOffset ),
            AvailableDischargePowerOffset( initialAvailableDischargePowerOffset ),
            NumberConnectedStringsOffset( initialNumberConnectedStringsOffset ),
            BusVoltageOffset( initialBusVoltageOffset ),
            HeartbeatOffset( initialHeartbeatOffset )
        {}

        explicit Gen1BatterySystemControllerLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Faults1Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults2Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults3Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MinStateOfChargeConnectedStringsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MinStateOfChargeVisibleStringsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfHealthOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AverageConnectedStringVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TotalPowerOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TotalCurrentOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MaximumCellTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MinimumCellTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AmbientBatteryTemperature1Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AmbientBatteryTemperature2Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AvailableChargeEnergyOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AvailableDischargeEnergyOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AvailableChargePowerOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AvailableDischargePowerOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            NumberConnectedStringsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BusVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            HeartbeatOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress Faults1Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults2Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults3Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MinStateOfChargeVisibleStringsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfHealthOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AverageConnectedStringVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TotalPowerOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TotalCurrentOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MaximumCellTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MinimumCellTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AmbientBatteryTemperature1Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AmbientBatteryTemperature2Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AvailableChargeEnergyOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AvailableDischargeEnergyOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AvailableChargePowerOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AvailableDischargePowerOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress NumberConnectedStringsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BusVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress HeartbeatOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Faults1Offset ) &&
                   HamJet::Types::IsValid( Faults2Offset ) &&
                   HamJet::Types::IsValid( Faults3Offset ) &&
                   HamJet::Types::IsValid( MinStateOfChargeConnectedStringsOffset ) &&
                   HamJet::Types::IsValid( MinStateOfChargeVisibleStringsOffset ) &&
                   HamJet::Types::IsValid( StateOfHealthOffset ) &&
                   HamJet::Types::IsValid( AverageConnectedStringVoltageOffset ) &&
                   HamJet::Types::IsValid( TotalPowerOffset ) &&
                   HamJet::Types::IsValid( TotalCurrentOffset ) &&
                   HamJet::Types::IsValid( MaximumCellTemperatureOffset ) &&
                   HamJet::Types::IsValid( MinimumCellTemperatureOffset ) &&
                   HamJet::Types::IsValid( AmbientBatteryTemperature1Offset ) &&
                   HamJet::Types::IsValid( AmbientBatteryTemperature2Offset ) &&
                   HamJet::Types::IsValid( AvailableChargeEnergyOffset ) &&
                   HamJet::Types::IsValid( AvailableDischargeEnergyOffset ) &&
                   HamJet::Types::IsValid( AvailableChargePowerOffset ) &&
                   HamJet::Types::IsValid( AvailableDischargePowerOffset ) &&
                   HamJet::Types::IsValid( NumberConnectedStringsOffset ) &&
                   HamJet::Types::IsValid( BusVoltageOffset ) &&
                   HamJet::Types::IsValid( HeartbeatOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Faults1Offset ) &&
                   HamJet::Types::IsInRange( Faults2Offset ) &&
                   HamJet::Types::IsInRange( Faults3Offset ) &&
                   HamJet::Types::IsInRange( MinStateOfChargeConnectedStringsOffset ) &&
                   HamJet::Types::IsInRange( MinStateOfChargeVisibleStringsOffset ) &&
                   HamJet::Types::IsInRange( StateOfHealthOffset ) &&
                   HamJet::Types::IsInRange( AverageConnectedStringVoltageOffset ) &&
                   HamJet::Types::IsInRange( TotalPowerOffset ) &&
                   HamJet::Types::IsInRange( TotalCurrentOffset ) &&
                   HamJet::Types::IsInRange( MaximumCellTemperatureOffset ) &&
                   HamJet::Types::IsInRange( MinimumCellTemperatureOffset ) &&
                   HamJet::Types::IsInRange( AmbientBatteryTemperature1Offset ) &&
                   HamJet::Types::IsInRange( AmbientBatteryTemperature2Offset ) &&
                   HamJet::Types::IsInRange( AvailableChargeEnergyOffset ) &&
                   HamJet::Types::IsInRange( AvailableDischargeEnergyOffset ) &&
                   HamJet::Types::IsInRange( AvailableChargePowerOffset ) &&
                   HamJet::Types::IsInRange( AvailableDischargePowerOffset ) &&
                   HamJet::Types::IsInRange( NumberConnectedStringsOffset ) &&
                   HamJet::Types::IsInRange( BusVoltageOffset ) &&
                   HamJet::Types::IsInRange( HeartbeatOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Faults1Offset, packer );
            HamJet::Types::PackInto( Faults2Offset, packer );
            HamJet::Types::PackInto( Faults3Offset, packer );
            HamJet::Types::PackInto( MinStateOfChargeConnectedStringsOffset, packer );
            HamJet::Types::PackInto( MinStateOfChargeVisibleStringsOffset, packer );
            HamJet::Types::PackInto( StateOfHealthOffset, packer );
            HamJet::Types::PackInto( AverageConnectedStringVoltageOffset, packer );
            HamJet::Types::PackInto( TotalPowerOffset, packer );
            HamJet::Types::PackInto( TotalCurrentOffset, packer );
            HamJet::Types::PackInto( MaximumCellTemperatureOffset, packer );
            HamJet::Types::PackInto( MinimumCellTemperatureOffset, packer );
            HamJet::Types::PackInto( AmbientBatteryTemperature1Offset, packer );
            HamJet::Types::PackInto( AmbientBatteryTemperature2Offset, packer );
            HamJet::Types::PackInto( AvailableChargeEnergyOffset, packer );
            HamJet::Types::PackInto( AvailableDischargeEnergyOffset, packer );
            HamJet::Types::PackInto( AvailableChargePowerOffset, packer );
            HamJet::Types::PackInto( AvailableDischargePowerOffset, packer );
            HamJet::Types::PackInto( NumberConnectedStringsOffset, packer );
            HamJet::Types::PackInto( BusVoltageOffset, packer );
            HamJet::Types::PackInto( HeartbeatOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen1BatterySystemControllerLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen1BatterySystemControllerLayoutBinding& a, const Gen1BatterySystemControllerLayoutBinding& b);
    bool operator!=(const Gen1BatterySystemControllerLayoutBinding& a, const Gen1BatterySystemControllerLayoutBinding& b);

    //*****************GEN4 BATTERY SYSTEM CONTROLLER LAYOUT BINDING******************

    struct Gen4BatterySystemControllerLayoutBinding
    {
        enum class Fields : uint16_t
        {
            NumberConnectedStringsOffset = 0,
            BusVoltageOffset,
            BusCurrentOffset,
            ChargeCurrentLimitOffset,
            DischargeCurrentLimitOffset,
            AvailableDischargeEnergyOffset,
            MinStateOfChargeConnectedStringsOffset,
            HeartbeatOffset,
            PackControllerStatusOffset,
            Count,
        };

        Gen4BatterySystemControllerLayoutBinding() = default;


        constexpr Gen4BatterySystemControllerLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialNumberConnectedStringsOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBusVoltageOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBusCurrentOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialChargeCurrentLimitOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialDischargeCurrentLimitOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAvailableDischargeEnergyOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMinStateOfChargeConnectedStringsOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialHeartbeatOffset,
                                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialPackControllerStatusOffset ) :
            NumberConnectedStringsOffset( initialNumberConnectedStringsOffset ),
            BusVoltageOffset( initialBusVoltageOffset ),
            BusCurrentOffset( initialBusCurrentOffset ),
            ChargeCurrentLimitOffset( initialChargeCurrentLimitOffset ),
            DischargeCurrentLimitOffset( initialDischargeCurrentLimitOffset ),
            AvailableDischargeEnergyOffset( initialAvailableDischargeEnergyOffset ),
            MinStateOfChargeConnectedStringsOffset( initialMinStateOfChargeConnectedStringsOffset ),
            HeartbeatOffset( initialHeartbeatOffset ),
            PackControllerStatusOffset( initialPackControllerStatusOffset )
        {}

        explicit Gen4BatterySystemControllerLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            NumberConnectedStringsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BusVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BusCurrentOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ChargeCurrentLimitOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            DischargeCurrentLimitOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AvailableDischargeEnergyOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MinStateOfChargeConnectedStringsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            HeartbeatOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PackControllerStatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress NumberConnectedStringsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BusVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BusCurrentOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ChargeCurrentLimitOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DischargeCurrentLimitOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AvailableDischargeEnergyOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress HeartbeatOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PackControllerStatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( NumberConnectedStringsOffset ) &&
                   HamJet::Types::IsValid( BusVoltageOffset ) &&
                   HamJet::Types::IsValid( BusCurrentOffset ) &&
                   HamJet::Types::IsValid( ChargeCurrentLimitOffset ) &&
                   HamJet::Types::IsValid( DischargeCurrentLimitOffset ) &&
                   HamJet::Types::IsValid( AvailableDischargeEnergyOffset ) &&
                   HamJet::Types::IsValid( MinStateOfChargeConnectedStringsOffset ) &&
                   HamJet::Types::IsValid( HeartbeatOffset ) &&
                   HamJet::Types::IsValid( PackControllerStatusOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( NumberConnectedStringsOffset ) &&
                   HamJet::Types::IsInRange( BusVoltageOffset ) &&
                   HamJet::Types::IsInRange( BusCurrentOffset ) &&
                   HamJet::Types::IsInRange( ChargeCurrentLimitOffset ) &&
                   HamJet::Types::IsInRange( DischargeCurrentLimitOffset ) &&
                   HamJet::Types::IsInRange( AvailableDischargeEnergyOffset ) &&
                   HamJet::Types::IsInRange( MinStateOfChargeConnectedStringsOffset ) &&
                   HamJet::Types::IsInRange( HeartbeatOffset ) &&
                   HamJet::Types::IsInRange( PackControllerStatusOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( NumberConnectedStringsOffset, packer );
            HamJet::Types::PackInto( BusVoltageOffset, packer );
            HamJet::Types::PackInto( BusCurrentOffset, packer );
            HamJet::Types::PackInto( ChargeCurrentLimitOffset, packer );
            HamJet::Types::PackInto( DischargeCurrentLimitOffset, packer );
            HamJet::Types::PackInto( AvailableDischargeEnergyOffset, packer );
            HamJet::Types::PackInto( MinStateOfChargeConnectedStringsOffset, packer );
            HamJet::Types::PackInto( HeartbeatOffset, packer );
            HamJet::Types::PackInto( PackControllerStatusOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatterySystemControllerLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen4BatterySystemControllerLayoutBinding& a, const Gen4BatterySystemControllerLayoutBinding& b);
    bool operator!=(const Gen4BatterySystemControllerLayoutBinding& a, const Gen4BatterySystemControllerLayoutBinding& b);

    //*****************GEN4 BATTERY SYSTEM CONTROLLER FAULTS LAYOUT BINDING******************

    struct Gen4BatterySystemControllerFaultsLayoutBinding
    {
        enum class Fields : uint16_t
        {
            FaultFlagsOffset = 0,
            WarningFlagsOffset,
            Count,
        };

        Gen4BatterySystemControllerFaultsLayoutBinding() = default;


        constexpr Gen4BatterySystemControllerFaultsLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultFlagsOffset,
                                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialWarningFlagsOffset ) :
            FaultFlagsOffset( initialFaultFlagsOffset ),
            WarningFlagsOffset( initialWarningFlagsOffset )
        {}

        explicit Gen4BatterySystemControllerFaultsLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            FaultFlagsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WarningFlagsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress FaultFlagsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WarningFlagsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( FaultFlagsOffset ) &&
                   HamJet::Types::IsValid( WarningFlagsOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( FaultFlagsOffset ) &&
                   HamJet::Types::IsInRange( WarningFlagsOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( FaultFlagsOffset, packer );
            HamJet::Types::PackInto( WarningFlagsOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatterySystemControllerFaultsLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen4BatterySystemControllerFaultsLayoutBinding& a, const Gen4BatterySystemControllerFaultsLayoutBinding& b);
    bool operator!=(const Gen4BatterySystemControllerFaultsLayoutBinding& a, const Gen4BatterySystemControllerFaultsLayoutBinding& b);

    //*****************BATTERY SYSTEM CONTROLLER BINDING******************

    struct BatterySystemControllerBinding
    {
        BatterySystemControllerBinding() = default;


        constexpr BatterySystemControllerBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsAddress ) :
            GlobalIndex( initialGlobalIndex ),
            BaseAddress( initialBaseAddress ),
            FaultsAddress( initialFaultsAddress )
        {}

        explicit BatterySystemControllerBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( BaseAddress ) &&
                   HamJet::Types::IsValid( FaultsAddress );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( BaseAddress ) &&
                   HamJet::Types::IsInRange( FaultsAddress );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
            HamJet::Types::PackInto( FaultsAddress, packer );
        }

    };

    bool operator==(const BatterySystemControllerBinding& a, const BatterySystemControllerBinding& b);
    bool operator!=(const BatterySystemControllerBinding& a, const BatterySystemControllerBinding& b);

    //*****************GEN1 BATTERY STRING LAYOUT BINDING******************

    struct Gen1BatteryStringLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            StateOfChargeOffset,
            AverageStateOfChargeOffset,
            StateOfHealthOffset,
            TotalVoltageOffset,
            CurrentOffset,
            CellMinimumVoltageOffset,
            CellMaximumVoltageOffset,
            CellAverageVoltageOffset,
            CellMinimumTemperatureOffset,
            CellMaximumTemperatureOffset,
            CellAverageTemperatureOffset,
            CellMinimumBalanceOffset,
            CellMaximumBalanceOffset,
            CellAverageBalanceOffset,
            Count,
        };

        Gen1BatteryStringLayoutBinding() = default;


        constexpr Gen1BatteryStringLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfChargeOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialAverageStateOfChargeOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfHealthOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTotalVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrentOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMinimumVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMaximumVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellAverageVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMinimumTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMaximumTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellAverageTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMinimumBalanceOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMaximumBalanceOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellAverageBalanceOffset ) :
            StatusOffset( initialStatusOffset ),
            StateOfChargeOffset( initialStateOfChargeOffset ),
            AverageStateOfChargeOffset( initialAverageStateOfChargeOffset ),
            StateOfHealthOffset( initialStateOfHealthOffset ),
            TotalVoltageOffset( initialTotalVoltageOffset ),
            CurrentOffset( initialCurrentOffset ),
            CellMinimumVoltageOffset( initialCellMinimumVoltageOffset ),
            CellMaximumVoltageOffset( initialCellMaximumVoltageOffset ),
            CellAverageVoltageOffset( initialCellAverageVoltageOffset ),
            CellMinimumTemperatureOffset( initialCellMinimumTemperatureOffset ),
            CellMaximumTemperatureOffset( initialCellMaximumTemperatureOffset ),
            CellAverageTemperatureOffset( initialCellAverageTemperatureOffset ),
            CellMinimumBalanceOffset( initialCellMinimumBalanceOffset ),
            CellMaximumBalanceOffset( initialCellMaximumBalanceOffset ),
            CellAverageBalanceOffset( initialCellAverageBalanceOffset )
        {}

        explicit Gen1BatteryStringLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AverageStateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfHealthOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TotalVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CurrentOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMinimumVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMaximumVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellAverageVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMinimumTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMaximumTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellAverageTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMinimumBalanceOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMaximumBalanceOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellAverageBalanceOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AverageStateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfHealthOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TotalVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CurrentOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMinimumVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMaximumVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellAverageVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMinimumTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMaximumTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellAverageTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMinimumBalanceOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMaximumBalanceOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellAverageBalanceOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( StateOfChargeOffset ) &&
                   HamJet::Types::IsValid( AverageStateOfChargeOffset ) &&
                   HamJet::Types::IsValid( StateOfHealthOffset ) &&
                   HamJet::Types::IsValid( TotalVoltageOffset ) &&
                   HamJet::Types::IsValid( CurrentOffset ) &&
                   HamJet::Types::IsValid( CellMinimumVoltageOffset ) &&
                   HamJet::Types::IsValid( CellMaximumVoltageOffset ) &&
                   HamJet::Types::IsValid( CellAverageVoltageOffset ) &&
                   HamJet::Types::IsValid( CellMinimumTemperatureOffset ) &&
                   HamJet::Types::IsValid( CellMaximumTemperatureOffset ) &&
                   HamJet::Types::IsValid( CellAverageTemperatureOffset ) &&
                   HamJet::Types::IsValid( CellMinimumBalanceOffset ) &&
                   HamJet::Types::IsValid( CellMaximumBalanceOffset ) &&
                   HamJet::Types::IsValid( CellAverageBalanceOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( StateOfChargeOffset ) &&
                   HamJet::Types::IsInRange( AverageStateOfChargeOffset ) &&
                   HamJet::Types::IsInRange( StateOfHealthOffset ) &&
                   HamJet::Types::IsInRange( TotalVoltageOffset ) &&
                   HamJet::Types::IsInRange( CurrentOffset ) &&
                   HamJet::Types::IsInRange( CellMinimumVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellMaximumVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellAverageVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellMinimumTemperatureOffset ) &&
                   HamJet::Types::IsInRange( CellMaximumTemperatureOffset ) &&
                   HamJet::Types::IsInRange( CellAverageTemperatureOffset ) &&
                   HamJet::Types::IsInRange( CellMinimumBalanceOffset ) &&
                   HamJet::Types::IsInRange( CellMaximumBalanceOffset ) &&
                   HamJet::Types::IsInRange( CellAverageBalanceOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( StateOfChargeOffset, packer );
            HamJet::Types::PackInto( AverageStateOfChargeOffset, packer );
            HamJet::Types::PackInto( StateOfHealthOffset, packer );
            HamJet::Types::PackInto( TotalVoltageOffset, packer );
            HamJet::Types::PackInto( CurrentOffset, packer );
            HamJet::Types::PackInto( CellMinimumVoltageOffset, packer );
            HamJet::Types::PackInto( CellMaximumVoltageOffset, packer );
            HamJet::Types::PackInto( CellAverageVoltageOffset, packer );
            HamJet::Types::PackInto( CellMinimumTemperatureOffset, packer );
            HamJet::Types::PackInto( CellMaximumTemperatureOffset, packer );
            HamJet::Types::PackInto( CellAverageTemperatureOffset, packer );
            HamJet::Types::PackInto( CellMinimumBalanceOffset, packer );
            HamJet::Types::PackInto( CellMaximumBalanceOffset, packer );
            HamJet::Types::PackInto( CellAverageBalanceOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen1BatteryStringLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen1BatteryStringLayoutBinding& a, const Gen1BatteryStringLayoutBinding& b);
    bool operator!=(const Gen1BatteryStringLayoutBinding& a, const Gen1BatteryStringLayoutBinding& b);

    //*****************GEN4 BATTERY STRING LAYOUT BINDING******************

    struct Gen4BatteryStringLayoutBinding
    {
        enum class Fields : uint16_t
        {
            DetailedStatusOffset = 0,
            StringVoltageOffset,
            StringBusVoltageOffset,
            StateOfChargeOffset,
            StateOfHealthOffset,
            CurrentOffset,
            CellMinimumVoltageOffset,
            CellMaximumVoltageOffset,
            CellAverageVoltageOffset,
            CellMinimumTemperatureOffset,
            CellMaximumTemperatureOffset,
            CellAverageTemperatureOffset,
            RedundancyLostOffset,
            AverageStateOfChargeOffset,
            Count,
        };

        Gen4BatteryStringLayoutBinding() = default;


        constexpr Gen4BatteryStringLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialDetailedStatusOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStringVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStringBusVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfChargeOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfHealthOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrentOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMinimumVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMaximumVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellAverageVoltageOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMinimumTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellMaximumTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialCellAverageTemperatureOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRedundancyLostOffset,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialAverageStateOfChargeOffset ) :
            DetailedStatusOffset( initialDetailedStatusOffset ),
            StringVoltageOffset( initialStringVoltageOffset ),
            StringBusVoltageOffset( initialStringBusVoltageOffset ),
            StateOfChargeOffset( initialStateOfChargeOffset ),
            StateOfHealthOffset( initialStateOfHealthOffset ),
            CurrentOffset( initialCurrentOffset ),
            CellMinimumVoltageOffset( initialCellMinimumVoltageOffset ),
            CellMaximumVoltageOffset( initialCellMaximumVoltageOffset ),
            CellAverageVoltageOffset( initialCellAverageVoltageOffset ),
            CellMinimumTemperatureOffset( initialCellMinimumTemperatureOffset ),
            CellMaximumTemperatureOffset( initialCellMaximumTemperatureOffset ),
            CellAverageTemperatureOffset( initialCellAverageTemperatureOffset ),
            RedundancyLostOffset( initialRedundancyLostOffset ),
            AverageStateOfChargeOffset( initialAverageStateOfChargeOffset )
        {}

        explicit Gen4BatteryStringLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            DetailedStatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StringVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StringBusVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfHealthOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CurrentOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMinimumVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMaximumVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellAverageVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMinimumTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellMaximumTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CellAverageTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RedundancyLostOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AverageStateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress DetailedStatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StringVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StringBusVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfHealthOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CurrentOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMinimumVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMaximumVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellAverageVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMinimumTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellMaximumTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CellAverageTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RedundancyLostOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AverageStateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( DetailedStatusOffset ) &&
                   HamJet::Types::IsValid( StringVoltageOffset ) &&
                   HamJet::Types::IsValid( StringBusVoltageOffset ) &&
                   HamJet::Types::IsValid( StateOfChargeOffset ) &&
                   HamJet::Types::IsValid( StateOfHealthOffset ) &&
                   HamJet::Types::IsValid( CurrentOffset ) &&
                   HamJet::Types::IsValid( CellMinimumVoltageOffset ) &&
                   HamJet::Types::IsValid( CellMaximumVoltageOffset ) &&
                   HamJet::Types::IsValid( CellAverageVoltageOffset ) &&
                   HamJet::Types::IsValid( CellMinimumTemperatureOffset ) &&
                   HamJet::Types::IsValid( CellMaximumTemperatureOffset ) &&
                   HamJet::Types::IsValid( CellAverageTemperatureOffset ) &&
                   HamJet::Types::IsValid( RedundancyLostOffset ) &&
                   HamJet::Types::IsValid( AverageStateOfChargeOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( DetailedStatusOffset ) &&
                   HamJet::Types::IsInRange( StringVoltageOffset ) &&
                   HamJet::Types::IsInRange( StringBusVoltageOffset ) &&
                   HamJet::Types::IsInRange( StateOfChargeOffset ) &&
                   HamJet::Types::IsInRange( StateOfHealthOffset ) &&
                   HamJet::Types::IsInRange( CurrentOffset ) &&
                   HamJet::Types::IsInRange( CellMinimumVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellMaximumVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellAverageVoltageOffset ) &&
                   HamJet::Types::IsInRange( CellMinimumTemperatureOffset ) &&
                   HamJet::Types::IsInRange( CellMaximumTemperatureOffset ) &&
                   HamJet::Types::IsInRange( CellAverageTemperatureOffset ) &&
                   HamJet::Types::IsInRange( RedundancyLostOffset ) &&
                   HamJet::Types::IsInRange( AverageStateOfChargeOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( DetailedStatusOffset, packer );
            HamJet::Types::PackInto( StringVoltageOffset, packer );
            HamJet::Types::PackInto( StringBusVoltageOffset, packer );
            HamJet::Types::PackInto( StateOfChargeOffset, packer );
            HamJet::Types::PackInto( StateOfHealthOffset, packer );
            HamJet::Types::PackInto( CurrentOffset, packer );
            HamJet::Types::PackInto( CellMinimumVoltageOffset, packer );
            HamJet::Types::PackInto( CellMaximumVoltageOffset, packer );
            HamJet::Types::PackInto( CellAverageVoltageOffset, packer );
            HamJet::Types::PackInto( CellMinimumTemperatureOffset, packer );
            HamJet::Types::PackInto( CellMaximumTemperatureOffset, packer );
            HamJet::Types::PackInto( CellAverageTemperatureOffset, packer );
            HamJet::Types::PackInto( RedundancyLostOffset, packer );
            HamJet::Types::PackInto( AverageStateOfChargeOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStringLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen4BatteryStringLayoutBinding& a, const Gen4BatteryStringLayoutBinding& b);
    bool operator!=(const Gen4BatteryStringLayoutBinding& a, const Gen4BatteryStringLayoutBinding& b);

    //*****************GEN4 BATTERY STRING FAULTS LAYOUT BINDING******************

    struct Gen4BatteryStringFaultsLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StringFaultFlagsOffset = 0,
            StringWarningFlagsOffset,
            Count,
        };

        Gen4BatteryStringFaultsLayoutBinding() = default;


        constexpr Gen4BatteryStringFaultsLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStringFaultFlagsOffset,
                                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialStringWarningFlagsOffset ) :
            StringFaultFlagsOffset( initialStringFaultFlagsOffset ),
            StringWarningFlagsOffset( initialStringWarningFlagsOffset )
        {}

        explicit Gen4BatteryStringFaultsLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StringFaultFlagsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StringWarningFlagsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StringFaultFlagsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StringWarningFlagsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StringFaultFlagsOffset ) &&
                   HamJet::Types::IsValid( StringWarningFlagsOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StringFaultFlagsOffset ) &&
                   HamJet::Types::IsInRange( StringWarningFlagsOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StringFaultFlagsOffset, packer );
            HamJet::Types::PackInto( StringWarningFlagsOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStringFaultsLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen4BatteryStringFaultsLayoutBinding& a, const Gen4BatteryStringFaultsLayoutBinding& b);
    bool operator!=(const Gen4BatteryStringFaultsLayoutBinding& a, const Gen4BatteryStringFaultsLayoutBinding& b);

    //*****************GEN4 BATTERY STRING DETAILED STATUS******************

    struct Gen4BatteryStringDetailedStatus
    {
        enum class Fields : uint16_t
        {
            Status = 0,
            PreChargeStatus,
            Count,
        };

        Gen4BatteryStringDetailedStatus() = default;


        constexpr Gen4BatteryStringDetailedStatus( uint8_t initialStatus,
                                                   uint8_t initialPreChargeStatus ) :
            Status( initialStatus ),
            PreChargeStatus( initialPreChargeStatus )
        {}

        explicit Gen4BatteryStringDetailedStatus( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Status( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) ),
            PreChargeStatus( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) )
        {}

        uint8_t Status = HamJet::Types::Default<uint8_t>();
        uint8_t PreChargeStatus = HamJet::Types::Default<uint8_t>();

        static constexpr uint32_t Width = 8 +
                                          8;

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Status ) &&
                   HamJet::Types::IsValid( PreChargeStatus );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Status ) &&
                   HamJet::Types::IsInRange( PreChargeStatus );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<uint8_t, 8>( Status, packer );
            HamJet::Types::PackInto<uint8_t, 8>( PreChargeStatus, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const uint8_t* Gen4BatteryStringDetailedStatus::GetField<uint8_t>( Fields field ) const;

    bool operator==(const Gen4BatteryStringDetailedStatus& a, const Gen4BatteryStringDetailedStatus& b);
    bool operator!=(const Gen4BatteryStringDetailedStatus& a, const Gen4BatteryStringDetailedStatus& b);

    //*****************BATTERY STRING BINDING******************

    struct BatteryStringBinding
    {
        BatteryStringBinding() = default;


        constexpr BatteryStringBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                        HamJet::Types::HJTypes::StringGroupID initialStringGroup,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsAddress ) :
            GlobalIndex( initialGlobalIndex ),
            StringGroup( initialStringGroup ),
            BaseAddress( initialBaseAddress ),
            FaultsAddress( initialFaultsAddress )
        {}

        explicit BatteryStringBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            StringGroup( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::StringGroupID>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::StringGroupID StringGroup = HamJet::Types::Default<HamJet::Types::HJTypes::StringGroupID>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::StringGroupID>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( StringGroup ) &&
                   HamJet::Types::IsValid( BaseAddress ) &&
                   HamJet::Types::IsValid( FaultsAddress );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( StringGroup ) &&
                   HamJet::Types::IsInRange( BaseAddress ) &&
                   HamJet::Types::IsInRange( FaultsAddress );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( StringGroup, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
            HamJet::Types::PackInto( FaultsAddress, packer );
        }

    };

    bool operator==(const BatteryStringBinding& a, const BatteryStringBinding& b);
    bool operator!=(const BatteryStringBinding& a, const BatteryStringBinding& b);

    //*****************GEN4 BATTERY STACK LAYOUT BINDING******************

    struct Gen4BatteryStackLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StackInletTemperatureOffset = 0,
            StackOutletTemperatureOffset,
            StackStatusAndMinimumCoolantFlowOffset,
            Count,
        };

        Gen4BatteryStackLayoutBinding() = default;


        constexpr Gen4BatteryStackLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStackInletTemperatureOffset,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialStackOutletTemperatureOffset,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialStackStatusAndMinimumCoolantFlowOffset ) :
            StackInletTemperatureOffset( initialStackInletTemperatureOffset ),
            StackOutletTemperatureOffset( initialStackOutletTemperatureOffset ),
            StackStatusAndMinimumCoolantFlowOffset( initialStackStatusAndMinimumCoolantFlowOffset )
        {}

        explicit Gen4BatteryStackLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StackInletTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StackOutletTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StackStatusAndMinimumCoolantFlowOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StackInletTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StackOutletTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StackStatusAndMinimumCoolantFlowOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StackInletTemperatureOffset ) &&
                   HamJet::Types::IsValid( StackOutletTemperatureOffset ) &&
                   HamJet::Types::IsValid( StackStatusAndMinimumCoolantFlowOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StackInletTemperatureOffset ) &&
                   HamJet::Types::IsInRange( StackOutletTemperatureOffset ) &&
                   HamJet::Types::IsInRange( StackStatusAndMinimumCoolantFlowOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StackInletTemperatureOffset, packer );
            HamJet::Types::PackInto( StackOutletTemperatureOffset, packer );
            HamJet::Types::PackInto( StackStatusAndMinimumCoolantFlowOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStackLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const Gen4BatteryStackLayoutBinding& a, const Gen4BatteryStackLayoutBinding& b);
    bool operator!=(const Gen4BatteryStackLayoutBinding& a, const Gen4BatteryStackLayoutBinding& b);

    //*****************STACK STATUS AND MINIMUM COOLANT FLOW******************

    struct StackStatusAndMinimumCoolantFlow
    {
        enum class Fields : uint16_t
        {
            StackAlarmStatus = 0,
            MinimumCoolantFlow,
            Count,
        };

        StackStatusAndMinimumCoolantFlow() = default;


        constexpr StackStatusAndMinimumCoolantFlow( uint8_t initialStackAlarmStatus,
                                                    HamJet::Types::CorvusESSTypes::PercentageShort initialMinimumCoolantFlow ) :
            StackAlarmStatus( initialStackAlarmStatus ),
            MinimumCoolantFlow( initialMinimumCoolantFlow )
        {}

        explicit StackStatusAndMinimumCoolantFlow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StackAlarmStatus( HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker ) ),
            MinimumCoolantFlow( HamJet::Types::UnpackFrom<HamJet::Types::CorvusESSTypes::PercentageShort>( unpacker ) )
        {}

        uint8_t StackAlarmStatus = HamJet::Types::Default<uint8_t>();
        HamJet::Types::CorvusESSTypes::PercentageShort MinimumCoolantFlow = HamJet::Types::Default<HamJet::Types::CorvusESSTypes::PercentageShort>();

        static constexpr uint32_t Width = 8 +
                                          HamJet::Types::Width<HamJet::Types::CorvusESSTypes::PercentageShort>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StackAlarmStatus ) &&
                   HamJet::Types::IsValid( MinimumCoolantFlow );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StackAlarmStatus ) &&
                   HamJet::Types::IsInRange( MinimumCoolantFlow );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<uint8_t, 8>( StackAlarmStatus, packer );
            HamJet::Types::PackInto( MinimumCoolantFlow, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const uint8_t* StackStatusAndMinimumCoolantFlow::GetField<uint8_t>( Fields field ) const;

    template<>
    const HamJet::Types::CorvusESSTypes::PercentageShort* StackStatusAndMinimumCoolantFlow::GetField<HamJet::Types::CorvusESSTypes::PercentageShort>( Fields field ) const;

    bool operator==(const StackStatusAndMinimumCoolantFlow& a, const StackStatusAndMinimumCoolantFlow& b);
    bool operator!=(const StackStatusAndMinimumCoolantFlow& a, const StackStatusAndMinimumCoolantFlow& b);

    //*****************BATTERY STACK BINDING******************

    struct BatteryStackBinding
    {
        BatteryStackBinding() = default;


        constexpr BatteryStackBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress ) :
            GlobalIndex( initialGlobalIndex ),
            BaseAddress( initialBaseAddress )
        {}

        explicit BatteryStackBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( BaseAddress );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( BaseAddress );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
        }

    };

    bool operator==(const BatteryStackBinding& a, const BatteryStackBinding& b);
    bool operator!=(const BatteryStackBinding& a, const BatteryStackBinding& b);


}
