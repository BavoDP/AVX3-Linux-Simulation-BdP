/// Application Main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "DPIUExternalInterface.h"
#include "GPIUCommon/Generated/HWMap.h"
#include "GPIUCommon/Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using HamJet::Comms::Network::NetworkPortID;


// Class Implementation

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<DPIUExternalInterface>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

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
