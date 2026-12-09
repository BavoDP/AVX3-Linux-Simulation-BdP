/// Static class to manage Dynamic Alignment Notifications in the Notification Area
///

// Includes
#include "AVX3SystemModel/Caster.h"

#include "AlignmentNotification.h"
#include "MembershipManager.h"
#include "DisplayModelManager.h"
#include "GUI/StandardControlSetModel.h"
#include "TransferRules.h"
#include "SDUDisplayParameters.h"
#include "SDUDisplay.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data;
using HamJet::Models::SystemModels::AVX3::SystemModel;

// Types

// External Functions & Data

// Global data

// Local data
AlignmentNotification::Mode AlignmentNotification::_mode = AlignmentNotification::Mode::Inactive;
HamJet::Models::SystemModels::AVX3::NotificationSubCode AlignmentNotification::_subCode;

StandardControlSetViewModel AlignmentNotification::_inputViewModel( "input" );
StandardControlSetViewModel AlignmentNotification::_targetViewModel( "target" );
AlignmentViewModel AlignmentNotification::_alignViewModel;

SystemModels::AVX3::StandardControlSet* AlignmentNotification::_pstandardInControlSet = nullptr;
SystemModels::AVX3::StandardControlSet* AlignmentNotification::_palignmentControlSet = nullptr;

constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_DeadAheadSteeringTarget;
constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_IdleThrottleTarget;
constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_SafeThrottleTarget;
constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_ZeroSpeedReverseTarget;
constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_ZeroSpeedIdleCombinedTarget;
constexpr HamJet::Types::HJTypes::SignalBipolar AlignmentNotification::_SafeCombinedTarget;

// Constant data

// Local Functions

// Class Implementation

void AlignmentNotification::SetNotification( const DisplayNotificationData* pnotification )
{
    Mode priorMode = _mode;
    if ( pnotification == nullptr )
    {
        // Deactivate the AlignmentNotification
        _mode = Mode::Inactive;
    }
    else
    {
        _mode = GetMode( pnotification->ID() );
    }

    AlignmentViewModel::AlignmentMode alignmentMode = GetAlignmentMode();
    _alignViewModel.SetMode( alignmentMode );
    if ( ( priorMode != _mode ) &&
         ( alignmentMode != AlignmentViewModel::AlignmentMode::Normal ) )
    {
        if ( pnotification == nullptr )
        {
            // Mode has been set to show some guidance in response to no Notification?
            _DEBUG_ASSERT_( false );
        }
        else
        {
            _alignViewModel.SetText( pnotification->Title() );
        }
        UpdateViewModels();
    }
}

void AlignmentNotification::SetSubCode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode )
{
    if ( _subCode != subCode )
    {
        // As the sub-code has changed we need to refresh which ControlSet we're aligning
        // PENDING: This lazy re-initialisation results in a small window in which we have no alignment Control Set.
        // This impacts the GUI as it will be populated first by Unknown/Defaulted values.
        // It may be preferable to go and hunt down the new one immediately rather than waiting for
        // HandleStandardControlInputUpdated.
        _palignmentControlSet = nullptr;
    }
    _subCode = subCode;
}

void AlignmentNotification::Refresh()
{
    // Refresh all
    _inputViewModel.Refresh();
    _targetViewModel.Refresh();
    _alignViewModel.Refresh();
}

void AlignmentNotification::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    SystemModels::AVX3::StandardControlSet* priorInControlSet = _pstandardInControlSet;
    // Note that _pstandardInControlSet will be nullptr if the In-Control ControlSet is not a StandardControlSet
    _pstandardInControlSet = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::StandardControlSet>( remoteController.RemoteControlSetInControl() );

    if ( priorInControlSet != _pstandardInControlSet )
    {
        UpdateViewModels();
    }
}

void AlignmentNotification::HandleStandardControlSteeringInputUpdated( SystemModels::AVX3::StandardControlSet& controlSet,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    HandleStandardControlInputUpdated( controlSet );
}

