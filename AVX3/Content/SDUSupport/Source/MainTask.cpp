/// SDU Support main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "SDUSupport.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using HamJet::Comms::Network::NetworkPortID;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<SDUSupport>( HWMap::USARTPort::Debug, HWMap::NVPort::Storage );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork1 ),
            new NetworkPortFlushJob( NetworkPortID::SupportNetwork ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork0, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::SupportNetwork, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
