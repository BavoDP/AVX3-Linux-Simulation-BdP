/// HRIU Remote Interface main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "HRIURemoteInterface.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using HamJet::Comms::Network::NetworkPortID;


// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<HRIURemoteInterface>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork ),
            new NetworkPortFlushJob( NetworkPortID::HandheldRemoteNetwork ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::HandheldRemoteNetwork, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
