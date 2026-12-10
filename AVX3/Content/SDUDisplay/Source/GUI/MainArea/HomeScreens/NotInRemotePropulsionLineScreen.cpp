/// Static class to manage the NotInRemote PropulsionLine Screen in the MainScreen area
///

// Includes
#include "NotInRemotePropulsionLineScreen.h"
#include "HamRTime/Collections/EnumMap.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "GUI/PropulsionLineModel.h"
#include "DisplayModelManager.h"
#include "SDUDisplayParameters.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::Engine;
using HamJet::Models::System::PropulsionLineMap;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;

// Types

// External Functions & Data

// Global data

// Local data
PropulsionLineViewModel NotInRemotePropulsionLineScreen::_propulsionLineViewModel;
VesselViewModel NotInRemotePropulsionLineScreen::_vesselViewModel( "pline" );

// Constant data
namespace
{
    constexpr uint32_t VesselPropulsionTypeCount = HamJet::Types::Count<HJTypes::VesselPropulsionType>();
    static_assert( VesselPropulsionTypeCount == static_cast<uint32_t>( HJTypes::VesselPropulsionType::ExternalHybrid ) + 1,
                   "Likely need to add a new message here for the new PropulsionType" );
    using PropulsionTypeBasedStringMap = HamJet::RTE::Collections::EnumMap<HJTypes::VesselPropulsionType, const char*, VesselPropulsionTypeCount>;
    constexpr PropulsionTypeBasedStringMap InFailsafeMessage{
    {
        // PENDING - Failsafe messages for Internal Combustion (or other future Types) should never be displayed.
        // If they are, the messages must be defined here:
        { HJTypes::VesselPropulsionType::ParallelHybrid, "Hybrid System Fault\\nStop Electric Machine" },
        { HJTypes::VesselPropulsionType::ExternalHybrid, "Hybrid System Fault" },
        { HJTypes::VesselPropulsionType::Electric, "Electrical System Fault\\nStop Electric Machine" },
        { HJTypes::VesselPropulsionType::SeriesHybrid, "Electrical System Fault\\nStop Electric Machine" },
    } };
}

// Local Functions

// Class Implementation

void NotInRemotePropulsionLineScreen::Refresh()
{
    // Refresh all
    _propulsionLineViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void NotInRemotePropulsionLineScreen::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine,
                                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        // UpdateMode will automatically see any expired values
        Update();
    }
}

void NotInRemotePropulsionLineScreen::HandleEngineStatusUpdated( Engine& engine,
                                                                 const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        // UpdateMode will automatically see any expired values
        Update();
    }
}

void NotInRemotePropulsionLineScreen::HandleNewParametersLoaded()
{
    Update();
}