void AlignmentNotification::HandleStandardControlInputUpdated( SystemModels::AVX3::StandardControlSet& standardControlSet )
{
    // Check if this Standard Control Set belongs to us if we don't already have one
    if ( _palignmentControlSet == nullptr &&
         SDUDisplay::NodeRecordExists() &&
         SDUDisplay::Context().LocalOperatingPositionIsFitted )
    {
        const auto& context = SDUDisplay::Context().LocalOperatingPosition;
        if ( standardControlSet.ParentOperatingPosition() == nullptr )
        {
            // This standard control set hasn't been built properly
            _DEBUG_ASSERT_( false );
        }
        else if ( (standardControlSet.ParentOperatingPosition()->Index() == context.OperatingPositionIndex) &&
                  (standardControlSet.Index() == _subCode.ControlSetIndex) )
        {
            if ( standardControlSet.ParentOperatingPosition()->ParentControlStation() == nullptr )
            {
                // This standard control set hasn't been built properly
                _DEBUG_ASSERT_( false );
            }
            else if ( standardControlSet.ParentOperatingPosition()->Index() == _subCode.OperatingPositionIndex )
            {
                if ( standardControlSet.ParentOperatingPosition()->ParentControlStation() == nullptr )
                {
                    // This operating position hasn't been built properly
                    _DEBUG_ASSERT_( false );
                }
                else if ( standardControlSet.ParentOperatingPosition()->ParentControlStation()->Index() == _subCode.ControlStationIndex )
                {
                    if ( standardControlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea() == nullptr )
                    {
                        // This control station hasn't been built properly
                        _DEBUG_ASSERT_( false );
                    }
                    else if ( standardControlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index() == _subCode.AreaIndex )
                    {
                        // Bingo, save this for this subCode
                        _palignmentControlSet = &standardControlSet;
                    }
                    else
                    {
                        // This standard control set doesn't belong to the same Area as the subCode
                    }
                }
                else
                {
                    // This standard control set doesn't belong to the same Control Station as the subCode
                }
            }
            else
            {
                // This standard control set doesn't belong to our Operating Position as the subCode
            }
        }
        else
        {
            // This standard control set is for another Operating Position OR
            //  isn't the one specified by the subCode
        }
    }
}

void AlignmentNotification::HandleSystemModelUpdated()
{
    // New System Model, clear out our stored pointers
    _pstandardInControlSet = nullptr;
    _palignmentControlSet = nullptr;
}

