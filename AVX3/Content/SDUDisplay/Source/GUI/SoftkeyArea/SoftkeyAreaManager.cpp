/// Static class to manage the Soft-key Area of the GUI
///
/// Terminology note: A Soft-key is the display of the soft functionality
/// A SoftButton is the physical button
///

// Includes
#include "SoftkeyAreaManager.h"

#include "DisplayModelManager.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::RemoteDemandController;
using HamJet::Types::AVX3Types::VesselPowerMode;

// Types

// External Functions & Data

// Global data

// Local data
SoftkeyViewModel SoftkeyAreaManager::_softkeyViewModel;
RemoteDemandController* SoftkeyAreaManager::_pleaderRemoteDemandController = nullptr;
RemoteController* SoftkeyAreaManager::_pleaderRemoteController = nullptr;

// Constant data

// Local Functions

// Class Implementation

void SoftkeyAreaManager::HandleSystemModelUpdated()
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

    // Reset all stored system model pointers, these are now invalid
    _pleaderRemoteDemandController = nullptr;
    // PENDING: Do we need to do anything else?

}

void SoftkeyAreaManager::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // We assume that the Source Manager will only call this handler when Operational
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );
    UpdateSoftkeys();
}

void SoftkeyAreaManager::HandleRemoteGearboxDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
{
    // We only get updated from the active leader
    if ( eventFlags.LatchedSourceUpdated )
    {
        // We assume that the Source Manager will only call this handler when Operational
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );
        _pleaderRemoteDemandController = &remoteDemandController;
    }
    if ( eventFlags.LatchedSourceUpdated ||
        ( MembershipManager::IsLastSeenLeader( *remoteDemandController.BoundUnit() ) ) )
    {
        UpdateSoftkeys();
    }
}

void SoftkeyAreaManager::HandleVesselPowerModeUpdated( RemoteController& remoteController,
    const SourceEvents& eventFlags )
{
    // We only get updated from the active leader
    if ( eventFlags.LatchedSourceUpdated )
    {
        // We assume that the Source Manager will only call this handler when Operational
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );
        _pleaderRemoteController = &remoteController;
    }
    if ( eventFlags.LatchedSourceUpdated ||
        ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) ) )
    {
        UpdateSoftkeys();
    }
}

void SoftkeyAreaManager::HandleControlGearboxFeedbackUpdated( Gearbox& gearbox, const SourceEvents& eventFlags )
{
    // We assume that the Source Manager will only call this handler when Operational
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );
    UpdateSoftkeys();
}

void SoftkeyAreaManager::HandlePowertrainOutputUpdated( const PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags )
{
    // We assume that the Source Manager will only call this handler when Operational
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );
    UpdateSoftkeys();
}


void SoftkeyAreaManager::Tick()
{
    // Refresh all ViewModels in this Area
    _softkeyViewModel.Refresh();
}

void SoftkeyAreaManager::HandleButtonFunctionChanged( DisplayButtonManager::Button button, DisplayButtonManager::Function function )
{
    uint32_t buttonIndex = static_cast<uint32_t>( button );
    if ( buttonIndex < SoftkeyViewModel::SoftkeyCount )
    {
        // We only care about the first SoftkeyCount buttons
        UpdateSoftkeys();
    }
}

