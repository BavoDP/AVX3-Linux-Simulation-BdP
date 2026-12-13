/// Server pipes that listen for incomming connections from a client
/// pipe.
///
/// @file   ServerPipe.cpp
/// @author MLH
/// @date   17/07/2007
///

// Includes
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <map>
#include <string>

#include "Linux.h"
#include "HamRTime/Extensions/Comms/LinuxServerPipe.h"
#include "HamRTime/Diagnostics/Trace.h"
#include <HamRTime/Diagnostics/Debug.h>

using namespace HamJet::RTE::Comms;

// Defines

// Types

// External data

// Local data

// Constant data
const char* ServerPipe::BaseName = Pipe::BaseName;

// Global data

// Macros

// External Functions

// Local Functions

void ServerPipe::Restart()
{
    Disconnect();
    Listen();
}

int ServerPipe::GetListenSocket(const char* name)
{
    static std::map<std::string, int> sockets;       // one listener per pipe name
    auto it = sockets.find(name);
    if (it != sockets.end()) return it->second;

    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    sockaddr_un addr = {};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SocketPathFor(name).c_str(), sizeof(addr.sun_path) - 1);
    unlink(addr.sun_path);                          // remove stale socket file
    if (bind(fd, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(fd, 10) != 0)
    {
        close(fd);
        fd = -1;
    }
    sockets[name] = fd;
    return fd;
}

ServerPipe::ServerPipe(const char* name, DataHandler* phandler) : Pipe(phandler)
{
    _listenFd = GetListenSocket(name);
    _pipe = INVALID_HANDLE_VALUE;
    _DEBUG_ASSERT_(_listenFd >= 0);
}

void ServerPipe::Listen() {}      // nothing to do: we poll the shared listen fd

void ServerPipe::HandleEvent()
{
    if (!_connected)
    {
        int fd = accept4(_listenFd, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
        if (fd < 0) return;                         // EAGAIN: another slot took it
        _pipe = reinterpret_cast<void*>(static_cast<intptr_t>(fd));
        _connected = true;
        if (_pdataHandler != nullptr) _pdataHandler->Connected(this);
        return;
    }
    Read();        // check how Pipe::Read handles 0 bytes (client closed) and call Restart()
}

void ServerPipe::Disconnect()
{
    if (_pipe != INVALID_HANDLE_VALUE) { close(ClientFd()); _pipe = INVALID_HANDLE_VALUE; }
    _rxPending.clear();
    _connected = false;
}

ServerPipeGroup::ServerPipeGroup(const char* name, DataHandler* phandler, int count /*=10*/)
{
    _TRACE_ASSERT_(count > 0);

    for (int i = 0; i < count; i++)
    {
        ServerPipe* ppipe = new ServerPipe(name, phandler);
        _eventHandlers.push_back(ppipe);
    }
}

bool ServerPipeGroup::Write(const uint8_t * pbuffer, uint32_t count)
{
    for (HamJet::RTE::Blocking::EventHandlerList::iterator it = _eventHandlers.begin(); it != _eventHandlers.end(); it++)
    {
        EndPoint *ppipe = static_cast<EndPoint*>(*it);

        if (ppipe->Connected())
        {
            ppipe->Write(pbuffer, count);
        }
    }

    return true;
}


