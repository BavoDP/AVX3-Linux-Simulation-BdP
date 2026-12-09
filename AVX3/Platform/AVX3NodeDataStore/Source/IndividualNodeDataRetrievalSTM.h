/// Implementation of the IndividualNodeDataRetrievalSTM.
/// This class inherits from  BaseIndividualNodeDataRetrievalSTM which is generated from a MagicDraw diagram.
/// This state machine is responsible for managing the retrieval of the NodeRecords and MemberMaps for an inidividual node.
///
/// Retrieved NodeRecords and MemberMaps are checked for validity and then notified back to the owner via Callbacks.
/// It is expected that the Callbacks will write these into the 'Pending' directories of the NodeDataStorage.
/// Retrieved Registration Data is checked for validity and then automagically written into the NodeDataStorage.
/// This STM will call a 'Success' callback or a 'Failure' callback on completion or timeout.
///

#pragma once

// Includes
#include <stdint.h>

#include "Generated/BaseIndividualNodeDataRetrievalSTM.h"

#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Comms/Requestor.h"
#include "ISO11783Comms/PDU.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HamRTime/Patterns/Functor.h"


// Types

namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{
    class IndividualNodeDataRetrievalSTM : public BaseIndividualNodeDataRetrievalSTM
    {
    public:
        // Callbacks for receiving valid Node Records and Member Maps
        // NOTE that the pointer to the data is NON-const - this is to allow changing it before it gets saved (i.e. for Unit Replacement).
        // However the callback is responsible for keeping this data correct - no more validity checking is done after the callback.
        // Mess with it at your own risk!!!
        using GotValidNodeDataICallback = HamJet::RTE::Patterns::IFunctor<void,
                                                                          HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                          uint8_t*, uint32_t>;
        template<typename T>
        using GotValidNodeDataCallback = HamJet::RTE::Patterns::Functor<T, void,
                                                                          HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                          uint8_t*, uint32_t>;

        /// Constructor
        ///
        /// @param psuccessCallback         A function to be called once all retrieval has successfully completed
        /// @param pfailureCallback         A function to be called if any part of the retrieval is unsuccessful
        /// @param pgotNodeRecordCallback   A function to be called on retrieval of the Node Record (which is provided in the parameters)
        /// @param pgotMemberMapCallback    A function to be called on retrieval of the Member Map (which is provided in the parameters)
        ///
        IndividualNodeDataRetrievalSTM( HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback,
                                        HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback,
                                        GotValidNodeDataICallback* pgotNodeRecordCallback = nullptr,
                                        GotValidNodeDataICallback* pgotMemberMapCallback = nullptr );

        /// Start retrieval of a specific node's record
        ///
        /// @param targetGUID           GUID of the node to retrieve
        /// @param targetNode           NodeNumber of the node to retrieve
        /// @param isRegistrationNode   Whether or not THIS Node is the Registration Node (only applicable for the local Node)
        ///
        void Retrieve( HamJet::Types::HJTypes::GUID28 targetGUID, HamJet::Types::HJTypes::NodeNumber targetNode,
                       bool isRegistrationNode );

        /// Handle the receipt of a NodeRecord message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param message  The received message
        /// @param pdu      Reference to the received PDU
        /// @param address  Source address
        ///
        void HandleNodeRecordMessage( const HamJet::Protocols::AVX3Protocol::NodeRecord& message,
                                      const HamJet::Comms::ISO11783::PDU& pdu,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle the receipt of a MemberMap message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param message  The received message
        /// @param pdu      Reference to the received PDU
        /// @param address  Source address
        ///
        void HandleMemberMapMessage( const HamJet::Protocols::AVX3Protocol::MemberMap& message,
                                     const HamJet::Comms::ISO11783::PDU& pdu,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddres );

        /// Handle the receipt of a Cumulative Registration Update Data (CRUD) message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param message  The received message
        /// @param pdu      Reference to the received PDU
        /// @param address  Source address
        ///
        void HandleCRUDMessage( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& message,
                                const HamJet::Comms::ISO11783::PDU& pdu,
                                HamJet::Protocols::ISO11783Protocol::Address sourceAddres );

        /// Handle the receipt of a Registration message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param message  The received message
        /// @param pdu      Reference to the received PDU
        /// @param address  Source address
        ///
        void HandleRegistrationMessage( const HamJet::Protocols::AVX3Protocol::Registration& message,
                                        const HamJet::Comms::ISO11783::PDU& pdu,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddres );

        /// Handle an error with a PG Request that we are running
        /// Not intended to be trigger Handler directly as this is not a static class
        ///
        /// @param pfailedRequest   Pointer to the group function wot failed
        ///
        void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfailedRequest );

        /// Set the Leader Node from which to retrieve the Node Data
        /// On dual network nodes the Leader may be seen on two addresses, so we decide which one when we are ready to submit requests.
        ///
        /// @param pleaderNode          Pointer to Leader Node to retrieve from (or nullptr if we are Leaderless)
        ///
        void SetLeader( const HamJet::Models::SystemModels::AVX3::Node* pleaderNode );

    private:
        /// True to turn debug/trace messages on.
        static constexpr bool _Trace = false;

        /// Requestor Retransmit timeout is set to 2 seconds to allow for
        /// the transfer or a large node record or memberlist. These can
        /// get to over 330 bytes, which can take over 1 second to transfer
        /// over WiFi.
        static const uint16_t _RequestorRetransmitTimeout = 2000;

        /// Requestor Retransmit timeout is higher for node record requests. Nodes with large node records (355 bytes for CCU) may take up to
        /// a second to send. The requests are queued in FSTool. It is possible that there are currently 3 items in the queue in FSTool
        /// and therefore the 2nd and the 3rd request will arrive late (to illustrate sending the 1st in the queue takes 1000ms, and the 2nd
        /// item in the queue will be sent another 1000ms and same for the 3rd item in the queue. Therefore the 3rd item in the queue will
        /// arrive around after 3 seconds it was sent). A larger timeout for node record retrieval will give enough time to wait for a response
        /// before sending another one.
        ///
        /// http://hamctl/trac/ticket/7606 - Binding is broken for CCU systems
        static const uint16_t _RequestorNodeRecordRequestRetransmitTimeout = 6000;

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit( Signal signal ) const override;

        bool ReceivedNodeRecordIsValid( const HamJet::Protocols::AVX3Protocol::NodeRecord& message );
        bool ReceivedMemberMapIsValid( const HamJet::Protocols::AVX3Protocol::MemberMap& message );

        // Base STM implementation
        bool HasMemberMap() override;
        bool IsRegistrationNode() override;
        void RequestMemberMap() override;
        void RequestNodeRecord() override;
        void RequestCRUD() override;
        void RequestRegistration() override;
        void ResetRetryCount() override;
        void DispatchFailure() override;
        void DispatchSuccess() override;
        void StopRequests() override;

        bool StoreCRUD( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& received );
        bool StoreRegistration( const HamJet::Protocols::AVX3Protocol::Registration& received );

        /// Get the preferred network to reach the given node
        ///
        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* PreferredNetwork( const HamJet::Models::SystemModels::AVX3::Node* pnode );

        const HamJet::Models::SystemModels::AVX3::Node* _pleaderNode;

        HamJet::Comms::NMEA2000::Requestor _requestor;
        HamJet::Types::HJTypes::GUID28 _targetGUID;
        HamJet::Types::HJTypes::NodeNumber _targetNodeNumber;
        bool _isRegistrationNode;
        bool _hasMembers;

        uint8_t _invalidCRCRetryCount;
        static constexpr uint_fast8_t _MaxDownloadRetryCount = 3;

        HamJet::RTE::Patterns::IFunctor0<void>* _psuccessCallback;
        HamJet::RTE::Patterns::IFunctor0<void>* _pfailureCallback;
        GotValidNodeDataICallback* _pgotNodeRecordCallback;
        GotValidNodeDataICallback* _pgotMemberMapCallback;
    };

}
}
}
}