void SoftkeyAreaManager::UpdateSoftkeys()
{
    for ( uint32_t i = 0; i < DisplayButtonManager::SoftButtonCount; i++ )
    {
        SoftkeyViewModel::SoftkeyState indicatorStateA = SoftkeyViewModel::SoftkeyState::NotFitted;
        SoftkeyViewModel::SoftkeyState indicatorStateB = SoftkeyViewModel::SoftkeyState::NotFitted;
        SoftkeyViewModel::SoftkeyState indicatorStateC = SoftkeyViewModel::SoftkeyState::NotFitted;
        SoftkeyViewModel::SoftkeyState indicatorStateD = SoftkeyViewModel::SoftkeyState::NotFitted;

        bool highlighted = false;
        SoftkeyViewModel::ShaftBrakeStatus shaftBrakeStatus = SoftkeyViewModel::ShaftBrakeStatus::NotFitted;

        DisplayButtonManager::Function function = DisplayButtonManager::GetButtonFunction( static_cast<DisplayButtonManager::Button>( i ) );
        switch ( function )
        {
        // Gearbox Soft-keys:
        case DisplayButtonManager::Function::GearboxPortOuter:
        case DisplayButtonManager::Function::GearboxPortInner:
        case DisplayButtonManager::Function::GearboxCentrePort:
        case DisplayButtonManager::Function::GearboxCentreStarboard:
        case DisplayButtonManager::Function::GearboxCentre:
        case DisplayButtonManager::Function::GearboxStarboardInner:
        case DisplayButtonManager::Function::GearboxStarboardOuter:
            indicatorStateA = GetGearboxState( function );
            shaftBrakeStatus = GetShaftBrakeStatus( function );
            break;
        // Hybrid Soft-keys:
        case DisplayButtonManager::Function::HybridAutomatic:
            indicatorStateA = GetHybridAutomaticState();
            highlighted = GetHybridHighlighted( function );
            break;
        case DisplayButtonManager::Function::HybridElectric:
        case DisplayButtonManager::Function::HybridBoost:
        case DisplayButtonManager::Function::HybridDiesel:
        case DisplayButtonManager::Function::HybridGeneration:
            static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumHybridPropulsionLines == 4,
                           "SDU Display currently only supports mode display for 4 PLines" );
            {
                SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
                if ( systemModel.PropulsionLines().Count() == 2 )
                {
                    indicatorStateA = GetHybridState( function, HJTypes::PropulsionLineLocation::PortOuter );
                    indicatorStateB = GetHybridState( function, HJTypes::PropulsionLineLocation::StarboardOuter );
                }
                else if ( systemModel.PropulsionLines().Count() == 4 )
                {
                    indicatorStateA = GetHybridState( function, HJTypes::PropulsionLineLocation::PortOuter );
                    indicatorStateB = GetHybridState( function, HJTypes::PropulsionLineLocation::PortInner );
                    indicatorStateC = GetHybridState( function, HJTypes::PropulsionLineLocation::StarboardInner );
                    indicatorStateD = GetHybridState( function, HJTypes::PropulsionLineLocation::StarboardOuter );
                }
                else
                {
                    _DEBUG_ASSERT_( false );
                }
            }
            highlighted = GetHybridHighlighted( function );
            break;
        // Other Soft-keys:
        case DisplayButtonManager::Function::Back:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::Back;
            break;
        case DisplayButtonManager::Function::BackToHomeScreen:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackToHomeScreen;
            break;
        case DisplayButtonManager::Function::EngineIdleAdjustmentShortcut:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::EngineIdleAdjustment;
            break;
        case DisplayButtonManager::Function::ThreeAxisGainAdjustmentShortcut:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::ThreeAxisGainAdjustment;
            break;
        case DisplayButtonManager::Function::NightVisionAdjustmentShortcut:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::NightVisionModeAdjustment;
            break;
        case DisplayButtonManager::Function::RemoteBackupToConfirmationScreen:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::EnterBackupControlConfirmation;
            break;
        case DisplayButtonManager::Function::RemoteBackupUnavailable:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupUnavailable;
            break;
        case DisplayButtonManager::Function::RemoteBackupExitToHomeScreen:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlExitToHomeScreen;
            break;
        case DisplayButtonManager::Function::RemoteBackupSteeringDecrement:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlSteeringDec;
            break;
        case DisplayButtonManager::Function::RemoteBackupSteeringIncrement:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlSteeringInc;
            break;
        case DisplayButtonManager::Function::RemoteBackupToHelpScreen:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlToHelpScreen;
            break;
        case DisplayButtonManager::Function::RemoteBackupToGearboxSelect:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlToGearboxSelect;
            break;
        case DisplayButtonManager::Function::RemoteBackupToGearboxNVISSelect:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlToGearboxNVISSelect;
            break;
        case DisplayButtonManager::Function::RemoteBackupSwitchToRPMControl:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlSwitchToRPMControl;
            break;
        case DisplayButtonManager::Function::RemoteBackupSwitchToRevControl:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::BackupControlSwitchToRevControl;
            break;
        case DisplayButtonManager::Function::RemoteBackupExitGearboxSelect:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::Back;
            break;
        case DisplayButtonManager::Function::ShoreChargingScreenShortcut:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::ShoreChargingScreen;
            break;
        case DisplayButtonManager::Function::None:
        default:
            indicatorStateA = SoftkeyViewModel::SoftkeyState::NotFitted;
            break;
        }

        _softkeyViewModel.SetSoftkey( i,
                                      SoftkeyViewModel::SoftkeyLabelState
                                      {
                                          indicatorStateA,
                                          indicatorStateB,
                                          indicatorStateC,
                                          indicatorStateD
                                      },
                                      highlighted, shaftBrakeStatus );
    }
}

