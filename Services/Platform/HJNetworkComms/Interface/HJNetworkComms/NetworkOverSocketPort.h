/// Defines NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
/// over a Socket Driver
///

#pragma once

// Includes
#include "NetworkPort.h"
#include "HamRTime/Blocking/ISettable.h"

#include "HJHAL/SocketDriver.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/AddressClaimSTM.h"

#include "HJProtocol/Protocol.h"

// Defines

namespace HamJet {
namespace Comms {
namespace Network
{
    class NetworkOverSocketPort : public NetworkPort
    {
    public:
        /// Create a new NetworkOverSocketPort
        ///
        /// @param  paddressClaimSTM       A pointer to the Address Claim StateMachine.
        ///                                May be nullptr for no Address Claim.
        /// @param  socket                 Socket Driver that is wrapped by this class and used to read and write data.
        /// @param  txWaitingEvent         Event to set when there are PDUs waiting to be sent.
        /// @param  txQueueCapacity        Capcaity of the Tx Queue for this Port.
        ///
        NetworkOverSocketPort( HamJet::Comms::ISO11783::AddressClaimSTM* paddressClaimSTM,
                               HamJet::Drivers::SocketDriver& socket,
                               HamJet::RTE::Blocking::ISettable& txWaitingEvent,
                               uint32_t txQueueCapacity );

        /// @see NetworkPort::HasDataToFetch
        ///
        /// In this case, it will be whether there is any data waiting to be read from the underlying Socket.
        ///
        bool HasDataToFetch() override;

        /// @see NetworkPort::RequiresFlush
        ///
        /// A NetworkOverSocketPort requires flushing if there are PDUs on the send queue to be sent.
        ///
        bool RequiresFlush() override;

        /// @see NetworkPort::Flush
        ///
        /// Send the PDUBuffers stored in the send queue using the Socket.
        /// Keep sending until the queue is empty.
        ///
        bool Flush() override;

        /// @see NetworkPort::HasCommsConnected
        ///
        bool HasCommsConnected() override;

        /// @see NetworkPort::Fetch
        ///
        HamJet::Comms::ISO11783::PDUBuffer* Fetch() override;

        /// @see NetworkPort::Send
        ///
        bool Send( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer ) override;

        /// @see NetworkPort::SendFrom
        ///
        bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) override;

        /// @see NetworkPortDiagnostics::PDUsUnfetched
        ///
        uint16_t PDUsUnfetched() const override { return _pduUnfetched; }

    protected:
        HamJet::Drivers::SocketDriver& _socket;
        HamJet::RTE::Blocking::ISettable& _txWaitingEvent;
        HamJet::Comms::ISO11783::PDUBufferQueue _pduTxQueue;

    private:
        uint16_t _pduUnfetched;
    };

}
}
}
