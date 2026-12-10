/// XIUBusGuardian main class and loop.
///
/// @file   MainTask.cpp
/// @date   22/07/2016
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "XIUBusGuardian.h"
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
        InitialiseApplication<XIUBusGuardian>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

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
