/// Connected Mode Receiver
///
/// @see ConnectedModeOriginatorSTM
///

#pragma once

#include <stdint.h>

#include "ISO11783Comms/BaseConnectedModeReceiverSTM.h"
#include "ISO11783Comms/ConnectedModeDefinitions.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/IParameterGroupSendFunctor.h"


namespace HamJet::Comms::ISO11783
{
    class ConnectedModeReceiverSTM : public BaseConnectedModeReceiverSTM
    {
    public:
        /// Constructor
        ///
        /// @param pgSendFunctor    A functor that can be used to Send Parameter Groups to a given address.
        /// @param pactivityFunctor Optional callback invoked after a CTS is successfully sent.
        ///
        explicit ConnectedModeReceiverSTM( IParameterGroupSendFunctor& pgSendFunctor,
                                           IConnectedModeActivityFunctor* pactivityFunctor = nullptr );

        /// Handle an incoming DataTransferMessage. If a connection is already
        /// established, the receiver will attempt to add this to the incoming PDU.
        ///
        /// @param receivedDT  The CAN frame buffer to process.
        ///
        /// @return   True if as a result of the received message a complete PDU is ready
        ///           (this can be retrieved using GetPDU), false otherwise).
        ///
        bool HandleDataTransferMessage( HamJet::Comms::DataLink::CANFrameBuffer& receivedDT );

        /// Handle a Connection Management message
        ///
        /// @param receivedFrame  The CAN frame buffer containing the connection management message.
        ///
        void HandleConnectionManagementMessage( HamJet::Comms::DataLink::CANFrameBuffer& receivedFrame );

        /// Get a complete PDU that has been received via a connected mode transfer.
        /// The PDU buffer will be returned with a single active Claim - it is the responsibility
        /// of the caller to Release the claim once they are done with the PDU.
        ///
        /// Calling this method will cause the receiver to return to its Idle state ready to
        /// receive another message.
        ///
        /// @return  A fully populated PDU if there is one available, nullptr otherwise.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* GetPDU();

    private:
        /// Time (in ms) since the last CTS or data frame before re-sending the CTS
        /// if we didn't receive the expected response from the Originator
        ///
        static const uint32_t _CTSTimeout = 200;

        /// Delay (in ms) between receiving the last packet of a CTS burst that
        /// we asked for, before sending the next CTS to request the next CTS burst.
        /// This is needed to avoid hogging the bus, and to prevent issues with
        /// Bus Guardians filtering frames.
        ///
        static const uint32_t _InterCTSDelay = 50;

        /// The maximum time between sending a CTS and receiving a data packet
        /// This is called "T2" in the ISO11783 Spec.
        ///
        static const uint32_t _AbortTimeoutPostCTS = 1250;

        /// The maximum time between receiving a data packet and receiving the
        /// next one, if expected
        /// This is called "T1" in the ISO11783 Spec.
        ///
        static const uint32_t _AbortTimeoutPostData = 250;


        void HandleRequestToSend( HamJet::Comms::DataLink::CANFrameBuffer& receivedRTS );

        void SendAbort( uint32_t pgn, HamJet::Protocols::ISO11783Protocol::Address destination,
                                      HamJet::Protocols::ISO11783Protocol::Address source );

        void ClaimAndInitalisePDUBuffer( HamJet::Comms::DataLink::CANFrameBuffer& toSend,
                                         HamJet::Protocols::ISO11783Protocol::ConnectionModeRequestToSend& rtsMessage );


        /// State Machine implementation

        /// Guards
        bool MessageIsComplete() override;
        bool NewCTSNeeded() override;

        /// Actions
        void Reset() override;
        void SendCTS() override;
        void SendEOM() override;
        void AbortConnection() override;
        void ScheduleCTS() override;

        /// Timer actions
        void StartAbortTimerPostCTS() override;
        void StartAbortTimerPostData() override;
        void StopAbortTimer() override;
        void StartCTSTimer() override;
        void StopCTSTimer() override;

        /// IStateMachine Changed() function implementation.
        /// Not used
        ///
        void Changed( State previous, State current ) const override {}

        /// IStateMachine Emit() function implementation.
        /// Not used
        ///
        void Emit( Signal signal ) const override {}

        /// Convenience functions - these make the code more readable
        uint8_t ReceivedPacketCount() { return _nextExpectedPacketNumber - 1; }
        uint8_t RemainingPacketCount() { return _expectedPacketCount - ReceivedPacketCount(); }


        static const bool _Trace = false;

        HamJet::Comms::ISO11783::PDUBuffer* _pincomingPDU;

        HamJet::RTE::Patterns::Functor<ConnectedModeReceiverSTM, void> _abortCallback;
        HamJet::RTE::Patterns::Functor<ConnectedModeReceiverSTM, void> _ctsCallback;

        HamJet::RTE::Timing::Timer _abortTimer;
        HamJet::RTE::Timing::Timer _ctsTimer;

        IParameterGroupSendFunctor& _pgSendFunctor;
        IConnectedModeActivityFunctor* _pactivityFunctor;

        uint8_t _nextExpectedPacketNumber;
        uint8_t _expectedPacketCount;
        uint16_t _expectedByteCount;
    };
}
