/// The LCU Local Control Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the LCULocalControl System Model.
///

// Includes
#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "LCULocalControl.h"
#include "LCULocalControlSourceManager.h"
#include "AVX3SystemModel/Caster.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;

void LCULocalControlSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Normally there would be a !IsOperational() check here, however the LCUJetSetupController relies on the PropulsionLine mode
    // while the PLine is Overridden and Stopped

    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::HandlePropulsionControlFeedbackMessage( const PropulsionControlFeedback& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // PENDING: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::DirectSurface.
    // Should we check for this or can we assume the PCU Propulsion-Line is doing its job?

    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionLine::UpdateDirectSurfaceControlFeedback( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::HandlePropulsionVectorControlFeedbackMessage( const PropulsionVectorControlFeedback& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // PENDING: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::ThrustVector.
    // Should we check for this or can we assume the PCU Propulsion-Line is doing its job?

    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionLine::UpdateVectorControlFeedback( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::HandleMessage( const PowertrainOutput& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork, isLeader );
    }
}


/// Used for Propulsion Line Error tracking.
///
void LCULocalControlSourceManager::HandlePropulsionLineErrorPageMessage( const PropulsionLineErrorPage& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionErrorController::UpdatePropulsionLineErrorList( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::HandleBackupErrorPageMessage( const BackupErrorPage& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        SystemModels::AVX3::PropulsionErrorController::UpdateBackupErrorList( message, pnode, sourceNetwork );
    }
}

void LCULocalControlSourceManager::HandlePropulsionIndicationFeedbackMessage( const PropulsionIndicationFeedback& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionLine::UpdateIndicationFeedback( message, pnode, sourceNetwork, isLeader );
    }
}

/// Handle an incoming SupplyStatus message
///
void LCULocalControlSourceManager::HandleSupplyStatusMessage( const SupplyStatus& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionLine::UpdateSupplyABStatus( message, pnode, sourceNetwork, isLeader );
    }
}

/// Handle an incoming JetOilStatus message
///
void LCULocalControlSourceManager::HandleJetOilStatusMessage( const JetOilStatus& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from - the 'Update' function will do the rest...
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    SystemModels::AVX3::JetSteering::UpdateJetOilSensors( message, pnode, sourceNetwork );
    SystemModels::AVX3::JetReverse::UpdateJetOilSensors( message, pnode, sourceNetwork );
}

void LCULocalControlSourceManager::HandleBackupPropulsionDemandMessage( const BackupPropulsionDemand& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        SystemModels::AVX3::BackupDemandController::UpdateBackupPropulsionDemand( message,
            pnode, sourceNetwork );

    }
}

void LCULocalControlSourceManager::HandleElectricMachineOutputMessage( const ElectricMachineOutput& message,
                                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::PropulsionOutputController::UpdateElectricMachineOutput( message, pnode, sourceNetwork, isLeader );
    }
}

void LCULocalControlSourceManager::Handle( const FFSStatus& message,
                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::FFSController::Update( message, pnode, sourceNetwork, isLeader );
    }
}
