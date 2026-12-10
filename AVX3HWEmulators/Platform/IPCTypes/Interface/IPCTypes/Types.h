/// Protocol level IPCTypes data-types definition, version 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/IPCTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::IPCTypes
{
    // Enums

    // The UART-specific type of the message. Allows line and modem control messages to be sent.
    enum class FrameType : uint8_t
    {
        // 0x0
        DataFrame = 0,
        Break,
        Idle,
        RTS,
        CTS,
    };

    const char* ToString(FrameType myFrameType, bool abbreviated = false);
    FrameType StringTo(const char* pinput, HamJet::Types::IPCTypes::FrameType fallback);
    static constexpr uint8_t FrameTypeWidth = 8;


    // Types

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline IPCTypes::FrameType Default<IPCTypes::FrameType>()
    {
        return IPCTypes::FrameType{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<IPCTypes::FrameType>()
    {
        return IPCTypes::FrameTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( IPCTypes::FrameType value )
    {
        switch ( value )
        {
        case IPCTypes::FrameType::DataFrame:
        case IPCTypes::FrameType::Break:
        case IPCTypes::FrameType::Idle:
        case IPCTypes::FrameType::RTS:
        case IPCTypes::FrameType::CTS:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::IPCTypes
{
    // Structures


}
