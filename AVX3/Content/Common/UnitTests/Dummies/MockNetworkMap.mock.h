/// A mock Network Map for Common Unit Tests.

#pragma once

// Includes
#include "HJNetworkComms/NetworkStack.h"

// Defines & Macros

namespace HamJet {
namespace Comms {
namespace Network
{
    enum class NetworkPortID : uint32_t
    {
        MockNetwork0,
        MockNetwork1,
    };
}
}
}