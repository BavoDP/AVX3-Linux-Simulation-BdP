/// Protocol level IPCTypes formats definition, version 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cpp.tmpl -o ./Source/Generated/Types.cpp -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

// Includes

#include <string.h>
#include "IPCTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::IPCTypes {

    // Enums

    // The UART-specific type of the message. Allows line and modem control messages to be sent.
    const char* ToString(FrameType myFrameType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFrameType)
        {
        case FrameType::DataFrame:
            return "DataFrame";
        case FrameType::Break:
            return "Break";
        case FrameType::Idle:
            return "Idle";
        case FrameType::RTS:
            return "RTS";
        case FrameType::CTS:
            return "CTS";
        default:
            return nullptr;
        }
    }

    FrameType StringTo(const char* pinput, FrameType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "DataFrame" ) == 0)
           )
        {
            return FrameType::DataFrame;
        }
        if((strcmp(pinput, "Break" ) == 0)
           )
        {
            return FrameType::Break;
        }
        if((strcmp(pinput, "Idle" ) == 0)
           )
        {
            return FrameType::Idle;
        }
        if((strcmp(pinput, "RTS" ) == 0)
           )
        {
            return FrameType::RTS;
        }
        if((strcmp(pinput, "CTS" ) == 0)
           )
        {
            return FrameType::CTS;
        }
        return fallback;

    }


    // Other stuff



}
