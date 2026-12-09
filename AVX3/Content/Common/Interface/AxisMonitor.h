/// Monitors the axes of a unit. Sends Signal messages based on a periodic polling of the axes.
///

#pragma once

// Includes
#include "Axis.h"
#include "Button.h"
#include "RateLimitedSender.h"

#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/RemoteController.h"


// Defines

// Types

/// Monitors the axes of a unit
///
namespace AVX3
{
class AxisMonitor
{
public:

    // A device can have up to three axes, but often less.
    // This must be kept aligned with capacity of AVX3Protocol::ControlInput message.
    static const uint32_t MaximumNumberOfAxes = HamJet::Protocols::AVX3Protocol::ControlInput::PositionCapacity;

    using AxesEnabledFunction = bool();

    /// Create and bind the axes according to the given mapping.
    /// This is a static class located in "Common" with a "Poll" method.
    /// This means that if Node-Apps that don't have an Axis forget to exclude this header in their Doxygen file then the Poll will get called.
    /// If Init is NOT called, the AxisMonitor will do nothing, thereby preventing any unintended side-effects of AxisMonitor::Poll being called
    /// in those cases.
    /// Unused Axes may have their pointer as 'nullptr' in the array.
    /// If the 'axesEnabled' function pointer is supplied, all Axes will be set to '0' when DISABLED (the function returns 'false').
    ///
    static void Init( Axis* paxes[], uint_fast8_t naxes, Button* ptakeControlButton, AxesEnabledFunction* paxesEnabled = nullptr );

    /// Set whether all fitted axes are inverted.
    ///
    static void SetAllAreInverted( bool inverted );

    /// Set whether a specific axis is inverted.
    ///
    static void SetIsInverted( bool inverted, uint_fast8_t axisIndex );

    /// Return true if faults, out of range, and over limit bits are not set for the given axis.
    ///
    static bool AxisIsOK( uint_fast8_t axisIndex );

    /// Setup for a 'Bound' Node by setting the local context. This is used to determine whether the local node is in control.
    /// Note that the Context may or may not actually have any shared control set indices.
    /// NOTE that setting this will automagically disable 'Unbound' Rate-Limited Sender message rate.
    ///
    static void ConfigureForBoundNode( const HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext* plocalContext );

    /// Setup for an 'Unbound' Node - this will clear any local context and will automagically ENABLE 'Unbound' Rate-Limited Sender message rate.
    ///
    static void ConfigureForUnboundNode();

private:
    /// Private constructor as this is a static class
    AxisMonitor();

    /// A mask of those axes with faults. Indexed by AxisIdx.
    static uint8_t _faultMask;
    /// A mask of those axes out of range. Indexed by AxisIdx.
    static uint8_t _oorMask;
    /// A mask of those axes over limit. Indexed by AxisIdx.
    static uint8_t _overLimitMask;

    static Axis** _ppaxes;
    static bool _axisIsInverted[MaximumNumberOfAxes];
    /// How many axes may be fitted
    static uint8_t _naxes;
    static HamJet::Comms::Network::NetworkPortReference _sendPort;

    static HamJet::Protocols::AVX3Protocol::ControlInput _msg;
    static RateLimitedSender _controlInputSender;

    static const HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext* _plocalContext;
    static AxesEnabledFunction* _paxesEnabled;

    /// The take control button
    static Button* _ptakeControlButton;

    /// Read all active axes and store the Field data
    ///
    static void ReadAll();

    /// Calibrate and check the read Field data for all active axes
    ///
    static void UpdateAll();

    /// Determine whether there are any changes in our axes
    ///
    static bool AnyChanges();

    /// Acknowledge changes in our axes
    ///
    static void AcknowledgeChanges();

    /// Update the fields of the message
    ///
    static void UpdateMessage();

public:
    /// Read the calibrated input value, and send it if appropriate.
    /// Drives the whole thing.
    ///
    /// Note that the following period must be a multiple of the schedule
    /// rate else this will beat with the sent PGNs.
    ///
    /// Poll every 10ms via the Command Tick loop
    /// Cannot be on the MainTick (at least on MBUs) as the ADCDriver (also used by the Button Monitor) is not thread-safe!
    /// http://hamctl/trac/ticket/7428
    ///
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Poll();

    /// Send the Axis immediately if we are in control on receipt of a FeedbackSync message
    ///
    /// @attribute Handler(FeedbackSync, Function)
    ///
    static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    /// AxisMonitor always sends on System Network ONLY (of Single-Network Nodes).
    ///
    /// @attribute Handler(SystemNetworkEstablished, Function)
    ///
    static void HandleSystemNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

};

}
// namespace AVX3


// Global data

// Macros


// Functions
