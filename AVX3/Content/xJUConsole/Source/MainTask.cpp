/// xJUConsole main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Common AVX3

// Node Specific Classes
#include "xJUConsole.h"
#include "xJUCommon/Generated/HWMap.h"
#include "xJUCommon/Generated/NetworkMap.h"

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
        InitialiseApplication<xJUConsole>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
// namespace AVX3
