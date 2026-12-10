/// Manager class providing the main point of access to the Node Data Storage.
/// Used to advertise the current Binding Key and to initiate Node Data retrieval when the System Key changes.
///

#pragma once

// Includes
#include <stdint.h>
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/GroupFunction.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Comms/PDU.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3Protocol/Protocol.h"
#include "HJFileSystem/FileSystem.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"

#include "AVX3NodeDataStore/NodeRecord.h"
#include "AVX3NodeDataStore/MemberMap.h"
#include "AVX3NodeDataStore/RegistrationData.h"


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Types

    // Forward declare NodeDataRetrievalSTM so we don't have to expose it
    class NodeDataRetrievalSTM;

    class NodeDataManager
    {
    public:
        // Callback Function definitions for receiving valid Node Records and Member Maps.
        // NOTE that the references to the data are NON-const - mess with it at your own risk!!!
        // There is no re-validation or checksum re-calculation after the callback. It is up to the callback to maintain validity of the data.
        using GotNodeRecordICallback = HamJet::RTE::Patterns::IFunctor<void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        NodeRecord::NodeRecordHeader&, uint32_t>;
        using GotNodeRecordFunction = HamJet::RTE::Patterns::Function<void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        NodeRecord::NodeRecordHeader&, uint32_t>;
        template<typename classT>
        using GotNodeRecordFunctor = HamJet::RTE::Patterns::Functor<classT, void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        NodeRecord::NodeRecordHeader&, uint32_t>;

        using GotMemberMapICallback = HamJet::RTE::Patterns::IFunctor<void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        MemberMap::MemberMapData&, uint32_t>;
        using GotMemberMapFunction = HamJet::RTE::Patterns::Function<void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        MemberMap::MemberMapData&, uint32_t>;
        template<typename classT>
        using GotMemberMapFunctor = HamJet::RTE::Patterns::Functor<classT, void, HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                        MemberMap::MemberMapData&, uint32_t>;


        /// Initialise the class.
        ///
        /// @param    pfileSystem                Pointer to an initialised FileSystem object, to be used for storing and retrieving node data.
        /// @param    packageVersion             Package Version of the currently running application.
        /// @param    isRegistrationNode         Whether this Node is the Registration Node for the System.
        /// @param    retrievalStandoffTime      The time to wait before initiating retrieval after the System Key changes.
        ///
        static void Init( HamJet::DataAccess::FileSystem* pfileSystem, PackageVersion packageVersion,
                          bool isRegistrationNode, uint32_t retrievalStandoffTime );

        /// Attempt to read the Node Record for the specified Node from NV and load in into a Node Record structure.
        ///
        /// @return  ErrorOK if the operation succeeded; ErrorNoEntry if the file could not be found; or ErrorInvalid if the file existed but was
        ///          too small
        ///
        static HamJet::RTE::Diagnostics::Error LoadNodeRecord( HamJet::Types::HJTypes::GUID28 myGUID, HamJet::Types::HJTypes::NodeNumber myNodeNumber,
                                                               uint8_t expectedVersion, HamJet::Data::Utilities::IPackable& targetStructure );

        /// Initiate the entire Node Data Retrieval operation from the designated provider ("Leader") Node
        ///
        static void FetchAll( HamJet::Types::HJTypes::GUID28 targetGUID, HamJet::Types::HJTypes::NodeNumber targetNodeNumber,
                              const HamJet::Models::SystemModels::AVX3::Node* pproviderNode, HamJet::Types::HJTypes::Key32 providersSystemKey,
                              HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback, HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback,
                              GotNodeRecordICallback* pgotNodeRecordCallback = nullptr,
                              GotMemberMapICallback* pgotMemberMapCallback = nullptr );

        /// Report the estimated progress through the entire Node Data Retrieval operation as a percentage
        ///
        static HamJet::Types::HJTypes::PercentageShort FetchProgress();


        /// Obtain the current Binding Key from the NodeRecord loaded by 'LoadNodeRecord()'.
        /// The System Key is formed from the combination (XOR) of the Binding Key and the package version of the running software.
        ///
        /// @return  The current Binding Key or 'None' if no Node Record is loaded
        ///
        static HamJet::Types::HJTypes::Key32 BindingKey() { return _myBindingKey; }

        /// Obtain the current Design Reference from the NodeRecord loaded by 'LoadNodeRecord()'.
        ///
        /// @return  The current Design Reference or 'None' if no Node Record is loaded
        ///
        static HamJet::Types::AVX3Types::DesignReference BindingDesignReference() { return _myDesignReference; }

        /// Attempt to map a Design Reference to a Unit GUID via the loaded Member Map.
        /// If no Member Map has been loaded or the target is not in the Map, 'GUID28::None' will be returned.
        ///
        /// @return  The Unit GUID corresponding to the Design Reference, or 'None'
        ///
        static HamJet::Types::HJTypes::GUID28 MapToUnitGUID( HamJet::Types::AVX3Types::DesignReference target );

        /// Attempt to map a Unit GUID to a Design Reference via the loaded Member Map.
        /// If no Member Map has been loaded or the target is not in the Map, 'Design Reference::None' will be returned.
        ///
        /// @return  The Design Reference corresponding to the Unit GUID, or 'None'
        ///
        static HamJet::Types::AVX3Types::DesignReference MapToDesignReference( HamJet::Types::HJTypes::GUID28 target );

        /// Obtain a flag indicating whether Registration is required.
        ///
        static bool RegistrationIsRequired();

        /// Obtain a flag indicating whether Registration Update Data is Available.
        ///
        static bool CumulativeRegistrationUpdateDataIsAvailable();


        /// Tick to start Node Data Retrieval operation after the standoff time has been reached.
        /// Ticked fast for the resolution only.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Handle Override Active - Node Data Store is write-locked if not Overridden
        ///
        /// @attribute Handler(OverrideActive, Function)
        ///
        static void HandleOverrideActive();

        /// Handle Override Cancelled - Node Data Store is write-locked if not Overridden
        ///
        /// @attribute Handler(OverrideCancelled, Function)
        ///
        static void HandleOverrideCancelled();

        /// Handle Stopped Active - Node Data Store is commit-locked if not Stopped
        ///
        /// @attribute Handler(StoppedActive, Function)
        ///
        static void HandleStoppedActive();

        /// Handle Stopped Cancelled - Node Data Store is commit-locked if not Stopped
        ///
        /// @attribute Handler(StoppedCancelled, Function)
        ///
        static void HandleStoppedCancelled();


        /// Handle an incoming NodeRecord message. Pass it down to the NodeDataRetrievalSTM to process.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord)
        ///
        static void HandleNodeRecordMessage( const HamJet::Protocols::AVX3Protocol::NodeRecord& received,
                                             const HamJet::Comms::ISO11783::PDU& pdu,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle an incoming MemberMap message. Pass it down to the NodeDataRetrievalSTM to process.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap)
        ///
        static void HandleMemberMapMessage( const HamJet::Protocols::AVX3Protocol::MemberMap& received,
                                            const HamJet::Comms::ISO11783::PDU& pdu,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle an incoming Cumulative Registration Update Data (CRUD) message. Pass it down to the NodeDataRetrievalSTM to process.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData)
        ///
        static void HandleCRUDMessage( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& received,
                                       const HamJet::Comms::ISO11783::PDU& pdu,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle an incoming Registration message. Pass it down to the NodeDataRetrievalSTM to process.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration)
        ///
        static void HandleRegistrationMessage( const HamJet::Protocols::AVX3Protocol::Registration& received,
                                               const HamJet::Comms::ISO11783::PDU& pdu,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


        /// Handle a command to Confirm the Registration Code.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        ///
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration)
        ///
        static bool HandleRegistrationCommand( const HamJet::Protocols::AVX3Protocol::RegistrationParameterPairs& fields,
                                               HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


        /// Handle a request for a node record.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord)
        ///
        static bool HandleNodeRecordRequest( const HamJet::Protocols::AVX3Protocol::NodeRecordParameterPairs& fields,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for a Member Mao.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap)
        ///
        static bool HandleMemberMapRequest( const HamJet::Protocols::AVX3Protocol::MemberMapParameterPairs& fields,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the current Cumulative Registration Update Data (CRUD).
        ///
        /// @param sourceNetwork    Network to send the response on
        /// @param sourceAddress    Address to send the response to
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return     whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData)
        ///
        static bool HandleCRUDRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                       HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a request for the current Registration data.
        ///
        /// @param sourceNetwork    Network to send the response on
        /// @param sourceAddress    Address to send the response to
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return     whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration)
        ///
        static bool HandleRegistrationRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                               HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle an error with a Requestor Group Function
        ///
        /// @attribute Handler(GroupFunctionError, Function)
        ///
        static void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    private:
        // True to turn debug/trace messages on.
        static constexpr bool _Trace = true;

        using GotValidNodeDataCallback = HamJet::RTE::Patterns::Function<void,
                                                                         HamJet::Types::HJTypes::GUID28&, HamJet::Types::HJTypes::NodeNumber,
                                                                         uint8_t*, uint32_t>;

        // Private constructor as this is a static class
        NodeDataManager() = delete;

        /// Indicate to any handlers that the binding key has been updated, and pass the new binding key.
        ///
        /// @attribute Trigger(BindingKeyUpdated, Function)
        ///
        static void BindingKeyUpdated( HamJet::Types::HJTypes::Key32 newBindingKey );

        /// Set write lock true/false (true on startup). When write locked, the
        /// NodeDataManager will not attempt to retrieve node data, and will not commit
        /// any pending node data. When write lock is disabled, the NodeDataManager will
        /// attempt to retrieve node data if appropriate, but will not commit pending
        /// record unless the commit lock is also disabled.
        ///
        /// @param lock  The new state of the write lock
        ///
        static void SetWriteLock( bool lock = true );

        /// Set commit lock true/false (true on startup). When commit locked, the
        /// NodeDataManager will not commit any pending node data (i.e. update the active node
        /// record from the pending). The NodeDataManager may attempt to retrieve node data
        /// whilst commit locked, depending on the state of the write lock.
        ///
        /// @param lock  The new state of the commit lock
        ///
        static void SetCommitLock( bool lock = true );


        // Callbacks for the state-machine to call
        static void RetrievalSucceeded();
        static void RetrievalFailed();
        static void NodeRecordRetrieved( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                                         uint8_t* pdata, uint32_t length );
        static void MemberMapRetrieved( HamJet::Types::HJTypes::GUID28& ownerGUID, HamJet::Types::HJTypes::NodeNumber ownerNodeNumber,
                                        uint8_t* pdata, uint32_t length );

        // Functors for the above callbacks
        static HamJet::RTE::Patterns::Function<void> _retrievalSucceeded;
        static HamJet::RTE::Patterns::Function<void> _retrievalFailed;
        static GotValidNodeDataCallback _retrievedNodeRecord;
        static GotValidNodeDataCallback _retrievedMemberMap;

        // Functors for Caller notification
        static HamJet::RTE::Patterns::IFunctor0<void>* _psuccessCallback;
        static HamJet::RTE::Patterns::IFunctor0<void>* _pfailureCallback;
        static GotNodeRecordICallback* _pgotNodeRecordCallback;
        static GotMemberMapICallback* _pgotMemberMapCallback;

        static NodeDataRetrievalSTM _retrievalSTM;

        static bool _writeLock;
        static bool _commitLock;

        static HamJet::Types::AVX3Types::DesignReference _myDesignReference;
        static HamJet::Types::HJTypes::Key32 _myBindingKey;
        static HamJet::Types::HJTypes::Key32 _systemKeyUnderRetrieval;

        // Wait for a certain duration after the System Key has changed before kicking off retrieval.
        // This is to minimise collisions and overall resource usage.
        static uint32_t _retrievalStandoffTime;
        static HamJet::RTE::Timing::ExpiryTimer _retrievalStandoffTimer;
    };

}
}
}
}
