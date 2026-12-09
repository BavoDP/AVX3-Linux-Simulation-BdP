/// Application Main class and high-priority processing loop
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SoftwareTick.h"

#include "HJHAL/HAL.h"

#include "ISO11783Comms/PDUBuffer.h"
#include "HJDataLinkComms/BusPort.h"
#include "HJNetworkComms/NetworkPort.h"

#include "CommandTask.h"
#include "OperatingConditionSTM.h"
#include "Watchdog.h"
#include "Measurements.h"

#include "JobRunner.h"
#include "Node.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HJIdentity/NodeIdentity.h"


// Defines & Macros

// Types
namespace AVX3
{
    uint16_t CommandThreadStackFree();
    uint16_t MainThreadStackFree();

    void MainThreadStackCheck();
    void CommandThreadStackCheck();

    /// Application Main class and loop.
    ///
    class MainTask
    {
    public:
        static void Init();
        static void Start();

        static const uint16_t StackSize = 2432;

        static HamJet::RTE::Blocking::EventGroup* pEventGroup;

        /// Handler for changes to the Operating Condition which we use to enable/disable the
        /// NVFileSystem erase protection.
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        static HamJet::Types::HJTypes::TimeInterval SlowestRunTime()
        {
            return _runner.SlowestRunTime();
        }

        static const char* SlowestDescription()
        {
            return _runner.SlowestDescription();
        }

        /// Handle a request for a file in the NV File System.
        /// This is primarily used by the Measurements backup/restore infrastructure,
        /// but is placed here in recognition that it will be used for other purposes in the future.
        ///
        /// @param fields               const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork        the network on which the request was received
        /// @param sourceAddress        the address from which the request was received
        /// @param destinationAddress   the address the request was directed at
        /// @param ack                  acknowledgement message that can be filled out by the function
        ///
        /// @return                     whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile)
        ///
        static bool HandleNVFileRequest( const HamJet::Protocols::HJProtocol::NVFileParameterPairs& fields,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                         HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        static constexpr bool _Trace = false;

        /// Private constructor as this is a static class
        MainTask() = default;
        ~MainTask() = default;

        /// Create the Node App and Initialise the Network
        ///
        template<typename NodeT>
        static void InitialiseApplication( HamJet::Drivers::HWMap::USARTPort debugUSART, HamJet::Drivers::HWMap::NVPort fileSystemNVPort )
        {
            InitialiseRTE( debugUSART );
            InitialiseServices( fileSystemNVPort );

            static NodeT node;
            InitialiseNodeApp( node );

            HamJet::Comms::Network::NetworkStack::Init( pEventGroup );
            node.NetworkStackDependentInit();

            StartCommandTask();
        }

        /// Do any special initialisation for Run Time Environment common to all AVX3 Node Applications
        ///
        static void InitialiseRTE( HamJet::Drivers::HWMap::USARTPort debugUSART );

        /// Do any special initialisation for Services common to all AVX3 Node Applications
        ///
        static void InitialiseServices( HamJet::Drivers::HWMap::NVPort fileSystemNVPort );

        /// Do any special initialisation for the Node App common to all AVX3 Node Applications
        ///
        static void InitialiseNodeApp( Node& node );

        /// Do everything required to Setup and Start the Command Task
        ///
        static void StartCommandTask();

        /// Start doing work
        ///
        static void StartDoingWork( IJob** pworkload );

        /// @attribute Trigger(MainTick, Periodic)
        ///
        static bool TimerTick( uint32_t tickCount, uint32_t& tickID );

        /// @attribute Trigger(MainPG, PG)
        ///
        static void PGTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// Get whether this task handles the given PGN.
        /// Automagically generated for each Node App.
        ///
        static bool PGTriggerHandles( const HamJet::Comms::ISO11783::PDU &pdu );

        /// @attribute Handler(MainPG, default)
        ///
        static void HandleUnknownPG( const HamJet::Comms::ISO11783::PDU& pdu );

        static HamJet::RTE::Timing::SoftwareTick* _pcommandTaskTick;

        static CommandTask::PDUInputQueue* _pprimaryRxQueue;
        static CommandTask::PDUInputQueue* _ploopbackQueue;

        static JobRunner _runner;

        // Main Task Jobs:
        class NetworkPortFlushJob : public IJob
        {
        public:
            explicit NetworkPortFlushJob( HamJet::Comms::Network::NetworkPortID networkPortID );

            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "NetworkPortFlush"; }

        private:
            HamJet::Comms::Network::NetworkPort& _network;
        };

