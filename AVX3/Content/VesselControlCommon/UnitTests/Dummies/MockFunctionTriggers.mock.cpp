#include "ControlModeSTM.h"
#include "GearboxDemandSTM.h"
#include "AutomaticGearboxDemandSTM.h"
#include "Node.h"
#include "HJNetworkComms/NetworkService.h"

#include "GearboxSTMManager.h"


void AVX3::ControlModeSTM::ControlModeChangeDenied( HamJet::Types::HJTypes::ControlMode deniedControlMode,
                                                    HamJet::Types::HJTypes::ControlAction deniedControlAction )
{
    (void)deniedControlMode;
    (void)deniedControlAction;
}

void AVX3::ControlModeSTM::JETanchorRefusedFunctionNotAvailable( HamJet::Types::HJTypes::ControlMode deniedControlMode,
                                                                 HamJet::Types::HJTypes::ControlAction deniedControlAction )
{
    ( void )deniedControlMode;
    ( void )deniedControlAction;
}

void AVX3::ControlModeSTM::JETanchorAlarmNotificationEnabled( HamJet::Types::HJTypes::ControlMode controlMode,
                                                              HamJet::Types::HJTypes::ControlAction controlAction )
{
    (void)controlMode;
    (void)controlAction;
}

void AVX3::ControlModeSTM::StateChanged( State previous, State current )
{
    (void)previous;
    (void)current;
}

void AVX3::ControlModeSTM::SignalEmitted( Signal signal )
{
    (void)signal;
}

void AVX3::Node::NewNodeRecordLoaded()
{
}

void HamJet::Comms::Network::NetworkService::CommsEstablished()
{
}

void HamJet::Comms::Network::NetworkService::CommsLost()
{
}

void HamJet::Models::SystemModels::AVX3::SupportInterface::WifiAccessPointUpdated( SupportInterface& supportInterface,
                                                                                   const SourceEvents& eventFlags )
{
    (void)supportInterface;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::SharedGearboxInput::SharedGearboxInputUpdated( SharedGearboxInput& sharedGearboxInput,
                                                                                        const SourceEvents& eventFlags )
{
    (void)sharedGearboxInput;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonInputsUpdated( DisplayController& displayController,
                                                                                        const SourceEvents& eventFlags )
{
    (void)displayController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonAvailabilityUpdated( DisplayController& displayController,
                                                                                              const SourceEvents& eventFlags )
{
    (void)displayController;
    (void)eventFlags;
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeTrackerCleared()
{

}

void AVX3::AutomaticGearboxDemandSTM::SignalEmitted( HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal )
{
    (void)location;
    (void)signal;
}

void AVX3::AutomaticGearboxDemandSTM::StateChanged( BaseAutomaticGearboxDemandSTM::State previous, BaseAutomaticGearboxDemandSTM::State current )
{
    GearboxSTMManager::HandleStateChanged( previous, current );
}

void AVX3::GearboxDemandSTM::SignalEmitted( HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal )
{
    (void)location;
    (void)signal;
}

