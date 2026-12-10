/// LCULocalControl main class and loop.
///
/// @file   MainTask.cpp
/// @date   20/11/2018
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Common AVX3

// Node Specific Classes
#include "LCULocalControl.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

// Common Services
using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;


// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<LCULocalControl>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork1 ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork0, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
// namespace AVX3
