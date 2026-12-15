/// A simple event based signal dispatcher. Required as there can only be one signal handler
/// per signal, per process. This allows multiple EventHandlers to subscribe to the same signal.
///
/// The pattern works by managing multiple event handlers.  One
/// thread waits for the signal specified then dispatches the event to the
/// handler.
///
/// @file   LinuxSignalHandler.h
/// @date   30/08/2016
///
#ifndef __LINUXSIGNALHANDLER_H__
#define __LINUXSIGNALHANDLER_H__

// Includes
#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <signal.h>
#include <string.h>


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
class SignalHandler
{
public:
    /// Construct a SignalHandler. Note that there can only be one SignalHandler per signal
    /// It is up to you to enforce this (using Highlander or otherwise)
    ///
    SignalHandler( int32_t signal );

    /// Add a new EventHandler for this SignalHandler to manage.
    void Add( EventHandler* phandler ) ;

    /// Callback for ALL SignalHandlers (selects which signal handler to fire based off signal number)
    ///
    static void SignalCallback( int32_t signal, siginfo_t* pSignalInfo, void* pValue );

    /// Callback for an individual SignalHandler (selects which events to fire based of signal info and value)
    ///
    void HandleSignal( siginfo_t* pSignalInfo, void* pValue );

    /// The signal this SignalHandler handles.
    ///
    int32_t Signal() const;

    /// Specify a signal to be ignored by the process.
    ///
    static void IgnoreSignal( int32_t signal );

private:
    /// We need a static array of SignalHandlers as the callback function must be static
    static const uint32_t MaxSignalHandlers = 10;
    static SignalHandler* _signalHandlers[MaxSignalHandlers];
    /// Each SignalHandler maintains an array of EventHandlers that have subscribed to that signal
    static const uint32_t MaxEventHandlers = 10;
    EventHandler* _eventHandlers[MaxEventHandlers];
    /// The signal of this SignalHandler
    int32_t _signal;
};

// Global data

// Macros

// Functions

} // namespace Blocking
} // namespace RTE
} // namespace HamJet

#endif // __LINUXSIGNALHANDLER_H__

