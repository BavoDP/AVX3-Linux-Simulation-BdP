/// Runs a group function against a target.
///
/// @file   GroupFunction.h
/// @date   11/04/16
///

#pragma once

// Includes
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/IPDUBufferPort.h"

#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "BaseProtocol/BaseParameterPairs.h"

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Collections/LinkedList.h"

namespace HamJet {
namespace Comms {
namespace NMEA2000 {

// Defines

// Types

    struct GroupFunctionTarget
    {
        uint32_t NetworkPortReference;
        HamJet::Protocols::ISO11783Protocol::Address Address;
    };

    /// Runs a group function against a target.
    ///
    /// @see Requestor, Commander
    ///
    class GroupFunction : public HamJet::RTE::Collections::LinkedListNode
    {
    public:
        /// Overall state of the function
        enum StateType
        {
            /// Just created and never used
            Idle,
            /// Currently running a function
            Running,
            /// Ran a function which succeeded
            Succeeded,
            /// Got an error from the target
            Error,
            /// No response from the target
            TimedOut
        };

        /// Destructor that automatically stops the function
        virtual ~GroupFunction();

        /// Called by the user when a matching PGN comes in.
        void Done();

        /// Cancel this function.  May be called at any time, even
        /// if the request hasn't been started.
        ///
        void Cancel();

        /// The current state of this request/command. Used by higher level applications to group requests/commands.
        ///
        StateType State() const { return _state; }

        bool IsRunning() const { return _state == StateType::Running; }

        /// Last error this request/command has had, one of:
        ///   - ErrorOK             last request worked fine
        ///   - ErrorUnknown        no requests have finished yet
        ///   - ErrorTimeout        last request timed out
        ///   - ErrorAccess         last request gave "access denied"
        ///   - ErrorAgain          responder busy, try again later
        ///   - ErrorNotSupported   PGN or request not supported
        ///   - ErrorInternal       address change occurred during the request
        ///
        ErrorNo LastError() const { return _lastError; }

        /// The PGN of this request/command
        uint32_t PGN() const { return _pgn; }

        /// The Network/Address we're requesting from / commanding to
        uint32_t NetworkPortReference() const { return _networkPortReference; }
        HamJet::Protocols::ISO11783Protocol::Address Address() const { return _address; }

        /// Called when an error occurs with any group function.
        ///
        /// @attribute Trigger(GroupFunctionError, Function)
        ///
        static void DispatchError(GroupFunction* pfunction);

        /// Called when any group function succeeds.
        ///
        /// @attribute Trigger(GroupFunctionSuccess, Function)
        ///
        static void DispatchSuccess(GroupFunction* pfunction);

        /// Helper method to determining the group function code of a received PDU, without having to unpack
        /// the whole PDU.
        ///
        static HamJet::Types::NMEA2000Types::GroupFunction GroupFunctionType( const HamJet::Comms::ISO11783::PDU& pdu );

    protected:
        /// The default retransmit time.  May be changed by the call to Start().
        static const uint16_t RetransmitTime = 1000;

        /// Create a new idle group function
        GroupFunction();

        /// Start a function running against a node.  Note that the
        /// supplied command fields must be usable for the life of the
        /// request as they may be sent multiple times.
        ///
        /// @param pgn      the PGN to request
        /// @param target   the network and address to run against
        /// @param pfields  fields to send in the function (optional for
        ///                 Requestor, required for Commander)
        /// @param timeout  the retransmission timeout in ms
        ///
        void StartInternal( uint32_t pgn, GroupFunctionTarget target,
                            HamJet::Protocols::BaseProtocol::BaseParameterPairs* pfields = nullptr,
                            uint16_t timeout =RetransmitTime );

        /// Called to stop a running function. Called when errors occur
        /// and when acknowledgements are received.
        ///
        void Stop();

        /// Called when an error occurs.  Override in derived classes to
        /// call the language specific callback.  Calls DispatchError() in
        /// the base version.
        ///
        virtual void OnError();

        /// Called when a a group function finishes.  Override in derived classes to
        /// call the language specific callback.
        ///
        virtual void OnSuccess();

        /// Called when this function is added to the managers list.  Used
        /// to maintain a reference in C#
        ///
        virtual void OnAdded();

        /// Called when this function is removed from the managers list.  Used
        /// to maintain a reference in C#
        ///
        virtual void OnRemoved();

        /// Pulled out into a function so that you can put a breakpoint on it
        void SetState(StateType value);

        /// Overridden by derived classes to actually send the message.
        /// Would be pure virtual but cannot have a List of an abstract class
        /// so it has a null implementation instead...
        virtual void Send()
        {
            _DEBUG_ASSERT_( false );
        };


        HamJet::Comms::ISO11783::IPDUBufferPort* _ppduPort;

        HamJet::Protocols::ISO11783Protocol::Address _address;
        uint32_t _networkPortReference;

        uint32_t _pgn;
        HamJet::Protocols::BaseProtocol::BaseParameterPairs* _pfields;
        StateType _state;
        ErrorNo _lastError;

    private:
        static const bool _Trace = false;
        static const uint8_t _Retries = 3;

        friend class GroupFunctionManager;

        void Begin();
        void Advance();
        void RefreshTimeout();

        void HandleTimeout();
        void HandleAcknowledge( const HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& msg );
        void HandleAcknowledge( const HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& msg );

        HamJet::RTE::Patterns::Functor<GroupFunction, void> _functor;
        HamJet::RTE::Timing::Timer _timer;
        uint8_t _tries;
        uint16_t _retransmitTime;


    };

// Global data

// Macros

// Functions

}
}
}
