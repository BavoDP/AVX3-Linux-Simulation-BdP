/// XCIUControlInterface main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "XCIUControlInterface.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;
using HamJet::Comms::Network::NetworkPortID;


// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{
    void MainTask::Start()
    {
        InitialiseApplication<XCIUControlInterface>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

        _TRACE_ASSERT_INFO_( NetworkStack::LoopbackPort() != nullptr, "XCIUControlInterface requires a Loopback Port" );

        IJob* pworkload[] =
        {
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::SystemNetwork1 ),
            new NetworkPortFlushJob( NetworkPortID::ExternalNetwork0 ),
            new NetworkPortFlushJob( NetworkPortID::ExternalNetwork1 ),

            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork0, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::SystemNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::ExternalNetwork0, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
            new HandlePDUFromNetworkJob( NetworkPortID::ExternalNetwork1, _pprimaryRxQueue, &CommandTask::PDUIsRelevant ),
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
