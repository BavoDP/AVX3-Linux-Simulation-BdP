/// Command Task (low-priority processing loop)
///

// Includes
#include "CommandTask.h"
#include "MainTask.h"

#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/GroupFunction.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Types::NMEA2000Types;


// Defines

// Types

// Local data
Blocking::EventGroup* AVX3::CommandTask::pEventGroup = nullptr;
AVX3::JobRunner AVX3::CommandTask::_runner( 10, AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime );
// NOTE: Pointers with 'static' storage duration are initialized to 'nullptr' - this is guaranteed by the language specification
AVX3::IJob* AVX3::CommandTask::_workload[] = { nullptr };

Timing::SoftwareTick* AVX3::CommandTask::_pticker = nullptr;


// Constant data

// Class Implementation

namespace AVX3
{
    void CommandTask::Init()
    {
        pEventGroup = Blocking::EventGroup::Create();
    }

    void CommandTask::Setup( SoftwareTick* pticker,
                             Collections::Vector<PDUInputQueue>& rxQueues,
                             PDUInputQueue* ploopbackQueue )
    {
        _pticker = pticker;

        // `_workload` MUST be initialized before MainTask Starts (as it will Lock the Heap)
        uint_fast8_t jobCount = 0;

        _workload[jobCount++] = new HandleSoftwareTickJob;
        // Do the Loopback FIRST - so we receive our own messages as quickly as possible
        if ( ploopbackQueue != nullptr )
        {
            _workload[jobCount++] = new HandlePDUFromQueueJob( *ploopbackQueue );
        }
        if ( rxQueues.Count() > 0 )
        {
            for ( auto& queue : rxQueues )
            {
                _workload[jobCount++] = new HandlePDUFromQueueJob( queue.Item() );
            }
            // We run TWO identical PDU handler Jobs for the Primary Queue so that we process PDUs at twice the rate of
            // Ticks (in the HandleSoftwareTickJob).
            // This matches our fastest message reception rate (more or less) and results in improved catch-up behaviour when the Command Task
            // gets behind.
            // http://hamctl/trac/ticket/7267
            _workload[jobCount++] = new HandlePDUFromQueueJob( rxQueues.Item( 0 ));
        }
        _workload[jobCount++] = new FeedWatchdogJob;
        // Ensure we have an End-of-array marker
        _TRACE_ASSERT_INFO_( jobCount <= _MaximumJobs, "Too many Jobs! `_MaximumJobs` is too small." );
    }


    void CommandTask::Start()
    {
        _runner.Run( pEventGroup, 250, _workload );
    }

    bool CommandTask::PDUIsRelevant( const HamJet::Comms::ISO11783::PDU& pdu )
    {
        return ( ( pdu.PGN() == ISO11783Protocol::PGNumber::PGNRequest ) ||
                 ( pdu.PGN() == NMEA2000Protocol::PGNumber::PGNRequestGroupFunction ) ||
                 PGTriggerHandles( pdu ) );
    }

    void CommandTask::HandlePDU( const HamJet::Comms::ISO11783::PDU& pdu )
    {
        if ( pdu.PGN() == ISO11783Protocol::PGNumber::PGNRequest )
        {
            RequestTrigger( pdu );
        }
        else if ( pdu.PGN() == NMEA2000Protocol::PGNumber::PGNRequestGroupFunction )
        {
            // Handle PGNRequestGroupFunction, PGNAcknowledgeGroupFunction and PGNCommandGroupFunction (which all have the same value)
            // The first payload byte of a GroupFunction PG is the _actual_ group function
            switch ( NMEA2000::GroupFunction::GroupFunctionType( pdu ) )
            {
                case GroupFunction::RequestMessage:
                    ComplexRequestTrigger( pdu );
                    break;

                case GroupFunction::CommandMessage:
                    ComplexCommandTrigger( pdu );
                    break;

                case GroupFunction::AcknowledgeMessage:
                    PGTrigger( pdu );
                    break;

                case GroupFunction::ReadFields:
                case GroupFunction::ReadFieldsReply:
                case GroupFunction::WriteFields:
                case GroupFunction::WriteFieldsReply:
                default:
                    // Not supported - do nothing
                    break;
            }
        }
        else
        {
            PGTrigger( pdu );
        }
    }

