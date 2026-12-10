///
/// A base class definition for a pipe driver used for sending and receiving formatted messages
/// over a named pipe.
///

#pragma once

// Includes
#include <stdint.h>
#include <string>

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"
#include "HamRTime/Extensions/Comms/LinuxDataHandler.h"
#include "HamRTime/Extensions/Comms/LinuxClientPipe.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Collections/Datablock.h"

#include "IPCProtocol/Protocol.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
/// A base class definition for a pipe driver used for sending and receiving messages
/// over a named pipe.
///
class FormattedPipeDriverBase
{
public:
    virtual ~FormattedPipeDriverBase();

    /// @see DriverPipe::DriverPipe
    FormattedPipeDriverBase( HamJet::RTE::Comms::ClientPipe& pipe,
                             HamJet::Protocols::BaseProtocol::MessageFormat type,
                             HamJet::RTE::Blocking::ISettable* pevent =nullptr );

    /// Returns true if there are no messages waiting to be read.
    bool IsEmpty() const;

    /// Called when a data received event is triggerd.
    ///
    /// @param psource   the event handler indicating data has been received
    /// @param pbuffer   the received data
    /// @param count     the number of bytes received
    ///
    virtual bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count );

    /// Write a batch of messages to the pipe.
    ///
    /// @return   the number of messages written, or zero if none
    ///
    int Write( const void* pitem, size_t size, int count = 1 );

    /// Read a batch of messages from the pipe.
    ///
    /// @return   the number of messages read, or zero if none
    ///
    int Read( void *pinto, size_t size, int maxRead = 1 );

    bool Connected() { return _pipe.Connected(); }

    HamJet::RTE::Comms::ClientPipe* Pipe() { return &_pipe; }

    // Perform basic checks of pipe message - length, type
    // PENDING: Not sure this belongs here really
    static bool CheckGenericPipeMessage(const uint8_t* pmessage, uint32_t count,
                                        HamJet::Protocols::BaseProtocol::MessageFormat type);

protected:
    HamJet::RTE::Comms::ClientPipe& _pipe;
    static const uint32_t _MaximumMessageSize = sizeof( HamJet::Protocols::IPCProtocol::GenericPipeMessage );

private:
    // Define a Datablock the size of the largest message we can send using the driver, for internal use only.
    using PipeDriverDatablock = HamJet::RTE::Collections::Datablock<_MaximumMessageSize>;

    // PENDING: This needs to be tuned to ensure FormattedMessages aren't dropped
    static const uint8_t _PipeDriverQueueCapacity = 50;

    HamJet::Protocols::BaseProtocol::MessageFormat _type;
    HamJet::RTE::Blocking::ISettable* const _pevent;

    // This queue needs to be thread safe.
    HamJet::RTE::Collections::MinQueue<PipeDriverDatablock, _PipeDriverQueueCapacity> _items;
};

/// A client pipe based connection for sending and receiving driver
/// related messages over.
///
template<typename T>
class FormattedPipeDriver : public FormattedPipeDriverBase
{
public:
    /// Create a new client pipe connection.
    ///
    /// @param pipe     the pipe to connect with
    /// @param type     the type ID of the messages through this connection
    /// @param pevent   an event to set when new messages arrive (if required)
    ///
    FormattedPipeDriver( HamJet::RTE::Comms::ClientPipe& pipe,
                         HamJet::Protocols::BaseProtocol::MessageFormat type,
                         HamJet::RTE::Blocking::ISettable* pevent =nullptr)
        : FormattedPipeDriverBase( pipe, type, pevent ) {}

    /// Reads a number of messages into the given buffer.
    ///
    /// @return The number of messages read.
    ///
    int Read( T* pinto, int maxRead = 1 )
    {
        uint8_t tempBytes[_MaximumMessageSize];
        int i = 0;
        do
        {
            if ( FormattedPipeDriverBase::Read( (void *)tempBytes, _MaximumMessageSize, 1 ) > 0 )
            {
                if ( pinto[i].UnpackFromBytes( tempBytes, _MaximumMessageSize ) )
                {
                    i++;
                }
            }
            maxRead--;
        } while (maxRead > 0 );

        return i;
    }

    /// Writes a number of messages to the other end.
    ///
    /// @return The number of messages written, or zero if none
    ///
    int Write( T* pitem, int count = 1 )
    {
        uint8_t tempBytes[_MaximumMessageSize];
        int writtenCount = 0;
        for ( int i = 0; i < count; i++ )
        {
            pitem[i].PackIntoBytes( tempBytes, _MaximumMessageSize );
            writtenCount += FormattedPipeDriverBase::Write( (const void *)tempBytes, pitem->Length, 1 );
        }
        return writtenCount;
    }
};

}
}