void AlignmentNotification::UpdateViewModels()
{
    using LeverOrientation = StandardControlSetViewModel::MixedLeverOrientation;

    // Update the Input ViewModel first
    HJTypes::SignalBipolar steeringInput = StandardControlSetModel::GetSteeringInput( _palignmentControlSet );
    HJTypes::SignalBipolar portReverseInput = StandardControlSetModel::GetReverseInput( _palignmentControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreReverseInput = StandardControlSetModel::GetReverseInput( _palignmentControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdReverseInput = StandardControlSetModel::GetReverseInput( _palignmentControlSet, HJTypes::InputTarget::Starboard );
    HJTypes::SignalBipolar portThrottleInput = StandardControlSetModel::GetThrottleInput( _palignmentControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreThrottleInput = StandardControlSetModel::GetThrottleInput( _palignmentControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdThrottleInput = StandardControlSetModel::GetThrottleInput( _palignmentControlSet, HJTypes::InputTarget::Starboard );
    StandardControlSetViewModel::LeverType leverType = StandardControlSetModel::GetLeverType( _palignmentControlSet );
    LeverOrientation mixedLeverOrientation = StandardControlSetModel::GetMixedLeverOrientation( _palignmentControlSet );
    HJTypes::SignalBipolar portCombinedInput = StandardControlSetModel::GetCombinedInput( _palignmentControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreCombinedInput = StandardControlSetModel::GetCombinedInput( _palignmentControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdCombinedInput = StandardControlSetModel::GetCombinedInput( _palignmentControlSet, HJTypes::InputTarget::Starboard );

    if ( SDUDisplayParameters::ReverseIsInverted() )
    {
        portReverseInput = Utilities::AdditiveInverse( portReverseInput );
        centreReverseInput = Utilities::AdditiveInverse( centreReverseInput );
        stbdReverseInput = Utilities::AdditiveInverse( stbdReverseInput );
    }

    _inputViewModel.SetSteering( steeringInput );
    _inputViewModel.SetLeverType( leverType );
    _inputViewModel.SetMixedLeverOrientation( mixedLeverOrientation );

    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    uint32_t pLineCount = systemModel.PropulsionLines().Count();

    if ( pLineCount == 1 )
    {
        _inputViewModel.SetReverse0( centreReverseInput );
        _inputViewModel.SetReverse1( centreReverseInput );
        _inputViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( centreThrottleInput ) );
        _inputViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( centreThrottleInput ) );
        _inputViewModel.SetCombined0( centreCombinedInput );
        _inputViewModel.SetCombined1( centreCombinedInput );
    }
    else
    {
        if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
        {
            _inputViewModel.SetReverse0( portReverseInput );
            _inputViewModel.SetReverse1( stbdReverseInput );
            _inputViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( portThrottleInput ) );
            _inputViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( stbdThrottleInput ) );
            _inputViewModel.SetCombined0( portCombinedInput );
            _inputViewModel.SetCombined1( stbdCombinedInput );
        }
        else
        {
            _inputViewModel.SetReverse0( stbdReverseInput );
            _inputViewModel.SetReverse1( portReverseInput );
            _inputViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( stbdThrottleInput ) );
            _inputViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( portThrottleInput ) );
            _inputViewModel.SetCombined0( stbdCombinedInput );
            _inputViewModel.SetCombined1( portCombinedInput );
        }
    }

    // Then update the Target ViewModel. Note the alignment checks and the GUI expect the value to be Error if the mode doesn't care.
    HJTypes::SignalBipolar steeringTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar portReverseTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar centreReverseTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar stbdReverseTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar portThrottleTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar centreThrottleTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar stbdThrottleTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar portCombinedTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar centreCombinedTarget = HJTypes::SignalBipolar::Error;
    HJTypes::SignalBipolar stbdCombinedTarget = HJTypes::SignalBipolar::Error;

    switch ( _mode )
    {
        case Mode::AutopilotAlign:
            // Autopilot alignment is always steering to dead ahead
            steeringTarget = _DeadAheadSteeringTarget;
            break;
        case Mode::ControlSetAlign:
            // Set all Steering, Reverse and Throttle Targets to match the control set currently in-control
            steeringTarget = StandardControlSetModel::GetSteeringInput( _pstandardInControlSet );
            portReverseTarget = StandardControlSetModel::GetReverseInput( _pstandardInControlSet, HJTypes::InputTarget::Port );
            centreReverseTarget = StandardControlSetModel::GetReverseInput( _pstandardInControlSet, HJTypes::InputTarget::Centre );
            stbdReverseTarget = StandardControlSetModel::GetReverseInput( _pstandardInControlSet, HJTypes::InputTarget::Starboard );
            portThrottleTarget = StandardControlSetModel::GetThrottleInput( _pstandardInControlSet, HJTypes::InputTarget::Port );
            centreThrottleTarget = StandardControlSetModel::GetThrottleInput( _pstandardInControlSet, HJTypes::InputTarget::Centre );
            stbdThrottleTarget = StandardControlSetModel::GetThrottleInput( _pstandardInControlSet, HJTypes::InputTarget::Starboard );
            portCombinedTarget = StandardControlSetModel::GetCombinedInput( _pstandardInControlSet, HJTypes::InputTarget::Port );
            centreCombinedTarget = StandardControlSetModel::GetCombinedInput( _pstandardInControlSet, HJTypes::InputTarget::Centre );
            stbdCombinedTarget = StandardControlSetModel::GetCombinedInput( _pstandardInControlSet, HJTypes::InputTarget::Starboard );
            break;
        case Mode::ZeroSpeedIdle:
            // Set all Reverse Targets to ZeroSpeed and all Throttle Targets to Idle
            portReverseTarget = _ZeroSpeedReverseTarget;
            centreReverseTarget = _ZeroSpeedReverseTarget;
            stbdReverseTarget = _ZeroSpeedReverseTarget;
            portThrottleTarget = _IdleThrottleTarget;
            centreThrottleTarget = _IdleThrottleTarget;
            stbdThrottleTarget = _IdleThrottleTarget;
            portCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            centreCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            stbdCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            break;
        case Mode::ReduceThrottle:
            if ( _subCode.InputTarget == HJTypes::InputTarget::All )
            {
                portThrottleTarget = _SafeThrottleTarget;
                centreThrottleTarget = _SafeThrottleTarget;
                stbdThrottleTarget = _SafeThrottleTarget;
                portCombinedTarget = _SafeCombinedTarget;
                centreCombinedTarget = _SafeCombinedTarget;
                stbdCombinedTarget = _SafeCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Port )
            {
                portThrottleTarget = _SafeThrottleTarget;
                portCombinedTarget = _SafeCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Centre )
            {
                centreThrottleTarget = _SafeThrottleTarget;
                centreCombinedTarget = _SafeCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Starboard )
            {
                stbdThrottleTarget = _SafeThrottleTarget;
                stbdCombinedTarget = _SafeCombinedTarget;
            }
            else
            {
                // No target we know about
            }
            break;
        case Mode::ThrottleShutdown:
            if ( _subCode.InputTarget == HJTypes::InputTarget::All )
            {
                portThrottleTarget = _IdleThrottleTarget;
                centreThrottleTarget = _IdleThrottleTarget;
                stbdThrottleTarget = _IdleThrottleTarget;
                portCombinedTarget = _ZeroSpeedIdleCombinedTarget;
                centreCombinedTarget = _ZeroSpeedIdleCombinedTarget;
                stbdCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Port )
            {
                portThrottleTarget = _IdleThrottleTarget;
                portCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Centre )
            {
                centreThrottleTarget = _IdleThrottleTarget;
                centreCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            }
            else if ( _subCode.InputTarget == HJTypes::InputTarget::Starboard )
            {
                stbdThrottleTarget = _IdleThrottleTarget;
                stbdCombinedTarget = _ZeroSpeedIdleCombinedTarget;
            }
            else
            {
                // No target we know about
            }
            break;
        case Mode::Inactive:
        default:
            // Do nothing
            break;
    }

    if ( SDUDisplayParameters::ReverseIsInverted() )
    {
        portReverseTarget = Utilities::AdditiveInverse( portReverseTarget );
        centreReverseTarget = Utilities::AdditiveInverse( centreReverseTarget );
        stbdReverseTarget = Utilities::AdditiveInverse( stbdReverseTarget );
    }

    _targetViewModel.SetSteering( steeringTarget );

    if ( pLineCount == 1 )
    {
        _targetViewModel.SetReverse0( centreReverseInput );
        _targetViewModel.SetReverse1( centreReverseInput );
        _targetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( centreThrottleInput ) );
        _targetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( centreThrottleInput ) );
        _targetViewModel.SetCombined0( centreCombinedInput );
        _targetViewModel.SetCombined1( centreCombinedInput );
    }
    else
    {
        if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
        {
            _targetViewModel.SetReverse0( portReverseTarget );
            _targetViewModel.SetReverse1( stbdReverseTarget );
            _targetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( portThrottleTarget ) );
            _targetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( stbdThrottleTarget ) );
            // The target's IsCombined property is irrelevant so it isn't set here.
            _targetViewModel.SetCombined0( portCombinedTarget );
            _targetViewModel.SetCombined1( stbdCombinedTarget );
        }
        else
        {
            _targetViewModel.SetReverse0( stbdReverseTarget );
            _targetViewModel.SetReverse1( portReverseTarget );
            _targetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( stbdThrottleTarget ) );
            _targetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( portThrottleTarget ) );
            // The target's IsCombined property is irrelevant so it isn't set here.
            _targetViewModel.SetCombined0( stbdCombinedTarget );
            _targetViewModel.SetCombined1( portCombinedTarget );
        }
    }

    // Now finally the Alignment ViewModel
    AlignmentViewModel::Alignment steeringAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment portReverseAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment centreReverseAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment stbdReverseAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment portThrottleAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment centreThrottleAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment stbdThrottleAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment portCombinedAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment centreCombinedAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    AlignmentViewModel::Alignment stbdCombinedAligned = AlignmentViewModel::Alignment::AlignmentNotNecessary;

    steeringAligned = CheckSteeringAlignment( steeringInput );
    // Special handling for Control Set Align:
    // If they're all aligned with the default, mark them all as such
    // If they're not, check for the alignment with target on an individual basis
    switch ( leverType )
    {
    case AVX3::StandardControlSetViewModel::LeverType::Mixed:
    case AVX3::StandardControlSetViewModel::LeverType::Separate:
        if ( pLineCount == 1 )
        {
            if ( _mode == Mode::ControlSetAlign &&
                TransferRules::ReverseIsAtZeroSpeed( centreReverseInput, true ) &&
                TransferRules::ThrottleIsAtIdle( centreThrottleInput, true ) )
            {
                centreReverseAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
                centreThrottleAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
            }
            else
            {
                centreReverseAligned = CheckReverseAlignment( centreReverseInput, centreReverseTarget );
                centreThrottleAligned = CheckThrottleAlignment( centreThrottleInput, centreThrottleTarget );
            }
        }
        else
        {
            if ( _mode == Mode::ControlSetAlign &&
                TransferRules::ReverseIsAtZeroSpeed( portReverseInput, true ) &&
                TransferRules::ReverseIsAtZeroSpeed( stbdReverseInput, true ) &&
                TransferRules::ThrottleIsAtIdle( portThrottleInput, true ) &&
                TransferRules::ThrottleIsAtIdle( stbdThrottleInput, true ) )
            {
                portReverseAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
                stbdReverseAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
                portThrottleAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
                stbdThrottleAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
            }
            else
            {
                portReverseAligned = CheckReverseAlignment( portReverseInput, portReverseTarget );
                stbdReverseAligned = CheckReverseAlignment( stbdReverseInput, stbdReverseTarget );
                portThrottleAligned = CheckThrottleAlignment( portThrottleInput, portThrottleTarget );
                stbdThrottleAligned = CheckThrottleAlignment( stbdThrottleInput, stbdThrottleTarget );
            }
        }
        break;
    case AVX3::StandardControlSetViewModel::LeverType::Combined:
        if ( pLineCount == 1 )
        {
            if ( _mode == Mode::ControlSetAlign &&
                TransferRules::CombinedIsAtZeroSpeedIdle( centreCombinedInput, true ) )
            {
                centreCombinedAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
            }
            else
            {
                centreCombinedAligned = CheckCombinedAlignment( centreCombinedInput, centreCombinedTarget );
            }
        }
        else
        {
            if ( _mode == Mode::ControlSetAlign &&
                TransferRules::CombinedIsAtZeroSpeedIdle( portCombinedInput, true ) &&
                TransferRules::CombinedIsAtZeroSpeedIdle( stbdCombinedInput, true ) )
            {
                portCombinedAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
                stbdCombinedAligned = AlignmentViewModel::Alignment::AlignedWithDefault;
            }
            else
            {
                portCombinedAligned = CheckCombinedAlignment( portCombinedInput, portCombinedTarget );
                stbdCombinedAligned = CheckCombinedAlignment( stbdCombinedInput, stbdCombinedTarget );
            }
        }
        break;
    case AVX3::StandardControlSetViewModel::LeverType::Unknown:
    default:
        // Do nothing
        break;
    }

    _alignViewModel.SetSteeringIsAligned( steeringAligned );
    if ( pLineCount == 1 )
    {
        _alignViewModel.SetReverse0IsAligned( centreReverseAligned );
        _alignViewModel.SetReverse1IsAligned( centreReverseAligned );
        _alignViewModel.SetThrottle0IsAligned( centreThrottleAligned );
        _alignViewModel.SetThrottle1IsAligned( centreThrottleAligned );
        // The alignment's IsCombined Property is irrelevant (and not exposed through it's interface)
        // therefore not set here.
        _alignViewModel.SetCombined0IsAligned( centreCombinedAligned );
        _alignViewModel.SetCombined1IsAligned( centreCombinedAligned );
    }
    else
    {
        if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
        {
            _alignViewModel.SetReverse0IsAligned( portReverseAligned );
            _alignViewModel.SetReverse1IsAligned( stbdReverseAligned );
            _alignViewModel.SetThrottle0IsAligned( portThrottleAligned );
            _alignViewModel.SetThrottle1IsAligned( stbdThrottleAligned );
            // The alignment's IsCombined Property is irrelevant (and not exposed through it's interface)
            // therefore not set here.
            _alignViewModel.SetCombined0IsAligned( portCombinedAligned );
            _alignViewModel.SetCombined1IsAligned( stbdCombinedAligned );
        }
        else
        {
            _alignViewModel.SetReverse0IsAligned( stbdReverseAligned );
            _alignViewModel.SetReverse1IsAligned( portReverseAligned );
            _alignViewModel.SetThrottle0IsAligned( stbdThrottleAligned );
            _alignViewModel.SetThrottle1IsAligned( portThrottleAligned );
            // The alignment's IsCombined Property is irrelevant (and not exposed through it's interface)
            // therefore not set here.
            _alignViewModel.SetCombined0IsAligned( stbdCombinedAligned );
            _alignViewModel.SetCombined1IsAligned( portCombinedAligned );
        }
    }

}

