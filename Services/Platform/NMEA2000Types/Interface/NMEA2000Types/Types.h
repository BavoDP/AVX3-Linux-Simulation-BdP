/// Protocol level NMEA2000Types data-types definition, version 2.101
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/NMEA2000Types/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::NMEA2000Types
{
    // Enums

    // DD002: DF52 Bit field
    enum class GenericStatusPair : uint8_t
    {
        // 0x0: Off/Disabled/Reset/0
        No = 0,
        // 0x1: On/Enabled/Set/1
        Yes,
        // 0x2
        Error,
        // 0x3: Unavailable
        Unknown,
    };

    const char* ToString(GenericStatusPair myGenericStatusPair, bool abbreviated = false);
    GenericStatusPair StringTo(const char* pinput, HamJet::Types::NMEA2000Types::GenericStatusPair fallback);
    static constexpr uint8_t GenericStatusPairWidth = 2;

    // DD025: DF52 Bit field
    enum class ModeData : uint8_t
    {
        // 0x0
        AutonomousMode = 0,
        // 0x1
        DifferentialEnhancedMode,
        // 0x2
        EstimatedMode,
        // 0x3
        SimulatorMode,
        // 0x4
        ManualMode,
        // 0xe
        Error = 14,
        // 0xf
        DataNotAvailable,
    };

    const char* ToString(ModeData myModeData, bool abbreviated = false);
    ModeData StringTo(const char* pinput, HamJet::Types::NMEA2000Types::ModeData fallback);
    static constexpr uint8_t ModeDataWidth = 4;

    // DD037: DF52 Bit field
    enum class ErrorCodesAcknowledgement : uint8_t
    {
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        // 0x1: PGN not supported
        NotSupported,
        // 0x2: PGN temporarily not available
        CurrentlyUnavailable,
        // 0x3: Access denied
        AccessDenied,
        // 0x4: Request or Command is not supported
        RequestOrCommandNotSupported,
        // 0xd: HJ-Specific - One or more parameters were invalid
        HJErrorInvalidParameter = 13,
        // 0xe: HJ-Specific - Not all required parameters were supplied
        HJErrorIncompleteParameters,
        // 0xf: HJ-Specific - Unknown Error
        HJErrorUnknown,
    };

    const char* ToString(ErrorCodesAcknowledgement myErrorCodesAcknowledgement, bool abbreviated = false);
    ErrorCodesAcknowledgement StringTo(const char* pinput, HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement fallback);
    static constexpr uint8_t ErrorCodesAcknowledgementWidth = 4;

    // DD058: DF52 Bit field
    enum class ModeGNSS : uint8_t
    {
        // 0x0
        _1D = 0,
        // 0x1
        _2D,
        // 0x2
        _3D,
        // 0x3
        Auto,
        // 0x4
        Reserved0,
        // 0x5
        Reserved1,
        // 0x6
        Error,
        // 0x7
        Null,
    };

    const char* ToString(ModeGNSS myModeGNSS, bool abbreviated = false);
    ModeGNSS StringTo(const char* pinput, HamJet::Types::NMEA2000Types::ModeGNSS fallback);
    static constexpr uint8_t ModeGNSSWidth = 3;

    // DD066: DF52 Bit field
    enum class TimeSource : uint8_t
    {
        // 0x0
        GPS = 0,
        // 0x1
        GLONASS,
        // 0x2
        WWVorequivalentRadioStationTimeSync,
        // 0x3
        LocalCesiumClock,
        // 0x4
        LocalRubidiumClock,
        // 0x5
        LocalCrystalClock,
        // 0xf
        Null = 15,
    };

    const char* ToString(TimeSource myTimeSource, bool abbreviated = false);
    TimeSource StringTo(const char* pinput, HamJet::Types::NMEA2000Types::TimeSource fallback);
    static constexpr uint8_t TimeSourceWidth = 4;

    // DD067: DF52 Bit field
    // Values 9-13 are Reserved.
    // Precise GNSS means no deliberate degradation (such as SA) and higher resolution code (P-code),
    // and 2 frequencies are used to correct atmospheric delays.
    enum class QualityGNSS : uint8_t
    {
        // 0x0
        NoGPS = 0,
        // 0x1
        GNSSFix,
        // 0x2
        DGNSSFix,
        // 0x3
        PreciseGNSS,
        // 0x4
        RTKFixedInteger,
        // 0x5
        RTKFloat,
        // 0x6
        EstimatedDRMode,
        // 0x7
        ManualInput,
        // 0x8
        SimulateMode,
        // 0xe
        Error = 14,
        // 0xf
        Null,
    };

    const char* ToString(QualityGNSS myQualityGNSS, bool abbreviated = false);
    QualityGNSS StringTo(const char* pinput, HamJet::Types::NMEA2000Types::QualityGNSS fallback);
    static constexpr uint8_t QualityGNSSWidth = 4;

    // DD117: DF52 Bit field
    enum class DirectionReference : uint8_t
    {
        // 0x0: Just 'True' according to the spec but Python can't handle the Truth
        TrueNorth = 0,
        // 0x1
        Magnetic,
        // 0x2
        Error,
        // 0x3
        Null,
    };

    const char* ToString(DirectionReference myDirectionReference, bool abbreviated = false);
    DirectionReference StringTo(const char* pinput, HamJet::Types::NMEA2000Types::DirectionReference fallback);
    static constexpr uint8_t DirectionReferenceWidth = 2;

    // DD119: DF52 Bit field
    enum class CalculationType : uint8_t
    {
        // 0x0
        GreatCircleCalculations = 0,
        // 0x1
        RhumbLineCalculations,
        // 0x2
        Error,
        // 0x3
        Null,
    };

    const char* ToString(CalculationType myCalculationType, bool abbreviated = false);
    CalculationType StringTo(const char* pinput, HamJet::Types::NMEA2000Types::CalculationType fallback);
    static constexpr uint8_t CalculationTypeWidth = 2;

    // DD139: DF52 Bit field
    enum class ErrorCodesTransmitIntervalAcknowledgement : uint8_t
    {
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        // 0x1: Transmit Interval /Priority not supported
        NotSupported,
        // 0x2: Transmit interval is less than measurement/calculation interval
        IntervalTooSmall,
        // 0x3: Access denied
        AccessDenied,
        // 0x4: Request or Command is not supported
        RequestOrCommandNotSupported,
    };

    const char* ToString(ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement, bool abbreviated = false);
    ErrorCodesTransmitIntervalAcknowledgement StringTo(const char* pinput, HamJet::Types::NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement fallback);
    static constexpr uint8_t ErrorCodesTransmitIntervalAcknowledgementWidth = 4;

    // DD141: DF52 Bit field
    enum class ErrorCodesCommandAcknowledgement : uint8_t
    {
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        // 0x1: Invalid request or command parameter field
        InvalidField,
        // 0x2: Temporarily unable to comply
        CurrentlyUnavailable,
        // 0x3: Request or command parameter out of range
        OutOfRange,
        // 0x4: Access denied
        AccessDenied,
        // 0x5: Request or Command is not supported
        RequestOrCommandNotSupported,
        // 0x6: Request or Command is not supported
        ReadOrWriteNotSupported,
        // 0xf: HJ-Specific - Unknown Error
        HJErrorUnknown = 15,
    };

    const char* ToString(ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement, bool abbreviated = false);
    ErrorCodesCommandAcknowledgement StringTo(const char* pinput, HamJet::Types::NMEA2000Types::ErrorCodesCommandAcknowledgement fallback);
    static constexpr uint8_t ErrorCodesCommandAcknowledgementWidth = 4;

    // DD144: DF53 Integer, 8 bit unsigned
    enum class GroupFunction : uint8_t
    {
        // 0x0
        RequestMessage = 0,
        // 0x1
        CommandMessage,
        // 0x2
        AcknowledgeMessage,
        // 0x3
        ReadFields,
        // 0x4
        ReadFieldsReply,
        // 0x5
        WriteFields,
        // 0x6
        WriteFieldsReply,
    };

    const char* ToString(GroupFunction myGroupFunction, bool abbreviated = false);
    GroupFunction StringTo(const char* pinput, HamJet::Types::NMEA2000Types::GroupFunction fallback);
    static constexpr uint8_t GroupFunctionWidth = 8;

    // DD182: DF52 Bit field
    enum class PrioritySet : uint8_t
    {
        // 0x8
        DoNotChangePriority = 8,
        // 0x9
        ReturnPriorityToDefault,
    };

    const char* ToString(PrioritySet myPrioritySet, bool abbreviated = false);
    PrioritySet StringTo(const char* pinput, HamJet::Types::NMEA2000Types::PrioritySet fallback);
    static constexpr uint8_t PrioritySetWidth = 4;

    // DD207: DF52 Bit field
    // Values 5-15 are reserved for future combinations.
    enum class TypeOfSystem : uint8_t
    {
        // 0x0
        GPS = 0,
        // 0x1
        GLONASS,
        // 0x2
        GPSandGLONASS,
        // 0x3
        GPSandSBASWAAS,
        // 0x4
        GPSandSBASandGLONASS,
    };

    const char* ToString(TypeOfSystem myTypeOfSystem, bool abbreviated = false);
    TypeOfSystem StringTo(const char* pinput, HamJet::Types::NMEA2000Types::TypeOfSystem fallback);
    static constexpr uint8_t TypeOfSystemWidth = 4;

    // DD209: DF52 Bit field
    // No Integrity Checking means the receiver does not have this capability
    enum class GNSSIntegrity : uint8_t
    {
        // 0x0
        NoIntegrityChecking = 0,
        // 0x1
        Safe,
        // 0x2
        Caution,
        // 0x3
        Unsafe,
    };

    const char* ToString(GNSSIntegrity myGNSSIntegrity, bool abbreviated = false);
    GNSSIntegrity StringTo(const char* pinput, HamJet::Types::NMEA2000Types::GNSSIntegrity fallback);
    static constexpr uint8_t GNSSIntegrityWidth = 2;

    // DD226: DF53 Integer, 8 bit unsigned
    // As of February 2015 and Version 2.000 of the NMEA 2000 Main Document, Certification Level Field (7) shall be set to 2
    // meaning “Not Applicable”.
    enum class NMEACertificationLevel : uint8_t
    {
        // 0x0
        LevelA = 0,
        // 0x1
        LevelB,
        // 0x2
        NotApplicable,
    };

    const char* ToString(NMEACertificationLevel myNMEACertificationLevel, bool abbreviated = false);
    NMEACertificationLevel StringTo(const char* pinput, HamJet::Types::NMEA2000Types::NMEACertificationLevel fallback);
    static constexpr uint8_t NMEACertificationLevelWidth = 8;

    // DD384: DF52 Bit field
    enum class CANState : uint8_t
    {
        // 0x0
        ErrorActive = 0,
        // 0x1
        ErrorPassive,
        // 0x2
        BusOff,
        // 0x3
        NotAvailable,
    };

    const char* ToString(CANState myCANState, bool abbreviated = false);
    CANState StringTo(const char* pinput, HamJet::Types::NMEA2000Types::CANState fallback);
    static constexpr uint8_t CANStateWidth = 2;

    // DD385: DF52 Bit field
    enum class DeviceStatus : uint8_t
    {
        // 0x0
        Operational = 0,
        // 0x1
        Fault,
        // 0x2
        Reserved,
        // 0x3
        NotAvailable,
    };

    const char* ToString(DeviceStatus myDeviceStatus, bool abbreviated = false);
    DeviceStatus StringTo(const char* pinput, HamJet::Types::NMEA2000Types::DeviceStatus fallback);
    static constexpr uint8_t DeviceStatusWidth = 2;

    // DD145: DF53 Integer, 8 bit unsigned
    // Group Function, Transmit and Receive PGN List
    enum class TransmittedPGNGroupFunctionCode : uint8_t
    {
        // 0x0
        TransmitPGNListMessage = 0,
        // 0x1
        ReceivePGNListMessage,
    };

    const char* ToString(TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode, bool abbreviated = false);
    TransmittedPGNGroupFunctionCode StringTo(const char* pinput, HamJet::Types::NMEA2000Types::TransmittedPGNGroupFunctionCode fallback);
    static constexpr uint8_t TransmittedPGNGroupFunctionCodeWidth = 8;

    // DD206: DF52 Bit field
    enum class EngineDiscreteWarningStatus1FlagID : uint16_t
    {
        // 0x0
        CheckEngine = 0,
        // 0x1
        OverTemperature,
        // 0x2
        LowOilPressure,
        // 0x3
        LowOilLevel,
        // 0x4
        LowFuelPressure,
        // 0x5
        LowSystemVoltage,
        // 0x6
        LowCoolantLevel,
        // 0x7
        WaterFlow,
        // 0x8
        WaterInFuel,
        // 0x9
        ChargeIndicator,
        // 0xa
        PreheatIndicator,
        // 0xb
        HighBoostPressure,
        // 0xc
        RevLimitExceeded,
        // 0xd
        EGRSystem,
        // 0xe
        ThrottlePositionSensor,
        // 0xf
        EngineEmergencyStopMode,
    };

    const char* ToString(EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID, bool abbreviated = false);
    EngineDiscreteWarningStatus1FlagID StringTo(const char* pinput, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus1FlagID fallback);
    static constexpr uint8_t EngineDiscreteWarningStatus1FlagIDWidth = 16;

    // DD223: DF52 Bit field
    enum class EngineDiscreteWarningStatus2FlagID : uint16_t
    {
        // 0x0
        WarningLevel1 = 0,
        // 0x1
        WarningLevel2,
        // 0x2
        PowerReduction,
        // 0x3
        MaintenanceNeeded,
        // 0x4
        EngineCommError,
        // 0x5
        SubOrSecondaryThrottle,
        // 0x6
        NeutralStartProtect,
        // 0x7
        EngineShuttingDown,
    };

    const char* ToString(EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID, bool abbreviated = false);
    EngineDiscreteWarningStatus2FlagID StringTo(const char* pinput, HamJet::Types::NMEA2000Types::EngineDiscreteWarningStatus2FlagID fallback);
    static constexpr uint8_t EngineDiscreteWarningStatus2FlagIDWidth = 16;


    // Types

    // ****************PGN******************

    // DD009: DF52 Bit field
    // 24-Bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first
    class PGN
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

        static const char* ToString(PGN myPGN);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PGN FromConstant( T value )
        {
            return PGN{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr PGN() : _value( FromConstant( 0 ) ) { }

        explicit PGN( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PGN(BaseT value) : _value( value ) { }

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

    // ****************GENERIC COUNTER, SHORT******************

    // DD006: DF53 Integer, 8 bit unsigned
    // Numeric count, event counter, sequence counter
    class GenericCounterShort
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

        static const char* ToString(GenericCounterShort myGenericCounterShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericCounterShort FromConstant( T value )
        {
            return GenericCounterShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr GenericCounterShort() : _value( FromConstant( 0 ) ) { }

        explicit GenericCounterShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit GenericCounterShort( BaseT value ) : _value( value ) { }
        constexpr GenericCounterShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        GenericCounterShort operator+( const GenericCounterShort& other ) const
        {
            return GenericCounterShort( _value + other._value );
        }

        GenericCounterShort operator-( const GenericCounterShort& other ) const
        {
            return GenericCounterShort( _value - other._value );
        }

        // Pre-increment
        GenericCounterShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        GenericCounterShort operator++(int)
        {
            GenericCounterShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        GenericCounterShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        GenericCounterShort operator--(int)
        {
            GenericCounterShort original( _value );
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

    // ****************GENERIC NUMERIC ID, MEDIUM******************

    // DD007: DF54 Integer, 16 bit unsigned
    class GenericNumericIDMedium
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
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

        static const char* ToString(GenericNumericIDMedium myGenericNumericIDMedium);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericNumericIDMedium FromConstant( T value )
        {
            return GenericNumericIDMedium{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr GenericNumericIDMedium() : _value( FromConstant( 0 ) ) { }

        explicit GenericNumericIDMedium( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericNumericIDMedium(BaseT value) : _value( value ) { }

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

    // ****************GENERIC NUMERIC ID, LARGE******************

    // DD010: DF55 Integer, 32 bit unsigned
    class GenericNumericIDLarge
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967292u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967292u };

        static constexpr auto Span = 4294967292u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GenericNumericIDLarge myGenericNumericIDLarge);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericNumericIDLarge FromConstant( T value )
        {
            return GenericNumericIDLarge{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr GenericNumericIDLarge() : _value( FromConstant( 0 ) ) { }

        explicit GenericNumericIDLarge( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericNumericIDLarge(BaseT value) : _value( value ) { }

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

    // ****************LATITUDE, WGS-84******************

    // DD022: DF23 Latitude
    // Latitude from -90 deg to +90 deg with 0.0000001 deg ( ~1.1cm ) resolution.
    class LatitudeWGS84
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8" deg";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        static constexpr Values Minimum{ -900000000 };
        static constexpr Values Maximum{ 900000000 };
        static constexpr Values NominalMinimum{ -900000000 };
        static constexpr Values NominalMaximum{ 900000000 };

        static constexpr auto Span = 1800000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000000;
        static constexpr auto ScaleMul = 10000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(LatitudeWGS84 myLatitudeWGS84);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LatitudeWGS84 FromConstant( T value )
        {
            return LatitudeWGS84{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  deg
        constexpr LatitudeWGS84() : _value( FromConstant( 0 ) ) { }

        explicit LatitudeWGS84( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LatitudeWGS84(BaseT value) : _value( value ) { }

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

    // ****************LONGITUDE, WGS-84******************

    // DD023: DF25 Longitude
    // Longitude from -180 deg to +180 deg with 0.0000001 deg ( ~1.1cm ) resolution.
    class LongitudeWGS84
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8" deg";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            Error = 2147483647,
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

        static const char* ToString(LongitudeWGS84 myLongitudeWGS84);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LongitudeWGS84 FromConstant( T value )
        {
            return LongitudeWGS84{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  deg
        constexpr LongitudeWGS84() : _value( FromConstant( 0 ) ) { }

        explicit LongitudeWGS84( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LongitudeWGS84(BaseT value) : _value( value ) { }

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

    // ****************GENERIC DATE******************

    // DD039: DF41 Date, day count
    // Days since January 1, 1970. Date is relative to UTC Time.
    class GenericDate
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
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

        static const char* ToString(GenericDate myGenericDate);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericDate FromConstant( T value )
        {
            return GenericDate{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr GenericDate() : _value( FromConstant( 0 ) ) { }

        explicit GenericDate( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericDate(BaseT value) : _value( value ) { }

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

    // ****************GENERIC SPEED******************

    // DD044: DF35 Speed
    // Speed from 0 to +655.32 m/s with 0.01 m/s resolution.
    class GenericSpeed
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m/s";
        static constexpr auto& Units = u8" m/s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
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

        static const char* ToString(GenericSpeed myGenericSpeed);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericSpeed FromConstant( T value )
        {
            return GenericSpeed{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericSpeed() : _value( GenericSpeed::Values::Error ) { }

        explicit GenericSpeed( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericSpeed(BaseT value) : _value( value ) { }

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

    // ****************CURRENT FLOW DIRECTION******************

    // DD048: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    class CurrentFlowDirection
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " radian";
        static constexpr auto& Units = u8" radian";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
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

        static const char* ToString(CurrentFlowDirection myCurrentFlowDirection);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentFlowDirection FromConstant( T value )
        {
            return CurrentFlowDirection{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentFlowDirection() : _value( CurrentFlowDirection::Values::Error ) { }

        explicit CurrentFlowDirection( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CurrentFlowDirection(BaseT value) : _value( value ) { }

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

    // ****************DOP******************

    // DD055: DF69 Ratio, Relative measure
    // Dilution of Precision (DOP) indicates the contribution of satellite configuration geometry to positioning error.
    // A lower DOP value is preferred because less error is being introduced. Reported as components: HDOP (Horizontal),
    // VDOP (Vertical), TDOP (Time). Minimum DOP value is 1.0 (no error introduced).
    class DOP
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Error = 32767,
        };

        static constexpr Values Minimum{ -32764 };
        static constexpr Values Maximum{ 32764 };
        static constexpr Values NominalMinimum{ -32764 };
        static constexpr Values NominalMaximum{ 32764 };

        static constexpr auto Span = 65528u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(DOP myDOP);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DOP FromConstant( T value )
        {
            return DOP{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DOP() : _value( DOP::Values::Error ) { }

        explicit DOP( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DOP(BaseT value) : _value( value ) { }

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

    // ****************SEQUENCE ID******************

    // DD056: DF52: Integer, 8 bit unsigned
    // An upward counting number used to tie related information together
    // between different PGNs. For example, the SID would be used to tie together
    // the COG, SOG and RAIM values to a given position. 255=no valid position fix
    // to tie it to. Range 0 to 252 for valid position fixes.
    class SequenceID
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            Invalid = 255,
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

        static const char* ToString(SequenceID mySequenceID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SequenceID FromConstant( T value )
        {
            return SequenceID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr SequenceID() : _value( SequenceID::Values::Invalid ) { }

        explicit SequenceID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SequenceID(BaseT value) : _value( value ) { }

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

    // ****************GEOIDAL SEPARATION******************

    // DD069: DF15 Distance, signed
    // Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution.
    class GeoidalSeparation
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        static constexpr Values Minimum{ -21470000 };
        static constexpr Values Maximum{ 21470000 };
        static constexpr Values NominalMinimum{ -21470000 };
        static constexpr Values NominalMaximum{ 21470000 };

        static constexpr auto Span = 42940000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GeoidalSeparation myGeoidalSeparation);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GeoidalSeparation FromConstant( T value )
        {
            return GeoidalSeparation{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GeoidalSeparation() : _value( GeoidalSeparation::Values::Error ) { }

        explicit GeoidalSeparation( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GeoidalSeparation(BaseT value) : _value( value ) { }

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

    // ****************HEADING SENSOR READING******************

    // DD118: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    class HeadingSensorReading
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " radian";
        static constexpr auto& Units = u8" radian";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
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

        static const char* ToString(HeadingSensorReading myHeadingSensorReading);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr HeadingSensorReading FromConstant( T value )
        {
            return HeadingSensorReading{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr HeadingSensorReading() : _value( HeadingSensorReading::Values::Error ) { }

        explicit HeadingSensorReading( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr HeadingSensorReading(BaseT value) : _value( value ) { }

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

    // ****************XTE******************

    // DD114: DF15 Distance, signed
    // Cross-track-error of a route. "-" = Left of track, need to steer right.
    // Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution.
    class XTE
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        static constexpr Values Minimum{ -21470000 };
        static constexpr Values Maximum{ 21470000 };
        static constexpr Values NominalMinimum{ -21470000 };
        static constexpr Values NominalMaximum{ 21470000 };

        static constexpr auto Span = 42940000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(XTE myXTE);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr XTE FromConstant( T value )
        {
            return XTE{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr XTE() : _value( XTE::Values::Error ) { }

        explicit XTE( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr XTE(BaseT value) : _value( value ) { }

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

    // ****************MAGNETIC HEADING CORRECTION******************

    // DD151: DF04 Angle, Signed
    // Angle from -3.1416 radians to +3.1416 radians (~180 deg) with 0.0001 radian (~0.006 deg) resolution.
    // Positive values are Easterly and negative values are Westerly
    class MagneticHeadingCorrection
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " radian";
        static constexpr auto& Units = u8" radian";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Error = 32767,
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

        static const char* ToString(MagneticHeadingCorrection myMagneticHeadingCorrection);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr MagneticHeadingCorrection FromConstant( T value )
        {
            return MagneticHeadingCorrection{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr MagneticHeadingCorrection() : _value( MagneticHeadingCorrection::Values::Error ) { }

        explicit MagneticHeadingCorrection( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr MagneticHeadingCorrection(BaseT value) : _value( value ) { }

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

    // ****************GENERIC TIME OF DAY******************

    // DD158: DF06 Time of day
    // 24 hour clock, 0 = midnight. Time is in UTC.
    class GenericTimeOfDay
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " seconds";
        static constexpr auto& Units = u8" seconds";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 86401u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 86401u };

        static constexpr auto Span = 86401u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(GenericTimeOfDay myGenericTimeOfDay);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericTimeOfDay FromConstant( T value )
        {
            return GenericTimeOfDay{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  seconds
        constexpr GenericTimeOfDay() : _value( FromConstant( 0 ) ) { }

        explicit GenericTimeOfDay( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericTimeOfDay(BaseT value) : _value( value ) { }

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

    // ****************BEARING******************

    // DD164: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    class Bearing
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " radian";
        static constexpr auto& Units = u8" radian";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62831u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62831u };

        static constexpr auto Span = 62831u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Bearing myBearing);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Bearing FromConstant( T value )
        {
            return Bearing{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Bearing() : _value( Bearing::Values::Error ) { }

        explicit Bearing( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Bearing(BaseT value) : _value( value ) { }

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

    // ****************COURSE-OVER-GROUND******************

    // DD165: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    class CourseOverGround
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " radian";
        static constexpr auto& Units = u8" radian";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 62831u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 62831u };

        static constexpr auto Span = 62831u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000u;
        static constexpr auto ScaleMul = 10000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(CourseOverGround myCourseOverGround);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CourseOverGround FromConstant( T value )
        {
            return CourseOverGround{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CourseOverGround() : _value( CourseOverGround::Values::Error ) { }

        explicit CourseOverGround( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr CourseOverGround(BaseT value) : _value( value ) { }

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

    // ****************DISTANCE, UNSIGNED******************

    // DD199: DF09 Distance
    // Distance from 0 m to 4.295 *10^7 m with 10^-2 deg (1 cm) resolution.
    class DistanceUnsigned
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            Error = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 42950000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 42950000u };

        static constexpr auto Span = 42950000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DistanceUnsigned myDistanceUnsigned);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceUnsigned FromConstant( T value )
        {
            return DistanceUnsigned{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DistanceUnsigned() : _value( DistanceUnsigned::Values::Error ) { }

        explicit DistanceUnsigned( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DistanceUnsigned(BaseT value) : _value( value ) { }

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

    // ****************LATITUDE (EXTENDED RESOLUTION)******************

    // DD202: DF76 Latitude (Extended)
    // Latitude from -90 deg to +90 deg with 10^-16 deg ( ~0.01 nm ) resolution.
    class LatitudeExtendedResolution
    {
    public:
        static constexpr uint8_t Width = 64;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8" deg";

        using BaseT = int64_t;
        enum Values : BaseT
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        static constexpr Values Minimum{ -900000000000000000 };
        static constexpr Values Maximum{ 900000000000000000 };
        static constexpr Values NominalMinimum{ -900000000000000000 };
        static constexpr Values NominalMaximum{ 900000000000000000 };

        static constexpr auto Span = 1800000000000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000000000000000;
        static constexpr auto ScaleMul = 10000000000000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(LatitudeExtendedResolution myLatitudeExtendedResolution);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LatitudeExtendedResolution FromConstant( T value )
        {
            return LatitudeExtendedResolution{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr LatitudeExtendedResolution() : _value( LatitudeExtendedResolution::Values::Error ) { }

        explicit LatitudeExtendedResolution( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LatitudeExtendedResolution(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int64_t() const { return _value; }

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

    // ****************LONGITUDE (EXTENDED RESOLUTION)******************

    // DD203: DF77 Longitude (Extended)
    // Longitude from -180 deg to +180 deg with 10^-16 deg ( ~0.01 nm ) resolution.
    class LongitudeExtendedResolution
    {
    public:
        static constexpr uint8_t Width = 64;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8" deg";

        using BaseT = int64_t;
        enum Values : BaseT
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        static constexpr Values Minimum{ -1800000000000000000 };
        static constexpr Values Maximum{ 1800000000000000000 };
        static constexpr Values NominalMinimum{ -1800000000000000000 };
        static constexpr Values NominalMaximum{ 1800000000000000000 };

        static constexpr auto Span = 3600000000000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000000000000000;
        static constexpr auto ScaleMul = 10000000000000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(LongitudeExtendedResolution myLongitudeExtendedResolution);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LongitudeExtendedResolution FromConstant( T value )
        {
            return LongitudeExtendedResolution{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr LongitudeExtendedResolution() : _value( LongitudeExtendedResolution::Values::Error ) { }

        explicit LongitudeExtendedResolution( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LongitudeExtendedResolution(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int64_t() const { return _value; }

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

    // ****************ALTITUDE (EXTENDED RESOLUTION)******************

    // DD204: DF78 Distance (Extended)
    // Distance from -9.233 *10^12 m to 9.233 *10^12 m with 10^-6 deg ( 1 micro metre ) resolution.
    class AltitudeExtendedResolution
    {
    public:
        static constexpr uint8_t Width = 64;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int64_t;
        enum Values : BaseT
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        static constexpr Values Minimum{ -9223000000000 };
        static constexpr Values Maximum{ 9223000000000 };
        static constexpr Values NominalMinimum{ -9223000000000 };
        static constexpr Values NominalMaximum{ 9223000000000 };

        static constexpr auto Span = 18446000000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000000;
        static constexpr auto ScaleMul = 1000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AltitudeExtendedResolution myAltitudeExtendedResolution);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AltitudeExtendedResolution FromConstant( T value )
        {
            return AltitudeExtendedResolution{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AltitudeExtendedResolution() : _value( AltitudeExtendedResolution::Values::Error ) { }

        explicit AltitudeExtendedResolution( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AltitudeExtendedResolution(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int64_t() const { return _value; }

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

    // ****************RATE OF TURN******************

    // DD224: DF85: Angular rate, signed - Precise
    // Angular rate from -67.0 radians/second to +67.0 radians/second with 1/32 x 10E-6 rad/s resolution.
    // + = Bow turning to starboard, 1 deg/min = .00029 rad/sec
    class RateofTurn
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " rad/s";
        static constexpr auto& Units = u8" rad/s";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        static constexpr Values Minimum{ -2144000000 };
        static constexpr Values Maximum{ 2144000000 };
        static constexpr Values NominalMinimum{ -2144000000 };
        static constexpr Values NominalMaximum{ 2144000000 };

        static constexpr auto Span = 4288000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 32000000;
        static constexpr auto ScaleMul = 32000000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RateofTurn myRateofTurn);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RateofTurn FromConstant( T value )
        {
            return RateofTurn{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RateofTurn() : _value( RateofTurn::Values::Error ) { }

        explicit RateofTurn( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RateofTurn(BaseT value) : _value( value ) { }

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

    // ****************GENERIC SPEED, SIGNED - LARGE******************

    // DD228: DF87 Speed, signed - large
    // Positive values represent ahead or starboard transverse speed and negative values represent astern or port transverse speed.
    // Speed from 327.66 m/s to +327.32 m/s with 0.01 m/s resolution.
    class GenericSpeedSignedLarge
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m/s";
        static constexpr auto& Units = u8" m/s";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Error = 32767,
        };

        static constexpr Values Minimum{ -32766 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32766 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GenericSpeedSignedLarge myGenericSpeedSignedLarge);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericSpeedSignedLarge FromConstant( T value )
        {
            return GenericSpeedSignedLarge{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericSpeedSignedLarge() : _value( GenericSpeedSignedLarge::Values::Error ) { }

        explicit GenericSpeedSignedLarge( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericSpeedSignedLarge(BaseT value) : _value( value ) { }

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

    // ****************LOAD EQUIVALENCY NUMBER******************

    // DD257: DF53 Integer, 8 bit unsigned
    // The "Load Equivalency Number" is defined in the NMEA 2000 Standard's Main
    // Document in section 2.4.7 Interface Power. Please consult this for details
    class LoadEquivalencyNumber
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

        static const char* ToString(LoadEquivalencyNumber myLoadEquivalencyNumber);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LoadEquivalencyNumber FromConstant( T value )
        {
            return LoadEquivalencyNumber{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr LoadEquivalencyNumber() : _value( FromConstant( 0 ) ) { }

        explicit LoadEquivalencyNumber( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LoadEquivalencyNumber(BaseT value) : _value( value ) { }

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

    // ****************DATA INTERVAL******************

    // DD383: DF116 Time Interval, .001 sec
    class DataInterval
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " seconds";
        static constexpr auto& Units = u8" seconds";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            DataNotAvailable = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Reserved = 65533,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DataInterval myDataInterval);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DataInterval FromConstant( T value )
        {
            return DataInterval{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DataInterval() : _value( DataInterval::Values::Error ) { }

        explicit DataInterval( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DataInterval(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DataInterval::Reserved:
                case DataInterval::DataNotAvailable:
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

    // ****************RATE OF ROTATION******************

    // DD129: DF72 Rotational Rate, Unsigned
    class RateOfRotation
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RateOfRotation myRateOfRotation);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RateOfRotation FromConstant( T value )
        {
            return RateOfRotation{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RateOfRotation() : _value( RateOfRotation::Values::Error ) { }

        explicit RateOfRotation( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RateOfRotation(BaseT value) : _value( value ) { }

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

    // ****************GENERIC PRESSURE******************

    // DD049: DF47 Pressure, Medium
    class GenericPressure
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Pa";
        static constexpr auto& Units = u8" Pa";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(GenericPressure myGenericPressure);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericPressure FromConstant( T value )
        {
            return GenericPressure{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericPressure() : _value( GenericPressure::Values::Error ) { }

        explicit GenericPressure( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericPressure(BaseT value) : _value( value ) { }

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

    // ****************GENERIC PRESSURE, HIGH******************

    // DD225: DF29 Pressure
    class GenericPressureHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Pa";
        static constexpr auto& Units = u8" Pa";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1000u;

        static const char* ToString(GenericPressureHigh myGenericPressureHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericPressureHigh FromConstant( T value )
        {
            return GenericPressureHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericPressureHigh() : _value( GenericPressureHigh::Values::Error ) { }

        explicit GenericPressureHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericPressureHigh(BaseT value) : _value( value ) { }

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

    // ****************GENERIC PERCENT OF RANGE******************

    // DD138: DF30 Percent, Relative Measure
    class GenericPercentOfRange
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            Error = 127,
        };

        static constexpr Values Minimum{ -124 };
        static constexpr Values Maximum{ 124 };
        static constexpr Values NominalMinimum{ -124 };
        static constexpr Values NominalMaximum{ 124 };

        static constexpr auto Span = 248u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(GenericPercentOfRange myGenericPercentOfRange);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericPercentOfRange FromConstant( T value )
        {
            return GenericPercentOfRange{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericPercentOfRange() : _value( GenericPercentOfRange::Values::Error ) { }

        explicit GenericPercentOfRange( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericPercentOfRange(BaseT value) : _value( value ) { }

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

    // ****************TEMPERATURE, HIGH******************

    // DD130: DF38 Temperature, High
    class TemperatureHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " K";
        static constexpr auto& Units = u8" K";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65532u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65532u };

        static constexpr auto Span = 65532u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TemperatureHigh myTemperatureHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureHigh FromConstant( T value )
        {
            return TemperatureHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TemperatureHigh() : _value( TemperatureHigh::Values::Error ) { }

        explicit TemperatureHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureHigh(BaseT value) : _value( value ) { }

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

    // ****************GENERIC TEMPERATURE******************

    // DD043: DF39 Temperature, Low
    class GenericTemperature
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " K";
        static constexpr auto& Units = u8" K";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Error = 65535,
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

        static const char* ToString(GenericTemperature myGenericTemperature);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GenericTemperature FromConstant( T value )
        {
            return GenericTemperature{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr GenericTemperature() : _value( GenericTemperature::Values::Error ) { }

        explicit GenericTemperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr GenericTemperature(BaseT value) : _value( value ) { }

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

    // ****************VOLTAGE, DC******************

    // DD136: DF42 Voltage, High
    class VoltageDC
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Error = 32767,
        };

        static constexpr Values Minimum{ -32764 };
        static constexpr Values Maximum{ 32764 };
        static constexpr Values NominalMinimum{ -32764 };
        static constexpr Values NominalMaximum{ 32764 };

        static constexpr auto Span = 65528u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(VoltageDC myVoltageDC);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageDC FromConstant( T value )
        {
            return VoltageDC{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageDC() : _value( VoltageDC::Values::Error ) { }

        explicit VoltageDC( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageDC(BaseT value) : _value( value ) { }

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

    // ****************FLOW RATE, LOW******************

    // DD131: DF18 Flow Rate, Low
    class FlowRateLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m^3/h";
        static constexpr auto& Units = u8" m^3/h";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Error = 32767,
        };

        static constexpr Values Minimum{ -32764 };
        static constexpr Values Maximum{ 32764 };
        static constexpr Values NominalMinimum{ -32764 };
        static constexpr Values NominalMaximum{ 32764 };

        static constexpr auto Span = 65528u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10000;
        static constexpr auto ScaleMul = 10000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(FlowRateLow myFlowRateLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FlowRateLow FromConstant( T value )
        {
            return FlowRateLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FlowRateLow() : _value( FlowRateLow::Values::Error ) { }

        explicit FlowRateLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FlowRateLow(BaseT value) : _value( value ) { }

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

    // ****************RUN TIME, ENGINE******************

    // DD132: DF67 Time Interval, Large
    class RunTimeEngine
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " seconds";
        static constexpr auto& Units = u8" seconds";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            Error = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294000000u };

        static constexpr auto Span = 4294000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RunTimeEngine myRunTimeEngine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RunTimeEngine FromConstant( T value )
        {
            return RunTimeEngine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RunTimeEngine() : _value( RunTimeEngine::Values::Error ) { }

        explicit RunTimeEngine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RunTimeEngine(BaseT value) : _value( value ) { }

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
    constexpr inline NMEA2000Types::GenericStatusPair Default<NMEA2000Types::GenericStatusPair>()
    {
        return NMEA2000Types::GenericStatusPair::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::GenericStatusPair>()
    {
        return NMEA2000Types::GenericStatusPairWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::GenericStatusPair value )
    {
        switch ( value )
        {
        case NMEA2000Types::GenericStatusPair::No:
        case NMEA2000Types::GenericStatusPair::Yes:
        case NMEA2000Types::GenericStatusPair::Error:
        case NMEA2000Types::GenericStatusPair::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::ModeData Default<NMEA2000Types::ModeData>()
    {
        return NMEA2000Types::ModeData::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::ModeData>()
    {
        return NMEA2000Types::ModeDataWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::ModeData value )
    {
        switch ( value )
        {
        case NMEA2000Types::ModeData::AutonomousMode:
        case NMEA2000Types::ModeData::DifferentialEnhancedMode:
        case NMEA2000Types::ModeData::EstimatedMode:
        case NMEA2000Types::ModeData::SimulatorMode:
        case NMEA2000Types::ModeData::ManualMode:
        case NMEA2000Types::ModeData::Error:
        case NMEA2000Types::ModeData::DataNotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::ErrorCodesAcknowledgement Default<NMEA2000Types::ErrorCodesAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::ErrorCodesAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesAcknowledgementWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::ErrorCodesAcknowledgement value )
    {
        switch ( value )
        {
        case NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK:
        case NMEA2000Types::ErrorCodesAcknowledgement::NotSupported:
        case NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable:
        case NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied:
        case NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported:
        case NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter:
        case NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters:
        case NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::ModeGNSS Default<NMEA2000Types::ModeGNSS>()
    {
        return NMEA2000Types::ModeGNSS::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::ModeGNSS>()
    {
        return NMEA2000Types::ModeGNSSWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::ModeGNSS value )
    {
        switch ( value )
        {
        case NMEA2000Types::ModeGNSS::_1D:
        case NMEA2000Types::ModeGNSS::_2D:
        case NMEA2000Types::ModeGNSS::_3D:
        case NMEA2000Types::ModeGNSS::Auto:
        case NMEA2000Types::ModeGNSS::Reserved0:
        case NMEA2000Types::ModeGNSS::Reserved1:
        case NMEA2000Types::ModeGNSS::Error:
        case NMEA2000Types::ModeGNSS::Null:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::TimeSource Default<NMEA2000Types::TimeSource>()
    {
        return NMEA2000Types::TimeSource::Null;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::TimeSource>()
    {
        return NMEA2000Types::TimeSourceWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::TimeSource value )
    {
        switch ( value )
        {
        case NMEA2000Types::TimeSource::GPS:
        case NMEA2000Types::TimeSource::GLONASS:
        case NMEA2000Types::TimeSource::WWVorequivalentRadioStationTimeSync:
        case NMEA2000Types::TimeSource::LocalCesiumClock:
        case NMEA2000Types::TimeSource::LocalRubidiumClock:
        case NMEA2000Types::TimeSource::LocalCrystalClock:
        case NMEA2000Types::TimeSource::Null:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::QualityGNSS Default<NMEA2000Types::QualityGNSS>()
    {
        return NMEA2000Types::QualityGNSS::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::QualityGNSS>()
    {
        return NMEA2000Types::QualityGNSSWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::QualityGNSS value )
    {
        switch ( value )
        {
        case NMEA2000Types::QualityGNSS::NoGPS:
        case NMEA2000Types::QualityGNSS::GNSSFix:
        case NMEA2000Types::QualityGNSS::DGNSSFix:
        case NMEA2000Types::QualityGNSS::PreciseGNSS:
        case NMEA2000Types::QualityGNSS::RTKFixedInteger:
        case NMEA2000Types::QualityGNSS::RTKFloat:
        case NMEA2000Types::QualityGNSS::EstimatedDRMode:
        case NMEA2000Types::QualityGNSS::ManualInput:
        case NMEA2000Types::QualityGNSS::SimulateMode:
        case NMEA2000Types::QualityGNSS::Null:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::DirectionReference Default<NMEA2000Types::DirectionReference>()
    {
        return NMEA2000Types::DirectionReference::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::DirectionReference>()
    {
        return NMEA2000Types::DirectionReferenceWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::DirectionReference value )
    {
        switch ( value )
        {
        case NMEA2000Types::DirectionReference::TrueNorth:
        case NMEA2000Types::DirectionReference::Magnetic:
        case NMEA2000Types::DirectionReference::Error:
        case NMEA2000Types::DirectionReference::Null:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::CalculationType Default<NMEA2000Types::CalculationType>()
    {
        return NMEA2000Types::CalculationType::Error;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::CalculationType>()
    {
        return NMEA2000Types::CalculationTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::CalculationType value )
    {
        switch ( value )
        {
        case NMEA2000Types::CalculationType::GreatCircleCalculations:
        case NMEA2000Types::CalculationType::RhumbLineCalculations:
        case NMEA2000Types::CalculationType::Error:
        case NMEA2000Types::CalculationType::Null:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement Default<NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::RequestOrCommandNotSupported;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgementWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement value )
    {
        switch ( value )
        {
        case NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK:
        case NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::NotSupported:
        case NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::IntervalTooSmall:
        case NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::AccessDenied:
        case NMEA2000Types::ErrorCodesTransmitIntervalAcknowledgement::RequestOrCommandNotSupported:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::ErrorCodesCommandAcknowledgement Default<NMEA2000Types::ErrorCodesCommandAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesCommandAcknowledgement::HJErrorUnknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::ErrorCodesCommandAcknowledgement>()
    {
        return NMEA2000Types::ErrorCodesCommandAcknowledgementWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::ErrorCodesCommandAcknowledgement value )
    {
        switch ( value )
        {
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::NoErrorAckOK:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::InvalidField:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::CurrentlyUnavailable:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::OutOfRange:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::AccessDenied:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::RequestOrCommandNotSupported:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::ReadOrWriteNotSupported:
        case NMEA2000Types::ErrorCodesCommandAcknowledgement::HJErrorUnknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::GroupFunction Default<NMEA2000Types::GroupFunction>()
    {
        return NMEA2000Types::GroupFunction{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::GroupFunction>()
    {
        return NMEA2000Types::GroupFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::GroupFunction value )
    {
        switch ( value )
        {
        case NMEA2000Types::GroupFunction::RequestMessage:
        case NMEA2000Types::GroupFunction::CommandMessage:
        case NMEA2000Types::GroupFunction::AcknowledgeMessage:
        case NMEA2000Types::GroupFunction::ReadFields:
        case NMEA2000Types::GroupFunction::ReadFieldsReply:
        case NMEA2000Types::GroupFunction::WriteFields:
        case NMEA2000Types::GroupFunction::WriteFieldsReply:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::PrioritySet Default<NMEA2000Types::PrioritySet>()
    {
        return NMEA2000Types::PrioritySet::DoNotChangePriority;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::PrioritySet>()
    {
        return NMEA2000Types::PrioritySetWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::PrioritySet value )
    {
        switch ( value )
        {
        case NMEA2000Types::PrioritySet::DoNotChangePriority:
        case NMEA2000Types::PrioritySet::ReturnPriorityToDefault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::TypeOfSystem Default<NMEA2000Types::TypeOfSystem>()
    {
        return NMEA2000Types::TypeOfSystem{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::TypeOfSystem>()
    {
        return NMEA2000Types::TypeOfSystemWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::TypeOfSystem value )
    {
        switch ( value )
        {
        case NMEA2000Types::TypeOfSystem::GPS:
        case NMEA2000Types::TypeOfSystem::GLONASS:
        case NMEA2000Types::TypeOfSystem::GPSandGLONASS:
        case NMEA2000Types::TypeOfSystem::GPSandSBASWAAS:
        case NMEA2000Types::TypeOfSystem::GPSandSBASandGLONASS:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::GNSSIntegrity Default<NMEA2000Types::GNSSIntegrity>()
    {
        return NMEA2000Types::GNSSIntegrity{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::GNSSIntegrity>()
    {
        return NMEA2000Types::GNSSIntegrityWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::GNSSIntegrity value )
    {
        switch ( value )
        {
        case NMEA2000Types::GNSSIntegrity::NoIntegrityChecking:
        case NMEA2000Types::GNSSIntegrity::Safe:
        case NMEA2000Types::GNSSIntegrity::Caution:
        case NMEA2000Types::GNSSIntegrity::Unsafe:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::NMEACertificationLevel Default<NMEA2000Types::NMEACertificationLevel>()
    {
        return NMEA2000Types::NMEACertificationLevel::NotApplicable;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::NMEACertificationLevel>()
    {
        return NMEA2000Types::NMEACertificationLevelWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::NMEACertificationLevel value )
    {
        switch ( value )
        {
        case NMEA2000Types::NMEACertificationLevel::LevelA:
        case NMEA2000Types::NMEACertificationLevel::LevelB:
        case NMEA2000Types::NMEACertificationLevel::NotApplicable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::CANState Default<NMEA2000Types::CANState>()
    {
        return NMEA2000Types::CANState::NotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::CANState>()
    {
        return NMEA2000Types::CANStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::CANState value )
    {
        switch ( value )
        {
        case NMEA2000Types::CANState::ErrorActive:
        case NMEA2000Types::CANState::ErrorPassive:
        case NMEA2000Types::CANState::BusOff:
        case NMEA2000Types::CANState::NotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::DeviceStatus Default<NMEA2000Types::DeviceStatus>()
    {
        return NMEA2000Types::DeviceStatus::NotAvailable;
    }
    template<>
    constexpr inline uint32_t Width<NMEA2000Types::DeviceStatus>()
    {
        return NMEA2000Types::DeviceStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::DeviceStatus value )
    {
        switch ( value )
        {
        case NMEA2000Types::DeviceStatus::Operational:
        case NMEA2000Types::DeviceStatus::Fault:
        case NMEA2000Types::DeviceStatus::Reserved:
        case NMEA2000Types::DeviceStatus::NotAvailable:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::TransmittedPGNGroupFunctionCode Default<NMEA2000Types::TransmittedPGNGroupFunctionCode>()
    {
        return NMEA2000Types::TransmittedPGNGroupFunctionCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::TransmittedPGNGroupFunctionCode>()
    {
        return NMEA2000Types::TransmittedPGNGroupFunctionCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::TransmittedPGNGroupFunctionCode value )
    {
        switch ( value )
        {
        case NMEA2000Types::TransmittedPGNGroupFunctionCode::TransmitPGNListMessage:
        case NMEA2000Types::TransmittedPGNGroupFunctionCode::ReceivePGNListMessage:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::EngineDiscreteWarningStatus1FlagID Default<NMEA2000Types::EngineDiscreteWarningStatus1FlagID>()
    {
        return NMEA2000Types::EngineDiscreteWarningStatus1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::EngineDiscreteWarningStatus1FlagID>()
    {
        return NMEA2000Types::EngineDiscreteWarningStatus1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::EngineDiscreteWarningStatus1FlagID value )
    {
        switch ( value )
        {
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::CheckEngine:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::OverTemperature:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::LowOilPressure:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::LowOilLevel:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::LowFuelPressure:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::LowSystemVoltage:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::LowCoolantLevel:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::WaterFlow:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::WaterInFuel:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::ChargeIndicator:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::PreheatIndicator:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::HighBoostPressure:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::RevLimitExceeded:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::EGRSystem:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::ThrottlePositionSensor:
        case NMEA2000Types::EngineDiscreteWarningStatus1FlagID::EngineEmergencyStopMode:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA2000Types::EngineDiscreteWarningStatus2FlagID Default<NMEA2000Types::EngineDiscreteWarningStatus2FlagID>()
    {
        return NMEA2000Types::EngineDiscreteWarningStatus2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<NMEA2000Types::EngineDiscreteWarningStatus2FlagID>()
    {
        return NMEA2000Types::EngineDiscreteWarningStatus2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA2000Types::EngineDiscreteWarningStatus2FlagID value )
    {
        switch ( value )
        {
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::WarningLevel1:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::WarningLevel2:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::PowerReduction:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::MaintenanceNeeded:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::EngineCommError:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::SubOrSecondaryThrottle:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::NeutralStartProtect:
        case NMEA2000Types::EngineDiscreteWarningStatus2FlagID::EngineShuttingDown:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::NMEA2000Types
{
    // Structures


}
