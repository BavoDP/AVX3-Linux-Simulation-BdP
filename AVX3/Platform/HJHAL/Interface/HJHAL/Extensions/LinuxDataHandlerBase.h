/// Base classes for Linux DataHandlers that use a PipeDriver to send and
/// receive formatted messages, where the message contains a field representing
/// the Port (and Channel in the case of LinuxChannelBasedDataHandler).
/// Automatically handles maintaining a cache of values for each port/channel,
/// which optionally is updated on receiving the appropriate message (depending
/// on the "HandleInput" template parameter).
/// Automatically handles change detection so that IPC messages are only sent when
/// something changes, or a client connects
///

// Includes
#include <stdint.h>
#include "IPCProtocol/Protocol.h"
#include "LinuxIOHWDataHandler.h"
#include "HamRTime/Diagnostics/Trace.h"


#pragma once

// Defines
using namespace HamJet::RTE::Diagnostics;

// Types
namespace HamJet {
namespace Drivers
{
template< typename MessageType,
          HamJet::Protocols::BaseProtocol::MessageFormat Format,
          uint32_t ReadingCapacity,
          bool HandleInput >
class LinuxPortBasedDataHandler : public HamJet::RTE::Comms::DataHandler
{
public:
    LinuxPortBasedDataHandler( LinuxIOHWDataHandler& ioDataHandler ) :
        _ppipeDriver( new FormattedPipeDriver<MessageType>( ioDataHandler.Pipe(), Format ) )
    {
        ioDataHandler.Register( *this );

        // Init the list of readings as invalid, i.e. overwriteable
        for ( auto& reading : _readings )
        {
            reading.Port = _Invalid;
        }
    }

    virtual ~LinuxPortBasedDataHandler()
    {
        delete _ppipeDriver;
    }

    /// @see    DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override
    {
        if ( ( _ppipeDriver != nullptr ) && _ppipeDriver->Dispatch( psource, pbuffer, count ) )
        {
            // Grab the message to clear the pipe regardless of if this data handler handles input.
            MessageType message;
            int readCount = _ppipeDriver->Read( &message );

            if ( HandleInput && ( readCount > 0 ) )
            {
                SetReading( message );
            }
            // ...else if we're receiving messages  and HandleInput is false
            // something is wrong with what we're talking to...
        }
        return true;

    }

    /// @see    DataHandler::Connected()
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override
    {
        if ( _ppipeDriver != nullptr )
        {
            for ( auto& reading : _readings )
            {
                if ( reading.Port != _Invalid )
                {
                    _ppipeDriver->Write( &reading );
                }
            }
        }
    }

protected:
    virtual MessageType* FindReading( MessageType& message )
    {
        return FindReading( message.Port );
    }

    MessageType* FindReading( uint16_t port )
    {
        MessageType* preading = nullptr;
        for ( auto& reading : _readings )
        {
            if ( reading.Port == port )
            {
                preading = &reading;
                break;
            }
        }
        return preading;
    }

    void Write( MessageType& message )
    {
        if ( SetReading( message ) && _ppipeDriver != nullptr )
        {
            _ppipeDriver->Write( &message );
        }
    }

    /// @return   true if the reading is new or changed
    ///
    bool SetReading( MessageType& message )
    {
        // Check if it's already in the list
        bool isNewOrUpdated = false;
        MessageType* preading = FindReading( message );
        if ( preading == nullptr )
        {
            // Otherwise add it
            isNewOrUpdated = true;
            for ( auto& reading : _readings )
            {
                if ( reading.Port == _Invalid )
                {
                    reading = message;
                    preading = &reading;
                    break;
                }
            }
        }
        else
        {
            isNewOrUpdated = ( *preading != message );
            if ( isNewOrUpdated )
            {
                ( *preading ) = message;
            }
        }
        // Should be set by now, if not there's a problem
        //   - probably need to increase ReadingCapacity
        _DEBUG_ASSERT_( preading != nullptr );
        return isNewOrUpdated;
    }

    FormattedPipeDriver<MessageType>* _ppipeDriver;
    MessageType _readings[ReadingCapacity];
};

template< typename MessageType,
          HamJet::Protocols::BaseProtocol::MessageFormat Format,
          uint32_t ReadingCapacity,
          bool HandleInput >
class LinuxChannelBasedDataHandler : public LinuxPortBasedDataHandler<MessageType, Format, ReadingCapacity, HandleInput>
{
public:
    using LinuxPortBasedDataHandler<MessageType, Format, ReadingCapacity, HandleInput>::LinuxPortBasedDataHandler;


protected:
    MessageType* FindReading( MessageType& message ) override
    {
        return FindReading( message.Port, message.Channel );
    }

    MessageType* FindReading( uint16_t port, uint16_t channel )
    {
        MessageType* preading = nullptr;
        for ( auto& reading : LinuxPortBasedDataHandler<MessageType, Format, ReadingCapacity, HandleInput>::_readings )
        {
            if ( ( reading.Port == port ) && ( reading.Channel == channel ) )
            {
                preading = &reading;
                break;
            }
        }
        return preading;
    }

};

}
}
