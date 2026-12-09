/// PCU-Propulsion-Line-specific Application Main class and high-priority processing loop
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "PCUPropulsionLine.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;
using HamJet::Comms::ISO11783::PDUBuffer;
using HamJet::RTE::Collections::BufferQueue;
using HamJet::RTE::Blocking::Event;

using AVX3::CommandTask;


// Defines & Macros

// Types

// Class Implementation
namespace
{

CommandTask::PDUInputQueue* pbackupRxQueue = nullptr;
CommandTask::PDUInputQueue* plocalRxQueue = nullptr;

bool ForwardSystemNetwork0ToBackupOrLocal( PDUBuffer& pdu, bool& wasForwarded )
{
    // "Handled" = "NOT Relevant" : i.e. if it's not relevant we have "handled" it and it shouldn't be considered for passing to ANY queue...
    bool handled = !CommandTask::PDUIsRelevant( pdu.PDUContent );
    if ( !handled )
    {
        HWMap::CANPort canPort = static_cast<HWMap::CANPort>( pdu.PDUContent.SourceCANPort() );
        switch ( canPort )
        {
            case HWMap::CANPort::SystemRing:
            case HWMap::CANPort::PropulsionLine:
            case HWMap::CANPort::PeerMicroLinkTunnelA:
            case HWMap::CANPort::PeerMicroLinkTunnelB:
            case HWMap::CANPort::None:
                // Apply the normal forwarding via the Primary Queue by leaving `handled` as false
                break;
            case HWMap::CANPort::BackupMicroLink:
                if ( pbackupRxQueue != nullptr )
                {
                    // If this fails to queue, we will get a second chance with it as it might fit into the Primary Rx Queue...
                    handled = wasForwarded = pbackupRxQueue->Enqueue( pdu );
                }
                break;
            case HWMap::CANPort::LocalMicroLink:
                if ( plocalRxQueue != nullptr )
                {
                    // If this fails to queue, we will get a second chance with it as it might fit into the Primary Rx Queue...
                    handled = wasForwarded = plocalRxQueue->Enqueue( pdu );
                }
                break;
        }
    }
    return handled;
}

}
// anonymouse namespace


namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<PCUPropulsionLine>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        _TRACE_ASSERT_INFO_( NetworkStack::LoopbackPort() != nullptr, "PCUPropulsionLine requires a Loopback Port" );

        // This *should* have already been called in InitialiseApplication() (via StartCommandTask() ), but even if the order gets swapped, the
        // queues will now get set-up here...
        auto& rxQueues = NetworkStack::InterTaskPDUQueues( *CommandTask::pEventGroup );
        pbackupRxQueue = &( rxQueues.Item( (uint32_t)RxQueueID::Backup ) );
        plocalRxQueue = &( rxQueues.Item( (uint32_t)RxQueueID::Local ) );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork1 ),

            // Create this one with NO Relevancy Check as we will do that ourselves in `ForwardSystemNetwork0ToBackupOrLocal()` and stop
            // the message there if we're not interested in it...
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork0, _pprimaryRxQueue, nullptr, &ForwardSystemNetwork0ToBackupOrLocal ),
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( *(NetworkStack::LoopbackPort()), _ploopbackQueue ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
// namespace AVX3
