/// Application Main class and high-priority processing loop
///

// Includes
#include "MainTask.h"
#include "OperatingConditionManager.h"
#include "Pacemaker.h"
#include "MembershipManager.h"
#include "NodeIdentity.h"
#include "PerformanceMonitor.h"
#include "FaultMonitor.h"

#include "HamRTime/Threading/Thread.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Diagnostics/StackChecker.h"
#include "HamRTime/Utilities/StringHelper.h"

#include "HJFileSystem/FileSystemManager.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJTypes/Convert.h"


using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;

using HamJet::RTE::Timing::SystemTick;
using HamJet::RTE::Timing::SoftwareTick;
using HamJet::RTE::Memory::SystemHeap;
using HamJet::RTE::Math::GlobalRandom;

using HamJet::Types::HJTypes::NodeNumber;

using HamJet::Repositories::System::AVX3Node::NodeDataManager;

using namespace HamJet::Repositories::System;
using namespace HamJet::Characteristics;


namespace AVX3
{
    // Types
    using WriterFunc = Functor<USARTDriver, int, const uint8_t*, uint32_t>;
    using FlusherFunc = Functor<USARTDriver, void>;
    using GetMicrosecondsFunc = Function<uint32_t>;


    // Local data
    EventGroup* MainTask::pEventGroup = nullptr;
    AVX3::JobRunner MainTask::_runner( 10, AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime );
    SoftwareTick* MainTask::_pcommandTaskTick = nullptr;
    CommandTask::PDUInputQueue* MainTask::_pprimaryRxQueue = nullptr;
    CommandTask::PDUInputQueue* MainTask::_ploopbackQueue = nullptr;
}

namespace
{
    CheckableStack<AVX3::CommandTask::StackSize> commandThreadStack;
}


// Constant data

// Class Implementation

namespace AVX3
{
    uint16_t CommandThreadStackFree()
    {
        return StackChecker::BytesFree( &commandThreadStack );
    }

    void CommandThreadStackCheck()
    {
        _TRACE_ASSERT_( !StackChecker::CheckGuards( &commandThreadStack ) );
    }

    void MainTask::Init()
    {
        pEventGroup = EventGroup::Create();

        Watchdog::Init( ( 1 << Watchdog::FoodType::Main ) | ( 1 << Watchdog::FoodType::Command ) );

        CommandTask::Init();
    }

    void MainTask::InitialiseRTE( HWMap::USARTPort debugUSART )
    {
        static WriterFunc write = WriterFunc( HAL::USARTPort( debugUSART ), &USARTDriver::Write );
        static FlusherFunc flush = FlusherFunc( HAL::USARTPort( debugUSART ), &USARTDriver::Flush );
        static GetMicrosecondsFunc getMicroseconds = GetMicrosecondsFunc( uPDriver::Microseconds );
        Trace::Init( &write, &flush, &getMicroseconds );
    }

    void MainTask::InitialiseServices( HWMap::NVPort fileSystemNVPort )
    {
        NodeIdentity::Init( HAL::GetDeviceGUID() );
        Trace::WriteLine( "UnitGUID=%u, NodeNumber=%u\r\n", Identity::NodeIdentity::UnitGUID().BaseValue(),
                          Identity::NodeIdentity::NodeNumber().BaseValue() );

        FileSystemManager::Init( HAL::NVPort( fileSystemNVPort ),
                                 PerformanceMonitor::Diagnostic( PerformanceMonitor::DedicatedSlot::FileSaveTime ) );

        // While it is part of the RTE, for AVX3 the Global Random depends on the NodeIdentity Service for a unique seed, so is initialised here.
        GlobalRandom.SetSeed( static_cast<uint32_t>( HJTypes::Convert::ToNodeGUID( Identity::NodeIdentity::UnitGUID(),
                                                                                   Identity::NodeIdentity::NodeNumber() ) ) );
    }

    void MainTask::InitialiseNodeApp( Node& node )
    {
        // Try to load the current Node Record (if there is one)
        Node::LoadNodeRecord();
    }