AlignmentViewModel::Alignment AlignmentNotification::CheckSteeringAlignment( HJTypes::SignalBipolar input )
{
    // The Steering Input matters when the Mode is AutopilotAlign
    // In all other Modes it's set to Aligned by default
    AlignmentViewModel::Alignment result = AlignmentViewModel::Alignment::NotAligned;

    if ( _mode == Mode::AutopilotAlign )
    {
        if ( TransferRules::SteeringIsAtDeadAhead( input ) )
        {
            result = AlignmentViewModel::Alignment::AlignedWithTarget;
        }
        else
        {
            result = AlignmentViewModel::Alignment::NotAligned;
        }
    }
    else
    {
        result = AlignmentViewModel::Alignment::AlignedWithDefault;
    }
    return result;
}

AlignmentViewModel::Alignment AlignmentNotification::CheckReverseAlignment( HJTypes::SignalBipolar input, HJTypes::SignalBipolar target )
{
    // The Reverse Input matters when the Mode is ControlSetAlign or ZeroSpeedIdle
    AlignmentViewModel::Alignment result = AlignmentViewModel::Alignment::NotAligned;
    if ( target == HJTypes::SignalBipolar::Error )
    {
        // We don't care where this input is
        result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    }
    else
    {
        if ( _mode == Mode::ControlSetAlign )
        {
            if ( TransferRules::ReverseIsAligned( input, target, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if (_mode == Mode::ZeroSpeedIdle )
        {
            if ( TransferRules::ReverseIsAtZeroSpeed( input, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else
        {
            // A target was set but we're not in a mode where we care
            _DEBUG_ASSERT_( false );
            result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
        }
    }
    return result;
}

AlignmentViewModel::Alignment AlignmentNotification::CheckThrottleAlignment( HJTypes::SignalBipolar input, HJTypes::SignalBipolar target )
{
    // The throttle input may be aligned when the Mode is ControlSetAlign,
    // At Idle when the Mode is ControlSetAlign, ZeroSpeedIdle, or Throttle Shutdown
    // And lower than the target when the Mode is ReduceThrottles
    AlignmentViewModel::Alignment result = AlignmentViewModel::Alignment::NotAligned;

    if ( target == HJTypes::SignalBipolar::Error )
    {
        // We don't care where this input is
        result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    }
    else
    {
        if ( _mode == Mode::ControlSetAlign )
        {
            if ( TransferRules::ThrottleIsAligned( input, target, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if ( _mode == Mode::ZeroSpeedIdle || _mode == Mode::ThrottleShutdown )
        {
            if ( TransferRules::ThrottleIsAtIdle( input, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if ( _mode == Mode::ReduceThrottle )
        {
            if ( TransferRules::ThrottleIsLowerThan( input, target ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else
        {
            // A target was set but we're not in a mode where we care
            _DEBUG_ASSERT_( false );
            result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
        }
    }
    return result;
}

AlignmentViewModel::Alignment AlignmentNotification::CheckCombinedAlignment( HJTypes::SignalBipolar input, HJTypes::SignalBipolar target )
{
    // The Combined Input is the combination of the Reverse and Throttle Inputs,
    // so it needs to handle all of the alignment modes
    AlignmentViewModel::Alignment result = AlignmentViewModel::Alignment::NotAligned;
    if ( target == HJTypes::SignalBipolar::Error )
    {
        // We don't care where this input is
        result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
    }
    else
    {
        if ( _mode == Mode::ControlSetAlign )
        {
            if ( TransferRules::CombinedIsAligned( input, target, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if ( _mode == Mode::ZeroSpeedIdle )
        {
            if ( TransferRules::CombinedIsAtZeroSpeedIdle( input, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if ( _mode == Mode::ThrottleShutdown )
        {
            if ( TransferRules::CombinedIsAtIdle( input, true ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else if ( _mode == Mode::ReduceThrottle )
        {
            if ( TransferRules::CombinedIsLowerInMagnitudeThan( input, target ) )
            {
                result = AlignmentViewModel::Alignment::AlignedWithTarget;
            }
            else
            {
                result = AlignmentViewModel::Alignment::NotAligned;
            }
        }
        else
        {
            // A target was set but we're not in a mode where we care
            _DEBUG_ASSERT_( false );
            result = AlignmentViewModel::Alignment::AlignmentNotNecessary;
        }
    }
    return result;
}

AlignmentViewModel::AlignmentMode AlignmentNotification::GetAlignmentMode()
{
    AlignmentViewModel::AlignmentMode alignmentMode;
    switch ( _mode )
    {
        case Mode::AutopilotAlign:
            alignmentMode = AlignmentViewModel::AlignmentMode::SteeringOnly;
            break;
        case Mode::ControlSetAlign:
            alignmentMode = AlignmentViewModel::AlignmentMode::FullControlSet;
            break;
        case Mode::ZeroSpeedIdle:
            alignmentMode = AlignmentViewModel::AlignmentMode::LeversOnly;
            break;
        case Mode::ReduceThrottle:
            alignmentMode = AlignmentViewModel::AlignmentMode::LeversOnly;
            break;
        case Mode::ThrottleShutdown:
            alignmentMode = AlignmentViewModel::AlignmentMode::LeversOnly;
            break;
        case Mode::Inactive:
        default:
            alignmentMode = AlignmentViewModel::AlignmentMode::Normal;
            break;
    }
    return alignmentMode;
}

AlignmentNotification::Mode AlignmentNotification::GetMode( HamJet::Types::AVX3Types::NotificationID id )
{
    AlignmentNotification::Mode mode;
    switch ( id )
    {
        case HamJet::Types::AVX3Types::NotificationID::DynamicAutopilotAlign:
            mode = AlignmentNotification::Mode::AutopilotAlign;
            break;
        case HamJet::Types::AVX3Types::NotificationID::DynamicControlSetAlign:
            mode = AlignmentNotification::Mode::ControlSetAlign;
            break;
        case HamJet::Types::AVX3Types::NotificationID::DynamicZeroSpeedIdleAlign:
            mode = AlignmentNotification::Mode::ZeroSpeedIdle;
            break;
        case HamJet::Types::AVX3Types::NotificationID::DynamicReduceThrottles:
            mode = AlignmentNotification::Mode::ReduceThrottle;
            break;
        case HamJet::Types::AVX3Types::NotificationID::DynamicThrottleShutdown:
            mode = AlignmentNotification::Mode::ThrottleShutdown;
            break;
        default:
            mode = AlignmentNotification::Mode::Inactive;
            break;
    }
    return mode;
}