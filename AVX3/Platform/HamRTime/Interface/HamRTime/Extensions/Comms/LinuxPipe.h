///
/// A base class for named pipes that is shared between the client and
/// server pipes.
///
#pragma once

// Includes
#include <stdint.h>
#include <string>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "Linux.h"

#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Extensions/Comms/LinuxDataHandler.h"
#include "HamRTime/Extensions/Comms/LinuxEndPoint.h"

// Defines


// Types

namespace HamJet {
namespace RTE {
namespace Comms
{

    /// Maps a Windows-style pipe name (/\\./\pipe\HJ.xyz) to the Unix domain socket path used by .NET named pipes
    /// ($TMPDIR or /tmp, then "CoreFxPipe_<name>"), so that this pipe interoperates with the .NET HW emulators.
    inline std::string SocketPathFor(const char* name)
    {
        const char* pleaf = strrchr(name, '\\');
        const char* ptmp = getenv("TMPDIR");
        std::string dir = ( ptmp != nullptr && ptmp[0] != '\0' ) ? ptmp : "/tmp";
        if ( dir.back() != '/' )
        {
            dir += '/';
        }
        return dir + "CoreFxPipe_" + (pleaf != nullptr ? pleaf + 1 : name);
    }

    /// Logs a message sent (TX) or received (RX) on a pipe or UDP end point, as hex. Callers should check
    /// Pipe::VerboseMessages first.
    void LogMessage( const char* direction, const char* name, const uint8_t* pbuffer, uint32_t count );

    /// Base class for the different types of pipe.
    ///
    class Pipe : public EndPoint
    {
    public:
        virtual ~Pipe();

        /// True if a client is connected to this pipe.
        bool Connected() /*override*/ { return _connected; }

        void* Event() const /*override*/ { return _rxEvent; }

        /// The file descriptor polled by the SignalHandler (-1 when not open).
        int32_t FileDescriptor() const override
        {
            return _pipe == INVALID_HANDLE_VALUE ? -1 : static_cast<int32_t>( reinterpret_cast<intptr_t>( _pipe ) );
        }

        /// Write data to the connected client.  Returns failure if the
        /// client is no longer connected.
        ///
        /// @return   true on success
        ///
        bool Write(const uint8_t * pbuffer, uint32_t count) override;

        /// The number of messages received over this pipe.
        int MessageCount() const override { return _messageCount; }

        /// The Base name for ALL the different types of pipe.
        /// From Windows Help:
        ///     Named pipes must have a unique pipe name. This string must have
        ///     the following form:
        ///         "\\.\pipe\{pipename}"
        ///     The pipename part of the name can include any character other than
        ///     a backslash, including numbers and special characters. The entire
        ///     pipe name string can be up to 256 characters long. Pipe names are
        ///     not case sensitive.
        /// Set (from the -verbose command line argument) to log pipe connection status to stdout.
        static bool Verbose;

        /// Set (from -verbose-messages) to log every message sent/received, as hex.
        static bool VerboseMessages;

        static const char BaseName[];
        static const char RootName[];
        static const char DefaultBase[];

    protected:
        Pipe(DataHandler* pdataHandler);

        void Dispatch(uint8_t * pbuffer, uint32_t count);
        void Read();
        virtual void Restart() = 0;

        /// The name of the pipe, used when logging messages (-verbose).
        virtual const char* PipeName() const { return ""; }

        bool _connected;
        DataHandler* _pdataHandler;

        void* _rxEvent;
        void* _pipe;
        //OVERLAPPED _overlappedRead;
        //OVERLAPPED _overlappedWrite;

        int _messageCount;

        unsigned char _readBuffer[4096];

        /// Received bytes not yet assembled into a complete length-prefixed message.
        std::vector<uint8_t> _rxPending;
    };

}
}
}
