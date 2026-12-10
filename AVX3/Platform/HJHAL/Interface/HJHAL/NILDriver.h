/// Base class definition for NIL Driver.
///
/// @file   NILDriver.h
/// @date   20/01/2016
///

#ifndef __NILDRIVER_H__
#define __NILDRIVER_H__

// Includes
#include <stdint.h>

#include "NILDriverDiagnostics.h"
#include "BaseProtocol/NIL.h"
#include "BaseProtocol/NILFrame.h"
#include "BaseProtocol/NILEncoderDecoder.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// A generic NIL (NIL isn't LIN) driver interface. The actual implementation
    /// is made available elsewhere.
    ///
    class NILDriver : public HamJet::Protocols::BaseProtocol::NIL, public NILDriverDiagnostics
    {
    public:

        /// NILDriver Constructor
        ///
        NILDriver() {}

        /// NILDriver Destructor
        ///
        virtual ~NILDriver() {}

        /// Write a single NILFrame using the NIL protocol.
        ///
        /// @param frame    The NIL frame to send
        ///
        /// @return         Returns true if the frame was sent successfully,
        ///                 false otherwise.
        ///
        virtual bool Write( const HamJet::Protocols::BaseProtocol::NILFrame& frame ) = 0;

        /// Read a single NIL frame from the queue of received frames.
        /// 
        /// @param into     Frame to copy receive data into
        ///
        /// @param tunnel   Stores the tunnel type of the message
        ///
        /// @return         Returns true if a frame was read from the driver
        ///                 rx queue, false otherwise.
        ///
        virtual bool Read( HamJet::Protocols::BaseProtocol::NILFrame& into, TunnelType tunnel ) = 0;

        /// @return  True if there are frames on the driver Rx queue to fetch,
        ///          false otherwise.
        ///
        virtual bool HasFramesToRead() = 0;

        virtual void DumpCounters() = 0;

    protected:
        static const uint8_t HeaderLength = 1 + 1 + 4;

        HamJet::Protocols::BaseProtocol::NILEncoderDecoder _encoderDecoder;

    };

} // namespace Drivers
} // namespace HamJet


#endif // __NILDRIVER_H__
