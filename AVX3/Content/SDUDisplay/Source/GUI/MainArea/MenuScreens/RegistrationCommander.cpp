/// Class to manage Commanding Registration codes to Remote Controllers for Registration updates
///

// Includes
#include "RegistrationCommander.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Caster.h"
#include "DisplayModelManager.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Diagnostics;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
RegistrationCommander::RegistrationCommander() : _premoteController( nullptr ),
                                                 _expectedRemoteControllerNodeCount( 0 )
{ }

void RegistrationCommander::SetRemoteController( RemoteController* premoteController )
{
    _premoteController = premoteController;
}

void RegistrationCommander::CommandRegistration( AVX3Protocol::RegistrationParameterPairs& registrationFields )
{
    NodeNetworkInfoVector nodeNetworkInfo = GetFirstPresentControlNodesNetworkInfo();

    for ( auto networkInfo : nodeNetworkInfo )
    {
        NetworkPort* pport = NetworkService::Port( networkInfo.NetworkID );

        Trace::WriteLine( "Commanding Registration Code %u to Remote Controller at %u.%d",
                          (uint32_t)registrationFields.RegistrationCode.GetValue().BaseValue(), networkInfo.NetworkID, networkInfo.Address );

        _remoteControllerCommander.Start( AVX3Protocol::PGNRegistration, *pport, networkInfo.NetworkID, networkInfo.Address, &registrationFields );
    }
}

bool RegistrationCommander::AllRemoteControllerNodesAreVisible()
{
    auto networkInfoCount = GetFirstPresentControlNodesNetworkInfo().Count();

    return ( ( networkInfoCount != 0 ) &&
             ( networkInfoCount == _expectedRemoteControllerNodeCount ) );
}

RegistrationCommander::NodeNetworkInfoVector RegistrationCommander::GetFirstPresentControlNodesNetworkInfo()
{
    NodeNetworkInfoVector nodeNetworkInfo;

    if ( _premoteController != nullptr )
    {
        const auto* punit = _premoteController->BoundUnit();

        // If the unit is a VCU, we expect only the single Control Node network info
        if ( const auto* pvcu = Caster::Cast<VesselControlUnit>( punit );
             pvcu != nullptr )
            {
                _expectedRemoteControllerNodeCount = SystemConstraints::VCURemoteControlNodesPerUnit;

                if ( const auto* pvcuNodeNetworkInfo = pvcu->ControlNode().FirstPresentNetworkInfo();
                     pvcuNodeNetworkInfo != nullptr )
                {
                    nodeNetworkInfo.Add( *pvcuNodeNetworkInfo );
                }
            }
        // If the unit is a CCU, we expect both Control Nodes' network info
        else if ( const auto* pccu = Caster::Cast<CombinedControlUnit>( punit );
                  pccu != nullptr )
        {
            _expectedRemoteControllerNodeCount = SystemConstraints::CCURemoteControlNodesPerUnit;

            if ( const auto* pccuNodeANetworkInfo = pccu->ControlNodeA().FirstPresentNetworkInfo();
                 pccuNodeANetworkInfo != nullptr )
            {
                nodeNetworkInfo.Add( *pccuNodeANetworkInfo );
            }
            if ( const auto* pccuNodeBNetworkInfo = pccu->ControlNodeB().FirstPresentNetworkInfo();
                 pccuNodeBNetworkInfo != nullptr )
            {
                nodeNetworkInfo.Add( *pccuNodeBNetworkInfo );
            }
        }
        else
        {
            // If the unit is something else, something is very, very wrong
            Debug::Assert( false, "Unsupported Remote Controller Unit Type" );
        }
    }
    else
    {
        // No remote controller, no network info
    }

    return nodeNetworkInfo;
}