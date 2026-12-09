/// Protocol level TransfluidTypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/TransfluidTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::TransfluidTypes
{
    // Enums

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect Parameter Number) in SAE-J1939.
    // Specific to Transfluid Hybrid Systems BUT MUST NOT OVERLAP with AVX3 or HJ or anything else used with Transfluid System Support.
    enum class DiagnosticCode : uint16_t
    {
        // 0x0
        None = 0,
        // 0xb100
        CommandStationIsEnabled = 45312,
        CommandStationIsRequestingCommand,
        CommandStationIsInCommand,
        CommandStationIsInThrottleWarmUp,
        GearboxDemand,
        ThrottleDemand,
        DriveMode,
        IsDemandingBoostMode,
        ToggleGenerationMode,
        ActivateDieselMode,
        ActivateElectricMode,
        DieselModeAvailable,
        ElectricModeAvailable,
        BoostModeAvailable,
        GenerationModeAvailable,
        RPMOutput,
        ThrottleAttenuation,
        // 0xffff
        Invalid = 65535,
    };

    const char* ToString(DiagnosticCode myDiagnosticCode, bool abbreviated = false);
    DiagnosticCode StringTo(const char* pinput, HamJet::Types::TransfluidTypes::DiagnosticCode fallback);
    static constexpr uint8_t DiagnosticCodeWidth = 16;

    // CANopen Node ID as used in Transfluid Lever-controlled Hybrid System.
    // NOTE that this is a pretty loose usage of Node ID - treat with a healthy suspicion. As such we don't actually use it in the Protocol,
    // this is only here for reference really.
    enum class NodeID : uint8_t
    {
        // 0x0
        Broadcast = 0,
        // 0x1
        TransfluidStation,
        // 0x2
        HJStation,
        // 0x3
        PortThrottleAttenuation,
        // 0x4
        StarboardThrottleAttenuation,
        // 0x7
        PortControlFeedback = 7,
        // 0x8
        StarboardControlFeedback,
    };

    const char* ToString(NodeID myNodeID, bool abbreviated = false);
    NodeID StringTo(const char* pinput, HamJet::Types::TransfluidTypes::NodeID fallback);
    static constexpr uint8_t NodeIDWidth = 7;

    enum class GearState : uint8_t
    {
        // 0x0
        Neutral = 0,
        // 0xff
        Forward = 255,
    };

    const char* ToString(GearState myGearState, bool abbreviated = false);
    GearState StringTo(const char* pinput, HamJet::Types::TransfluidTypes::GearState fallback);
    static constexpr uint8_t GearStateWidth = 8;

    enum class HeartbeatStatus : uint8_t
    {
        // 0x0
        Bootup = 0,
        // 0x4
        Stopped = 4,
        // 0x5
        Operational,
        // 0x7f
        Preoperational = 127,
    };

    const char* ToString(HeartbeatStatus myHeartbeatStatus, bool abbreviated = false);
    HeartbeatStatus StringTo(const char* pinput, HamJet::Types::TransfluidTypes::HeartbeatStatus fallback);
    static constexpr uint8_t HeartbeatStatusWidth = 8;

    enum class DriveMode : uint8_t
    {
        NoControl = 0,
        DieselMode,
        ElectricMode,
        BoostMode,
        GenerationMode,
        TransitionMode,
    };

    const char* ToString(DriveMode myDriveMode, bool abbreviated = false);
    DriveMode StringTo(const char* pinput, HamJet::Types::TransfluidTypes::DriveMode fallback);
    static constexpr uint8_t DriveModeWidth = 8;


    // Types

    // ****************PERCENT******************

    class Percent
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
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

        static const char* ToString(Percent myPercent);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Percent FromConstant( T value )
        {
            return Percent{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  %
        constexpr Percent() : _value( FromConstant( 0 ) ) { }

        explicit Percent( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Percent(BaseT value) : _value( value ) { }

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

    class RPM
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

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

        static const char* ToString(RPM myRPM);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPM FromConstant( T value )
        {
            return RPM{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  RPM
        constexpr RPM() : _value( FromConstant( 0 ) ) { }

        explicit RPM( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPM(BaseT value) : _value( value ) { }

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

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline TransfluidTypes::DiagnosticCode Default<TransfluidTypes::DiagnosticCode>()
    {
        return TransfluidTypes::DiagnosticCode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<TransfluidTypes::DiagnosticCode>()
    {
        return TransfluidTypes::DiagnosticCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( TransfluidTypes::DiagnosticCode value )
    {
        switch ( value )
        {
        case TransfluidTypes::DiagnosticCode::None:
        case TransfluidTypes::DiagnosticCode::CommandStationIsEnabled:
        case TransfluidTypes::DiagnosticCode::CommandStationIsRequestingCommand:
        case TransfluidTypes::DiagnosticCode::CommandStationIsInCommand:
        case TransfluidTypes::DiagnosticCode::CommandStationIsInThrottleWarmUp:
        case TransfluidTypes::DiagnosticCode::GearboxDemand:
        case TransfluidTypes::DiagnosticCode::ThrottleDemand:
        case TransfluidTypes::DiagnosticCode::DriveMode:
        case TransfluidTypes::DiagnosticCode::IsDemandingBoostMode:
        case TransfluidTypes::DiagnosticCode::ToggleGenerationMode:
        case TransfluidTypes::DiagnosticCode::ActivateDieselMode:
        case TransfluidTypes::DiagnosticCode::ActivateElectricMode:
        case TransfluidTypes::DiagnosticCode::DieselModeAvailable:
        case TransfluidTypes::DiagnosticCode::ElectricModeAvailable:
        case TransfluidTypes::DiagnosticCode::BoostModeAvailable:
        case TransfluidTypes::DiagnosticCode::GenerationModeAvailable:
        case TransfluidTypes::DiagnosticCode::RPMOutput:
        case TransfluidTypes::DiagnosticCode::ThrottleAttenuation:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline TransfluidTypes::NodeID Default<TransfluidTypes::NodeID>()
    {
        return TransfluidTypes::NodeID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<TransfluidTypes::NodeID>()
    {
        return TransfluidTypes::NodeIDWidth;
    }

    template<>
    constexpr inline bool IsValid( TransfluidTypes::NodeID value )
    {
        switch ( value )
        {
        case TransfluidTypes::NodeID::Broadcast:
        case TransfluidTypes::NodeID::TransfluidStation:
        case TransfluidTypes::NodeID::HJStation:
        case TransfluidTypes::NodeID::PortThrottleAttenuation:
        case TransfluidTypes::NodeID::StarboardThrottleAttenuation:
        case TransfluidTypes::NodeID::PortControlFeedback:
        case TransfluidTypes::NodeID::StarboardControlFeedback:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline TransfluidTypes::GearState Default<TransfluidTypes::GearState>()
    {
        return TransfluidTypes::GearState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<TransfluidTypes::GearState>()
    {
        return TransfluidTypes::GearStateWidth;
    }

    template<>
    constexpr inline bool IsValid( TransfluidTypes::GearState value )
    {
        switch ( value )
        {
        case TransfluidTypes::GearState::Neutral:
        case TransfluidTypes::GearState::Forward:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline TransfluidTypes::HeartbeatStatus Default<TransfluidTypes::HeartbeatStatus>()
    {
        return TransfluidTypes::HeartbeatStatus::Bootup;
    }
    template<>
    constexpr inline uint32_t Width<TransfluidTypes::HeartbeatStatus>()
    {
        return TransfluidTypes::HeartbeatStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( TransfluidTypes::HeartbeatStatus value )
    {
        switch ( value )
        {
        case TransfluidTypes::HeartbeatStatus::Bootup:
        case TransfluidTypes::HeartbeatStatus::Stopped:
        case TransfluidTypes::HeartbeatStatus::Operational:
        case TransfluidTypes::HeartbeatStatus::Preoperational:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline TransfluidTypes::DriveMode Default<TransfluidTypes::DriveMode>()
    {
        return TransfluidTypes::DriveMode::NoControl;
    }
    template<>
    constexpr inline uint32_t Width<TransfluidTypes::DriveMode>()
    {
        return TransfluidTypes::DriveModeWidth;
    }

    template<>
    constexpr inline bool IsValid( TransfluidTypes::DriveMode value )
    {
        switch ( value )
        {
        case TransfluidTypes::DriveMode::NoControl:
        case TransfluidTypes::DriveMode::DieselMode:
        case TransfluidTypes::DriveMode::ElectricMode:
        case TransfluidTypes::DriveMode::BoostMode:
        case TransfluidTypes::DriveMode::GenerationMode:
        case TransfluidTypes::DriveMode::TransitionMode:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::TransfluidTypes
{
    // Structures


}