        class HandlePDUFromNetworkJob : public IJob
        {
        public:
            // This job will only forward PDUs to the forwardingQueue if they pass the PDUIsRelevantFunction check.
            // Not supplying a function (with nullptr) means that all PDUs will be forwarded to the Forwarding Queue.
            using PDUIsRelevantFunction = bool( const HamJet::Comms::ISO11783::PDU& );
            // This function allows custom forwarding rules to be applied to an incoming PDUBuffer.
            // Returns 'handled' - if false the PDU will be passed through the normal forwarding rules;
            //      if true then the PDU is considered done and dusted and should not be considered for posting into the Forwarding Queue.
            // NOTE that this is by design so that extra Queues are allowed to overflow into the main Queue, but never the other way around...
            // The `wasForwarded` value is used purely for some nice Diagnostic messaging.
            using PDUManualForwardingFunction = bool( HamJet::Comms::ISO11783::PDUBuffer&, bool& wasForwarded );

            explicit HandlePDUFromNetworkJob( HamJet::Comms::Network::NetworkPortID networkPortID,
                                              CommandTask::PDUInputQueue* pforwardingQueue,
                                              PDUIsRelevantFunction* ppduisRelevantToForwardee =nullptr,
                                              PDUManualForwardingFunction* papplySpecialForwarding =nullptr );

            explicit HandlePDUFromNetworkJob( HamJet::Comms::ISO11783::IPDUBufferPort& networkPort,
                                              CommandTask::PDUInputQueue* pforwardingQueue,
                                              PDUIsRelevantFunction* ppduisRelevantToForwardee =nullptr,
                                              PDUManualForwardingFunction* papplySpecialForwarding =nullptr );

            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "PDUFromNetwork"; }

            void GetDescription( char* pdescription, uint32_t descriptionSize ) const override;

        private:
            HamJet::Comms::ISO11783::IPDUBufferPort& _network;
            CommandTask::PDUInputQueue* _pforwardingQueue;
            PDUIsRelevantFunction* _ppduisRelevantToForwardee;
            PDUManualForwardingFunction* _papplySpecialForwarding;

            // Record of the last PG processed, so that we can generate a useful description, if required
            uint32_t _lastPGN;
            HamJet::Protocols::ISO11783Protocol::Address _lastSourceAddress;
            HamJet::Protocols::ISO11783Protocol::Address _lastDestinationAddress;
            bool _lastForwarded;
        };

        class DiscardPDUFromNetworkJob : public IJob
        {
        public:
            explicit DiscardPDUFromNetworkJob( HamJet::Comms::Network::NetworkPortID networkPortID );

            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "DiscardPDU"; }

        private:
            HamJet::Comms::ISO11783::IPDUBufferPort& _network;
        };

        class HandleSystemTickJob : public IJob
        {
        public:
            HandleSystemTickJob() :
                _lastTickID( UINT32_MAX )
            {}

            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "SystemTick"; }

            void GetDescription( char* pdescription, uint32_t descriptionSize ) const override;

        private:
            uint32_t _lastTickID;
        };

        class TickCommandTaskJob : public IJob
        {
        public:
            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "TickCommandTask"; }

            void GetDescription( char* pdescription, uint32_t descriptionSize ) const override;
        };

        class FeedWatchdogJob : public IJob
        {
        public:
            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "FeedWatchdog"; }

        };
    };

}
// namespace AVX3
