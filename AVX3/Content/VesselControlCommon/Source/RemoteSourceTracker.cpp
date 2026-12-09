/// Remote Source Tracker
///
/// Static class to report Source Functionality to the RemoteNotificationController.
///

// Includes
#include "RemoteSourceTracker.h"
#include "SystemModelManager.h"
#include "VesselControlParameters.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using SystemModels::AVX3::SystemConstraints;
using namespace HamJet::RTE::Patterns;

using RemoteControlSetCheckFunction = Function<bool, RemoteControlSet&>;
using StandardControlSetCheckFunction = Function<bool, StandardControlSet&>;
using ThreeAxisControlSetCheckFunction = Function<bool, ThreeAxisControlSet&>;
using FireFightingControlSetCheckFunction = Function<bool, FireFightingControlSet&>;
using OperatorHMICheckFunction = Function<bool, OperatorHMI&>;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
static_assert( SystemConstraints::MaximumAdvancedControllers < ( sizeof( uint8_t ) * 8 ), "An 8 bit array is not large enough" );
HamJet::RTE::Collections::BitArray8 RemoteSourceTracker::_advancedControlSurgeIsDysfunctional;
HamJet::RTE::Collections::BitArray8 RemoteSourceTracker::_advancedControlSwayIsDysfunctional;
HamJet::RTE::Collections::BitArray8 RemoteSourceTracker::_advancedControlYawIsDysfunctional;

// Constant data

// Local Functions

void RemoteSourceTracker::HandleAdvancedControlsInputUpdated( SystemModels::AVX3::AdvancedController& advancedController,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    uint32_t advancedControllerIndex = advancedController.Index();

    _advancedControlSurgeIsDysfunctional.Set( advancedControllerIndex, advancedController.SurgeInput().IsDysfunctional() );
    _advancedControlSwayIsDysfunctional.Set( advancedControllerIndex, advancedController.SwayInput().IsDysfunctional() );
    _advancedControlYawIsDysfunctional.Set( advancedControllerIndex, advancedController.YawInput().IsDysfunctional() );
}

bool RemoteSourceTracker::CheckRemoteAdvancedControlSurgeInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    return CheckFunctionality( isDysfunctional, advancedControllerIndex, _advancedControlSurgeIsDysfunctional );
}

bool RemoteSourceTracker::CheckRemoteAdvancedControlSwayInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    return CheckFunctionality( isDysfunctional, advancedControllerIndex, _advancedControlSwayIsDysfunctional );
}

bool RemoteSourceTracker::CheckRemoteAdvancedControlYawInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    return CheckFunctionality( isDysfunctional, advancedControllerIndex, _advancedControlYawIsDysfunctional );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteTakeControlInputIsDysfunctional( uint32_t& controlSetIndex,
                                                                                  ControlSetType& controlSetType )
{
    RemoteControlSetCheckFunction takeControlInputCheck( []( RemoteControlSet& controlSet )
    {
        return ButtonIsDysfunctional( controlSet.TakeControlInput() );
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, controlSetType, takeControlInputCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteSteeringInputIsDysfunctional( uint32_t& controlSetIndex )
{
    StandardControlSetCheckFunction steeringCheck( []( StandardControlSet& controlSet )
    {
        return controlSet.SteeringInput().IsDysfunctional();
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, steeringCheck );
}

FireFightingControlSetCheck RemoteSourceTracker::RemoteJETfighterOnOffInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex )
{
    FireFightingControlSetCheckFunction onOffInputsCheck( []( FireFightingControlSet& controlSet )
    {
        return ( ButtonIsDysfunctional( controlSet.OnOffInput() ) );
    } );

    return FireFightingControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                        controlStationIndex, fificontrolSetIndex, onOffInputsCheck );
}

FireFightingControlSetCheck RemoteSourceTracker::RemoteJETfighterThrottleIdleInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex )
{
    FireFightingControlSetCheckFunction throttleIdleInputsCheck( []( FireFightingControlSet& controlSet )
    {
        return ( ButtonIsDysfunctional( controlSet.ThrottleIdleInput() ) );
    } );

    return FireFightingControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                        controlStationIndex, fificontrolSetIndex, throttleIdleInputsCheck );
}

