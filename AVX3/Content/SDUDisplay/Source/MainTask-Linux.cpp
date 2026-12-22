/// SDU Display main class and loop.
///
/// @file   MainTask.cpp
/// @date   21/07/2016
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "LinuxSDUDisplay.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;
using HamJet::Comms::Network::NetworkPortID;


// Defines & Macros

// Types

// Class Implementation


namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<SDUDisplay>( HWMap::USARTPort::Debug, HWMap::NVPort::Storage );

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
// namespace AVX3
