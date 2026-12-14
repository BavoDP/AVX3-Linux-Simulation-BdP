/// A client pipe that automatically connects and maintains the
/// connection to a server pipe.
///
#pragma once

// Includes
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Extensions/Comms/LinuxPipe.h"
#include "HamRTime/Blocking/ISettable.h"

// Defines

// Types

namespace HamJet::RTE::Comms
{
    /// A client pipe that automatically connects and maintains the
    /// connection to a server pipe.
    ///
    class ClientPipe : public Pipe
    {
    public:
        static const unsigned ConnectFailureReportRate = 50;

        // The read mode of the pipe we are connecting to:
        // In the vast majority of cases the mode is MessageMode,
        // however for QLocalSocket pipes the mode MUST be ByteMode.
        enum class ReadMode
        {
            ByteMode = PIPE_READMODE_BYTE,
            MessageMode = PIPE_READMODE_MESSAGE
        };

        ClientPipe( const char* name, DataHandler* pdataHandler, HamJet::RTE::Blocking::ISettable* pupEvent, ReadMode mode=ReadMode::MessageMode );
        virtual ~ClientPipe();

        virtual void HandleEvent();
        virtual void Tick();
        virtual const char* PipeName() const { return _name; }

    private:
        void Connect();
        void Close();

        virtual void Restart();

        char * _name;
        uint32_t _mode;
        unsigned _connectFailureCount;

        HamJet::RTE::Blocking::ISettable* _pupEvent;

        /// True to turn Trace messages on
        static const bool _TraceOn = false;
    };

    // Global data

    // Macros

    // Functions

}