SoftkeyViewModel::SoftkeyState SoftkeyAreaManager::DetermineGearboxState( HJTypes::GearboxState feedback,
                                                                          HJTypes::GearboxState demand,
                                                                          bool feedbackIsHighRatio, bool demandIsHighRatio )
{
    SoftkeyViewModel::SoftkeyState gearboxState = SoftkeyViewModel::SoftkeyState::UnknownSoftkeyState;

    switch ( feedback )
    {
    case HJTypes::GearboxState::Drive:
        switch ( demand )
        {
        case HJTypes::GearboxState::Neutral:
            if ( feedbackIsHighRatio || demandIsHighRatio )
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::Drive2ToNeutral;
            }
            else
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::DriveToNeutral;
            }
            break;
        default:
            if ( feedbackIsHighRatio )
            {
                if ( demandIsHighRatio )
                {
                    gearboxState = SoftkeyViewModel::SoftkeyState::Drive2;
                }
                else
                {
                    // Demand = D and High Ratio = OFF and High Ratio Feedback = ON => D2->D
                    gearboxState = SoftkeyViewModel::SoftkeyState::Drive2ToDrive;
                }
            }
            else
            {
                if ( demandIsHighRatio )
                {
                    // Demand = D and High Ratio = ON and High Ratio Feedback = OFF => D->D2
                    gearboxState = SoftkeyViewModel::SoftkeyState::DriveToDrive2;
                }
                else
                {
                    gearboxState = SoftkeyViewModel::SoftkeyState::Drive;
                }
            }
            break;
        }
        break;

    case HJTypes::GearboxState::Neutral:
        switch ( demand )
        {
        case HJTypes::GearboxState::Drive:
            if ( feedbackIsHighRatio && demandIsHighRatio )
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::Neutral2ToDrive2;
            }
            else if ( demandIsHighRatio )
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::NeutralToDrive2;
            }
            else
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::NeutralToDrive;
            }
            break;
        case HJTypes::GearboxState::Backflush:
            gearboxState = SoftkeyViewModel::SoftkeyState::NeutralToBackflush;
            break;
        default:
            if ( feedbackIsHighRatio )
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::Neutral2ToNeutral;
            }
            else
            {
                gearboxState = SoftkeyViewModel::SoftkeyState::Neutral;
            }
            break;
        }
        break;

    case HJTypes::GearboxState::AutoNeutral:
        switch ( demand )
        {
        case HJTypes::GearboxState::AutoDrive:
            gearboxState = SoftkeyViewModel::SoftkeyState::AutoNeutralToAutoDrive;
            break;
        default:
            gearboxState = SoftkeyViewModel::SoftkeyState::AutoNeutral;
            break;
        }
        break;

    case HJTypes::GearboxState::AutoDrive:
        switch ( demand )
        {
        case HJTypes::GearboxState::AutoNeutral:
            gearboxState = SoftkeyViewModel::SoftkeyState::AutoDriveToAutoNeutral;
            break;
        case HJTypes::GearboxState::Neutral:
            gearboxState = SoftkeyViewModel::SoftkeyState::AutoDriveToNeutral;
            break;
        default:
            gearboxState = SoftkeyViewModel::SoftkeyState::AutoDrive;
            break;
        }
        break;

    case HJTypes::GearboxState::Backflush:
        switch ( demand )
        {
        case HJTypes::GearboxState::Neutral:
            gearboxState = SoftkeyViewModel::SoftkeyState::BackflushToNeutral;
            break;
        default:
            gearboxState = SoftkeyViewModel::SoftkeyState::Backflush;
            break;
        }
        break;

    case HJTypes::GearboxState::NotFitted:
        gearboxState = SoftkeyViewModel::SoftkeyState::NotFitted;
        break;
    case HJTypes::GearboxState::Unknown:
        // Do nothing
        break;
    default:
        // Should never happen
        _DEBUG_ASSERT_( false );
        break;
    }
    return gearboxState;
}

