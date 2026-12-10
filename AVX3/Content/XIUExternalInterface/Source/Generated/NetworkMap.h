
/// The Network Stack for an XIUExternalInterface
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkMap.h.tmpl -o Source/Generated/NetworkMap.h Definitions/XIUExternalInterfaceNetworkStack.xml
///

#pragma once

// Includes
#include "HJNetworkComms/NetworkStack.h"


// Defines & Macros

namespace HamJet::Comms::Network
{
// Local data
enum class BusPortID : uint32_t
{
    MainAMicro,
    MainBMicro,
    NMEA2000,
};

enum class BusBridgeID : uint32_t
{
};

enum class NetworkPortID : uint32_t
{
    SystemNetwork0,
    SystemNetwork1,
    ExternalNetwork,
};

enum class FrameTunnelID : uint32_t
{
};

enum class RxQueueID : uint8_t
{
    Primary = 0,
};

}
// namespace HamJet::Comms::Network