FireFightingControlSetCheck RemoteSourceTracker::RemoteJETfighterThrottleInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex )
{
    FireFightingControlSetCheckFunction throttleInputCheck( []( FireFightingControlSet& controlSet )
    {
        return controlSet.ThrottleInput().IsDysfunctional();
    } );

    return FireFightingControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                        controlStationIndex, fificontrolSetIndex, throttleInputCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteReverseInputIsDysfunctional( uint32_t& controlSetIndex )
{
    StandardControlSetCheckFunction reverseCheck( []( StandardControlSet& controlSet )
    {
        bool inputIsDysfunctional = false;
        if ( ( !controlSet.HasDualInputs() ) || ( controlSet.ReverseAndThrottleInputsAreCombined() ) )
        {
            // Can never be dysfunctional as there's no Reverse Input
        }
        else
        {
            for ( uint32_t index = 0; ( ( index < DualInput::MaxInputs ) && !inputIsDysfunctional ); index++ )
            {
                DualInput* dualInput = controlSet.GetDualInput( index );

                // Only perform the check for this Control Set if it's the Primary Parent, to avoid triggering multiple Alarms
                // when the Dual Input is shared amongst multiple Standard Control Sets
                if ( ( dualInput != nullptr ) && ( &( dualInput->PrimaryParent() ) == &controlSet ) )
                {
                    for ( uint32_t j = 0; ( ( j < DualInput::MaxInputs ) && !inputIsDysfunctional ); j++ )
                    {
                        if ( dualInput->InputSurface( j ) == HamJet::Types::HJTypes::ControlSurface::Reverse )
                        {
                            inputIsDysfunctional = dualInput->Input( index )->IsDysfunctional();
                        }
                    }
                }
            }
        }
        return inputIsDysfunctional;
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, reverseCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteThrottleInputIsDysfunctional( uint32_t& controlSetIndex )
{
    StandardControlSetCheckFunction throttleCheck( []( StandardControlSet& controlSet )
    {
        bool inputIsDysfunctional = false;
        if ( ( !controlSet.HasDualInputs() ) || ( controlSet.ReverseAndThrottleInputsAreCombined() ) )
        {
            // Can never be dysfunctional as there's no Throttle Input
        }
        else
        {
            for ( uint32_t index = 0; ( ( index < DualInput::MaxInputs ) && !inputIsDysfunctional ); index++ )
            {
                DualInput* dualInput = controlSet.GetDualInput( index );

                // Only perform the check for this Control Set if it's the Primary Parent, to avoid triggering multiple Alarms
                // when the Dual Input is shared amongst multiple Standard Control Sets
                if ( ( dualInput != nullptr ) && ( &( dualInput->PrimaryParent() ) == &controlSet ) )
                {
                    for ( uint32_t j = 0; ( ( j < DualInput::MaxInputs ) && !inputIsDysfunctional ); j++ )
                    {
                        if ( dualInput->InputSurface( j ) == HamJet::Types::HJTypes::ControlSurface::Throttle )
                        {
                            inputIsDysfunctional = dualInput->Input( index )->IsDysfunctional();
                        }
                    }
                }
            }
        }
        return inputIsDysfunctional;
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, throttleCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteCombinedInputIsDysfunctional( uint32_t& controlSetIndex )
{
    StandardControlSetCheckFunction combinedCheck( []( StandardControlSet& controlSet )
    {
        bool inputIsDysfunctional = false;
        if ( ( controlSet.HasDualInputs() ) && ( controlSet.ReverseAndThrottleInputsAreCombined() ) )
        {
            for ( uint32_t index = 0; ( ( index < DualInput::MaxInputs ) && !inputIsDysfunctional ); index++ )
            {
                // No need to check individual inputs as we can assume that both Inputs on a Combined Lever are Combined,
                // and there are no other Unit Configurations with Combined Inputs."
                DualInput* dualInput = controlSet.GetDualInput( DualInput::UnitConfiguration::Combined );

                // Only perform the check for this Control Set if it's the Primary Parent, to avoid triggering multiple Alarms
                // when the Dual Input is shared amongst multiple Standard Control Sets
                if ( (dualInput != nullptr) && ( &( dualInput->PrimaryParent() ) == &controlSet ) )
                {
                    inputIsDysfunctional = dualInput->Input( index )->IsDysfunctional();
                }
            }
        }
        else
        {
            // Can never be dysfunctional as there's no Combined Input
        }
        return inputIsDysfunctional;
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, combinedCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteVirtualAnchorInputIsDysfunctional( uint32_t& controlSetIndex )
{
    ThreeAxisControlSetCheckFunction virtualAnchorInputCheck( []( ThreeAxisControlSet& controlSet )
    {
        return ButtonIsDysfunctional( controlSet.VirtualAnchorInput() );
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, virtualAnchorInputCheck );
}

RemoteControlSetCheck RemoteSourceTracker::RemoteStationKeepingInputIsDysfunctional( uint32_t& controlSetIndex )
{
    ThreeAxisControlSetCheckFunction stationKeepingInputCheck( []( ThreeAxisControlSet& controlSet )
    {
        return ButtonIsDysfunctional( controlSet.StationKeepingInput() );
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, stationKeepingInputCheck );
}

RemoteControlSetCheck RemoteSourceTracker::MouseboatHandleButtonsInputIsDysfunctional( uint32_t& controlSetIndex)
{
    ThreeAxisControlSetCheckFunction handleInputsCheck( []( ThreeAxisControlSet& controlSet )
    {
        return ( ButtonIsDysfunctional( controlSet.HoldInput() ) ||
                 ButtonIsDysfunctional( controlSet.GainDecrementInput() ) ||
                 ButtonIsDysfunctional( controlSet.GainIncrementInput() ) );
    } );

    return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(),
                                  controlSetIndex, handleInputsCheck );
}

OperatorHMICheck RemoteSourceTracker::RemoteGearboxButtonsInputIsDysfunctional( uint32_t& operatorHMIIndex )
{
    OperatorHMICheckFunction gearboxCheck( []( OperatorHMI& operatorHMI )
    {
        bool inputIsDysfunctional = false;
        for ( uint_fast8_t i = 0; ( ( operatorHMI.GearboxInput( i ) != nullptr ) && !inputIsDysfunctional ); i++ )
        {
            /// PENDING: Should this use a ButtonIsDysfunctional(LocationTargetedSource) ?
            inputIsDysfunctional = operatorHMI.GearboxInput( i )->IsDysfunctional();
        }
        return inputIsDysfunctional;
    } );

    // Primary and External Operator HMIs all get their own Operating Position.
    // We can exclude Primary Hybrid because those don't get GearboxInputs bound.
    // We must exclude ExternalAssociated (PENDING: or future Secondary OperatorHMIs) because those may alias with the indices for Primary Operator HMIs.
    OperatorHMICheckFunction isPrimaryOrExternal( []( OperatorHMI& operatorHMI )
                                                      {
                                                          return ( operatorHMI.Role == AVX3Types::OperatorHMIRole::Primary ) ||
                                                                 ( operatorHMI.Role == AVX3Types::OperatorHMIRole::External );
                                                      } );

    return OperatorHMICheck( SystemModelManager::Instance().SystemModel(),
                             operatorHMIIndex, gearboxCheck, isPrimaryOrExternal );
}

OperatorHMICheck RemoteSourceTracker::ExternalElectricAndHybridInputIsDysfunctional( uint32_t& operatorHMIIndex )
{
    OperatorHMICheckFunction inputCheck( []( OperatorHMI& operatorHMI )
    {
        return operatorHMI.AnyElectricAndHybridInputSourcesAreDysfunctional();
    } );

    // PENDING: External Operator HMIs could be easily included in this check, as External and External Associated Operator HMIs can't alias:
    // External Operator HMIs get their own Operating Position. however the XCIU doesn't currently send the required PGs.
    // A JETlink Hybrid or Electric Vessel would probably want to re-use the same PGs we're using for the EHDU.
    // It stands to reason that such an implementation would want the same Alarms, however the Alarm wording may need changing at that time.
    OperatorHMICheckFunction isExternalAssociated( []( OperatorHMI& operatorHMI )
                                                     {
                                                         return ( operatorHMI.Role == AVX3Types::OperatorHMIRole::ExternalAssociated );
                                                     } );
    return OperatorHMICheck( SystemModelManager::Instance().SystemModel(),
                             operatorHMIIndex, inputCheck, isExternalAssociated );
}

bool RemoteSourceTracker::ButtonIsDysfunctional( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::ButtonState>& source )
{
    // ButtonStates may be Functional but Unknown: this is considered as Dysfunctional for this case
    bool valueIsOK = ( source.NotEquals( HamJet::Types::HJTypes::ButtonState::IsUnknown ) );
    return ( !valueIsOK || source.IsDysfunctional() );
}

bool RemoteSourceTracker::CheckFunctionality( bool& isDysfunctional, uint32_t& index, HamJet::RTE::Collections::BitArray8& bitArray )
{
    isDysfunctional = bitArray.Get( index );

    return ++index < bitArray.Count();
}