/// PCU Backup Control main class and loop.
///
/// @file   MainTask.cpp
/// @date   29/02/2016
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "PCUBackupControl.h"
#include "FrameTunnelManager.h"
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

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<PCUBackupControl>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        _TRACE_ASSERT_INFO_( NetworkStack::LoopbackPort() != nullptr, "PCUBackupControl requires a Loopback Port" );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork1 ),
            new NetworkPortFlushJob( NetworkPortID::BackupNetwork ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork0, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::BackupNetwork, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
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
