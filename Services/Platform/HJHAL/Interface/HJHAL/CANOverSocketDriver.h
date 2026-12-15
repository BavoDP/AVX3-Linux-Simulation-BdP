/// Provides encoding and decoding between CAN and UDP.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/CANDriver.h"
#include "HJHAL/RingDriver.h"
#include "HJHAL/SocketDriver.h"
#include "IPCProtocol/Protocol.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{

    /// Provides encoding and decoding between CAN and UDP.
    ///
    class CANOverSocketDriver : public CANDriver
    {
    public:
        /// CANOverSocketDriver Constructor
        ///
        /// @param  socket  socket to use as the emulated can bus
        ///
        explicit CANOverSocketDriver( SocketDriver& socket );

        /// CANOverSocketDriver Constructor
        ///
        virtual ~CANOverSocketDriver() = default;

        /// @see    CANDriver::Send()
        virtual bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::Fetch()
        virtual bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::HasDataToFetch()
        virtual bool HasFramesToFetch() override;

        /// @see    CANDriver::DumpCounters()
        virtual void DumpCounters() override;

        /// @see    CANDriver::ApplyFilter()
        virtual void ApplyFilter( CANFrameFilter filter ) override;


    protected:
        /// Helper
        virtual SocketDriver* GetActiveSocket();

        static void CANMessageToFrame( HamJet::Protocols::BaseProtocol::CANFrame& to,
                                       const HamJet::Protocols::IPCProtocol::CANMessage& from,
                                       bool updateTimeStamp = true );
        static void CANFrameToMessage( HamJet::Protocols::IPCProtocol::CANMessage& to,
                                       const HamJet::Protocols::BaseProtocol::CANFrame& from,
                                       bool updateTimeStamp = true );

    private:
        SocketDriver& _socket;
    };

    class CANRingOverSocketDriver : public CANOverSocketDriver, public RingDriver
    {
    public:
        explicit CANRingOverSocketDriver( SocketDriver& socket ) :
            CANOverSocketDriver( socket )
        {
        }
    };

}
}
