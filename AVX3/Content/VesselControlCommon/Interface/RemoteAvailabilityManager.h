/// Manages the availability indication for all remote control sets
///

#pragma once

// Includes


// Types
namespace AVX3::RemoteAvailabilityManager
{
    /// Send a RemoteAvailabilityIndication message.
    /// Will only send at the rate limit or on change.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    void SendRemoteAvailabilityIndication();

}
