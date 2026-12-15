/// Linux PipeDriver implementation.
/// This has two pipes: one for rx data and the other for tx data.
///
/// @file   LinuxPipeDriver.h
/// @date   18/08/2016
///

// Includes
#include "HJHAL/Extensions/LinuxPipeDriver.h"
#include "HJHAL/Extensions/LinuxIPCSignalHandler.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <iostream>

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

// Defines

// Types

// External data

// Local data

using HamJet::Drivers::LinuxPipeDriver;
using namespace HamJet::RTE::Blocking;
using HamJet::RTE::Diagnostics::Trace;

// Local Functions

// Class Implementation

LinuxPipeDriver::LinuxPipeDriver(const char *prxPipeName,
                                 const char *ptxPipeName,
                                 HamJet::RTE::Blocking::ISettable* prxEvent)
{
    _prxPipeName = ( prxPipeName == nullptr ) ? nullptr : strdup( prxPipeName );
    _ptxPipeName = ( ptxPipeName == nullptr ) ? nullptr : strdup( ptxPipeName );
    _prxEvent = prxEvent;
    
    // If no rx pipe name was given, there shouldn't be an rx event.
    if ( _prxPipeName == nullptr )
    {
        _DEBUG_ASSERT_( _prxEvent == nullptr );
    }

    _rxReadPos = 0;
    _rxHolding = 0;
    _rxPipeHandle = -1;
    _txPipeHandle = -1;

    if ( _prxPipeName != nullptr )
    {
        // CheckRXBuffer to open the pipe the first time and set up the events
        CheckRxBuffer();
        // Add ourselves as an event handler to the IPCRxSignal signal handler
        LinuxIPCSignalHandler* psignalHandler = LinuxIPCSignalHandler::GetInstance();
        if (psignalHandler != nullptr)
        {
            psignalHandler->Add(this);
        }
    }
}

void LinuxPipeDriver::RxEvent()
{
    ISettable::SafeSet(_prxEvent);
}

bool LinuxPipeDriver::HasReceiveData()
{
    CheckRxBuffer();
    return (_rxHolding > 0) && (_rxReadPos < _rxHolding);
}

void LinuxPipeDriver::ConnectPipe()
{
    if ( _prxPipeName == nullptr )
    {
        // No Pipe to read from
         _rxPipeHandle = -1;
    }
    else
    {
        int32_t accessResult = access(_prxPipeName, F_OK);
        if (accessResult != 0)
        {
            // file doesn't exist
            int32_t mkfifoResult = mkfifo(_prxPipeName, 0666);
            if (mkfifoResult != 0)
            {
                perror("mkfifo");
            }
        }
        else
        {
            // it's already set up for us, do nothing
        }
        _rxPipeHandle = open(_prxPipeName, O_RDONLY | O_NONBLOCK);

        // Set up all the stuff to get events from the IPCSignalHandler.
        if (_rxPipeHandle < 0)
        {
            perror("open");
        }
        else
        {
            int32_t fcntlResult = fcntl(_rxPipeHandle, F_SETOWN, getpid());
            if (fcntlResult != 0)
            {
                perror("Setting rx pipe owner");
            }
            LinuxIPCSignalHandler* psignalHandler = LinuxIPCSignalHandler::GetInstance();
            if (psignalHandler != nullptr)
            {
                fcntlResult = fcntl(_rxPipeHandle, F_SETSIG, psignalHandler->Signal());
                if (fcntlResult != 0)
                {
                    perror("Setting socket sigio");
                }
            }
        }
    }
}
void LinuxPipeDriver::CheckRxBuffer()
{
    // If there is nothing in the buffer, or if we've read everything then try to read something new
    if ( _rxHolding == 0 || _rxReadPos == _rxHolding )
    {
        if (_rxPipeHandle < 0)
        {
            // No pipe, so create it if required and open it.
            ConnectPipe();
        }

        int32_t readCount;
        if (_rxPipeHandle >= 0)
        {
            readCount = read(_rxPipeHandle, _rxBuffer, RxBuffSize);
        }
        else
        {
            readCount = 0;
        }

        if (readCount > 0)
        {
            _rxHolding = readCount;
        }
        else
        {
            _rxHolding = 0;
        }

        _rxReadPos = 0;
    }
}

uint32_t LinuxPipeDriver::Read(uint8_t* pbuffer, uint32_t count)
{
    uint32_t got = 0;
    
    // Note: If _prxPipeName was nullptr, HasReceiveData will always return false
    while (got < count && HasReceiveData())
    {
        pbuffer[got] = _rxBuffer[_rxReadPos];
        _rxReadPos++;
        got++;
    }
    return got;
}

uint32_t LinuxPipeDriver::Write( const uint8_t* pbuffer, uint32_t count )
{
    int written = 0;

    if (count == 0)
    {
        return 0;
    }
    if ( ( _txPipeHandle < 0 ) && ( _ptxPipeName != nullptr ) )
    {
        _txPipeHandle = open(_ptxPipeName, O_WRONLY | O_NONBLOCK);
    }
    if (_txPipeHandle >= 0)
    {
        written = write(_txPipeHandle, pbuffer, count);
        if (written < 0)
        {
            // error
            close(_txPipeHandle);
            _txPipeHandle = -1;
            written = 0;
        }
    }
    return written;
}

void LinuxPipeDriver::Flush()
{
    // No action required
}

int32_t LinuxPipeDriver::FileDescriptor() const
{
    return _rxPipeHandle;
}

void LinuxPipeDriver::HandleEvent()
{
    RxEvent();
}

