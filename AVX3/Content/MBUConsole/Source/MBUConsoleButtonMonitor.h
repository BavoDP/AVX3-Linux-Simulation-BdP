/// Sends MBUConsole button inputs as Remote Button Inputs
///

#pragma once

#include "AVX3Types/Types.h"
#include "RateLimitedSender.h"

#include "InputButton.h"

namespace AVX3 {

class MBUConsoleButtonMonitor
{

public:
    /// Initialise the buttons for this node
    ///
    static void Init( ButtonVector& buttons );

    /// Poll the state to see if anything has changed
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

private:
    // Private constructor as this is a static class
    MBUConsoleButtonMonitor() = default;
    ~MBUConsoleButtonMonitor() = default;

    /// Send the state of the MBUConsole buttons in a RemoteButtonInput message
    ///
    static void SendRemoteButtons();

    static ButtonVector* _pbuttons;

    static RateLimitedSender _remoteButtonSender;
};

}
