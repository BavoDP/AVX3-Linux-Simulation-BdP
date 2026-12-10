/// A pipe driver used for sending and receiving messages over
/// a named pipe.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxFormattedPipeDriver.h"
#include "HamRTime/Extensions/Comms/LinuxClientPipe.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Comms;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::Protocols;

// Defines

namespace HamJet {
namespace Drivers
{
    // Types

    // External data

    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions
    FormattedPipeDriverBase::FormattedPipeDriverBase( ClientPipe& pipe, BaseProtocol::MessageFormat type, ISettable* pevent /*=nullptr*/ )
        : _pipe( pipe ), _type( type ), _pevent( pevent )
    { }

    FormattedPipeDriverBase::~FormattedPipeDriverBase()
    { }


    bool FormattedPipeDriverBase::IsEmpty() const
    {
        return _items.IsEmpty();
    }

    int FormattedPipeDriverBase::Read( void *pinto, size_t size, int maxRead )
    {
        uint8_t* pbytes = static_cast<uint8_t*>(pinto);
        int got = 0;

        while ( !_items.IsEmpty() && maxRead > 0 )
        {
            PipeDriverDatablock* pTail = _items.Tail();
            _DEBUG_ASSERT_( pTail != nullptr );
            memcpy( pbytes, pTail->Data(), size );
            _items.Dequeue();

            maxRead--;
            got++;
            pbytes += size;
        }

        return got;
    }

    int FormattedPipeDriverBase::Write( const void* pitem, size_t size, int count )
    {
        const uint8_t* pbytes = static_cast<const uint8_t*>(pitem);

        int writtenCount = 0;

        for ( int i = 0; i < count; i++ )
        {
            //Trace::WriteLine("%s: %s", "LinuxFormattedPipeDriver.h - Write - _pipe",_pipe);

            //if ( _pipe.Write( pbytes, (uint32_t)size ) )
            //{
            //    writtenCount++;
            //}

            pbytes += size;
        }

        return writtenCount;
    }

    bool FormattedPipeDriverBase::CheckGenericPipeMessage( const uint8_t* pbuffer, uint32_t count, BaseProtocol::MessageFormat type )
    {
        if ( count < sizeof( BaseProtocol::FormattedMessage ) )
        {
            // Too small to tell
        }
        else
        {
            // This is cheating a bit, but it saves us the overhead of fully unpacking the
            // GenericPipeMessage when we're not really interested in the content - just the Header
            const BaseProtocol::FormattedMessage* pmessage = (const BaseProtocol::FormattedMessage*)pbuffer;
            if ( pmessage->Length != count )
            {
                // A protocol error
            }
            else if ( pmessage->Format != type )
            {
                // Some other type of message
            }
            else if (count > sizeof(IPCProtocol::GenericPipeMessage))
            {
                // Can't store it
                _DEBUG_ASSERT_(false);
            }
            else
            {
                // Success!
                return true;
            }
        }
        return false;
    };

    bool FormattedPipeDriverBase::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
    {
        if ( !CheckGenericPipeMessage( pbuffer, count, _type ) )
        {
            // Bad message or not the droid we're looking for - ignore
            return false;
        }
        else if ( _items.IsFull() )
        {
            // Ran out of room - toss it
            return false;
        }
        else
        {
            PipeDriverDatablock* pnext = _items.Head();
            _DEBUG_ASSERT_( pnext != nullptr );
            if ( pnext != nullptr )
            {
                memcpy( pnext->Data(), pbuffer, count );
                _items.Enqueue();
                // Only trigger the Rx Event if we need to
                if ( _pevent != nullptr )
                {
                    _pevent->Set();
                }
                return true;
            }
        }
        return false;
    }

}
}