/// Defines NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
/// over a CANFrameBufferPort.
///

#pragma once

// Includes
#include "NetworkPort.h"
#include "HamRTime/Blocking/ISettable.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"

#include "ISO11783Comms/IPDUBufferPort.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/AddressClaimSTM.h"

#include "NMEA2000Comms/PDUForge.h"

#include "HJNetworkComms/NetworkPortDiagnostics.h"

#include "HJProtocol/Protocol.h"
#include "HJHAL/HAL.h"


// Defines

class TestNetworkOverCANPort;

namespace HamJet::Comms::Network
{
    class NetworkOverCANPort : public NetworkPort
    {
    public:
        /// Create a new NetworkOverCANPort
        ///
        /// @param  paddressClaimSTM       Pointer to the Address Claim STM. May be nullptr to claim no address (listen only).
        /// @param  framePort              Frame port that is wrapped by this class and used to read and write data.
        /// @param  txFramesWaitingEvent   Event to set when there are frames waiting to be sent.
        /// @param  txQueueCapacity        Capacity of the CAN Frame Tx Queue for this Port.
        /// @param fastPacketFormat        The format for encoding and decoding NMEA2000 Standard or
        ///                                NMEA2000-ish HJ Fast-Packets
        ///
        NetworkOverCANPort( HamJet::Comms::ISO11783::AddressClaimSTM* paddressClaimSTM,
                            HamJet::Comms::DataLink::ICANFrameBufferPort& framePort,
                            HamJet::RTE::Blocking::ISettable& txFramesWaitingEvent,
                            uint32_t txQueueCapacity,
                            HamJet::Comms::NMEA2000::FastPacketFormat fastPacketFormat = NMEA2000::FastPacketFormat::HJ );

        /// @see NetworkPort::Tick
        ///
        void Tick() override;

        /// @return  True if the framePort reports that there are frames available to fetch
        ///          or if the loopback queue contains PDUs, False otherwise.
        ///
        bool HasDataToFetch() override;

        /// @see NetworkPort::RequiresFlush
        ///
        /// A NetworkOverCANPort requires flushing if the framePort reports that there are frames on the send queue to be sent.
        ///
        bool RequiresFlush() override;

        /// @see NetworkPort::Flush
        ///
        /// Send the frame buffers stored in the PDU forge Frame-Buffer queue using the CANFrameBufferPort.
        /// Keep sending until the CANFrameBufferPort can no longer send.
        ///
        bool Flush() override;

        /// @return  True if the framePort has connected since last time this was called,
        ///          False otherwise.
        ///
        bool HasCommsConnected() override;

        /// Fetch a single PDU by fetching a frame from the frame port and using it to make a PDU.
        ///
        /// @return  A PDU that has been made from a fetched frame or set of frames from the framePort.
        ///          If a complete PDU is not able to be made from the fetched frame then it returns null.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* Fetch() override;

        /// Send a single PDU by converting it into frames and then sending the frames via the
        /// frame port.
        ///
        /// @param  pduBuffer  The PDU to send. This should contain an encoded parameter group along with
        ///              the transmit priority of that parameter group and if appropriate the destination
        ///              address for the parameter group. The source address will be set to the current
        ///              claimed address by this function.
        ///
        bool Send( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer ) override;

        /// Send a single PDU by converting it into frames and then sending the frames via the
        /// frame port with a specific address.
        ///
        /// @param  pduBuffer      The PDU to send. This should contain an encoded parameter group along with
        ///                        the transmit priority of that parameter group and if appropriate the destination
        ///                        address for the parameter group. The source address will be set to the current
        ///                        claimed address by this function.
        /// @param  sourceAddress  The address that the PDU is sent from. This breaks the address claim process
        ///                        and sends on the specified address regardless of who has claimed it.
        ///
        bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) override;

        /// Check the NMEA2000::PDUForge Fast-Packet PDU Maker to determine if the receive
        /// session needs to be timed out. If a valid frame has not been received within 750ms
        /// then the session needs to be aborted.
        ///
        void CheckFastPacketRxTimeout();

        /// Tick the NMEA2000::PDUForge Fast-Packet Frame Maker to determine if another batch
        /// of Fast-Packet frames should be sent. We send these in periodic batches to avoid:
        ///     a) requiring a LARGE amount of Frame Buffers
        ///     b) flooding the bus with our Fast-Packets
        ///     c) falling foul of the Bus Guardians
        ///
        void TickFastPacketTx();

        /// @see NetworkPortDiagnostics::PDUsUnfetched
        ///
        uint16_t PDUsUnfetched() const override { return _pdusUnfetched + _pduForge.PDUsUnfetched(); }

        /// @see NetworkPort::DumpCounters
        ///
        void DumpCounters() const override;

        /// @see NetworkPort::ConnectedModeInProgress
        ///
        bool ConnectedModeInProgress() const override { return _pduForge.ConnectedModeInProgress(); }

    protected:
        uint32_t _pdusUnfetched;
        HamJet::Comms::DataLink::ICANFrameBufferPort* _pframeBufferPort;
        HamJet::RTE::Blocking::ISettable& _txFramesWaitingEvent;
        HamJet::Comms::NMEA2000::PDUForge _pduForge;

        friend class ::TestNetworkOverCANPort;

    private:
        ISO11783::PDUBuffer* ProcessStandardFrameBuffer( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer );
        bool ProcessStandardFramePDU( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer );
    };

}

// Global data

// Macros

// Functions