void NotInRemotePropulsionLineScreen::Update()
{
    static_assert( SystemConstraints::MaximumPropulsionLines <= PropulsionLineViewModel::MaximumDisplayedPropulsionLines,
                   "Not enough space on the screen for all the propulsion lines!");

    // Go get the information from the SystemModel:

    bool inverted = SDUDisplayParameters::VesselDisplayOrientationIsInverted();
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();

    int32_t nextDisplayIndex = 0;
    if ( inverted )
    {
        // PENDING: handle inversion in the GUI using RowLayout.RightToLeft
        uint32_t fittedPropulsionLineCount = 0;
        // Count fitted propulsion lines to determine where to start indexing
        for ( const auto& iterator : systemModel.PropulsionLines() )
        {
            auto mode = PropulsionLineModel::GetMode( iterator.Item() );
            if ( mode != PropulsionLineViewModel::PropulsionLineMode::NotFitted )
            {
                fittedPropulsionLineCount++;
            }
        }
        nextDisplayIndex = fittedPropulsionLineCount - 1;
    }

    bool anyPLineIndicatingInFailsafe = false;
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        const auto& propulsionLine = iterator.Item();
        auto mode = PropulsionLineModel::GetMode( propulsionLine );
        if ( mode != PropulsionLineViewModel::PropulsionLineMode::NotFitted )
        {
            _propulsionLineViewModel.SetMode( mode, nextDisplayIndex );

            const bool engineInLocal = ( propulsionLine.Engine() != nullptr ) && propulsionLine.Engine()->InLocal().Value( false );
            _propulsionLineViewModel.SetEngineInLocal( engineInLocal, nextDisplayIndex );
            _propulsionLineViewModel.SetElectricMachineInLocal( propulsionLine.ElectricMachineInLocal().Value( false ), nextDisplayIndex );

            const auto powerMode = iterator.Item().PowerMode().Value( AVX3Types::PropulsionLinePowerMode::Invalid );
            const bool inFailsafe = ( powerMode == AVX3Types::PropulsionLinePowerMode::EngagingFailsafe ) ||
                                    ( powerMode == AVX3Types::PropulsionLinePowerMode::Failsafe );

            const bool inBackupOrLocal = ( mode == PropulsionLineViewModel::PropulsionLineMode::Backup ) ||
                                         ( mode == PropulsionLineViewModel::PropulsionLineMode::Local );

            const auto location = iterator.Item().BoundLocation();
            if ( inFailsafe && inBackupOrLocal && !_propulsionLineViewModel.HybridFaultIsSet( nextDisplayIndex ) )
            {
                // When entering backup or local, some hybrid types use a failsafe transition to return to a safe mode.
                // We don't want to indicate this as a fault to the user, unless that transition takes longer
                // than is reasonable, OR the fault was already present, so we apply a delay time here.
                _inFailsafeIndicationDelayInBackupOrLocalTimer[location].StartIfNotAlreadyRunning( _InFailsafeIndicationDelayInBackupOrLocal );
            }
            else
            {
                _inFailsafeIndicationDelayInBackupOrLocalTimer[location].Stop();
            }
            const bool indicateInFailsafe = inFailsafe && !_inFailsafeIndicationDelayInBackupOrLocalTimer[location].IsActive();

            anyPLineIndicatingInFailsafe = anyPLineIndicatingInFailsafe || indicateInFailsafe;

            _propulsionLineViewModel.SetHybridFault( indicateInFailsafe, nextDisplayIndex );

            const auto state = propulsionLine.FFSController() != nullptr ? propulsionLine.FFSController()->State().Value( HJTypes::JETfighterState::Unknown )
                                                                         : HJTypes::JETfighterState::NotFitted;
            auto fifiStatus = SDUDisplayTypes::JETfighterStatus::NotFitted;
            if ( HJTypes::Utilities::JETfighterIsActive( state ) )
            {
                fifiStatus = SDUDisplayTypes::JETfighterStatus::Active;
            }
            else if ( state == HJTypes::JETfighterState::Priming )
            {
                fifiStatus = SDUDisplayTypes::JETfighterStatus::Priming;
            }
            else
            {
                // Leave as NotFitted.
                // JETfighter icon is shown in Propulsion line screen when in Activated State. The icon is
                // flashing when in Priming state.
            }

            _propulsionLineViewModel.SetFiFiStatus( fifiStatus, nextDisplayIndex );

            _propulsionLineViewModel.SetRole( propulsionLine.Role(), nextDisplayIndex );

            _propulsionLineViewModel.SetNextMode( PropulsionLineModel::GetNextMode( propulsionLine ), nextDisplayIndex );

            nextDisplayIndex += ( !inverted ) ? 1 : -1;
        }
    }

    // Assume no message required at first, then go see if we need one, and if we do, whether we actually have one:
    const char* pmessage = nullptr;
    if ( anyPLineIndicatingInFailsafe )
    {
        const auto propulsionType = SDUDisplayParameters::PropulsionType();
        if ( InFailsafeMessage.Contains( propulsionType ) )
        {
           pmessage = InFailsafeMessage[propulsionType];
        }
    }
    // Convert nullptr to an empty string:
    _propulsionLineViewModel.SetMessage( ( pmessage != nullptr ) ?  pmessage : "" );

    // Set the remaining propulsion-line slots to NotFitted
    for ( ; nextDisplayIndex < (int32_t)PropulsionLineViewModel::MaximumDisplayedPropulsionLines && nextDisplayIndex >= 0;
            (!inverted) ? nextDisplayIndex++ : nextDisplayIndex--)
    {
        _propulsionLineViewModel.SetMode( PropulsionLineViewModel::PropulsionLineMode::NotFitted, nextDisplayIndex );
        _propulsionLineViewModel.SetEngineInLocal( false, nextDisplayIndex );
        _propulsionLineViewModel.SetElectricMachineInLocal( false, nextDisplayIndex );
        _propulsionLineViewModel.SetRole( HJTypes::JetRole::Normal, nextDisplayIndex );
        _propulsionLineViewModel.SetNextMode( PropulsionLineViewModel::PropulsionLineMode::NotFitted, nextDisplayIndex );
    }

}
