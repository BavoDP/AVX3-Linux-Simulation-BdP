/// The ViewModel for a single Soft-key.
///

#include "SoftkeyViewModel.h"

using namespace AVX3;
using SDUGUITypes::SoftkeyState;
using HamJet::Protocols::GUIProtocol::IPCResult;

SoftkeyViewModel::SoftkeyViewModel() :
    _shaftBrakeStatus( SDUGUITypes::ShaftBrakeStatus::NotFitted ),
    _highlighted( false )

{
    for ( int i = 0; i < MaximumSoftkeyLabels; i++ )
    {
        _softKeyStates.append( static_cast<int>( SoftkeyState::NotFitted ) );
    }

}

IPCResult SoftkeyViewModel::SetState( int labelIndex, SDUGUITypes::SoftkeyState displayState )
{
    IPCResult result = IPCResult::BadInteger;

    if ( labelIndex >= 0 && labelIndex < MaximumSoftkeyLabels )
    {
        SoftkeyState priorState = static_cast<SoftkeyState>( _softKeyStates[labelIndex] );
        if ( StateIsValid( displayState ) )
        {
            _softKeyStates[labelIndex] = static_cast<int>( displayState );
            result = IPCResult::OK;

            if ( priorState != displayState )
            {
                emit softkeyStateChanged();
                emit activeLabelCountChanged();
            }
        }
    }

    return result;
}

IPCResult SoftkeyViewModel::SetHighlighted( bool highlighted )
{
    bool changed = ( _highlighted != highlighted );

    _highlighted = highlighted;

    if ( changed )
    {
        emit highlightedChanged();
    }
    return IPCResult::OK;
}

int SoftkeyViewModel::activeLabelCount() const
{
    int activeLabels = 0;

    // Soft-keys must be added consecutively. So it's safe to count the number of "active"
    // keys by the first NotFitted key. The layout will auto arrange the active keys.
    for ( auto keyState : _softKeyStates )
    {
        if ( keyState == static_cast<int>( SoftkeyState::NotFitted ) )
        {
            break;
        }
        activeLabels++;
    }

    return activeLabels;
}

bool SoftkeyViewModel::StateIsValid( SDUGUITypes::SoftkeyState state )
{
    switch ( state )
    {
    case SoftkeyState::UnknownSoftkeyState:
    case SoftkeyState::NotFitted:
    case SoftkeyState::Backflush:
    case SoftkeyState::NeutralToBackflush:
    case SoftkeyState::Neutral:
    case SoftkeyState::BackflushToNeutral:
    case SoftkeyState::Drive:
    case SoftkeyState::NeutralToDrive:
    case SoftkeyState::DriveToNeutral:
    case SoftkeyState::Drive2:
    case SoftkeyState::NeutralToDrive2:
    case SoftkeyState::Neutral2ToDrive2:
    case SoftkeyState::Drive2ToNeutral:
    case SoftkeyState::Neutral2ToNeutral:
    case SoftkeyState::Drive2ToDrive:
    case SoftkeyState::DriveToDrive2:
    case SoftkeyState::AutoDrive:
    case SoftkeyState::AutoNeutral:
    case SoftkeyState::AutoNeutralToAutoDrive:
    case SoftkeyState::AutoDriveToAutoNeutral:
    case SoftkeyState::AutoDriveToNeutral:
    case SoftkeyState::Back:
    case SoftkeyState::BackToHomeScreen:
    case SoftkeyState::EngineIdleAdjustment:
    case SoftkeyState::ThreeAxisGainAdjustment:
    case SoftkeyState::NightVisionModeAdjustment:
    case SoftkeyState::EnterBackupControlConfirmation:
    case SoftkeyState::BackupControlExitToHomeScreen:
    case SoftkeyState::BackupControlSteeringDec:
    case SoftkeyState::BackupControlSteeringInc:
    case SoftkeyState::BackupControlToGearboxSelect:
    case SoftkeyState::BackupControlSwitchToRevControl:
    case SoftkeyState::BackupControlSwitchToRPMControl:
    case SoftkeyState::BackupControlToHelpScreen:
    case SoftkeyState::BackupUnavailable:
    case SoftkeyState::BackupControlToGearboxNVISSelect:
    case SoftkeyState::HybridAutomaticActive:
    case SoftkeyState::HybridAutomaticInactive:
    case SoftkeyState::HybridElectricInactive:
    case SoftkeyState::HybridElectricUnavailable:
    case SoftkeyState::HybridElectricEngaging:
    case SoftkeyState::HybridElectricActive:
    case SoftkeyState::HybridElectricLocked:
    case SoftkeyState::HybridBoostInactive:
    case SoftkeyState::HybridBoostUnavailable:
    case SoftkeyState::HybridBoostEngaging:
    case SoftkeyState::HybridBoostActive:
    case SoftkeyState::HybridBoostLocked:
    case SoftkeyState::HybridDieselInactive:
    case SoftkeyState::HybridDieselUnavailable:
    case SoftkeyState::HybridDieselEngaging:
    case SoftkeyState::HybridDieselActive:
    case SoftkeyState::HybridDieselLocked:
    case SoftkeyState::HybridGenerationInactive:
    case SoftkeyState::HybridGenerationUnavailable:
    case SoftkeyState::HybridGenerationEngaging:
    case SoftkeyState::HybridGenerationActive:
    case SoftkeyState::HybridGenerationLocked:
    case SoftkeyState::ShoreChargingScreen:
        return true;
    default:
        return false;
    }
}

IPCResult SoftkeyViewModel::SetShaftBrakeStatus( SDUGUITypes::ShaftBrakeStatus shaftBrakeStatus )
{
    bool changed = ( _shaftBrakeStatus != shaftBrakeStatus );

    _shaftBrakeStatus = shaftBrakeStatus;

    if ( changed )
    {
        emit shaftBrakeStatusChanged();
    }
    return IPCResult::OK;
}