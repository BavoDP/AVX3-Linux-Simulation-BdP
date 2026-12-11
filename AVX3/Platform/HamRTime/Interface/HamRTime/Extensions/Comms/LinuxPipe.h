///
/// A base class for named pipes that is shared between the client and
/// server pipes.
///
#pragma once

// Includes
#include <stdint.h>
#include <string>
#include <string.h>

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

    /// Maps a Windows-style pipe name (\\.\pipe\HJ.xyz) to a Unix domain socket path.
    inline std::string SocketPathFor(const char* name)
    {
        const char* pleaf = strrchr(name, '\\');
        return std::string("/tmp/") + (pleaf != nullptr ? pleaf + 1 : name); //TODO make sure this is OK, AI chose this
    }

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
        static const char BaseName[];
        static const char RootName[];
        static const char DefaultBase[];

    protected:
        Pipe(DataHandler* pdataHandler);

        void Dispatch(uint8_t * pbuffer, uint32_t count);
        void Read();
        virtual void Restart() = 0;

        bool _connected;
        DataHandler* _pdataHandler;

        void* _rxEvent;
        void* _pipe;
        //OVERLAPPED _overlappedRead;
        //OVERLAPPED _overlappedWrite;

        int _messageCount;

        unsigned char _readBuffer[4096];
    };

}
}
}
