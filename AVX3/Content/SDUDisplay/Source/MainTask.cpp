/// SDU Display main class and loop.
///
/// @file   MainTask.cpp
/// @date   21/07/2016
///

// Includes
#include "MainTask.h"
#include "CommandTask.h"

// Node Specific Classes
#include "SDUDisplay.h"
#include "GUI/GUIManager.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;
using HamJet::Comms::Network::NetworkPortID;


// Defines & Macros

// Types

// Class Implementation

namespace
{
    class HandleMessageFromGUIJob : public AVX3::IJob
    {
    public:
        HandleMessageFromGUIJob() :
            _guiPipeDriver( *HAL::PipePort( HWMap::PipePort::GUI ) )
        {}

        bool NeedsWork() override
        {
            return _guiPipeDriver.HasReceiveData();
        }

        bool DoWork() override
        {
            constexpr uint8_t bufsize = 50;
            uint8_t msg[bufsize];
            _lastSize = _guiPipeDriver.Read( msg, bufsize );
            if ( _lastSize == 0 )
            {
                // No more messages
                return false;
            }
            else
            {
                AVX3::GUIManager::HandleGUIMessages( msg, _lastSize );
                // Go and see if there are more
                return true;
            }
        }

        const char* Name() const override { return "MessageFromGUI"; }

        void GetDescription( char* pdescription, uint32_t descriptionSize ) const override
        {
            StringHelper::Format( pdescription, descriptionSize, "%s size=%u", Name(), _lastSize );
        }

    private:
        HamJet::Drivers::PipeDriver& _guiPipeDriver;
        uint32_t _lastSize;
    };
}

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

            new HandleMessageFromGUIJob,

            new HandleSystemTickJob,
            new TickCommandTaskJob,
            new FeedWatchdogJob,

            nullptr
        };

        StartDoingWork( pworkload );
    }

}
// namespace AVX3
