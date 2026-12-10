/// Linux IPCSignalHandler.
/// Implements a SignalHandler for IPC receive signals.
/// Highlander as there can be only one signal handler per signal per process.
///
/// @file   LinuxIPCSignalHandler.h
/// @date   01/09/2016
///

#ifndef __LINUXIPCSIGNALHANDLER_H__
#define __LINUXIPCSIGNALHANDLER_H__

// Includes
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Patterns/Highlander.h"

// Types
namespace HamJet {
namespace Drivers
{
    class LinuxIPCSignalHandler : public HamJet::RTE::Blocking::SignalHandler, public HamJet::RTE::Patterns::Highlander<LinuxIPCSignalHandler>
    {
    public:
        /// Constructor
        ///
        LinuxIPCSignalHandler() : HamJet::RTE::Blocking::SignalHandler(SIGRTMIN + 1)
        {}
    };
}
}

#endif // __LINUXIPCSIGNALHANDLER_H__
