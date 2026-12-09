/// ESIUControlInterface main class and loop.
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

#include "HJInternetComms/InternetStack.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Threading/ThreadHelper.h"

// Node Specific Classes
#include "ESIUControlInterface.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Comms::Internet;
using HamJet::Comms::Network::NetworkPortID;
using HamJet::Comms::Network::NetworkStack;


// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{
    class FetchFrameFromInternetJob : public IJob
    {
    public:
        FetchFrameFromInternetJob( IPNetworkInterfaceID interfaceID )
            : _interface( *(InternetStack::NetworkInterface( interfaceID ) ) )
        {
            // InternetStack::NetworkInterface should NEVER return nullptr under normal circumstances.
            // Dereferencing it above without checking will cause a boot loop, but the circumstances are already abnormal
            // and no Diagnostics can help us so there's no point doing anything else.
        }

        bool NeedsWork() override { return _interface.HasFramesToFetch();  }

        bool DoWork() override { return _interface.Fetch(); }

        const char* Name() const override { return "FetchFrameFromInternet"; }

        void GetDescription( char* pdescription, uint32_t descriptionSize ) const override
        {
            StringHelper::Format( pdescription, descriptionSize, "Fetches IP frames from network interface and passes up the stack" );
        }

    private:
        HamJet::Comms::Internet::IPNetworkInterface& _interface;
    };

    void MainTask::Start()
    {
        InitialiseApplication<ESIUControlInterface>( HWMap::USARTPort::Debug, HWMap::NVPort::FRAM );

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

            new FetchFrameFromInternetJob( IPNetworkInterfaceID::Ethernet ),

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
// namespace AVX3
