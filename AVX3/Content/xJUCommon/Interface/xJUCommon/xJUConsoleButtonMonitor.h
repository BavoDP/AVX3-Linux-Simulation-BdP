/// Sends xJUConsole button inputs as Remote Button Inputs
///

#pragma once

#include "AVX3Types/Types.h"
#include "RateLimitedSender.h"
#include "Button.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"

namespace AVX3 {

class xJUConsoleButtonMonitor
{

public:
    /// Initialise the buttons for this node
    ///
    static void Init( ButtonVector& buttons );

    /// Poll the state to see if anything has changed
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Call this when the Parameters change
    ///
    static void HandleParametersUpdated( bool stationKeepingInputIsFitted, bool virtualAnchorInputIsFitted );

    /// Setup for a 'Bound' Node by setting the local context. This is used to populate the message.
    /// NOTE that setting this will automagically disable 'Unbound' Rate-Limited Sender message rate.
    ///
    static void ConfigureForBoundNode( const HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext );

    /// Setup for an 'Unbound' Node - this will clear any local context and will automagically ENABLE 'Unbound' Rate-Limited Sender message rate.
    ///
    static void ConfigureForUnboundNode();

private:
    // Private constructor as this is a static class
    xJUConsoleButtonMonitor() = default;
    ~xJUConsoleButtonMonitor() = default;

    /// Send the state of the xJUConsole buttons in a RemoteButtonInput message
    ///
    static void SendRemoteButtons();

    static ButtonVector* _pbuttons;

    static RateLimitedSender _remoteButtonSender;

    static bool _stationKeepingInputIsFitted;
    static bool _virtualAnchorInputIsFitted;
    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;
};

}
