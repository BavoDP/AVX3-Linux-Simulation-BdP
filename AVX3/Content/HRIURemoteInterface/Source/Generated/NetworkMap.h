
/// The Network Stack for an HRIURemoteInterface
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkMap.h.tmpl -o Source/Generated/NetworkMap.h Definitions/HRIURemoteInterfaceNetworkStack.xml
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
    Cross,
    HandheldRemote,
};

enum class BusBridgeID : uint32_t
{
};

enum class NetworkPortID : uint32_t
{
    SystemNetwork,
    HandheldRemoteNetwork,
};

enum class FrameTunnelID : uint32_t
{
    SystemNetwork,
    HandheldRemoteNetwork,
};

enum class RxQueueID : uint8_t
{
    Primary = 0,
};

}
// namespace HamJet::Comms::Network