    void MainTask::StartCommandTask()
    {
        // Create our normal priority 'Command' thread
        static Event commandTaskTickEvent = CommandTask::pEventGroup->MakeEvent();
        static SoftwareTick commandTaskTick( &commandTaskTickEvent );
        _pcommandTaskTick = &commandTaskTick;

        // Create our inter-thread PDU queues:
        auto& rxQueues = NetworkStack::InterTaskPDUQueues( *CommandTask::pEventGroup );
        //  There is ALWAYS at least one queue in this vector - the Primary one...
        _pprimaryRxQueue = &( rxQueues.Item( 0 ) );
        _ploopbackQueue = NetworkStack::LoopbackPDUQueue( *CommandTask::pEventGroup );

        CommandTask::Setup( _pcommandTaskTick, rxQueues, _ploopbackQueue );

        Thread0* pcommandThread = Thread0::Create( *new Function<void>( &CommandTask::Start ), &commandThreadStack );
        pcommandThread->Start( "Command", ThreadPriority::Normal );
    }

    void MainTask::StartDoingWork( IJob** pworkload )
    {
        // Lock the system heap: no 'new' calls allowed from here on out
        SystemHeap::Lock();
        // Make one final check for Critical Faults now that everything is Initialised (some Critical Faults don't become apparent until
        // after the Hardware was been configured)
        FaultMonitor::Poll( true );

        OperatingConditionManager::FunctionsInitialised();
        // We are initialised - set the 'RESET Boot Delay' to a single 500 ms period
        uPDriver::GetInstance()->SetResetBootDelay( 1 );

        _runner.Run( pEventGroup, 250, pworkload );
    }

    void MainTask::HandleUnknownPG( const PDU& pdu )
    {
        (void)pdu;
    }

    void MainTask::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                            OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
    {
        Trace::WriteLine("OpCondSTM: %u => %u", (uint32_t)previous, (uint32_t)current);
        if ( psignallingSTM->SubstateOfNonFunctional( current ) || psignallingSTM->SubstateOfNonParticipating( current ) )
        {
            // We are 'Stopped' or otherwise in Non-Participating or Non-Functional -
            // Allow the NV to be erased if required...
            FileSystemManager::SetNVFileSystemEraseProtection( false );
        }
        else if ( psignallingSTM->SubstateOfOperational( current ) )
        {
            // In a sub-state of Operational - DON'T allow the NV to be erased...
            FileSystemManager::SetNVFileSystemEraseProtection( true );
        }
        else if ( ( current == OperatingConditionSTM::State::Reset ) || ( current == OperatingConditionSTM::State::Init ) )
        {
            // Either Init or Reset - no changes to NV state necessary
        }
        else
        {
            // State missing from logic!
            _DEBUG_ASSERT_( true );
        }
    }

