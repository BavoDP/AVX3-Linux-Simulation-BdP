/// Protocol level NMEA0183Types data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/NMEA0183Types/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::NMEA0183Types
{
    // Enums

    // Identifying who's talking.
    enum class TalkerID : uint8_t
    {
        // 0x0
        GPS = 0,
        Proprietary,
        ProprietaryVShip,
        ReceiverResponse,
        PropulsionMachineryIncludingRemoteControlSystem,
        SteeringGear,
        CWFHamiltonCoSpecific,
        GNSS,
        Gyro,
        TurnIndicator,
        Count,
        // 0xff
        Unknown = 255,
    };

    const char* ToString(TalkerID myTalkerID, bool abbreviated = false);
    TalkerID StringTo(const char* pinput, HamJet::Types::NMEA0183Types::TalkerID fallback);
    static constexpr uint8_t TalkerIDWidth = 8;

    // The Proprietary sub-sentence IDs for the PSAT Sentence
    enum class HemisphereProprietaryID : uint8_t
    {
        Unknown = 0,
        GBS,
        HPR,
        INTLT,
    };

    const char* ToString(HemisphereProprietaryID myHemisphereProprietaryID, bool abbreviated = false);
    HemisphereProprietaryID StringTo(const char* pinput, HamJet::Types::NMEA0183Types::HemisphereProprietaryID fallback);
    static constexpr uint8_t HemisphereProprietaryIDWidth = 2;

    // The Mode of the Heading measurement
    enum class HeadingMode : uint8_t
    {
        Unknown = 0,
        Gyro,
        GPS,
        Invalid,
    };

    const char* ToString(HeadingMode myHeadingMode, bool abbreviated = false);
    HeadingMode StringTo(const char* pinput, HamJet::Types::NMEA0183Types::HeadingMode fallback);
    static constexpr uint8_t HeadingModeWidth = 2;

    // System Type
    enum class SystemType : uint8_t
    {
        Unknown = 0,
        AVX,
    };

    const char* ToString(SystemType mySystemType, bool abbreviated = false);
    SystemType StringTo(const char* pinput, HamJet::Types::NMEA0183Types::SystemType fallback);
    static constexpr uint8_t SystemTypeWidth = 8;

    // NMEA0183 Standard Control Station Name.
    // Enum values are chosen to match the valid range for Control Station ID.
    enum class ControlStationName : uint8_t
    {
        // 0x0
        Bridge = 0,
        // 0x1
        PortWing,
        // 0x2
        StarboardWing,
        // 0x3
        EngineControlRoom,
        // 0x4
        EngineSide,
        // 0x5
        Wing,
        // 0x7
        None = 7,
    };

    const char* ToString(ControlStationName myControlStationName, bool abbreviated = false);
    ControlStationName StringTo(const char* pinput, HamJet::Types::NMEA0183Types::ControlStationName fallback);
    static constexpr uint8_t ControlStationNameWidth = 8;

    // Shaft Speed Source
    enum class ShaftSpeedSource : uint8_t
    {
        NotFitted = 0,
        Engine,
        JetShaft,
    };

    const char* ToString(ShaftSpeedSource myShaftSpeedSource, bool abbreviated = false);
    ShaftSpeedSource StringTo(const char* pinput, HamJet::Types::NMEA0183Types::ShaftSpeedSource fallback);
    static constexpr uint8_t ShaftSpeedSourceWidth = 8;

    // bool
    enum class TransducerSwitchState : uint8_t
    {
        // 0x0
        Normal = 0,
        // 0x1
        NotNormal,
        // 0x3
        Unknown = 3,
    };

    const char* ToString(TransducerSwitchState myTransducerSwitchState, bool abbreviated = false);
    TransducerSwitchState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::TransducerSwitchState fallback);
    static constexpr uint8_t TransducerSwitchStateWidth = 2;

    // General Switch State
    enum class SwitchState : uint8_t
    {
        // 0x0
        Off = 0,
        // 0x1
        On,
        // 0x3
        Unknown = 3,
    };

    const char* ToString(SwitchState mySwitchState, bool abbreviated = false);
    SwitchState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::SwitchState fallback);
    static constexpr uint8_t SwitchStateWidth = 2;

    // bool
    enum class ValidState : uint8_t
    {
        Unknown = 0,
        True,
        False,
    };

    const char* ToString(ValidState myValidState, bool abbreviated = false);
    ValidState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::ValidState fallback);
    static constexpr uint8_t ValidStateWidth = 8;

    // bool
    enum class RPMValidState : uint8_t
    {
        Unknown = 0,
        True,
        False,
    };

    const char* ToString(RPMValidState myRPMValidState, bool abbreviated = false);
    RPMValidState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::RPMValidState fallback);
    static constexpr uint8_t RPMValidStateWidth = 8;

    // bool
    enum class PercentageValidState : uint8_t
    {
        Unknown = 0,
        True,
        False,
    };

    const char* ToString(PercentageValidState myPercentageValidState, bool abbreviated = false);
    PercentageValidState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::PercentageValidState fallback);
    static constexpr uint8_t PercentageValidStateWidth = 8;

    // Cardinal Direction
    enum class CardinalDirection : uint8_t
    {
        Unknown = 0,
        North,
        South,
        East,
        West,
    };

    const char* ToString(CardinalDirection myCardinalDirection, bool abbreviated = false);
    CardinalDirection StringTo(const char* pinput, HamJet::Types::NMEA0183Types::CardinalDirection fallback);
    static constexpr uint8_t CardinalDirectionWidth = 8;

    // Satellite Mode
    enum class SatelliteMode : uint8_t
    {
        Unknown = 0,
        NotUsed,
        NoFix,
        Autonomous,
        Differential,
        Precise,
        RTK,
        FloatRTK,
        Estimated,
        ManualInput,
        Simulator,
    };

    const char* ToString(SatelliteMode mySatelliteMode, bool abbreviated = false);
    SatelliteMode StringTo(const char* pinput, HamJet::Types::NMEA0183Types::SatelliteMode fallback);
    static constexpr uint8_t SatelliteModeWidth = 8;

    // Navigational Status
    enum class NavigationalStatus : uint8_t
    {
        Unknown = 0,
        Safe,
        Caution,
        Unsafe,
        NotValidForNavigation,
    };

    const char* ToString(NavigationalStatus myNavigationalStatus, bool abbreviated = false);
    NavigationalStatus StringTo(const char* pinput, HamJet::Types::NMEA0183Types::NavigationalStatus fallback);
    static constexpr uint8_t NavigationalStatusWidth = 8;

    enum class GPSQuality : uint8_t
    {
        // 0x0
        NoGPS = 0,
        // 0x1
        GPSFix,
        // 0x2
        DGPSFix,
        // 0x3
        PreciseGPS,
        // 0x4
        RTKFixedInteger,
        // 0x5
        RTKFloat,
        // 0xe
        Error = 14,
        // 0xf
        Unknown,
    };

    const char* ToString(GPSQuality myGPSQuality, bool abbreviated = false);
    GPSQuality StringTo(const char* pinput, HamJet::Types::NMEA0183Types::GPSQuality fallback);
    static constexpr uint8_t GPSQualityWidth = 4;

    enum class GearboxState : uint8_t
    {
        // 0x1
        Drive = 1,
        // 0x2
        Neutral,
        // 0x4
        Backflush = 4,
        // 0x9
        DriveAuto = 9,
        // 0xa
        NeutralAuto,
        // 0xf
        Unknown = 15,
    };

    const char* ToString(GearboxState myGearboxState, bool abbreviated = false);
    GearboxState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::GearboxState fallback);
    static constexpr uint8_t GearboxStateWidth = 4;

    enum class GearboxRatio : uint8_t
    {
        // 0x1
        LowRatio = 1,
        // 0x2
        HighRatio,
        // 0xf
        Unknown = 15,
    };

    const char* ToString(GearboxRatio myGearboxRatio, bool abbreviated = false);
    GearboxRatio StringTo(const char* pinput, HamJet::Types::NMEA0183Types::GearboxRatio fallback);
    static constexpr uint8_t GearboxRatioWidth = 4;

    // JETfighter State of a single Propulsion-Line.
    enum class JETfighterState : uint8_t
    {
        // 0x0
        Inactive = 0,
        // 0x1
        Priming,
        // 0x2
        Active,
        // 0x3
        PumpStationMode,
        // 0xf
        Unknown = 15,
    };

    const char* ToString(JETfighterState myJETfighterState, bool abbreviated = false);
    JETfighterState StringTo(const char* pinput, HamJet::Types::NMEA0183Types::JETfighterState fallback);
    static constexpr uint8_t JETfighterStateWidth = 4;


    // Types

    // ****************JET ID******************

    class JetID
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
        static constexpr Values Maximum{ 6u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 6u };

        static constexpr auto Span = 6u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(JetID myJetID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr JetID FromConstant( T value )
        {
            return JetID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr JetID() : _value( JetID::Values::Invalid ) { }

        explicit JetID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr JetID(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case JetID::Invalid:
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

    // ****************FAULT FLAGS******************

    // This is a Type rather than an Enum as it is not an enumeration of FlagIDs,
    // but rather the result of the union of all present Fault Flag IDs ( 1 lsh 0 ) | ... | (1 lsh 32 ).
    // There are no special values defined as all combinations are Valid and InRange.
    // Note that this is uint32_t as a full-range uint64_t is not supported by all code-gens
    class FaultFlags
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
        static constexpr Values Maximum{ 4294967295u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967295u };

        static constexpr auto Span = 4294967295u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FaultFlags myFaultFlags);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FaultFlags FromConstant( T value )
        {
            return FaultFlags{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr FaultFlags() : _value( FromConstant( 0 ) ) { }

        explicit FaultFlags( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FaultFlags(BaseT value) : _value( value ) { }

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

    // ****************DEPRECATED NOTIFICATION ID******************

    // The Identity Number of a Notification. The actual ID definition is defined
    // in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types.
    class DEPRECATEDNotificationID
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Error = 0,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 255u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 255u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DEPRECATEDNotificationID myDEPRECATEDNotificationID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DEPRECATEDNotificationID FromConstant( T value )
        {
            return DEPRECATEDNotificationID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr DEPRECATEDNotificationID() : _value( DEPRECATEDNotificationID::Values::Error ) { }

        explicit DEPRECATEDNotificationID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DEPRECATEDNotificationID(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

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

    // ****************NOTIFICATION ID******************

    // The Identity Number of a Notification. The actual ID definition is defined
    // in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types.
    class NotificationID
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x0
            Error = 0,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 999u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 999u };

        static constexpr auto Span = 998u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(NotificationID myNotificationID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr NotificationID FromConstant( T value )
        {
            return NotificationID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr NotificationID() : _value( NotificationID::Values::Error ) { }

        explicit NotificationID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr NotificationID(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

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

    // ****************UNIT TYPE******************

    // Associates a Unit Type name with an ID for the AVX3 Product Family.
    class UnitType
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: An invalid value
            Error = 0,
            // 0xff: Probably unprogrammed Flash
            Unknown = 255,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(UnitType myUnitType);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr UnitType FromConstant( T value )
        {
            return UnitType{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr UnitType() : _value( UnitType::Values::Error ) { }

        explicit UnitType( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr UnitType(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case UnitType::Unknown:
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

    // ****************RPM, BIPOLAR******************

    // Revolutions Per Minute from 0 to 8100 with single resolution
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

        constexpr PercentageUnipolar(BaseT value) : _value( value ) { }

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

    // ****************CONTROL STATION ID******************

    // Control Station Identifier within the Vessel (maximum of 6 Control Stations per Vessel)
    class ControlStationID
    {
    public:
        static constexpr uint8_t Width = 4;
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

        static const char* ToString(ControlStationID myControlStationID);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ControlStationID FromConstant( T value )
        {
            return ControlStationID{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: None
        constexpr ControlStationID() : _value( ControlStationID::Values::None ) { }

        explicit ControlStationID( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ControlStationID(BaseT value) : _value( value ) { }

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

    // ****************ANGLE DEGREES, BIPOLAR, HIGH, LONGISH******************

    // Angle from -360.0 to 360.0 degrees with 0.01 degree resolution
    class AngleDegreesBipolarHighLongish
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ -36000 };
        static constexpr Values Maximum{ 36000 };
        static constexpr Values NominalMinimum{ -36000 };
        static constexpr Values NominalMaximum{ 36000 };

        static constexpr auto Span = 72000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolarHighLongish myAngleDegreesBipolarHighLongish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolarHighLongish FromConstant( T value )
        {
            return AngleDegreesBipolarHighLongish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolarHighLongish() : _value( AngleDegreesBipolarHighLongish::Values::Error ) { }

        explicit AngleDegreesBipolarHighLongish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolarHighLongish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolarHighLongish::NotFitted:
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

    // ****************ANGLE DEGREES, BIPOLAR, SUPER HIGH, LONGISH******************

    // Angle from -40000.0 to 40000.0 degrees with 0.1 degree resolution
    class AngleDegreesBipolarSuperHighLongish
    {
    public:
        static constexpr uint8_t Width = 20;
        static constexpr auto& UnitsASCII = " deg";
        static constexpr auto& Units = u8"\u00B0";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0x7ffff
            NotFitted = 524287,
            // 0x7fffe
            Error = 524286,
        };

        static constexpr Values Minimum{ -400000 };
        static constexpr Values Maximum{ 400000 };
        static constexpr Values NominalMinimum{ -400000 };
        static constexpr Values NominalMaximum{ 400000 };

        static constexpr auto Span = 800000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(AngleDegreesBipolarSuperHighLongish myAngleDegreesBipolarSuperHighLongish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AngleDegreesBipolarSuperHighLongish FromConstant( T value )
        {
            return AngleDegreesBipolarSuperHighLongish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr AngleDegreesBipolarSuperHighLongish() : _value( AngleDegreesBipolarSuperHighLongish::Values::Error ) { }

        explicit AngleDegreesBipolarSuperHighLongish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AngleDegreesBipolarSuperHighLongish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AngleDegreesBipolarSuperHighLongish::NotFitted:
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

    // ****************VELOCITY, BIPOLAR******************

    // Velocity from -65.50 m/s to 65.50 m/s with 0.002 m/s resolution.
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

        constexpr ValidatedUInt16(BaseT value) : _value( value ) { }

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
            Error = 268435455,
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

        // Well defined default: Error
        constexpr GUID28() : _value( GUID28::Values::Error ) { }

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
            Error = 0,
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

        // Well defined default: Error
        constexpr Key32() : _value( Key32::Values::Error ) { }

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
            Error = 15,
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

        // Well defined default: Error
        constexpr NodeNumber() : _value( NodeNumber::Values::Error ) { }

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

    // ****************SPEED, KNOTS******************

    // Speed from 0 to 655 knots with 0.01 knot resolution
    class SpeedKnots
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
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SpeedKnots mySpeedKnots);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SpeedKnots FromConstant( T value )
        {
            return SpeedKnots{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SpeedKnots() : _value( SpeedKnots::Values::Error ) { }

        explicit SpeedKnots( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SpeedKnots(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SpeedKnots::NotFitted:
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

    // ****************SPEED******************

    // Speed from 0 to 655 meters per second with 0.01 m/s resolution
    class Speed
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
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Speed mySpeed);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Speed FromConstant( T value )
        {
            return Speed{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Speed() : _value( Speed::Values::Error ) { }

        explicit Speed( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Speed(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Speed::NotFitted:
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

    // ****************SPEED, KPH******************

    // Speed from 0 to 655 km per hour with 0.01 km/hr resolution
    class SpeedKPH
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
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(SpeedKPH mySpeedKPH);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SpeedKPH FromConstant( T value )
        {
            return SpeedKPH{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr SpeedKPH() : _value( SpeedKPH::Values::Error ) { }

        explicit SpeedKPH( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr SpeedKPH(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case SpeedKPH::NotFitted:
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
    constexpr inline NMEA0183Types::TalkerID Default<NMEA0183Types::TalkerID>()
    {
        return NMEA0183Types::TalkerID::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::TalkerID>()
    {
        return NMEA0183Types::TalkerIDWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::TalkerID value )
    {
        switch ( value )
        {
        case NMEA0183Types::TalkerID::GPS:
        case NMEA0183Types::TalkerID::Proprietary:
        case NMEA0183Types::TalkerID::ProprietaryVShip:
        case NMEA0183Types::TalkerID::ReceiverResponse:
        case NMEA0183Types::TalkerID::PropulsionMachineryIncludingRemoteControlSystem:
        case NMEA0183Types::TalkerID::SteeringGear:
        case NMEA0183Types::TalkerID::CWFHamiltonCoSpecific:
        case NMEA0183Types::TalkerID::GNSS:
        case NMEA0183Types::TalkerID::Gyro:
        case NMEA0183Types::TalkerID::TurnIndicator:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::HemisphereProprietaryID Default<NMEA0183Types::HemisphereProprietaryID>()
    {
        return NMEA0183Types::HemisphereProprietaryID::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::HemisphereProprietaryID>()
    {
        return NMEA0183Types::HemisphereProprietaryIDWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::HemisphereProprietaryID value )
    {
        switch ( value )
        {
        case NMEA0183Types::HemisphereProprietaryID::GBS:
        case NMEA0183Types::HemisphereProprietaryID::HPR:
        case NMEA0183Types::HemisphereProprietaryID::INTLT:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::HeadingMode Default<NMEA0183Types::HeadingMode>()
    {
        return NMEA0183Types::HeadingMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::HeadingMode>()
    {
        return NMEA0183Types::HeadingModeWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::HeadingMode value )
    {
        switch ( value )
        {
        case NMEA0183Types::HeadingMode::Unknown:
        case NMEA0183Types::HeadingMode::Gyro:
        case NMEA0183Types::HeadingMode::GPS:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::SystemType Default<NMEA0183Types::SystemType>()
    {
        return NMEA0183Types::SystemType::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::SystemType>()
    {
        return NMEA0183Types::SystemTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::SystemType value )
    {
        switch ( value )
        {
        case NMEA0183Types::SystemType::AVX:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::ControlStationName Default<NMEA0183Types::ControlStationName>()
    {
        return NMEA0183Types::ControlStationName::None;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::ControlStationName>()
    {
        return NMEA0183Types::ControlStationNameWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::ControlStationName value )
    {
        switch ( value )
        {
        case NMEA0183Types::ControlStationName::Bridge:
        case NMEA0183Types::ControlStationName::PortWing:
        case NMEA0183Types::ControlStationName::StarboardWing:
        case NMEA0183Types::ControlStationName::EngineControlRoom:
        case NMEA0183Types::ControlStationName::EngineSide:
        case NMEA0183Types::ControlStationName::Wing:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::ShaftSpeedSource Default<NMEA0183Types::ShaftSpeedSource>()
    {
        return NMEA0183Types::ShaftSpeedSource::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::ShaftSpeedSource>()
    {
        return NMEA0183Types::ShaftSpeedSourceWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::ShaftSpeedSource value )
    {
        switch ( value )
        {
        case NMEA0183Types::ShaftSpeedSource::Engine:
        case NMEA0183Types::ShaftSpeedSource::JetShaft:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::TransducerSwitchState Default<NMEA0183Types::TransducerSwitchState>()
    {
        return NMEA0183Types::TransducerSwitchState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::TransducerSwitchState>()
    {
        return NMEA0183Types::TransducerSwitchStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::TransducerSwitchState value )
    {
        switch ( value )
        {
        case NMEA0183Types::TransducerSwitchState::Normal:
        case NMEA0183Types::TransducerSwitchState::NotNormal:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::SwitchState Default<NMEA0183Types::SwitchState>()
    {
        return NMEA0183Types::SwitchState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::SwitchState>()
    {
        return NMEA0183Types::SwitchStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::SwitchState value )
    {
        switch ( value )
        {
        case NMEA0183Types::SwitchState::Off:
        case NMEA0183Types::SwitchState::On:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::ValidState Default<NMEA0183Types::ValidState>()
    {
        return NMEA0183Types::ValidState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::ValidState>()
    {
        return NMEA0183Types::ValidStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::ValidState value )
    {
        switch ( value )
        {
        case NMEA0183Types::ValidState::True:
        case NMEA0183Types::ValidState::False:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::RPMValidState Default<NMEA0183Types::RPMValidState>()
    {
        return NMEA0183Types::RPMValidState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::RPMValidState>()
    {
        return NMEA0183Types::RPMValidStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::RPMValidState value )
    {
        switch ( value )
        {
        case NMEA0183Types::RPMValidState::True:
        case NMEA0183Types::RPMValidState::False:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::PercentageValidState Default<NMEA0183Types::PercentageValidState>()
    {
        return NMEA0183Types::PercentageValidState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::PercentageValidState>()
    {
        return NMEA0183Types::PercentageValidStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::PercentageValidState value )
    {
        switch ( value )
        {
        case NMEA0183Types::PercentageValidState::True:
        case NMEA0183Types::PercentageValidState::False:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::CardinalDirection Default<NMEA0183Types::CardinalDirection>()
    {
        return NMEA0183Types::CardinalDirection::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::CardinalDirection>()
    {
        return NMEA0183Types::CardinalDirectionWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::CardinalDirection value )
    {
        switch ( value )
        {
        case NMEA0183Types::CardinalDirection::North:
        case NMEA0183Types::CardinalDirection::South:
        case NMEA0183Types::CardinalDirection::East:
        case NMEA0183Types::CardinalDirection::West:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::SatelliteMode Default<NMEA0183Types::SatelliteMode>()
    {
        return NMEA0183Types::SatelliteMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::SatelliteMode>()
    {
        return NMEA0183Types::SatelliteModeWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::SatelliteMode value )
    {
        switch ( value )
        {
        case NMEA0183Types::SatelliteMode::NotUsed:
        case NMEA0183Types::SatelliteMode::NoFix:
        case NMEA0183Types::SatelliteMode::Autonomous:
        case NMEA0183Types::SatelliteMode::Differential:
        case NMEA0183Types::SatelliteMode::Precise:
        case NMEA0183Types::SatelliteMode::RTK:
        case NMEA0183Types::SatelliteMode::FloatRTK:
        case NMEA0183Types::SatelliteMode::Estimated:
        case NMEA0183Types::SatelliteMode::ManualInput:
        case NMEA0183Types::SatelliteMode::Simulator:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::NavigationalStatus Default<NMEA0183Types::NavigationalStatus>()
    {
        return NMEA0183Types::NavigationalStatus::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::NavigationalStatus>()
    {
        return NMEA0183Types::NavigationalStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::NavigationalStatus value )
    {
        switch ( value )
        {
        case NMEA0183Types::NavigationalStatus::Safe:
        case NMEA0183Types::NavigationalStatus::Caution:
        case NMEA0183Types::NavigationalStatus::Unsafe:
        case NMEA0183Types::NavigationalStatus::NotValidForNavigation:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::GPSQuality Default<NMEA0183Types::GPSQuality>()
    {
        return NMEA0183Types::GPSQuality::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::GPSQuality>()
    {
        return NMEA0183Types::GPSQualityWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::GPSQuality value )
    {
        switch ( value )
        {
        case NMEA0183Types::GPSQuality::NoGPS:
        case NMEA0183Types::GPSQuality::GPSFix:
        case NMEA0183Types::GPSQuality::DGPSFix:
        case NMEA0183Types::GPSQuality::PreciseGPS:
        case NMEA0183Types::GPSQuality::RTKFixedInteger:
        case NMEA0183Types::GPSQuality::RTKFloat:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::GearboxState Default<NMEA0183Types::GearboxState>()
    {
        return NMEA0183Types::GearboxState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::GearboxState>()
    {
        return NMEA0183Types::GearboxStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::GearboxState value )
    {
        switch ( value )
        {
        case NMEA0183Types::GearboxState::Drive:
        case NMEA0183Types::GearboxState::Neutral:
        case NMEA0183Types::GearboxState::Backflush:
        case NMEA0183Types::GearboxState::DriveAuto:
        case NMEA0183Types::GearboxState::NeutralAuto:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::GearboxRatio Default<NMEA0183Types::GearboxRatio>()
    {
        return NMEA0183Types::GearboxRatio::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::GearboxRatio>()
    {
        return NMEA0183Types::GearboxRatioWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::GearboxRatio value )
    {
        switch ( value )
        {
        case NMEA0183Types::GearboxRatio::LowRatio:
        case NMEA0183Types::GearboxRatio::HighRatio:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline NMEA0183Types::JETfighterState Default<NMEA0183Types::JETfighterState>()
    {
        return NMEA0183Types::JETfighterState::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<NMEA0183Types::JETfighterState>()
    {
        return NMEA0183Types::JETfighterStateWidth;
    }

    template<>
    constexpr inline bool IsValid( NMEA0183Types::JETfighterState value )
    {
        switch ( value )
        {
        case NMEA0183Types::JETfighterState::Inactive:
        case NMEA0183Types::JETfighterState::Priming:
        case NMEA0183Types::JETfighterState::Active:
        case NMEA0183Types::JETfighterState::PumpStationMode:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::NMEA0183Types
{
    // Structures

    //*****************FAULT FLAGS, LONG******************

    struct FaultFlagsLong
    {
        FaultFlagsLong() = default;


        constexpr FaultFlagsLong( HamJet::Types::NMEA0183Types::FaultFlags initialFirst32Flags,
                                  HamJet::Types::NMEA0183Types::FaultFlags initialSecond32Flags,
                                  HamJet::Types::NMEA0183Types::FaultFlags initialFirst32ExtendedFlags,
                                  HamJet::Types::NMEA0183Types::FaultFlags initialSecond32ExtendedFlags ) :
            First32Flags( initialFirst32Flags ),
            Second32Flags( initialSecond32Flags ),
            First32ExtendedFlags( initialFirst32ExtendedFlags ),
            Second32ExtendedFlags( initialSecond32ExtendedFlags )
        {}

        explicit FaultFlagsLong( HamJet::Data::Utilities::Unpacker& unpacker ) :
            First32Flags( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::FaultFlags>( unpacker ) ),
            Second32Flags( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::FaultFlags>( unpacker ) ),
            First32ExtendedFlags( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::FaultFlags>( unpacker ) ),
            Second32ExtendedFlags( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::FaultFlags>( unpacker ) )
        {}

        HamJet::Types::NMEA0183Types::FaultFlags First32Flags = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlags>();
        HamJet::Types::NMEA0183Types::FaultFlags Second32Flags = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlags>();
        HamJet::Types::NMEA0183Types::FaultFlags First32ExtendedFlags = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlags>();
        HamJet::Types::NMEA0183Types::FaultFlags Second32ExtendedFlags = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlags>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::NMEA0183Types::FaultFlags>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::FaultFlags>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::FaultFlags>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::FaultFlags>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( First32Flags ) &&
                   HamJet::Types::IsValid( Second32Flags ) &&
                   HamJet::Types::IsValid( First32ExtendedFlags ) &&
                   HamJet::Types::IsValid( Second32ExtendedFlags );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( First32Flags ) &&
                   HamJet::Types::IsInRange( Second32Flags ) &&
                   HamJet::Types::IsInRange( First32ExtendedFlags ) &&
                   HamJet::Types::IsInRange( Second32ExtendedFlags );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( First32Flags, packer );
            HamJet::Types::PackInto( Second32Flags, packer );
            HamJet::Types::PackInto( First32ExtendedFlags, packer );
            HamJet::Types::PackInto( Second32ExtendedFlags, packer );
        }

    };

    bool operator==(const FaultFlagsLong& a, const FaultFlagsLong& b);
    bool operator!=(const FaultFlagsLong& a, const FaultFlagsLong& b);

    //*****************TIME IN DAY******************

    struct TimeInDay
    {
        TimeInDay() = default;


        constexpr TimeInDay( HamJet::Types::NMEA0183Types::ValidatedUInt8 initialHour,
                             HamJet::Types::NMEA0183Types::ValidatedUInt8 initialMinute,
                             HamJet::Types::NMEA0183Types::ValidatedUInt8 initialSecond,
                             HamJet::Types::NMEA0183Types::CentiSeconds initialCentiSeconds ) :
            Hour( initialHour ),
            Minute( initialMinute ),
            Second( initialSecond ),
            CentiSeconds( initialCentiSeconds )
        {}

        explicit TimeInDay( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Hour( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt8>( unpacker ) ),
            Minute( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt8>( unpacker ) ),
            Second( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt8>( unpacker ) ),
            CentiSeconds( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::CentiSeconds>( unpacker ) )
        {}

        HamJet::Types::NMEA0183Types::ValidatedUInt8 Hour = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
        HamJet::Types::NMEA0183Types::ValidatedUInt8 Minute = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
        HamJet::Types::NMEA0183Types::ValidatedUInt8 Second = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
        HamJet::Types::NMEA0183Types::CentiSeconds CentiSeconds = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CentiSeconds>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt8>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt8>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt8>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::CentiSeconds>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Hour ) &&
                   HamJet::Types::IsValid( Minute ) &&
                   HamJet::Types::IsValid( Second ) &&
                   HamJet::Types::IsValid( CentiSeconds );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Hour ) &&
                   HamJet::Types::IsInRange( Minute ) &&
                   HamJet::Types::IsInRange( Second ) &&
                   HamJet::Types::IsInRange( CentiSeconds );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Hour, packer );
            HamJet::Types::PackInto( Minute, packer );
            HamJet::Types::PackInto( Second, packer );
            HamJet::Types::PackInto( CentiSeconds, packer );
        }

    };

    bool operator==(const TimeInDay& a, const TimeInDay& b);
    bool operator!=(const TimeInDay& a, const TimeInDay& b);

    //*****************SATELLITES MODE INDICATOR******************

    struct SatellitesModeIndicator
    {
        SatellitesModeIndicator() = default;


        constexpr SatellitesModeIndicator( HamJet::Types::NMEA0183Types::SatelliteMode initialGPS,
                                           HamJet::Types::NMEA0183Types::SatelliteMode initialGLONASS,
                                           HamJet::Types::NMEA0183Types::SatelliteMode initialOther ) :
            GPS( initialGPS ),
            GLONASS( initialGLONASS ),
            Other( initialOther )
        {}

        explicit SatellitesModeIndicator( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GPS( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::SatelliteMode>( unpacker ) ),
            GLONASS( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::SatelliteMode>( unpacker ) ),
            Other( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::SatelliteMode>( unpacker ) )
        {}

        HamJet::Types::NMEA0183Types::SatelliteMode GPS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SatelliteMode>();
        HamJet::Types::NMEA0183Types::SatelliteMode GLONASS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SatelliteMode>();
        HamJet::Types::NMEA0183Types::SatelliteMode Other = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SatelliteMode>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::NMEA0183Types::SatelliteMode>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::SatelliteMode>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::SatelliteMode>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GPS ) &&
                   HamJet::Types::IsValid( GLONASS ) &&
                   HamJet::Types::IsValid( Other );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GPS ) &&
                   HamJet::Types::IsInRange( GLONASS ) &&
                   HamJet::Types::IsInRange( Other );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GPS, packer );
            HamJet::Types::PackInto( GLONASS, packer );
            HamJet::Types::PackInto( Other, packer );
        }

    };

    bool operator==(const SatellitesModeIndicator& a, const SatellitesModeIndicator& b);
    bool operator!=(const SatellitesModeIndicator& a, const SatellitesModeIndicator& b);

    //*****************DATE******************

    struct Date
    {
        Date() = default;


        constexpr Date( HamJet::Types::NMEA0183Types::ValidatedUInt8 initialDay,
                        HamJet::Types::NMEA0183Types::ValidatedUInt8 initialMonth,
                        HamJet::Types::NMEA0183Types::ValidatedUInt16 initialYear ) :
            Day( initialDay ),
            Month( initialMonth ),
            Year( initialYear )
        {}

        explicit Date( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Day( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt8>( unpacker ) ),
            Month( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt8>( unpacker ) ),
            Year( HamJet::Types::UnpackFrom<HamJet::Types::NMEA0183Types::ValidatedUInt16>( unpacker ) )
        {}

        HamJet::Types::NMEA0183Types::ValidatedUInt8 Day = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
        HamJet::Types::NMEA0183Types::ValidatedUInt8 Month = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
        HamJet::Types::NMEA0183Types::ValidatedUInt16 Year = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt16>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt8>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt8>() +
                                          HamJet::Types::Width<HamJet::Types::NMEA0183Types::ValidatedUInt16>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Day ) &&
                   HamJet::Types::IsValid( Month ) &&
                   HamJet::Types::IsValid( Year );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Day ) &&
                   HamJet::Types::IsInRange( Month ) &&
                   HamJet::Types::IsInRange( Year );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Day, packer );
            HamJet::Types::PackInto( Month, packer );
            HamJet::Types::PackInto( Year, packer );
        }

    };

    bool operator==(const Date& a, const Date& b);
    bool operator!=(const Date& a, const Date& b);


}
