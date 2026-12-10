/// ControlSync Manager for the Propulsion Controller.
///
/// Sends PropulsionControlSync messages to synchronise transmission of all relevant Inputs, Demands, Outputs and Feedbacks
/// required for Propulsion Control.
///

// Includes
#include "ControlSyncManager.h"
#include "ControlSyncClient.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using HamJet::Protocols::AVX3Protocol::PropulsionControlSync;


void ControlSyncManager::SendControlSyncMessage()
{
    if ( OperatingConditionManager::IsOperational() && LeadershipManager::IsLeading( Group::PropulsionLine ) )
    {
        PropulsionControlSync message( ControlSyncClient::Count() );
        HamJet::Comms::Network::NetworkService::Send( &message );
    }
}