    bool MainTask::HandleNVFileRequest( const HJProtocol::NVFileParameterPairs& fields,
                                        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                        ISO11783Protocol::Address destinationAddress,
                                        NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        // NV File Requests MUST be to a specific address - can't be to 'Broadcast' or 'Null Address'
        if ( destinationAddress > ISO11783Protocol::AddressLast )
        {
            // DO NOT ACKNOWLEDGE! Simply ignore it and hope it goes away...
            Trace::WriteLineIf( _Trace, "%s: IGNORED!!!", __FUNCTION__ );
            return false;
        }

        // Maximum file size is given by Block::BlockCapacity
        uint8_t content[Block::BlockCapacity];
        HJProtocol::NVFile msg;

        if ( FileSystemManager::ProcessNVFileRequest( fields, ack, content, msg ) )
        {
            Trace::WriteLineIf( _Trace, "%s: ProcessNVFileRequest returned ack=%s", __FUNCTION__, ToString( ack.PGNErrorCode ) );

            if ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK )
            {
                // Send an NVFile PG
                NetworkService::Send( &msg, sourceNetwork, sourceAddress );

                // But don't send any ack
                return false;
            }
            else
            {
                // Send the ack, generated by ProcessNVFileRequest(), as is
                return true;
            }
        }
        else
        {
            Trace::WriteLineIf( _Trace, "% s: ProcessNVFileRequest returned false", __FUNCTION__ );

            // Don't respond with anything
            return false;
        }
    }

    // Send Frames Job:
    MainTask::NetworkPortFlushJob::NetworkPortFlushJob( NetworkPortID networkPortID ) :
        _network( *( NetworkStack::NetworkPort( networkPortID ) ) )
    {
        // NetworkStack::NetworkPort should NEVER return nullptr under normal circumstances.
        // Dereferencing it above without checking will cause a boot loop, but the circumstances are already abnormal
        // and no Diagnostics can help us so there's no point doing anything else.
    }

    bool MainTask::NetworkPortFlushJob::NeedsWork()
    {
        return _network.RequiresFlush();
    }

    bool MainTask::NetworkPortFlushJob::DoWork()
    {
        return _network.Flush();
    }


    // Handle PDU From Network Job:
    MainTask::HandlePDUFromNetworkJob::HandlePDUFromNetworkJob( NetworkPortID networkPortID,
                                                                CommandTask::PDUInputQueue* pforwardingQueue,
                                                                PDUIsRelevantFunction* ppduisRelevantToForwardee /*=nullptr*/,
                                                                PDUManualForwardingFunction* papplySpecialForwarding /*=nullptr*/ ) :
        _network( *( NetworkStack::NetworkPort( networkPortID ) ) ),
        _pforwardingQueue( pforwardingQueue ),
        _ppduisRelevantToForwardee( ppduisRelevantToForwardee ),
        _papplySpecialForwarding( papplySpecialForwarding )
    {
        // NetworkStack::NetworkPort should NEVER return nullptr under normal circumstances.
        // Dereferencing it above without checking will cause a boot loop, but the circumstances are already abnormal
        // and no Diagnostics can help us so there's no point doing anything else.
    }

    MainTask::HandlePDUFromNetworkJob::HandlePDUFromNetworkJob( IPDUBufferPort& networkPort,
                                                                CommandTask::PDUInputQueue* pforwardingQueue,
                                                                PDUIsRelevantFunction* ppduisRelevantToForwardee /*=nullptr*/,
                                                                PDUManualForwardingFunction* papplySpecialForwarding /*=nullptr*/ ) :
        _network( networkPort ),
        _pforwardingQueue( pforwardingQueue ),
        _ppduisRelevantToForwardee( ppduisRelevantToForwardee ),
        _papplySpecialForwarding( papplySpecialForwarding )
    {
    }

    bool MainTask::HandlePDUFromNetworkJob::NeedsWork()
    {
        // Ensure there is space in the PDU pool for the network stack to do it's job ... if there is not spare PDU buffers,
        // the behaviour would otherwise be to pull received can frames from the incoming buffer, and then throw it away
        // because the stack can't process it ...
        return (PDUPool::FreeCount() > 0) && _network.HasDataToFetch();
    }

    bool MainTask::HandlePDUFromNetworkJob::DoWork()
    {
        PDUBuffer* ppdu = _network.Fetch();

        if ( ppdu == nullptr )
        {
            // No more PDUs to process
            return false;
        }
        else
        {
            // Record this PG's info, in case we need to generate a description
            _lastPGN = ppdu->PDUContent.PGN();
            _lastSourceAddress = ppdu->PDUContent.SourceAddress();
            _lastDestinationAddress = ppdu->PDUContent.DestinationAddress();

            _lastForwarded = false;
            // See if we should pass the PDU to the next Task for non-real-time message processing...
            // If we don't do any "special forwarding" and there IS a Queue to forward into, proceed...
            if ( ( (_papplySpecialForwarding == nullptr) || !(*_papplySpecialForwarding)( *ppdu, _lastForwarded ) ) &&
                 ( _pforwardingQueue != nullptr ) )
            {
                // No relevancy check means always forward the PDU...
                if ( (_ppduisRelevantToForwardee == nullptr) || (*_ppduisRelevantToForwardee)( ppdu->PDUContent ) )
                {
                    _lastForwarded = _pforwardingQueue->Enqueue( *ppdu );
                }
            }

            // Do any Main Task hard-real-time message processing
            PGTrigger( ppdu->PDUContent );
            // -:LOOPBACKCLAIM:-
            // -:ISOPDUMAKERPDUOWNERCLAIM:-
            // -:NMEAPDUMAKERPDUOWNERCLAIM:-
            // -:NPPROPPDUOWNERCLAIM:-
            // -:NETOVERUDPPORTPDUOWNERCLAIM:-
            // Main Task is finished with the PDU so release the claim on it
            ppdu->ReleaseClaim();

            return true;
        }
    }

    void MainTask::HandlePDUFromNetworkJob::GetDescription( char* pdescription, uint32_t descriptionSize ) const
    {
        StringHelper::Format( pdescription, descriptionSize, "%s PGN=%u, source=%d, destination=%d, forwarded=%d",
                              Name(), _lastPGN, _lastSourceAddress, _lastDestinationAddress, _lastForwarded );
    }

    // Discard PDU From Network Job
    MainTask::DiscardPDUFromNetworkJob::DiscardPDUFromNetworkJob( NetworkPortID networkPortID ) :
        _network( *( NetworkStack::NetworkPort( networkPortID ) ) )
    {
        // NetworkStack::NetworkPort should NEVER return nullptr under normal circumstances.
        // Dereferencing it above without checking will cause a boot loop, but the circumstances are already abnormal
        // and no Diagnostics can help us so there's no point doing anything else.
    }

    bool MainTask::DiscardPDUFromNetworkJob::NeedsWork()
    {
        return _network.HasDataToFetch();
    }

    bool MainTask::DiscardPDUFromNetworkJob::DoWork()
    {
        PDUBuffer* ppdu = _network.Fetch();

        if ( ppdu == nullptr )
        {
            // No more PDU's to process
            return false;
        }
        else
        {
            // Stop right there! Discard the PDU rather than processing it.
            // -:ISOPDUMAKERPDUOWNERCLAIM:-
            // -:NMEAPDUMAKERPDUOWNERCLAIM:-
            // -:NPPROPPDUOWNERCLAIM:-
            // Main Task is finished with the PDU so release the claim on it
            ppdu->ReleaseClaim();

            return true;
        }
    }


    // Handle System Tick Job:
    bool MainTask::HandleSystemTickJob::NeedsWork()
    {
        return SystemTick::HasTicked();
    }

    bool MainTask::HandleSystemTickJob::DoWork()
    {
        return TimerTick( SystemTick::GetTickCount(), _lastTickID );
    }

    void MainTask::HandleSystemTickJob::GetDescription( char* pdescription, uint32_t descriptionSize ) const
    {
        StringHelper::Format( pdescription, descriptionSize, "%s tickID=%u", Name(), _lastTickID );
    }


    // Handle Tick Command Task Job:
    bool MainTask::TickCommandTaskJob::NeedsWork()
    {
        return SystemTick::HasTicked();
    }

    bool MainTask::TickCommandTaskJob::DoWork()
    {
        _pcommandTaskTick->Tick();
        // Only ever tick the Software tick one tick at a time
        return false;
    }

    void MainTask::TickCommandTaskJob::GetDescription( char* pdescription, uint32_t descriptionSize ) const
    {
        StringHelper::Format( pdescription, descriptionSize, "%s tick=%u", Name(), _pcommandTaskTick->GetTickCount() );
    }


    // Feed Watchdog Job:
    bool MainTask::FeedWatchdogJob::NeedsWork()
    {
        return true;
    }

    bool  MainTask::FeedWatchdogJob::DoWork()
    {
        Watchdog::Feed( Watchdog::FoodType::Main );
        MainThreadStackCheck();

        return false;
    }

}
// namespace AVX3
