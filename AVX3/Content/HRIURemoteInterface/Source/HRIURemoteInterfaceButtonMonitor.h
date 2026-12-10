/// Sends HRIURemoteInterface button inputs as Remote Button Inputs
///

#pragma once

#include "Button.h"
#include "RateLimitedSender.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"

namespace AVX3 {

class HRIURemoteInterfaceButtonMonitor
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
    static void HandleParametersUpdated( bool stationKeepingInputIsFitted,
                                         bool virtualAnchorInputIsFitted,
                                         HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext );

    /// Button Monitors always send on System Network ONLY (of Single-Network Nodes).
    ///
    /// @attribute Handler(SystemNetworkEstablished, Function)
    ///
    static void HandleSystemNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

private:
    // Private constructor as this is a static class
    HRIURemoteInterfaceButtonMonitor() = default;
    ~HRIURemoteInterfaceButtonMonitor() = default;

    /// Send the state of the HRIURemoteInterface buttons in a RemoteButtonInput message
    ///
    static void SendRemoteButtons();

    // The maximum number of buttons for an HRIURemoteInterface
    // Note: The TakeControl button input is sent as part of the ControlInput message
    // so this class doesn't need to worry about that button
    static const uint8_t _MaxButtonCount = 2;

    static ButtonVector* _pbuttons;
    static uint8_t _fittedButtonCount;
    static HamJet::Comms::Network::NetworkPortReference _sendPort;

    static RateLimitedSender _remoteButtonSender;

    static bool _stationKeepingInputIsFitted;
    static bool _virtualAnchorInputIsFitted;
    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;

};

}