HJTypes::PropulsionLineLocation SoftkeyAreaManager::GetGearboxLocation( DisplayButtonManager::Function function )
{
    switch ( function )
    {
    case DisplayButtonManager::Function::GearboxPortOuter:
        return HJTypes::PropulsionLineLocation::PortOuter;
    case DisplayButtonManager::Function::GearboxPortInner:
        return HJTypes::PropulsionLineLocation::PortInner;
    case DisplayButtonManager::Function::GearboxCentrePort:
        return HJTypes::PropulsionLineLocation::CentrePort;
    case DisplayButtonManager::Function::GearboxCentreStarboard:
        return HJTypes::PropulsionLineLocation::CentreStarboard;
    case DisplayButtonManager::Function::GearboxCentre:
        return HJTypes::PropulsionLineLocation::Centre;
    case DisplayButtonManager::Function::GearboxStarboardInner:
        return HJTypes::PropulsionLineLocation::StarboardInner;
    case DisplayButtonManager::Function::GearboxStarboardOuter:
        return HJTypes::PropulsionLineLocation::StarboardOuter;
    default:
        return HJTypes::PropulsionLineLocation::Unknown;
    }
}

SoftkeyViewModel::SoftkeyState SoftkeyAreaManager::GetGearboxState( DisplayButtonManager::Function function )
{
    const HJTypes::PropulsionLineLocation location = GetGearboxLocation( function );
    // Go through as many PropulsionLines as it takes to find the one matching the location requested.
    // If the PropulsionLine isn't in our Model then the result will be Unknown rather than NotFitted,
    // as we expect to only be asked for locations to which a button is bound
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    SoftkeyViewModel::SoftkeyState indicatorState = SoftkeyViewModel::SoftkeyState::UnknownSoftkeyState;
    auto* ppropulsionLine = systemModel.FindPropulsionLine( location );
    if ( ppropulsionLine != nullptr )
    {
        // Find the correct Demand Source based on the mode of this PropulsionLine
        Source<HJTypes::GearboxState>* pgearboxDemandSource = nullptr;
        // As we are part of the Remote System, show the Remote Demand if the Propulsion-Line
        // is in Remote and know about the Leader, otherwise just trust the Propulsion-Line Output.
        if ( ( ppropulsionLine->Mode().Equals( AVX3Types::PropulsionLineMode::Remote ) ) &&
             ( _pleaderRemoteDemandController != nullptr ) )
        {
            pgearboxDemandSource = &( _pleaderRemoteDemandController->RemoteGearboxDemand( ppropulsionLine->BoundLocation() ) );
        }
        else
        {
            pgearboxDemandSource = &( ppropulsionLine->PropulsionOutputController()->ShaftEngagementOutput() );
        }

        // Get the actual Feedback and Demand values: PENDING: use Indication Feedback if Control Feedback is Unknown or Expired?
        HJTypes::GearboxState gearboxFeedback = ppropulsionLine->ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );
        HJTypes::GearboxState gearboxDemand = HJTypes::GearboxState::Unknown;
        if ( pgearboxDemandSource != nullptr )
        {
            gearboxDemand = pgearboxDemandSource->Value( HJTypes::GearboxState::Unknown );
        }
        else
        {
            // No source
        }
        const bool highRatioIsOutput = ppropulsionLine->PropulsionOutputController()->GearboxHighRatioOutput().Equals( HJTypes::Discrete::On );
        const bool highRatioIsEngaged = ppropulsionLine->GearboxHighRatioIsEngaged().Value( false );

        indicatorState = DetermineGearboxState( gearboxFeedback, gearboxDemand, highRatioIsEngaged, highRatioIsOutput );
    }

    return indicatorState;
}

