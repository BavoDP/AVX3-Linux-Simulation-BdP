/// Manages the multiplexer that controls which node is physically connected to the outputs
/// Allows control to be requested, relinquished, and determined
///
/// This contains an empty Linux specific implementation of RequestMux().
///
/// Multiplexer logic table:
/// A  B  Switch
/// 0  0  Stay
/// 0  1  B
/// 1  0  A
/// 1  1  Stay
///
/// @file   LinuxMuxManager.cpp
/// @date   11/04/17
///

// Includes
#include "MuxManager.h"

// Defines

namespace AVX3
{
    // Partial Class Implementation
    void MuxManager::RequestMux()
    {
    }

} // namespace AVX3