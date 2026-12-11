/// Server pipes that listen for incomming connections from a client
/// pipe.
///
/// @file   ServerPipe.h
/// @author MLH
/// @date   17/07/2007
///

#ifndef __SERVERPIPE_H__
#define __SERVERPIPE_H__

// Includes
#include <stdint.h>

#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Extensions/Comms/LinuxPipe.h"

namespace HamJet {
namespace RTE {
namespace Comms
{
    // Defines

    // Types

    /// A group of server pipes.  Servers are normally created as a group
    /// to handle multiple connections.
    ///
    class ServerPipeGroup : public HamJet::RTE::Blocking::EventHandlerGroup
    {
    public:
        /// Create a new pipe group with the given pipe name.
        ///
        /// @param name     the full pipe name including the "\\\\pipe\\.\\" prefix
        /// @param phandler the handler to pass data onto.
        /// @param count    the maximum number of client connections
        ///
        ServerPipeGroup(const char* name, DataHandler *phandler, int count = 10);

        /// Write to all connected clients.
        ///
        /// @see Pipe::Write
        ///
        bool Write(const uint8_t * pbuffer, uint32_t count);
    };

    /// A single bi-directional named pipe.
    /// Do not create directly.  Only create as part of a server group.
    ///
    class ServerPipe : public Pipe
    {
    public:
        ServerPipe(const char* name, DataHandler* phandler);

        virtual void HandleEvent();

        /// The Base name for ALL the different types of pipe.
        /// Reproduced here so it gets SWIG'ed to C#.
        /// @see Pipe.h
        static const char* BaseName;

        int32_t FileDescriptor() const override { return _connected ? ClientFd() : _listenFd; }

    private:
        int ClientFd() const { return static_cast<int>(reinterpret_cast<intptr_t>(_pipe)); }
        static int GetListenSocket(const char* name);   // shared per name
        int _listenFd;

        void Listen();
        void Disconnect();
        virtual void Restart();

        static const int Timeout = 1000;
    };

    // Global data

    // Macros

    // Functions

} // namespace Comms
} // namespace RTE
} // namespace HamJet

#endif // __SERVERPIPE_H__
