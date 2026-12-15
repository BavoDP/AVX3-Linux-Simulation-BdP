/// Event Handler and collections of Event Handlers for Linux
///
/// @file   LinuxEventHandler.h
/// @date   30/08/2016
///

#ifndef __LINUXEVENTHANDLER_H__
#define __LINUXEVENTHANDLER_H__

// Includes
#include <stdint.h>
#include <vector>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
/// A event handler managed by a SignalHandler.
class EventHandler
{
public:
    /// The FileDescriptor this EventHandler is interested in.
    /// The SignalHandler will only call HandleEvent if the 
    /// incoming signal's file descriptor matches
    ///
    virtual int32_t FileDescriptor() const = 0;
    
    /// Called when the event is set.
    virtual void HandleEvent() = 0;

    virtual void Tick() {}
};

}
}
}

// Global data

// Macros

// Functions

#endif // __LINUXEVENTHANDLER_H__
