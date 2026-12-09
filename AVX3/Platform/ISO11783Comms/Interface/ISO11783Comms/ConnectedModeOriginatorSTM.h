/// Connected Mode Originator
///
/// Originates ISO11783 "Connected Mode" connections. In the spec this is also
/// referred to as "Transport Protocol".
///
/// When given a PDU to send, the Originator will attempt to open a connection
/// with the receiver by sending a "Request to Send" (RTS) message. The
/// receiver will reply with a "Clear To Send" (CTS) if it can accept the
/// connection, or an "Abort" otherwise. The CTS specifies the number of
/// packets ("Transport Protocol Data Frame" PGs) that the Originator can send
/// at this stage. After the Originator has sent the number of packets
/// specified in the CTS, the receiver should send another CTS specifying the
/// packet number of the next packet to send, and the number of packets that
/// the Originator can send. This continues until all packets have been sent,
/// at which point the Receiver should send an EndOfMessageAck which completes
/// the connection.
///
/// The Originator will abort the connection if it doesn't get a CTS or Abort
/// or Ack for more than 1250 ms after sending an RTS or the last "cleared"
/// packet (T3 in the spec).
///
/// The Receiver will abort the connection if it doesn't get a data packet for
/// 1250 ms after sending a CTS (T2 in the spec) or 250 ms after the last data
/// packet if more are expected (T1 in the spec).
///
/// The spec also specifies that the Receiver may "pause" the transfer by
/// sending a CTS specifying to send 0 frames. This is supported by the
/// Originator but not currently used by the Receiver as it is not necessary.
///

#pragma once

#include "ISO11783Comms/ConnectedModeDefinitions.h"
#include "ISO11783Comms/BaseConnectedModeOriginatorSTM.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Comms/IParameterGroupSendFunctor.h"


namespace HamJet::Comms::ISO11783
{

    class ConnectedModeOriginatorSTM : public BaseConnectedModeOriginatorSTM
    {
    public:
        /// There is no "Tick" method because we know that Receiver won't
        /// request more packets per CTS than we can send in a cycle. This
        /// static_assert checks that this is the case.
        static_assert( ConnectedModeDefinitions::PacketsPerCTS <= ConnectedModeDefinitions::MaximumPacketsSentPerCycle,
        "The Receiver may ask for more packets per CTS than the Originator can send in one burst so we need a Tick method!" );

        /// Constructor
        ///
        /// @param ppgSendFunctor   A Functor that the Originator can use to send
        ///                         Parameter Groups. This is used to send control
        ///                         messages and the data packets themselves.
        ///
        explicit ConnectedModeOriginatorSTM( IParameterGroupSendFunctor& ppgSendFunctor );

        /// Handle a Connection Management message
        ///
        /// @param receivedFrame  The CAN frame buffer containing the connection management message.
        ///
        void HandleConnectionManagementMessage( HamJet::Comms::DataLink::CANFrameBuffer& receivedFrame );

        /// Send an encoded PDU parameter group using ISO11783 Connected Mode.
        ///
        /// @param toSend  The PDU to convert. This is expected to contain an encoded block
        ///                   of parameter group data and meta-data such as destination address.
        ///
        /// @return  True if the Originator was able to accept the PDU for sending
        ///          (this does not imply that the PDU was actually sent successfully).
        ///          False if the Originator is busy sending another PDU.
        ///
        bool Send( HamJet::Comms::ISO11783::PDUBuffer& toSend );

    private:
        /// The maximum time between sending an RTS and receiving a CTS, or
        /// between sending the last cleared packet and receiving the next CTS or ACK.
        /// This is called "T3" in the ISO11783 Spec.
        ///
        static const uint32_t _AbortTimeout = 1250;

        /// Time after which to abort the connection if no CTS is received
        /// following a CTS specifying 0 packets
        /// This is called "T4" in the ISO11783 Spec.
        ///
        static const uint32_t _AbortTimeoutPause = 550;

        /// Time since the last RTS or data frame before re-sending the CTS.
        ///
        static const uint32_t _RTSTimeout = 200;


        /// Helper functions
        void HandleClearToSend( HamJet::Comms::DataLink::CANFrameBuffer& receivedCTS );
        void SendAbort( HamJet::Protocols::ISO11783Protocol::Address destination, uint32_t pgn );


        /// State machine implementation

        /// Actions
        void Reset() override;
        void SendRTS() override;
        void AbortConnection() override;
        void SendData();

        /// Timer manipulation
        void StartAbortTimer() override;
        void StartAbortTimerPause() override;
        void StopAbortTimer() override;
        void StartRTSTimer();
        void StopRTSTimer() override;

        /// IStateMachine Changed() function implementation.
        /// Not used
        ///
        void Changed( State previous, State current ) const override {}

        /// IStateMachine Emit() function implementation.
        /// Not used
        ///
        void Emit( Signal signal ) const override {}

        static const bool _Trace = false;

        HamJet::Comms::ISO11783::PDUBuffer* _ppduToSend;

        HamJet::RTE::Patterns::Functor<ConnectedModeOriginatorSTM, void> _abortCallback;
        HamJet::RTE::Patterns::Functor<ConnectedModeOriginatorSTM, void> _rtsCallback;

        HamJet::RTE::Timing::Timer _abortTimer;
        HamJet::RTE::Timing::Timer _rtsTimer;

        IParameterGroupSendFunctor& _pgSendFunctor;

        uint8_t _nextPacketNumber;
        uint8_t _clearedToSendCount;
    };
}