SoftkeyViewModel::ShaftBrakeStatus SoftkeyAreaManager::GetShaftBrakeStatus( DisplayButtonManager::Function function )
{
    // #9875 (http://hamctl/trac/ticket/9875)
    if ( !OperatingConditionManager::IsOperational() )
    {
        return SoftkeyViewModel::ShaftBrakeStatus::NotFitted;
    }
    const HJTypes::PropulsionLineLocation location = GetGearboxLocation( function );
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();

    auto* ppropulsionLine = systemModel.FindPropulsionLine( location );

    if ( ppropulsionLine == nullptr )
    {
        return SoftkeyViewModel::ShaftBrakeStatus::NotFitted;
    }
    else
    {
        switch ( ppropulsionLine->ShaftBrakeStatus().Value( HJTypes::ShaftBrakeStatus::Error ) )
        {
            case HJTypes::ShaftBrakeStatus::Active:
                    return SoftkeyViewModel::ShaftBrakeStatus::Active;
            case HJTypes::ShaftBrakeStatus::Inhibited:
                    return SoftkeyViewModel::ShaftBrakeStatus::Inhibited;
            case HJTypes::ShaftBrakeStatus::Failed:
                    return SoftkeyViewModel::ShaftBrakeStatus::Failed;
            case HJTypes::ShaftBrakeStatus::Inactive:
                    return SoftkeyViewModel::ShaftBrakeStatus::Inactive;
            case HJTypes::ShaftBrakeStatus::Error:
                    return SoftkeyViewModel::ShaftBrakeStatus::Error;
            case HJTypes::ShaftBrakeStatus::NotFitted:
            default:
                    return SoftkeyViewModel::ShaftBrakeStatus::NotFitted;
        }
    }
}

SoftkeyViewModel::SoftkeyState SoftkeyAreaManager::GetHybridAutomaticState()
{
    bool inHybridAutomatic = false;
    if ( _pleaderRemoteController != nullptr )
    {
        inHybridAutomatic = _pleaderRemoteController->InHybridAutomatic().Value( false );
    }
    return ( inHybridAutomatic ) ? SoftkeyViewModel::SoftkeyState::HybridAutomaticActive
                                 : SoftkeyViewModel::SoftkeyState::HybridAutomaticInactive;
}

SoftkeyViewModel::SoftkeyState SoftkeyAreaManager::GetHybridState( DisplayButtonManager::Function function,
                                                                   HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    // PENDING: IPA - Aft Facing
    switch ( function )
    {
    case DisplayButtonManager::Function::HybridElectric:
        return GetHybridState( location,
                               AVX3Types::PropulsionLinePowerMode::EngagingElectric,
                               AVX3Types::PropulsionLinePowerMode::Electric,
                               SoftkeyViewModel::SoftkeyState::HybridElectricInactive,
                               SoftkeyViewModel::SoftkeyState::HybridElectricUnavailable,
                               SoftkeyViewModel::SoftkeyState::HybridElectricEngaging,
                               SoftkeyViewModel::SoftkeyState::HybridElectricActive,
                               SoftkeyViewModel::SoftkeyState::HybridElectricLocked );
    case DisplayButtonManager::Function::HybridBoost:
        return GetHybridState( location,
                               AVX3Types::PropulsionLinePowerMode::EngagingBoost,
                               AVX3Types::PropulsionLinePowerMode::Boost,
                               SoftkeyViewModel::SoftkeyState::HybridBoostInactive,
                               SoftkeyViewModel::SoftkeyState::HybridBoostUnavailable,
                               SoftkeyViewModel::SoftkeyState::HybridBoostEngaging,
                               SoftkeyViewModel::SoftkeyState::HybridBoostActive,
                               SoftkeyViewModel::SoftkeyState::HybridBoostLocked );
    case DisplayButtonManager::Function::HybridDiesel:
        return GetHybridState( location,
                               AVX3Types::PropulsionLinePowerMode::EngagingDiesel,
                               AVX3Types::PropulsionLinePowerMode::Diesel,
                               SoftkeyViewModel::SoftkeyState::HybridDieselInactive,
                               SoftkeyViewModel::SoftkeyState::HybridDieselUnavailable,
                               SoftkeyViewModel::SoftkeyState::HybridDieselEngaging,
                               SoftkeyViewModel::SoftkeyState::HybridDieselActive,
                               SoftkeyViewModel::SoftkeyState::HybridDieselLocked );
    case DisplayButtonManager::Function::HybridGeneration:
        return GetHybridState( location,
                               AVX3Types::PropulsionLinePowerMode::EngagingGeneration,
                               AVX3Types::PropulsionLinePowerMode::Generation,
                               SoftkeyViewModel::SoftkeyState::HybridGenerationInactive,
                               SoftkeyViewModel::SoftkeyState::HybridGenerationUnavailable,
                               SoftkeyViewModel::SoftkeyState::HybridGenerationEngaging,
                               SoftkeyViewModel::SoftkeyState::HybridGenerationActive,
                               SoftkeyViewModel::SoftkeyState::HybridGenerationLocked );
    default:
        // Shouldn't happen
        _DEBUG_ASSERT_( false );
        return SoftkeyViewModel::SoftkeyState::NotFitted;
    }
}

