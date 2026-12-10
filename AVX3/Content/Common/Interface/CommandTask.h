/// Command Task
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Blocking/EventGroup.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/SoftwareTick.h"
#include "Watchdog.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "HamRTime/Collections/MinBufferQueue.h"

#include "HJProtocol/Protocol.h"
#include "JobRunner.h"


// Defines

// Defines & Macros

// Types
namespace AVX3
{
    class CommandTask
    {
    public:
        static void Init();

        using PDUInputQueue = HamJet::RTE::Collections::MinBufferQueue<HamJet::Comms::ISO11783::PDUBuffer>;

        static void Setup( HamJet::RTE::Timing::SoftwareTick* pticker,
                           HamJet::RTE::Collections::Vector<PDUInputQueue>& rxQueues,
                           PDUInputQueue* ploopbackQueue );

        static void Start();

        static const uint16_t StackSize = 3072;

        static HamJet::RTE::Blocking::EventGroup* pEventGroup;

        static HamJet::Types::HJTypes::TimeInterval SlowestRunTime()
        {
            return _runner.SlowestRunTime();
        }

        static const char* SlowestDescription()
        {
            return _runner.SlowestDescription();
        }

        /// Get whether this Task wants to handle the given PDU.
        ///
        static bool PDUIsRelevant( const HamJet::Comms::ISO11783::PDU &pdu );

    private:
        static void HandlePDU( const HamJet::Comms::ISO11783::PDU& pdu );

        /// Private / Deleted constructor as this is a static class
        CommandTask() = delete;
        ~CommandTask() = delete;

        static JobRunner _runner;

        // Command Task needs to customise its workload depending on the Setup
        static constexpr uint_fast8_t _MaximumJobs = 7;
        // MUST be initialized before MainTask Starts (as it will Lock the Heap)
        // +1 for End-Of-Array nullptr marker
        static IJob* _workload[_MaximumJobs + 1];

        static HamJet::RTE::Timing::SoftwareTick* _pticker;

        /// @attribute Trigger(CommandTick, Periodic)
        ///
        static bool CommandTick( uint32_t tickCount, uint32_t& tickID );

        /// @attribute Trigger(CommandPG, PG)
        ///
        static void PGTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// Get whether this task handles the given PGN.
        /// Automagically generated for each Node App.
        ///
        static bool PGTriggerHandles( const HamJet::Comms::ISO11783::PDU &pdu );

        /// @attribute Trigger(Request, PGRequest)
        ///
        static void RequestTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(ComplexRequest, PGComplexRequest)
        ///
        static void ComplexRequestTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(ComplexCommand, PGCommand)
        ///
        static void ComplexCommandTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// Where Unknown PGNs come to die...
        ///
        /// @attribute Handler(CommandPG, default)
        ///
        static void HandleUnknownPG( const HamJet::Comms::ISO11783::PDU& pdu );

        /// Command Task Jobs:
        class HandleSoftwareTickJob : public IJob
        {
        public:
            HandleSoftwareTickJob() :
                _lastTickID( UINT32_MAX )
            {}

            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "SoftwareTick"; }

            void GetDescription( char* pdescription, uint32_t descriptionSize ) const override;

        private:
            uint32_t _lastTickID;
        };

        class HandlePDUFromQueueJob : public IJob
        {
        public:
            explicit HandlePDUFromQueueJob( PDUInputQueue& queue );
            bool NeedsWork() override;
            bool DoWork() override;

            const char* Name() const override { return "PDUFromQueue"; }

            void GetDescription( char* pdescription, uint32_t descriptionSize ) const override;

        private:
            PDUInputQueue& _queue;

            // Record of the last PG processed, so that we can generate a useful description, if required
            uint32_t _lastPGN;
            HamJet::Protocols::ISO11783Protocol::Address _lastSourceAddress;
            HamJet::Protocols::ISO11783Protocol::Address _lastDestinationAddress;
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
