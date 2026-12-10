/// Server pipes that listen for incomming connections from a client
/// pipe.
///
/// @file   ServerPipe.cpp
/// @author MLH
/// @date   17/07/2007
///

// Includes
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
ServerPipe::ServerPipe(const char* name, DataHandler* phandler)
    : Pipe(phandler)
{
    //_pipe = CreateNamedPipe(name,
    //    PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED,
    //    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
    //    PIPE_UNLIMITED_INSTANCES,
    //    sizeof(_readBuffer), sizeof(_readBuffer), Timeout, NULL);
    _DEBUG_ASSERT_(_pipe != INVALID_HANDLE_VALUE);

    Listen();
}

void ServerPipe::Restart()
{
    Disconnect();
    Listen();
}

void ServerPipe::Listen()
{
    //ResetEvent(_rxEvent);

    //bool connected = ConnectNamedPipe(_pipe, &_overlappedRead);

    //if (connected)
    //{
    //    _DEBUG_ASSERT_(false);
    //}

    uint32_t err = 0; //GetLastError();

    if (err == ERROR_IO_PENDING)
    {
        // Keep listening
    }
    else if (err == ERROR_PIPE_CONNECTED)
    {
        // Connected straight away
//        SetEvent(_rxEvent);
    }
    else
    {
        _DEBUG_ASSERT_(false);
    }
}

void ServerPipe::HandleEvent()
{
    uint32_t got;
    bool success = false; //GetOverlappedResult(_pipe, &_overlappedRead, &got, FALSE);

    if (success == 0)
    {
        Restart();
    }
    else
    {
        if (!_connected)
        {
            _connected = true;
        }
        else
        {
            if (got > 0)
            {
                Dispatch(_readBuffer, got);
            }
        }

 //       ResetEvent(_rxEvent);
        Read();
    }
}

void ServerPipe::Disconnect()
{
//    DisconnectNamedPipe(_pipe);
    _connected = false;
}


ServerPipeGroup::ServerPipeGroup(const char* name, DataHandler* phandler, int count /*=10*/)
{
    _TRACE_ASSERT_(count > 0);

    for (int i = 0; i < count; i++)
    {
        ServerPipe* ppipe = new ServerPipe(name, phandler);
//        _eventHandlers.push_back(ppipe);
    }
}

bool ServerPipeGroup::Write(const uint8_t * pbuffer, uint32_t count)
{
  /*  for (HamJet::RTE::Blocking::EventHandlerList::iterator it = _eventHandlers.begin(); it != _eventHandlers.end(); it++)
    {
        EndPoint *ppipe = static_cast<EndPoint*>(*it);

        if (ppipe->Connected())
        {
            ppipe->Write(pbuffer, count);
        }
    }*/

    return true;
}


