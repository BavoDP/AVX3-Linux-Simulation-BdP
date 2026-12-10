/// Static class to manage the NotInControl Input Screen in the MainScreen area
///

// Includes
#include "NotInControlInputScreen.h"
#include "MembershipManager.h"
#include "SDUDisplayParameters.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "DisplayModelManager.h"
#include "AVX3SystemModel/Caster.h"
#include "GUI/StandardControlSetModel.h"
#include "GUI/TargetedControlSetModel.h"


// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data;
using namespace HamJet::Models::SystemModels::AVX3;


// Local data
StandardControlSetViewModel NotInControlInputScreen::_inControlSetViewModel( "incontrol" );
RemoteControlSet* NotInControlInputScreen::_pinControlSet;


// Class Implementation

void NotInControlInputScreen::Refresh()
{
    // Refresh all
    _inControlSetViewModel.Refresh();
}

void NotInControlInputScreen::HandleSystemModelUpdated()
{
    // Reset all stored system model pointers, these are now invalid
    _pinControlSet = nullptr;

    // Update the display with the new invalid pointer
    UpdateInputs();
}

void NotInControlInputScreen::HandleInControlSetUpdated( RemoteController& remoteController,
                                                         const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        auto* ppriorInControlSet = _pinControlSet;
        _pinControlSet = remoteController.RemoteControlSetInControl();
        if ( (_pinControlSet != nullptr) && (_pinControlSet->Type() == HJTypes::ControlSetType::ThreeAxis) )
        {
            _pinControlSet = nullptr;
        }

        if ( ppriorInControlSet != _pinControlSet )
        {
            UpdateInputs();
        }
    }
}

void NotInControlInputScreen::UpdateInputs()
{
    using LeverOrientation = StandardControlSetViewModel::MixedLeverOrientation;

    auto* pstandardInControlSet = Caster::Cast<StandardControlSet>( _pinControlSet );

    HJTypes::SignalBipolar steering = StandardControlSetModel::GetSteeringInput( pstandardInControlSet );
    HJTypes::SignalBipolar portReverse = StandardControlSetModel::GetReverseInput( pstandardInControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreReverse = StandardControlSetModel::GetReverseInput( pstandardInControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdReverse = StandardControlSetModel::GetReverseInput( pstandardInControlSet, HJTypes::InputTarget::Starboard );
    HJTypes::SignalBipolar portThrottle = StandardControlSetModel::GetThrottleInput( pstandardInControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreThrottle = StandardControlSetModel::GetThrottleInput( pstandardInControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdThrottle = StandardControlSetModel::GetThrottleInput( pstandardInControlSet, HJTypes::InputTarget::Starboard );
    StandardControlSetViewModel::LeverType leverType = StandardControlSetModel::GetLeverType( pstandardInControlSet );
    LeverOrientation mixedLeverOrientation = StandardControlSetModel::GetMixedLeverOrientation( pstandardInControlSet );
    HJTypes::SignalBipolar portCombined = StandardControlSetModel::GetCombinedInput( pstandardInControlSet, HJTypes::InputTarget::Port );
    HJTypes::SignalBipolar centreCombined = StandardControlSetModel::GetCombinedInput( pstandardInControlSet, HJTypes::InputTarget::Centre );
    HJTypes::SignalBipolar stbdCombined = StandardControlSetModel::GetCombinedInput( pstandardInControlSet, HJTypes::InputTarget::Starboard );

    if ( auto* ptargetedInControlSet = Caster::Cast<TargetedControlSet>( _pinControlSet );
         ptargetedInControlSet != nullptr )
    {
        steering = TargetedControlSetModel::GetSteeringInput( ptargetedInControlSet );
        portReverse = TargetedControlSetModel::GetReverseInput( ptargetedInControlSet, HJTypes::InputTarget::Port );
        centreReverse = TargetedControlSetModel::GetReverseInput( ptargetedInControlSet, HJTypes::InputTarget::Centre );
        stbdReverse = TargetedControlSetModel::GetReverseInput( ptargetedInControlSet, HJTypes::InputTarget::Starboard );
        portThrottle = TargetedControlSetModel::GetThrottleInput( ptargetedInControlSet, HJTypes::InputTarget::Port );
        centreThrottle = TargetedControlSetModel::GetThrottleInput( ptargetedInControlSet, HJTypes::InputTarget::Centre );
        stbdThrottle = TargetedControlSetModel::GetThrottleInput( ptargetedInControlSet, HJTypes::InputTarget::Starboard );
        leverType = TargetedControlSetModel::GetLeverType( ptargetedInControlSet );
        mixedLeverOrientation = TargetedControlSetModel::GetMixedLeverOrientation( ptargetedInControlSet );
        // Targeted Control Sets are never ever 'Combined' Levers.
    }


    if ( SDUDisplayParameters::ReverseIsInverted() )
    {
        portReverse = Utilities::AdditiveInverse( portReverse );
        centreReverse = Utilities::AdditiveInverse( centreReverse );
        stbdReverse = Utilities::AdditiveInverse( stbdReverse );

        // Don't forget the Combined Lever too...
        // http://hamctl/trac/ticket/7447
        portCombined = Utilities::AdditiveInverse( portCombined );
        centreCombined = Utilities::AdditiveInverse( centreCombined );
        stbdCombined = Utilities::AdditiveInverse( stbdCombined );
    }

    _inControlSetViewModel.SetSteering( steering );
    _inControlSetViewModel.SetLeverType( leverType );
    _inControlSetViewModel.SetMixedLeverOrientation( mixedLeverOrientation );


    // Set the input states. Note that the ViewModel will handle the scaling to what the GUI expects.
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    uint32_t pLineCount = systemModel.PropulsionLines().Count();

    if ( pLineCount == 1 )
    {
        _inControlSetViewModel.SetReverse0( centreReverse );
        _inControlSetViewModel.SetReverse1( centreReverse );
        _inControlSetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( centreThrottle ) );
        _inControlSetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( centreThrottle ) );
        _inControlSetViewModel.SetCombined0( centreCombined );
        _inControlSetViewModel.SetCombined1( centreCombined );
    }
    else
    {
        if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
        {
            _inControlSetViewModel.SetReverse0( portReverse );
            _inControlSetViewModel.SetReverse1( stbdReverse );
            _inControlSetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( portThrottle ) );
            _inControlSetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( stbdThrottle ) );
            _inControlSetViewModel.SetCombined0( portCombined );
            _inControlSetViewModel.SetCombined1( stbdCombined );
        }
        else
        {
            _inControlSetViewModel.SetReverse0( stbdReverse );
            _inControlSetViewModel.SetReverse1( portReverse );
            _inControlSetViewModel.SetThrottle0( Convert::Depolarise<HJTypes::Signal>( stbdThrottle ) );
            _inControlSetViewModel.SetThrottle1( Convert::Depolarise<HJTypes::Signal>( portThrottle ) );
            _inControlSetViewModel.SetCombined0( stbdCombined );
            _inControlSetViewModel.SetCombined1( portCombined );
        }
    }
}
