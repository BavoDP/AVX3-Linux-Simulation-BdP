/// Implementation of the NodeDataRetrievalSTM. This class inherits from
/// BaseNodeDataRetrievalSTM which is generated from a MagicDraw diagram.
/// This state machine is responsible for managing the retrieval of the full set of
/// NodeRecords and MemberMaps for this node and all of its members (if any).
/// It uses IndividualNodeDataRetrievalSTM to handle the retrieval of the records for
/// an individual node
///
/// Retrieved NodeRecords and MemberMaps are written into the pending directories of the
/// NodeDataStorage. This STM will call a success callback or a failure callback on completion
/// or timeout. It will not commit the pending records - it is up to the managing code to do this.
///

#pragma once

// Includes
#include <stdint.h>

#include "IndividualNodeDataRetrievalSTM.h"
#include "AVX3NodeDataStore/MemberMap.h"
#include "Generated/BaseNodeDataRetrievalSTM.h"


// Types

namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{
    class NodeDataRetrievalSTM : public BaseNodeDataRetrievalSTM
    {
    public:
        /// Constructor
        ///
        /// @param psuccessCallback         A function to be called when ALL retrieval has successfully completed
        /// @param pfailureCallback         A function to be called if retrieval is unsuccessful
        /// @param pgotNodeRecordCallback   A function to be called on retrieval of EACH Node Record (which is provided in the parameters)
        /// @param pgotMemberMapCallback    A function to be called on retrieval of EACH Member Map (which is provided in the parameters)
        ///
        NodeDataRetrievalSTM( HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback,
                              HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback,
                              IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* pgotNodeRecordCallback = nullptr,
                              IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* pgotMemberMapCallback = nullptr );

        /// Initialise - This has to be separate from the ctor as the Node doesn't know if it's a Registration Node until the Node itself has been
        /// constructed.
        ///
        /// @param isRegistrationNode   Whether this Node is the Registration Node for the System
        ///
        void Init( bool isRegistrationNode );

        /// Setup the STM for the Retrieval operationm, including the Leader Node from which to retrieve the Node Data.
        /// On dual network nodes the Leader may be seen on two addresses, so we decide which one when we are ready to submit requests.
        ///
        /// @param targetGUID           GUID of FIRST node to get Node Data for (usually this node)
        /// @param targetNodeNumber     NodeNumber of FIRST node to get Node Data for (usually this node)
        /// @param pleaderNode          Pointer to Leader Node to retrieve from (or nullptr if we are Leaderless)
        ///
        void Setup( HamJet::Types::HJTypes::GUID28 targetGUID, HamJet::Types::HJTypes::NodeNumber targetNodeNumber,
                    const HamJet::Models::SystemModels::AVX3::Node* pleaderNode );

        /// Report the estimated progress through the entire operation as a percentage
        ///
        HamJet::Types::HJTypes::PercentageShort Progress() const;

        /// Attempt to read a Member Map for the specified Node from NV if one exists.
        ///
        void LoadMemberMap( HamJet::Types::HJTypes::GUID28 myGUID, HamJet::Types::HJTypes::NodeNumber myNodeNumber );

        /// Attempt to map a Design Reference to a Unit GUID via the loaded Member Map.
        /// If no Member Map has been loaded or the target is not in the Map, 'GUID28::None' will be returned.
        ///
        /// @return  The Unit GUID corresponding to the Design Reference, or 'None'
        ///
        HamJet::Types::HJTypes::GUID28 MapToUnitGUID( HamJet::Types::AVX3Types::DesignReference target );

        /// Attempt to map a Unit GUID to a Design Reference via the loaded Member Map.
        /// If no Member Map has been loaded or the target is not in the Map, 'DesignReference::None' will be returned.
        ///
        /// @return  The Design Reference corresponding to the Unit GUID, or 'None'
        ///
        HamJet::Types::AVX3Types::DesignReference MapToDesignReference( HamJet::Types::HJTypes::GUID28 target );


        /// Handle the receipt of a NodeRecord message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param received     The received message
        /// @param pdu          Reference to the received PDU
        /// @param source       Source address
        ///
        void HandleNodeRecordMessage( const HamJet::Protocols::AVX3Protocol::NodeRecord& received,
                                      const HamJet::Comms::ISO11783::PDU& pdu,
                                      HamJet::Protocols::ISO11783Protocol::Address source );

        /// Handle the receipt of a MemberMap message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param received     The received message
        /// @param pdu          Reference to the received PDU
        /// @param source       Source address
        ///
        void HandleMemberMapMessage( const HamJet::Protocols::AVX3Protocol::MemberMap& received,
                                     const HamJet::Comms::ISO11783::PDU& pdu,
                                     HamJet::Protocols::ISO11783Protocol::Address source );

        /// Handle the receipt of a Cumulative Registration Update Data (CRUD) message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param received     The received message
        /// @param pdu          Reference to the received PDU
        /// @param source       Source address
        ///
        void HandleCRUDMessage( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& received,
                                const HamJet::Comms::ISO11783::PDU& pdu,
                                HamJet::Protocols::ISO11783Protocol::Address source );

        /// Handle the receipt of a Registration message.
        /// Not intended to be PGNHandler directly as this is not a static class
        ///
        /// @param received     The received message
        /// @param pdu          Reference to the received PDU
        /// @param source       Source address
        ///
        void HandleRegistrationMessage( const HamJet::Protocols::AVX3Protocol::Registration& received,
                                        const HamJet::Comms::ISO11783::PDU& pdu,
                                        HamJet::Protocols::ISO11783Protocol::Address source );

        /// Handle an error with a PG Request that we are running
        /// Not intended to be trigger Handler directly as this is not a static class
        ///
        /// @param pfailedRequest  Pointer to the group function wot failed
        ///
        void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfailedRequest );

    private:
        static constexpr bool _Trace = false;

        /// Function to be called by the IndividualNodeDataSTM on successful read of a Node Record
        ///
        /// @param ownerGUID        Unit GUID of the Node the Node Record is for
        /// @param ownerNodeNumber  Node Number of the Node the Node Record is for
        /// @param pdata            The retrieved Node Record Header + Data (already checked to be valid)
        /// @param length           Length (in bytes) of the retrieved Node Record Header + Data
        ///
        void NodeRecordRetrieved( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                                  uint8_t* pdata, uint32_t length );

        /// Function to be called by the IndividualNodeDataSTM on successful read of a Member Map
        ///
        /// @param ownerGUID        Unit GUID of the Node the Member Map is for
        /// @param ownerNodeNumber  Node Number of the Node the Member Map is for
        /// @param pdata            The retrieved Member Map Data (already checked to be valid)
        /// @param length           Length (in bytes) of the retrieved Member Map Data
        ///
        void MemberMapRetrieved( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                                 uint8_t* pdata, uint32_t length );

        /// Passes on signals emitted by the NodeDataRetrievalSTM to any handlers.
        ///
        /// @attribute Trigger(NodeDataRetrievalSTMSignal, Function)
        ///
        static void SignalEmitted( const NodeDataRetrievalSTM* psignallingClaimSTM, Signal signal );

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit( Signal signal ) const override;


        // Base STM implementation
        bool MoreToRetrieve() override;
        void DispatchSuccess() override;
        void DispatchFailure() override;
        void StartOwnDataRetrieval() override;
        void StartRetrieveData() override;
        void StopRetrievals() override;

        IndividualNodeDataRetrievalSTM _individualNodeDataRetrievalSTM;

        HamJet::Types::HJTypes::GUID28 _targetGUID;
        HamJet::Types::HJTypes::NodeNumber _targetNodeNumber;
        bool _initialised;
        bool _isRegistrationNode;
        bool _hasMembers;
        static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeRecordsPerSystem <= UINT8_MAX,
                       "NodeDataRetrievalSTM::_nextMemberIndex is too small - need a bigger size" );
        uint8_t _nextMemberIndex;
        bool _memberMapIsValid;
        // A local copy of the Target Node's Member Map for iterating over, and for Mapping
        MemberMap _memberMap;

        HamJet::RTE::Patterns::Functor<NodeDataRetrievalSTM, void> _individualRetrievalSuccessFunctor;
        HamJet::RTE::Patterns::Functor<NodeDataRetrievalSTM, void> _individualRetrievalFailureFunctor;
        IndividualNodeDataRetrievalSTM::GotValidNodeDataCallback<NodeDataRetrievalSTM> _individualGotNodeRecordFunctor;
        IndividualNodeDataRetrievalSTM::GotValidNodeDataCallback<NodeDataRetrievalSTM> _individualGotMemberMapFunctor;

        HamJet::RTE::Patterns::IFunctor0<void>* _psuccessCallback;
        HamJet::RTE::Patterns::IFunctor0<void>* _pfailureCallback;
        IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* _pgotNodeRecordCallback;
        IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* _pgotMemberMapCallback;

    };

}
}
}
}
