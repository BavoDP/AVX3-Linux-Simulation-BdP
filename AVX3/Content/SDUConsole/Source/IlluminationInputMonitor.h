/// A static class to control the generation of Illumination Inc/Dec Inputs.
///
/// @file   IlluminationInputMonitor.h
/// @date   06/01/2017
///

#ifndef __ILLUMINATIONINPUTMONITOR_H__
#define __ILLUMINATIONINPUTMONITOR_H__

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "RateLimitedSender.h"

// Defines

// Types

namespace AVX3
{
class IlluminationInputMonitor
{
public:
    /// Handle a local Up button event. Only called if Nav buttons have been set to active in SDUConsoleButtonMonitor.
    ///
    /// @attribute Handler(UpButtonEvent, Function)
    ///
    static void HandleUpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// Handle a local Down button event. Only called if Nav buttons have been set to active in SDUConsoleButtonMonitor.
    ///
    /// @attribute Handler(DownButtonEvent, Function)
    ///
    static void HandleDownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// This is using a RateLimitedSender so will only actually send every 1s,
    /// but it needs a higher Tick rate to decrease latency after an immediate send.
    ///
    /// @attribute Handler(CommandTick, 50)
    /// 
    static void Tick();

private:
    // Private constructor as this is a static class
    IlluminationInputMonitor();

    /// Increment, decrement, or keep constant the Illumination Input, sending immediately if specified.
    ///
    static void SendIlluminationInput( HamJet::Types::HJTypes::IncDec demand, bool immediate );

    static RateLimitedSender _illuminationInputSender;
};

} // namespace AVX3

// Global data

// Macros

// Functions

#endif // __ILLUMINATIONINPUTMONITOR_H__