bool SoftkeyAreaManager::GetHybridHighlighted( DisplayButtonManager::Function function )
{
    bool isHighlighted = false;

    if ( _pleaderRemoteController != nullptr )
    {
        auto vesselPowerMode = _pleaderRemoteController->VesselPowerMode().Value( VesselPowerMode::Invalid );
        bool inAutomatic = _pleaderRemoteController->InHybridAutomatic().Value( false );

        switch ( function )
        {
        case DisplayButtonManager::Function::HybridElectric:
            isHighlighted = !inAutomatic && ( vesselPowerMode == VesselPowerMode::Electric );
            break;
        case DisplayButtonManager::Function::HybridBoost:
            isHighlighted = !inAutomatic && ( vesselPowerMode == VesselPowerMode::Boost );
            break;
        case DisplayButtonManager::Function::HybridDiesel:
            isHighlighted = !inAutomatic && ( vesselPowerMode == VesselPowerMode::Diesel );
            break;
        case DisplayButtonManager::Function::HybridGeneration:
            isHighlighted = !inAutomatic && ( vesselPowerMode == VesselPowerMode::Generation );
            break;
        case DisplayButtonManager::Function::HybridAutomatic:
            isHighlighted = inAutomatic;
            break;
        default:
            // Shouldn't happen
            _DEBUG_ASSERT_( false );
            break;
        }
    }
    return isHighlighted;
}

SoftkeyViewModel::SoftkeyState SoftkeyAreaManager::GetHybridState( const HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                                   const AVX3Types::PropulsionLinePowerMode engagingMode,
                                                                   const AVX3Types::PropulsionLinePowerMode activeMode,
                                                                   const SoftkeyViewModel::SoftkeyState inactiveState,
                                                                   const SoftkeyViewModel::SoftkeyState unavailableState,
                                                                   const SoftkeyViewModel::SoftkeyState engagingState,
                                                                   const SoftkeyViewModel::SoftkeyState activeState,
                                                                   const SoftkeyViewModel::SoftkeyState lockedState )
{
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    auto* ppropulsionLine = systemModel.FindPropulsionLine( location );
    if ( ppropulsionLine != nullptr )
    {
        if ( ppropulsionLine->PowerMode().Equals( activeMode ) )
        {
            if ( ppropulsionLine->PowerModeIsLocked().Equals( true ) )
            {
                return lockedState;
            }
            else
            {
                return activeState;
            }
        }
        else if ( ppropulsionLine->PowerMode().Equals( engagingMode ) )
        {
            return engagingState;
        }
        else if ( !ppropulsionLine->PowerModeIsAvailable( activeMode ) )
        {
            return unavailableState;
        }
        else
        {
            return inactiveState;
        }
    }

    // PENDING: unknownState?
    return inactiveState;
}