    /// Has attribute Handler(CommandPG, default)
    ///
    void CommandTask::HandleUnknownPG( const ISO11783::PDU& pdu )
    {
    }


    // Handle Software Tick Job:
    bool CommandTask::HandleSoftwareTickJob::NeedsWork()
    {
        return _pticker->HasTicked();
    }

    bool CommandTask::HandleSoftwareTickJob::DoWork()
    {
        // This code might look strange, but it is important to not use the _pticker to calculate runtime as it
        // will run behind real-time in high CPU-utilisation situations (which is what we are trying to find!)
        uint32_t startTick = SystemTick::GetTickCount();

        bool result = CommandTick( _pticker->GetTickCount(), _lastTickID );

        uint32_t runtime = SystemTick::GetTickCount() - startTick;
        Trace::WriteLineIf( runtime > 20, "DANGER!! %s too long! Runtime=%ums on tick %u", Name(), runtime, _lastTickID );

        return result;
    }

    void CommandTask::HandleSoftwareTickJob::GetDescription( char* pdescription, uint32_t descriptionSize ) const
    {
        StringHelper::Format( pdescription, descriptionSize, "%s tickID=%u", Name(), _lastTickID );
    }

    // HandlePDUFromQueueJob
    CommandTask::HandlePDUFromQueueJob::HandlePDUFromQueueJob( PDUInputQueue& queue ) :
        _queue( queue )
    { }

    bool CommandTask::HandlePDUFromQueueJob::NeedsWork()
    {
        return ( _queue.Count() > 0 );
    }

    bool CommandTask::HandlePDUFromQueueJob::DoWork()
    {
        // Dequeue a PDU WITHOUT releasing the queue's claim on it
        ISO11783::PDUBuffer* ppduBuffer = _queue.Dequeue();

        if ( ppduBuffer == nullptr )
        {
            return false;
        }
        else
        {
            // Record this PG's info, in case we need to generate a description
            _lastPGN = ppduBuffer->PDUContent.PGN();
            _lastSourceAddress = ppduBuffer->PDUContent.SourceAddress();
            _lastDestinationAddress = ppduBuffer->PDUContent.DestinationAddress();

            uint32_t startTick = SystemTick::GetTickCount();

            HandlePDU( ppduBuffer->PDUContent );

            uint32_t runtime = SystemTick::GetTickCount() - startTick;
            Trace::WriteLineIf( runtime > 20, "DANGER!! %s too long! Runtime=%ums for PDU=%u, Source=%d, Dest=%d",
                                Name(), runtime, ppduBuffer->PDUContent.PGN(),
                                ppduBuffer->PDUContent.SourceAddress(), ppduBuffer->PDUContent.DestinationAddress() );

            // NOW Command Task is finished with the PDU so release the claim on it
            // -:BQUSERCLAIM:- Release the claim we DIDN'T release at Dequeue() above...
            ppduBuffer->ReleaseClaim();
            return true;
        }
    }

    void CommandTask::HandlePDUFromQueueJob::GetDescription( char* pdescription, uint32_t descriptionSize ) const
    {
        StringHelper::Format( pdescription, descriptionSize, "%s PGN=%u, source=%d, destination=%d",
                              Name(), _lastPGN, _lastSourceAddress, _lastDestinationAddress );
    }

    // Feed Watchdog Job:
    bool CommandTask::FeedWatchdogJob::NeedsWork()
    {
        return true;
    }

    bool CommandTask::FeedWatchdogJob::DoWork()
    {
        Watchdog::Feed( Watchdog::FoodType::Command );
        CommandThreadStackCheck();

        return false;
    }

}
// namespace AVX3
