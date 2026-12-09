/// A simple event based signal dispatcher. Required as there can only be one signal handler
/// per signal, per process. This allows multiple EventHandlers to subscribe to the same signal.
///
/// The pattern works by managing multiple event handlers.  One
/// thread waits for the signal specified then dispatches the event to the
/// handler.
///
/// @file   LinuxSignalHandler.cpp
/// @date   01/09/2016
///

// Includes
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data
HamJet::RTE::Blocking::SignalHandler* HamJet::RTE::Blocking::SignalHandler::_signalHandlers[MaxSignalHandlers] = { nullptr };
// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Blocking 
{
    SignalHandler::SignalHandler(int32_t signal)
    {
        memset( _eventHandlers, 0, sizeof( _eventHandlers ) );
        struct sigaction signalAction = {};

        // Set up the SIGIO handler.
        signalAction.sa_sigaction = SignalCallback;
        signalAction.sa_flags = SA_SIGINFO;
        signalAction.sa_restorer = 0;

        sigaction( signal, &signalAction, nullptr );

        // Add this SignalHandler to the static list
        bool registered = false;
        for ( uint32_t i=0; i < MaxSignalHandlers; i++ )
        {
            if ( _signalHandlers[i] == nullptr )
            {
                _signalHandlers[i] = this;
                registered = true;
                break;
            }
        }
        // if this fails MaxSignalHandlers is too low!
        _DEBUG_ASSERT_( registered );
    }

    void SignalHandler::Add( EventHandler* phandler )
    {
        bool registered = false;
        for ( uint32_t i = 0; i < MaxEventHandlers; i++ )
        {
            if ( _eventHandlers[i] == nullptr )
            {
                _eventHandlers[i] = phandler;
                registered = true;
                break;
            }
        }
        // if this fails MaxEventHandlers is too low!
        _DEBUG_ASSERT_( registered );
    }

    void SignalHandler::SignalCallback(int32_t signal, siginfo_t* pSignalInfo, void* pValue)
    {
        for ( uint32_t i = 0; i < MaxSignalHandlers; i++ )
        {
            SignalHandler* phandler = _signalHandlers[i];
            if ( phandler == nullptr )
            {
                return; // End of list
            }
            if (phandler->Signal() == signal)
            {
                phandler->HandleSignal(pSignalInfo, pValue);
            }
        }
    }

    void SignalHandler::HandleSignal( siginfo_t* pSignalInfo, void* pValue )
    {
        for ( uint32_t i = 0; i < MaxEventHandlers; i++ )
        {
            EventHandler* phandler = _eventHandlers[i];

            if ( phandler == nullptr )
            {
                return; // End of list
            }

            // trigger the rx event if one of the connected sockets has data
            if ( phandler->FileDescriptor() == pSignalInfo->si_fd )
            {
                if ( pSignalInfo->si_code & POLL_IN || pSignalInfo->si_code & POLL_MSG || pSignalInfo->si_code & POLL_PRI )
                {
                    phandler->HandleEvent();
                }
                else
                {
                    // handle other events here?
                    // POLL_IN
                    //      Data input available.
                    // POLL_OUT
                    //      Output buffers available.
                    // POLL_MSG
                    //      Input message available.
                    // POLL_ERR
                    //      I/O error.
                    // POLL_PRI
                    //      High priority input available.
                    // POLL_HUP
                    //      Device disconnected.
                }
            }
        }
    }
    
    int32_t SignalHandler::Signal() const 
    {
        return _signal;
    }

    void SignalHandler::IgnoreSignal( int32_t signal )
    {
        struct sigaction action = {};

        // Set the handler to the special value SIG_IGN to that the signal is not sent to the program.
        // https://man7.org/linux/man-pages/man2/sigaction.2.html
        action.sa_handler = SIG_IGN;

        sigaction( signal, &action, nullptr );
    }
}
}
}
