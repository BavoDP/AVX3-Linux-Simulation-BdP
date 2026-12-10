
/// The Network Stack for a PCUPropulsionLine
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkMap.h.tmpl -o Source/Generated/NetworkMap.h Definitions/PCUPropulsionLineNetworkStack.xml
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
    SystemRing,
    PropulsionLine,
    BackupMicro,
    LocalMicro,
    PeerMicroTunnel0,
    PeerMicroTunnel1,
};

enum class BusBridgeID : uint32_t
{
    System0,
};

enum class NetworkPortID : uint32_t
{
    SystemNetwork0,
    SystemNetwork1,
};

enum class FrameTunnelID : uint32_t
{
};

enum class RxQueueID : uint8_t
{
    Primary = 0,
    Backup,
    Local,
};

static const uint_fast8_t LoopbackPortCapacity = 10;

}
// namespace HamJet::Comms::Network
