/// Manages the control mode
///

// Includes
#include "ControlModeManager.h"
#include "RemoteSourceTracker.h"
#include "ErrorController.h"
#include "VesselControlParameters.h"
#include "Transfer.h"
#include "RemoteBackupController.h"

#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "SystemModelManager.h"
#include "TransferRules.h"
#include "Context.h"
#include "Synchronisation.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3SystemModel/Caster.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJThrustModels/VesselModel.h"
#include "HJTypes/Utilities.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Models::Control;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Data::Utilities;

using namespace HamJet::Types;
using HamJet::RTE::Collections::List;


// Defines & Macros

// Types

// Local Data
const AVX3Types::PropulsionLineErrorID ControlModeManager::_RelevantPropulsionLineErrorIDsForPropulsionLineCriteria[] =
{
    AVX3Types::PropulsionLineErrorID::JetSteeringPosition,
    AVX3Types::PropulsionLineErrorID::JetReverseDuctPosition,
    AVX3Types::PropulsionLineErrorID::JetSteeringFeedback,
    AVX3Types::PropulsionLineErrorID::JetReverseDuctFeedback,
    AVX3Types::PropulsionLineErrorID::LostShaftRPM,
    AVX3Types::PropulsionLineErrorID::LostJetFunctionality,
    AVX3Types::PropulsionLineErrorID::LostRemoteControl,
    AVX3Types::PropulsionLineErrorID::ThrottleControl,
    AVX3Types::PropulsionLineErrorID::ShaftNotRotating,
    AVX3Types::PropulsionLineErrorID::TooManyErrors
};

const AVX3Types::PropulsionLineErrorID ControlModeManager::_RelevantPropulsionLineErrorIDsForAdvancedControlCriteria[] =
{
    AVX3Types::PropulsionLineErrorID::ThrustVectorControl,
    AVX3Types::PropulsionLineErrorID::TooManyErrors
};

const AVX3Types::RemoteErrorID ControlModeManager::_RelevantRemoteErrorIDsForPropulsionLineCriteria[] =
{
    AVX3Types::RemoteErrorID::LostPropulsionSystemFunctionality,
    AVX3Types::RemoteErrorID::TooManyErrors
};

const AVX3Types::RemoteErrorID ControlModeManager::_RelevantRemoteErrorIDsForAdvancedControlCriteria[] =
{
    AVX3Types::RemoteErrorID::ThrustVectorControl,
    AVX3Types::RemoteErrorID::AdvancedControlsGPSPowerFault,
    AVX3Types::RemoteErrorID::AdvancedControlsGPSLossOfComms,
    AVX3Types::RemoteErrorID::AdvancedControlsGPSDegraded,
    AVX3Types::RemoteErrorID::AdvancedControlsMotionSensorFault,
    AVX3Types::RemoteErrorID::DisallowedGPSSoftwareVersion,
    AVX3Types::RemoteErrorID::AdvancedControlsMeasurements,
    AVX3Types::RemoteErrorID::AdvancedControlsControlInput,
    AVX3Types::RemoteErrorID::TooManyErrors
};

ControlModeSTM ControlModeManager::_controlModeStateMachine;

HJTypes::ControlMode ControlModeManager::_controlMode = HJTypes::ControlMode::Thrust;
HJTypes::ControlAction ControlModeManager::_controlAction = HJTypes::ControlAction::Manoeuvring;
HJTypes::ControlMethod ControlModeManager::_controlMethod = HJTypes::ControlMethod::DirectSurface;

ButtonStateReceiver ControlModeManager::_holdToggleButton{};
ButtonStateReceiver ControlModeManager::_takeControlButton{};
ButtonStateReceiver ControlModeManager::_virtualAnchorButton{};
ButtonStateReceiver ControlModeManager::_stationKeepingButton{};

bool ControlModeManager::_advancedControlFunctionsAreAvailable = false;
bool ControlModeManager::_advancedControlInputsAreFunctional = false;
bool ControlModeManager::_inControlInputsAreInRange = false;
bool ControlModeManager::_relevantPropulsionLineErrorPresentInPropulsionLineErrorList = false;
bool ControlModeManager::_relevantAdvancedControlErrorPresentInPropulsionLineErrorList = false;
bool ControlModeManager::_relevantPropulsionLineErrorPresentInRemoteErrorList = false;
bool ControlModeManager::_relevantAdvancedControlErrorPresentInRemoteErrorList = false;

bool ControlModeManager::_allPropulsionLinesAreInRemote = false;
bool ControlModeManager::_allPropulsionLinesAreInDrive = false;
bool ControlModeManager::_emergencyDisengageIsPresent = false;
bool ControlModeManager::_engineInLocal = false;
bool ControlModeManager::_electricMachineInLocal = false;
bool ControlModeManager::_acuPowerFaultIsPresent = false;
bool ControlModeManager::_anyPropulsionLineIsInElectric = false;
bool ControlModeManager::_anyUtilisedPropulsionLineIsInFiFiActivated = false;

PropulsionLineSpecific<bool> ControlModeManager::_propulsionLineCriteriaIsIgnored( false );

// Class Implementation

HJTypes::ControlMode ControlModeManager::ControlMode()
{
    return _controlMode;
}

HJTypes::ControlAction ControlModeManager::ControlAction()
{
    return _controlAction;
}

HJTypes::ControlMethod ControlModeManager::ControlMethod()
{
    return _controlMethod;
}

bool ControlModeManager::StationKeepingIsAvailable()
{
    return JETanchorControlModesAreAvailable() && VesselModel::SwayControlIsPossible();
}

bool ControlModeManager::VirtualAnchorIsAvailable()
{
    return JETanchorControlModesAreAvailable();
}

bool ControlModeManager::HeadingAndVelocityIsAvailable()
{
    return AutoTuneHasCompleted() && NavigationControlCriteriaIsMet();
}

bool ControlModeManager::IsSubstateOfThreeAxis( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfThreeAxis( state );
}

bool ControlModeManager::IsSubstateOfThreeAxisThrustHolding( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfThreeAxisThrustHolding( state );
}

bool ControlModeManager::IsSubstateOfVirtualAnchor( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfVirtualAnchor( state );
}

bool ControlModeManager::IsSubstateOfStationKeeping( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfStationKeeping( state );
}

bool ControlModeManager::IsSubstateOfVelocityHolding( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfVelocityHolding( state );
}

bool ControlModeManager::IsSubstateOfAdvancedControlExternal( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfAdvancedControlExternal( state );
}

bool ControlModeManager::IsSubstateOfThreeAxisExternal( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfThreeAxisExternal( state );
}

bool ControlModeManager::IsSubstateOfThrustVector( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfThrustVector( state );
}

bool ControlModeManager::IsSubstateOfHeadingAndVelocity( ControlModeSTM::State state )
{
    return _controlModeStateMachine.SubstateOfHeadingAndVelocity( state );
}

bool ControlModeManager::InAdvancedControl()
{
    ControlModeSTM::State current = _controlModeStateMachine.GetState();

    // Basically ANY Advanced Control Mode EXCEPT for Advanced Control External ( // PENDING:(WLF:) Is that right??? )
    return _controlModeStateMachine.SubstateOfVirtualAnchor( current ) ||
           _controlModeStateMachine.SubstateOfStationKeeping( current ) ||
           _controlModeStateMachine.SubstateOfVelocity( current ) ||
           _controlModeStateMachine.SubstateOfStabilisedHelm( current ) ||
           _controlModeStateMachine.SubstateOfHeadingAndVelocity( current );
}

bool ControlModeManager::InThreeAxis()
{
    ControlModeSTM::State current = _controlModeStateMachine.GetState();

    /// For symmetry with InAdvancedControl, this is "Three Axis Thrust" but NOT for "Three Axis External"
    /// ( // PENDING:(NE:) Is that right??? ).
    return _controlModeStateMachine.SubstateOfThreeAxisThrust( current );
}

bool ControlModeManager::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() )
    {
        SystemModelManager* pmodelManager = SystemModelManager::GetInstance();
        SystemModels::AVX3::RemoteController* ppeer = pmodelManager->PeerRemoteController();
        if ( ppeer != nullptr )
        {
            isSynchronised &= (
                // Control Mode
                Synchronisation::ValueIsAligned(
                    _controlMode, ppeer->ControlMode().Latched() ) &&
                // Control Action
                Synchronisation::ValueIsAligned(
                    _controlAction, ppeer->ControlAction().Latched() )
                );
        }
        else
        {
            // We can't compare for Synchronisation
            // PENDING: What to do?
            // Currently returns 'true' as there is nothing to synchronise against, so we
            // should proceed as if all is well.
        }
    }
    return isSynchronised;
}
void ControlModeManager::HandleControlModeSTMStateChanged( ControlModeSTM::State previous, ControlModeSTM::State current )
{
    if ( _controlModeStateMachine.SubstateOfStandardThrust( current ) )
    {
        _controlMode = ControlMode::Thrust;
        _controlAction = ControlAction::Manoeuvring;
    }
    else if ( _controlModeStateMachine.SubstateOfThreeAxisThrust( current ) )
    {
        _controlMode = ControlMode::Thrust;
        _controlAction = _controlModeStateMachine.SubstateOfThreeAxisThrustHolding( current ) ? ControlAction::Holding
                                                                                              : ControlAction::Manoeuvring;
    }
    else if ( _controlModeStateMachine.SubstateOfVelocity( current ) )
    {
        _controlMode = ControlMode::Velocity;
        _controlAction = _controlModeStateMachine.SubstateOfVelocityHolding( current ) ? ControlAction::Holding
                                                                                       : ControlAction::Manoeuvring;
    }
    else if ( _controlModeStateMachine.SubstateOfVirtualAnchor( current ) )
    {
        _controlMode = ControlMode::VirtualAnchor;
        _controlAction = _controlModeStateMachine.SubstateOfVirtualAnchorManoeuvring( current ) ? ControlAction::Manoeuvring
                                                                                                : ControlAction::Holding;
    }
    else if ( _controlModeStateMachine.SubstateOfStationKeeping( current ) )
    {
        _controlMode = ControlMode::StationKeeping;
        _controlAction = _controlModeStateMachine.SubstateOfStationKeepingManoeuvring( current ) ? ControlAction::Manoeuvring
                                                                                                 : ControlAction::Holding;
    }
    else if ( _controlModeStateMachine.SubstateOfAdvancedControlExternal( current ) )
    {
        _controlMode = ControlMode::AdvancedControlExternal;
        _controlAction = ControlAction::Manoeuvring;
    }
    else if ( _controlModeStateMachine.SubstateOfThreeAxisExternal( current ) )
    {
        _controlMode = ControlMode::ThreeAxisExternal;
        _controlAction = ControlAction::Manoeuvring;
    }
    else if ( _controlModeStateMachine.SubstateOfStabilisedHelm( current ) )
    {
        _controlMode = ControlMode::StabilisedHelm;
        _controlAction = _controlModeStateMachine.SubstateOfStabilisedHelmManoeuvring( current )                ? ControlAction::Manoeuvring :
                         _controlModeStateMachine.GetState() == ControlModeSTM::State::StabilisedHelmHolding    ? ControlAction::Holding :
                         _controlModeStateMachine.SubstateOfStabilisedHelmTransiting(current)                   ? ControlAction::Transiting : ControlAction::Invalid;
    }
    else if ( _controlModeStateMachine.SubstateOfHeadingAndVelocity( current ) )
    {
        _controlMode = ControlMode::HeadingAndVelocity;
        // Heading & Velocity 'Holding' is a safe fall-back state - it means we cannot control to a Heading and/or Velocity, but we have
        // NOWHERE else to drop back to. The best we can do is drop to Zero / Null Thrust and warn the User...
        _controlAction = _controlModeStateMachine.GetState() == ControlModeSTM::State::HeadingAndVelocityHoldingZeroThrust ? ControlAction::Holding
                                                                                                                           : ControlAction::Manoeuvring;
        // PENDING:(WLF:) Support for Heading And Yaw Thrust + Yaw Thrust And Velocity
        // Do we do them as separate Control Modes? Or just go from the Navigation Control Set Control Mode Input?
        // We *COULD* do the latter and do it so:
        //  Heading + Velocity = ControlMode::HeadingAndVelocity + ControlAction::Transiting
        //  Heading + Surge Thrust = ControlMode::HeadingAndVelocity + ControlAction::Manoeuvring
        //  Yaw Thrust + Velocity = ControlMode::Velocity + ControlAction::Manoeuvring
        // ... but that doesn't mean that we *should*...
        // In fact, does ControlModeManager need to be involved at all??? Can't the ACUControl VesselDynamicsManager just follow the Navigation Control Set Control Mode Input???
        // And this Manager simply stays as `HeadingAndVelocity` + `Manoeuvring` / `Holding` ???
    }
    else
    {
        // This should never happen. All states should be covered above.
        _DEBUG_ASSERT_( false );
        _controlMode = ControlMode::Thrust;
        _controlAction = ControlAction::Manoeuvring;
    }

    // Work out Control Method.
    if ( _controlModeStateMachine.SubstateOfThrustVector( current ) )
    {
        _controlMethod = ControlMethod::ThrustVector;
    }
    else
    {
        _controlMethod = ControlMethod::DirectSurface;
    }
}

void ControlModeManager::HandleControlTransferredOrReasserted()
{
    if ( Caster::Cast<ThreeAxisControlSet>( Transfer::ControlSetInControl() ) != nullptr )
    {
        // Three Axis Controller Inputs
        _controlModeStateMachine.ThreeAxisControlSetInControl();
    }
    else if ( Caster::Cast<NavigationControlSet>( Transfer::ControlSetInControl() ) != nullptr )
    {
        _inControlInputsAreInRange = NavigationInputsAreInRange( *( Caster::Cast<NavigationControlSet>( Transfer::ControlSetInControl() ) ) );
        _controlModeStateMachine.SetControlInputCriteriaIsMet( _inControlInputsAreInRange );
        // Navigation Control (Heading & Velocity) Inputs
        _controlModeStateMachine.NavigationControlSetInControl();
    }
    else
    {
        // Either NOTHING, a Standard, a Targeted, or an Unknown Type of Control Set - safest thing to do is pretend it's a Standard one
        // as this disables all 3-axis features...
        _controlModeStateMachine.StandardControlSetInControl();
    }
}


void ControlModeManager::HandleControlModeAndActionUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // Trying the best to synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
    if ( !LeadershipManager::IsLeading( Group::Vessel ) )
    {
        const auto peerControlMode = remoteController.ControlMode().Latched();
        const auto peerControlAction = remoteController.ControlAction().Latched();
        const auto inControlSet = remoteController.InControlSetContext().Latched();

        if ( peerControlMode.has_value() &&
             peerControlAction.has_value() &&
             inControlSet.has_value() )
        {
            if ( ( _controlMode != peerControlMode.value() ) || ( _controlAction != peerControlAction.value() ) )
            {
                // Set the correct state using the leader's ControlMode and ControlAction
                if ( ( peerControlMode.value() == ControlMode::Thrust ) && ( peerControlAction.value() == ControlAction::Manoeuvring ) )
                {
                    if ( ( inControlSet.value().Type() == HJTypes::ControlSetType::Standard ) ||
                         ( inControlSet.value().Type() == HJTypes::ControlSetType::Targeted ) )
                    {
                        // NOTE that for the porpoises of the State Machine, Standard and Targeted are effectively the same thing.
                        // See HandleControlTransferredOrReasserted() - "...safest thing to do is pretend it's a Standard one as this
                        // disables all 3-axis features..."
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StandardThrustManoeuvringWithNonZeroInput );
                    }
                    else if ( inControlSet.value().Type() == HJTypes::ControlSetType::ThreeAxis )
                    {
                        // Sub-state entry point
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
                    }
                    else
                    {
                        // Unhandled ControlSetType
                        // We never ever do "Thrust Manoeuvring" with a Navigation Control Set in-control...
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( ( peerControlMode.value() == ControlMode::Thrust ) && ( peerControlAction.value() == ControlAction::Holding ) )
                {
                    // Sub-state entry point
                    _controlModeStateMachine.SetState( BaseControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );
                }
                else if ( peerControlMode.value() == ControlMode::StationKeeping )
                {
                    if ( peerControlAction.value() == ControlAction::Manoeuvring )
                    {
                        // Sub-state entry point
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StationKeepingWithNonZeroInput );
                    }
                    else if ( peerControlAction.value() == ControlAction::Holding )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StationKeepingHolding );
                    }
                    else
                    {
                        // Invalid ControlAction
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( peerControlMode.value() == ControlMode::VirtualAnchor )
                {
                    if ( peerControlAction.value() == ControlAction::Manoeuvring )
                    {
                        // Sub-state entry point
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::VirtualAnchorWithNonZeroInput );
                    }
                    else if ( peerControlAction.value() == ControlAction::Holding )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::VirtualAnchorHolding );
                    }
                    else
                    {
                        // Invalid ControlAction
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( peerControlMode.value() == ControlMode::Velocity )
                {
                    if ( peerControlAction.value() == ControlAction::Holding )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::VelocityHoldWaitingForZeroInput );
                    }
                    else
                    {
                        // Undefined (Velocity - Manoeuvring) or Invalid ControlAction
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( peerControlMode.value() == ControlMode::StabilisedHelm )
                {
                    if ( peerControlAction.value() == ControlAction::Manoeuvring )
                    {
                        // Sub-state entry point
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StabilisedHelmWithNonZeroInput );
                    }
                    else if ( peerControlAction.value() == ControlAction::Holding )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StabilisedHelmHolding );
                    }
                    else if ( peerControlAction.value() == ControlAction::Transiting )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::StabilisedHelmTransitingWithNonZeroInput );
                    }
                    else
                    {
                        // Invalid ControlAction
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( peerControlMode.value() == ControlMode::HeadingAndVelocity )
                {
                    if ( peerControlAction.value() == ControlAction::Manoeuvring )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::HeadingAndVelocityManoeuvring );
                    }
                    else if ( peerControlAction.value() == ControlAction::Holding )
                    {
                        _controlModeStateMachine.SetState( BaseControlModeSTM::State::HeadingAndVelocityHoldingZeroThrust );
                    }
                    else
                    {
                        // Invalid ControlAction
                        _DEBUG_ASSERT_( false );
                        // Do nothing. Stays in the last valid state.
                    }
                }
                else if ( peerControlMode.value() == ControlMode::AdvancedControlExternal )
                {
                    _controlModeStateMachine.SetState( BaseControlModeSTM::State::AdvancedControlExternalWaitingForZeroInput );
                }
                else if ( peerControlMode.value() == ControlMode::ThreeAxisExternal )
                {
                    _controlModeStateMachine.SetState( BaseControlModeSTM::State::ThreeAxisExternalWaitingForZeroInput );
                }
                else
                {
                    // Unknown ControlMode ControlAction combination
                    _DEBUG_ASSERT_( false );
                    // Do nothing. Stays in the last valid state.
                }
            }
        }
    }
}


void ControlModeManager::UpdateCriteria()
{
    _controlModeStateMachine.SetControlInputCriteriaIsMet( _inControlInputsAreInRange );

    _controlModeStateMachine.SetPropulsionLineCriteriaIsMet( _allPropulsionLinesAreInRemote &&
                                                             _allPropulsionLinesAreInDrive &&
                                                             !_emergencyDisengageIsPresent &&
                                                             !_engineInLocal &&
                                                             !_electricMachineInLocal &&
                                                             !_relevantPropulsionLineErrorPresentInPropulsionLineErrorList &&
                                                             !_relevantPropulsionLineErrorPresentInRemoteErrorList &&
                                                             !_anyUtilisedPropulsionLineIsInFiFiActivated &&
                                                             // Effectively the same as "_allPropulsionLinesAreInRemote" for Remote (SDU-based) Backup
                                                             !RemoteBackupController::IsActiveOnAnyPropulsionLine() );

    // Helper functions are put at the end to take the performance advantage of short circuiting.
    _controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( _advancedControlFunctionsAreAvailable &&
                                                                 ( VesselModel::Status == ErrorNo::ErrorOK ) &&
                                                                 !_relevantAdvancedControlErrorPresentInRemoteErrorList &&
                                                                 !_relevantAdvancedControlErrorPresentInPropulsionLineErrorList &&
                                                                 !_acuPowerFaultIsPresent &&
                                                                 _advancedControlInputsAreFunctional &&
                                                                 ( DEPRECATEDVesselControlParameters::AllowAdvancedControlsInElectricMode() || !_anyPropulsionLineIsInElectric ) );
}

void ControlModeManager::HandleHeadingAndVelocityFeedbackUpdated( AdvancedController& advancedController,
                                                                  const SourceEvents& eventFlags )
{
    const auto SurgeVesselVelocityFeedback = advancedController.SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );
    const auto SwayVesselVelocityFeedback = advancedController.SwayVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );
    const auto YawVesselVelocityFeedback = advancedController.YawVesselVelocityFeedback().Value( HJTypes::AngularVelocityBipolar::Error );

    bool vesselIsStationaryInSurge = IsInRange( DEPRECATEDVesselControlParameters::SurgeStationaryLimit() ) &&
                                     IsInRange( SurgeVesselVelocityFeedback ) &&
                                     IsWithinTolerance( Convert::ConstantTo<VelocityBipolar>( 0 ),
                                                        SurgeVesselVelocityFeedback,
                                                        Convert::TypeTo<VelocityBipolar>( DEPRECATEDVesselControlParameters::SurgeStationaryLimit() ) );

    bool vesselIsStationaryInSway = IsInRange( DEPRECATEDVesselControlParameters::SwayStationaryLimit() ) &&
                                    IsInRange( SwayVesselVelocityFeedback ) &&
                                    IsWithinTolerance( Convert::ConstantTo<VelocityBipolar>( 0 ),
                                                       SwayVesselVelocityFeedback,
                                                       Convert::TypeTo<VelocityBipolar>( DEPRECATEDVesselControlParameters::SwayStationaryLimit() ) );

    bool vesselIsStationaryInYaw = IsInRange( DEPRECATEDVesselControlParameters::YawStationaryLimit() ) &&
                                   IsInRange( YawVesselVelocityFeedback ) &&
                                   IsWithinTolerance( Convert::ConstantTo<AngularVelocityBipolar>( 0 ),
                                                      YawVesselVelocityFeedback,
                                                      Convert::TypeTo<AngularVelocityBipolar>( DEPRECATEDVesselControlParameters::YawStationaryLimit() ) );

    if ( vesselIsStationaryInSurge && vesselIsStationaryInSway && vesselIsStationaryInYaw )
    {
        _controlModeStateMachine.VesselIsStationary();
    }
}

void ControlModeManager::HandleAdvancedControlInputUpdated( AdvancedController& advancedController,
                                                            const SourceEvents& eventFlags )
{
    _advancedControlInputsAreFunctional = !advancedController.SurgeInput().IsDysfunctional() &&
                                          !advancedController.SwayInput().IsDysfunctional() &&
                                          !advancedController.YawInput().IsDysfunctional();

    UpdateCriteria();
}

void ControlModeManager::HandleStandardDualInputUpdated( DualInput& dualInput,
                                                         const SourceEvents& eventFlags )
{
    StandardControlSet* pcontrolSet = dualInput.InControlParent();

    // Only interested in the Control Set that's IN-CONTROL
    if ( ( pcontrolSet != nullptr ) &&
         ( pcontrolSet == Transfer::ControlSetInControl() ) )
    {
        HandleStandardInputsUpdated( *pcontrolSet );

        UpdateCriteria();
    }
}

void ControlModeManager::HandleStandardSteeringInputUpdated( StandardControlSet& controlSet,
                                                             const SourceEvents& eventFlags )
{
    // Only interested in the Control Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        HandleStandardInputsUpdated( controlSet );

        UpdateCriteria();
    }
}

void ControlModeManager::HandleStandardInputsUpdated( StandardControlSet& controlSet )
{
    bool inputsAreInRange = true;
    bool transitingInputsAreZero = true;

    if ( controlSet.ReverseAndThrottleInputsAreCombined() )
    {
        InputTargetedSignalBipolarSource* pcombinedPortInput = controlSet.Input( InputTarget::Port, ControlSurface::Combined );
        SignalBipolar combinedPort = ( pcombinedPortInput != nullptr ) ? pcombinedPortInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;
        InputTargetedSignalBipolarSource* pcombinedStarboardInput = controlSet.Input( InputTarget::Starboard, ControlSurface::Combined );
        SignalBipolar combinedStarboard = ( pcombinedStarboardInput != nullptr ) ? pcombinedStarboardInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;

        if ( IsInRange( combinedPort ) && IsInRange( combinedStarboard ) )
        {
            transitingInputsAreZero &= TransferRules::CombinedIsAtZeroSpeedIdle( combinedPort ) &&
                                       TransferRules::CombinedIsAtZeroSpeedIdle( combinedStarboard );
            inputsAreInRange &= true;
        }
        else
        {
            transitingInputsAreZero = inputsAreInRange = false;
        }
    }
    else
    {
        InputTargetedSignalBipolarSource* pthrottlePortInput = controlSet.Input( InputTarget::Port, ControlSurface::Throttle );
        SignalBipolar throttlePort = ( pthrottlePortInput != nullptr ) ? pthrottlePortInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;
        InputTargetedSignalBipolarSource* preversePortInput = controlSet.Input( InputTarget::Port, ControlSurface::Reverse );
        SignalBipolar reversePort = ( preversePortInput != nullptr ) ? preversePortInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;
        InputTargetedSignalBipolarSource* pthrottleStarboardInput = controlSet.Input( InputTarget::Starboard, ControlSurface::Throttle );
        SignalBipolar throttleStarboard = ( pthrottleStarboardInput != nullptr ) ? pthrottleStarboardInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;
        InputTargetedSignalBipolarSource* preverseStarboardInput = controlSet.Input( InputTarget::Starboard, ControlSurface::Reverse );
        SignalBipolar reverseStarboard = ( preverseStarboardInput != nullptr ) ? preverseStarboardInput->Value( SignalBipolar::Error ) : SignalBipolar::Error;

        if ( IsInRange( throttlePort ) && IsInRange( reversePort ) &&
             IsInRange( throttleStarboard ) && IsInRange( reverseStarboard ) )
        {
            transitingInputsAreZero &= TransferRules::ThrottleIsAtIdle( throttlePort ) &&
                                       TransferRules::ReverseIsAtZeroSpeed( reversePort ) &&
                                       TransferRules::ThrottleIsAtIdle( throttleStarboard ) &&
                                       TransferRules::ReverseIsAtZeroSpeed( reverseStarboard );
            inputsAreInRange &= true;

        }
        else
        {
            transitingInputsAreZero = inputsAreInRange = false;
        }
    }

    bool helmInputIsZero = true;

    {
        const auto steeringInput = controlSet.SteeringInput().Latched();

        // PENDING: Keep aligned with ManoeuvringInput steeringInput
        helmInputIsZero &= steeringInput.has_value() ? TransferRules::SteeringIsAtDeadAhead( steeringInput.value(), Convert::ConstantTo<SignalBipolar>( 8 ) ) : false;
        inputsAreInRange &= steeringInput.has_value() ? IsInRange( steeringInput.value() ) : false;
    }

    _inControlInputsAreInRange = inputsAreInRange;

    // Trigger the call events based on the state of the inputs

    if ( helmInputIsZero && transitingInputsAreZero )
    {
        _controlModeStateMachine.InputReturnedToZero();
    }
    else
    {
        if ( helmInputIsZero )
        {
            _controlModeStateMachine.HelmInputReturnedToZero();
        }
        else
        {
            _controlModeStateMachine.HelmInputMovedToNonZero();
        }

        if ( !transitingInputsAreZero )
        {
            _controlModeStateMachine.TransitingInputMovedToNonZero();
        }

        // Do nothing else, everything of interested has been covered.
    }
}


void ControlModeManager::HandleThreeAxisInputsUpdated( ThreeAxisControlSet& controlSet, const SourceEvents& eventFlags )
{
    // Only interested in the Three Axis Control Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        bool surgeInputIsZero = false;
        bool surgeInputIsInRange = false;
        {
            SignalBipolar surgeInput = controlSet.SurgeInput().Value( SignalBipolar::Error );
            surgeInputIsZero = TransferRules::ThreeAxisInputIsAtCenter( surgeInput, DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
            surgeInputIsInRange = IsInRange( surgeInput );
        }

        bool swayInputIsZero = false;
        bool swayInputIsInRange = false;
        {
            SignalBipolar swayInput = controlSet.SwayInput().Value( SignalBipolar::Error );
            swayInputIsZero = TransferRules::ThreeAxisInputIsAtCenter( swayInput, DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
            // We can allow a NotFitted Surge Input (i.e. SMJU)
            // PENDING: This could be conditioned for ONLY 2-Axis Control Sets, however I'm not sure this would actually buy us anything
            swayInputIsInRange = ( IsInRange( swayInput ) || ( swayInput == SignalBipolar::NotFitted ) );
        }

        bool yawInputIsZero = false;
        bool yawInputIsInRange = false;
        {
            SignalBipolar yawInput = controlSet.YawInput().Value( SignalBipolar::Error );
            yawInputIsZero = TransferRules::ThreeAxisInputIsAtCenter( yawInput, DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
            yawInputIsInRange = IsInRange( yawInput );

        }

        _inControlInputsAreInRange = surgeInputIsInRange &&
                                     swayInputIsInRange &&
                                     yawInputIsInRange;
        bool inputsAreZero =  _inControlInputsAreInRange &&
                              surgeInputIsZero &&
                              swayInputIsZero &&
                              yawInputIsZero;
        if ( inputsAreZero )
        {
            _controlModeStateMachine.InputReturnedToZero();
        }
        else
        {
            _controlModeStateMachine.InputMovedToNonZero();
        }

        UpdateCriteria();
    }
}

void ControlModeManager::HandleThreeAxisButtonInputsUpdated( ThreeAxisControlSet& controlSet, const SourceEvents& eventFlags )
{
    // Only interested in the Three Axis Control Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        // Hold Toggle Button
        ButtonEvent holdToggleButtonEvent = _holdToggleButton.Update( controlSet.HoldInput().Value( ButtonState::IsUnknown ) );
        if ( ( holdToggleButtonEvent == ButtonEvent::ShortPress ) ||
             ( holdToggleButtonEvent == ButtonEvent::LongPress ) )
        {
            _controlModeStateMachine.HoldButtonPress();
        }

        // Virtual Anchor Button
        ButtonEvent virtualAnchorButtonEvent = _virtualAnchorButton.Update( controlSet.VirtualAnchorInput().Value( ButtonState::IsUnknown ) );
        if ( ( virtualAnchorButtonEvent == ButtonEvent::ShortPress ) ||
             ( virtualAnchorButtonEvent == ButtonEvent::LongPress ) )
        {
            _controlModeStateMachine.VirtualAnchorButtonPress();
        }

        // Station Keeping Button
        ButtonEvent stationKeepingButtonEvent = _stationKeepingButton.Update( controlSet.StationKeepingInput().Value( ButtonState::IsUnknown ) );
        if ( ( stationKeepingButtonEvent == ButtonEvent::ShortPress ) ||
             ( stationKeepingButtonEvent == ButtonEvent::LongPress ) )
        {
            _controlModeStateMachine.StationKeepingButtonPress();
        }
    }
}

void ControlModeManager::HandleTakeControlInputUpdated( RemoteControlSet& controlSet, const SourceEvents& eventFlags )
{
    // Only interested in the Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        ButtonEvent takeControlButtonEvent = _takeControlButton.Update( controlSet.TakeControlInput().Value( ButtonState::IsUnknown ) );

        // Count both short and long presses here. Locking (triggered by holding the button) will generate
        // a LongPress Event on release, meaning that you cannot Lock to a Station without exiting Advanced Controls.
        // This is an explicit trade-off to ensure the safety goal of pressing the Take Control button as
        // an exit strategy in an emergency will work even if pressed for longer than required.
        // http://hamctl/trac/ticket/6318
        if ( controlSet.Type() == HJTypes::ControlSetType::Navigation )
        {
            // ... except for Navigation Control Sets which LIVE in Advanced Controls - there is nowhere to exit to - so 'Lock' means 'Lock'...
        }
        else if ( ( takeControlButtonEvent == ButtonEvent::ShortPress ) ||
                  ( takeControlButtonEvent == ButtonEvent::LongPress ) )
        {
            _controlModeStateMachine.InControlSetTakeControlButtonPress();
        }
    }
}

void ControlModeManager::HandleTargetedInputsUpdated( TargetedControlSet& controlSet, const SourceEvents& eventFlags )
{
    // Only interested in the Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        // 'Targeted' Control Sets cannot be used for ANY Advanced Controls.
        // Make sure we set this to 'false' rather than carrying on with whatever was set by the last Control Set that happened to be in-control.
        _inControlInputsAreInRange = false;

        UpdateCriteria();
    }
}

void ControlModeManager::HandleNavigationInputsUpdated( NavigationControlSet& controlSet, const SourceEvents& eventFlags )
{
    // Only interested in the Set that's IN-CONTROL
    if ( &controlSet == Transfer::ControlSetInControl() )
    {
        bool inputsInRange = NavigationInputsAreInRange( controlSet );
        bool inputsAreZero;

        if ( controlSet.ControlModeInput().Equals( ControlMode::HeadingAndVelocity ) )
        {
            auto velocity = controlSet.VelocityInput().Value( VelocityBipolar::Error );

            // PENDING:(WLF:) For now... same Tolerance as Transfer
            inputsAreZero = IsWithinTolerance( velocity, Zero<VelocityBipolar>, TransferRules::VelocityAlignmentThreshold );
        }
        // PENDING:(WLF:) TO-DO!!! ControlMode::HeadingAndSurgeThrust + ControlMode::YawThrustAndVelocity
        else
        {
            inputsAreZero = false;
        }

        _inControlInputsAreInRange = inputsInRange;
        if ( inputsInRange && inputsAreZero )
        {
            _controlModeStateMachine.InputReturnedToZero();
        }
        else
        {
            _controlModeStateMachine.InputMovedToNonZero();
        }

        UpdateCriteria();
    }
}

bool ControlModeManager::NavigationInputsAreInRange( NavigationControlSet& controlSet )
{
    bool result;
    if ( controlSet.ControlModeInput().Equals( ControlMode::HeadingAndVelocity ) )
    {
        auto velocity = controlSet.VelocityInput().Value( VelocityBipolar::Error );
        auto heading = controlSet.HeadingInput().Value( AngleDegrees::Error );
        auto rateOfTurnLimit = controlSet.RateOfTurnLimitInput().Value( AngularVelocity::Error );

        result = IsInRange( velocity ) && IsInRange( heading ) && IsInRange( rateOfTurnLimit );
    }
    // PENDING:(WLF:) TO-DO!!! ControlMode::HeadingAndSurgeThrust + ControlMode::YawThrustAndVelocity
    else
    {
        result = false;
    }
    return result;
}


void ControlModeManager::HandleRemoteErrorListUpdated( RemoteErrorController& remoteErrorController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    bool hasRelevantPropulsionLineError = false;
    bool hasRelevantAdvancedControlError = false;
    const List<ErrorListItem>& remoteErrorList = remoteErrorController.RemoteErrorList().Value();
    for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !( hasRelevantPropulsionLineError && hasRelevantAdvancedControlError ); i++ )
    {
        const ErrorListItem* perror = remoteErrorList.Item( i );
        // Error ID can be None. Check for valid error ID.
        if ( ( perror != nullptr ) && ( perror->ID != ( uint8_t )AVX3Types::RemoteErrorID::None ) )
        {
            if ( !hasRelevantPropulsionLineError )
            {
                // Is this one of the relevant error IDs for propulsion line criteria?
                for ( auto id : _RelevantRemoteErrorIDsForPropulsionLineCriteria )
                {
                    if ( perror->ID == ( uint8_t )id )
                    {
                        bool isIgnored = false;
                        ErrorSubCode subcode( perror->SubCode );
                        if ( subcode.IsLocationBased() )
                        {
                            HJTypes::PropulsionLineLocation location = subcode.Location();
                            if ( IsValid( location ) )
                            {
                                isIgnored = _propulsionLineCriteriaIsIgnored[location];
                            }

                        }

                        if ( !isIgnored )
                        {
                            hasRelevantPropulsionLineError = true;
                        }
                        break;
                    }
                }
            }

            if ( !hasRelevantAdvancedControlError )
            {
                // Is this one of the relevant error IDs for advanced control criteria?
                for ( auto id : _RelevantRemoteErrorIDsForAdvancedControlCriteria )
                {
                    if ( perror->ID == ( uint8_t )id )
                    {
                        hasRelevantAdvancedControlError = true;
                        break;
                    }
                }
            }
        }
    }

    _relevantPropulsionLineErrorPresentInRemoteErrorList = hasRelevantPropulsionLineError;
    _relevantAdvancedControlErrorPresentInRemoteErrorList = hasRelevantAdvancedControlError;

    // `UpdateCriteria()` will also trigger any calls to <Thing>CriteriaIsNoLongerMet()`
    UpdateCriteria();
}

void ControlModeManager::HandlePropulsionLineErrorListUpdated( PropulsionErrorController& propulsionErrorController, const SourceEvents& eventFlags )
{
    // As we set and clear a flag that has to take into account all Propulsion-Lines,
    // we have to re-check each and every one on every update: not just the one we got now
    ( void )propulsionErrorController;

    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // NOTE that Highlander::Instance() will _TRACE_ASSERT_ if we haven't actually been
    // set-up yet, and the System Model is ALWAYS present - we don't need to check for ANY nullptr's here
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

    auto propulsionLines = systemModel.PropulsionLines();

    bool hasRelevantPropulsionLineError = false;
    bool hasRelevantAdvancedControlsError = false;
    for ( uint_fast8_t i = 0;
          ( i < propulsionLines.Count() ) && ( !hasRelevantPropulsionLineError || !hasRelevantAdvancedControlsError );
          i++ )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( i );
        if ( IsValid( propulsionLine.BoundLocation() ) &&
             !_propulsionLineCriteriaIsIgnored[propulsionLine.BoundLocation()] )
        {
            if ( const auto errorController = propulsionLine.PropulsionErrorController();
                 errorController != nullptr )
            {
                const List<ErrorListItem>& propulsionLineErrorList = errorController->PropulsionLineErrorList().Value();
                for ( uint_fast8_t j = 0;
                      ( j < propulsionLineErrorList.Count() ) &&
                      ( !hasRelevantPropulsionLineError || !hasRelevantAdvancedControlsError );
                      j++ )
                {
                    const ErrorListItem* perror = propulsionLineErrorList.Item( j );
                    // Error ID can be None. Check for valid error ID.
                    if ( ( perror != nullptr ) && ( perror->ID != ( uint8_t )PropulsionLineErrorID::None ) )
                    {
                        // Is this one of the relevant error IDs?
                        for ( auto id : _RelevantPropulsionLineErrorIDsForPropulsionLineCriteria )
                        {
                            if ( perror->ID == ( uint8_t )id )
                            {
                                hasRelevantPropulsionLineError = true;
                                break;
                            }
                        }

                        // Is this one of the relevant error IDs?
                        for ( auto id : _RelevantPropulsionLineErrorIDsForAdvancedControlCriteria )
                        {
                            if ( perror->ID == ( uint8_t )id )
                            {
                                hasRelevantAdvancedControlsError = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    _relevantPropulsionLineErrorPresentInPropulsionLineErrorList = hasRelevantPropulsionLineError;
    _relevantAdvancedControlErrorPresentInPropulsionLineErrorList = hasRelevantAdvancedControlsError;

    // `UpdateCriteria()` will also trigger any calls to <Thing>CriteriaIsNoLongerMet()`
    UpdateCriteria();
}

void ControlModeManager::HandlePropulsionLineModeUpdated( const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // As we set and clear flags that have to take into account all Propulsion-Lines,
    // we have to re-check each and every one on every update: not just the one we got now
    bool emergencyDisengaging = false;
    bool engineInLocal = false;
    bool electricMachineInLocal = false;
    bool propulsionLineIsNotInRemote = false;
    bool propulsionLineIsNotInDrive = false;
    bool anyPropulsionLineIsInElectric = false;

    // NOTE that Highlander::Instance() will _TRACE_ASSERT_ if we haven't actually been
    // set-up yet, and the System Model is ALWAYS present - we don't need to check for ANY nullptr's here
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

    auto propulsionLines = systemModel.PropulsionLines();

    for ( const auto& iterator : propulsionLines )
    {
        PropulsionLine& propulsionLine = iterator.Item();

        bool isIgnored = false;
        if ( const auto shaftEngagement = propulsionLine.ControlShaftEngagementFeedback().Latched();
             shaftEngagement.has_value() )
        {
            // Refresh the propulsion line ignore list.
            const PropulsionLineLocation location = propulsionLine.BoundLocation();
            if ( IsValid( location ) )
            {
                // Ignore the inner jet(s) if we only use outer jets for Advanced Controls and this inner jet is in Neutral,
                // and ignore any boost jets that are already in Neutral
                isIgnored = ( shaftEngagement.value() == HJTypes::GearboxState::Neutral ) &&
                            ( HJTypes::Utilities::IsBoostRole( propulsionLine.Role() ) ||
                              ( DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines() &&
                                PropulsionLineMap::IsInner( location, Context::PropulsionLineCount() ) ) );
                _propulsionLineCriteriaIsIgnored[location] = isIgnored;
            }

            if ( !isIgnored )
            {
                // If a Gearbox is Not Fitted then it's always in "Drive"
                propulsionLineIsNotInDrive = propulsionLineIsNotInDrive ||
                                             ( ( shaftEngagement.value() != HJTypes::GearboxState::Drive ) &&
                                               ( shaftEngagement.value() != HJTypes::GearboxState::NotFitted ) );
            }
        }
        if ( !isIgnored )
        {
            propulsionLineIsNotInRemote = propulsionLineIsNotInRemote ||
                                          propulsionLine.Mode().NotEquals( AVX3Types::PropulsionLineMode::Remote );

            emergencyDisengaging = emergencyDisengaging ||
                                       propulsionLine.EmergencyDisengageIsInProgress().Value( false );

            if ( propulsionLine.Engine() != nullptr )
            {
                engineInLocal = engineInLocal || propulsionLine.Engine()->InLocal().Value( false );
            }

            electricMachineInLocal = electricMachineInLocal || propulsionLine.ElectricMachineInLocal().Value( false );

            anyPropulsionLineIsInElectric = anyPropulsionLineIsInElectric ||
                                            propulsionLine.PowerMode().Equals( AVX3Types::PropulsionLinePowerMode::Electric );
        }
    }

    _emergencyDisengageIsPresent = emergencyDisengaging;
    _engineInLocal = engineInLocal;
    _electricMachineInLocal = electricMachineInLocal;
    _allPropulsionLinesAreInRemote = !propulsionLineIsNotInRemote;
    _allPropulsionLinesAreInDrive = !propulsionLineIsNotInDrive;
    _anyPropulsionLineIsInElectric = anyPropulsionLineIsInElectric;

    // `UpdateCriteria()` will also trigger any calls to <Thing>CriteriaIsNoLongerMet()`
    UpdateCriteria();
}

void ControlModeManager::HandleFFSStatusUpdated( const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // As we set and clear a flag that has to take into account all Propulsion-Lines,
    // we have to re-check each and every one on every update: not just the one we got now

    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    bool anyUtilisedPropulsionLineIsInFiFiActivated = false;
    auto propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();
    for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && !anyUtilisedPropulsionLineIsInFiFiActivated; i++ )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( i );
             IsValid( propulsionLine.BoundLocation() ) &&
             // PENDING: FiFi: Phase2: Exit Thrust Hold if inner FiFi jet changes the Thrust since entered Holding.
             // Note that this doesn't check if gear is engaged or not.
             ( DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines() &&
               !PropulsionLineMap::IsInner( propulsionLine.BoundLocation(), Context::PropulsionLineCount() ) ) )
        {
            if ( const auto* pffsController = propulsionLine.FFSController();
                 pffsController != nullptr )
            {
                anyUtilisedPropulsionLineIsInFiFiActivated = HJTypes::Utilities::JETfighterIsActivated( pffsController->State().Value( JETfighterState::Unknown ) );
            }
        }
    }

    _anyUtilisedPropulsionLineIsInFiFiActivated = anyUtilisedPropulsionLineIsInFiFiActivated;

    // `UpdateCriteria()` will also trigger any calls to <Thing>CriteriaIsNoLongerMet()`
    UpdateCriteria();
}

void ControlModeManager::HandleNodeFaultsChanged( const SystemModels::AVX3::Node& node,
                                                  ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( node.Type() != AVX3Types::AppType::ACUControlNode )
    {
        // Not a fault flag change in ACUControlNode.
        // Not interested.
        return;
    }

    bool autoTuneHasNotCompleted = node.FaultIsPresent( ACUControlFaultFlagID::AdvancedControlsSetup );
    _controlModeStateMachine.SetAutoTuneHasCompleted( !autoTuneHasNotCompleted );

    // PENDING: Assumes only one ACU
    constexpr HamJet::RTE::Collections::Flags powerFaults(
        {
                ACUControlFaultFlagID::PowerInput48V,
                ACUControlFaultFlagID::PowerInternal5V,
                ACUControlFaultFlagID::PowerInternal3V3,
                ACUControlFaultFlagID::PowerOutputCAN,
                ACUControlFaultFlagID::PowerOutputSerial
        } );
    _acuPowerFaultIsPresent = node.FaultIsPresent( powerFaults );

    // `UpdateCriteria()` will also trigger any calls to <Thing>CriteriaIsNoLongerMet()`
    UpdateCriteria();
}


void ControlModeManager::Tick()
{
    _controlModeStateMachine.CheckExpiry();
}

bool ControlModeManager::HandleDEPRECATEDControlSyncCommand( const AVX3Protocol::DEPRECATEDControlSyncParameterPairs& fields,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.ControlMode.IsRelevant() )
    {
        // This is for us!
        if ( !MembershipManager::IsOverridden() )
        {
            // Not Overridden - Can't command the Control Mode...
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else
        {
            // All good! Do that thang...
            // Assume success...
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

            switch ( fields.ControlMode.GetValue() )
            {
            case ControlMode::AdvancedControlExternal:
                _controlModeStateMachine.EnterAdvancedControlExternalMode();
                if ( !_controlModeStateMachine.SubstateOfAdvancedControlExternal( _controlModeStateMachine.GetState() ) )
                {
                    // State Machine refused the transition - must be blocked somehow...
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            case ControlMode::ThreeAxisExternal:
                _controlModeStateMachine.EnterThreeAxisExternalMode();
                if ( !_controlModeStateMachine.SubstateOfThreeAxisExternal( _controlModeStateMachine.GetState() ) )
                {
                    // State Machine refused the transition - must be blocked somehow...
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            default:
                switch ( ControlMode() )
                {
                case ControlMode::AdvancedControlExternal:
                    _controlModeStateMachine.ExitAdvancedControlExternalMode();
                    break;
                case ControlMode::ThreeAxisExternal:
                    _controlModeStateMachine.ExitThrustExternalMode();
                    break;
                default:
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                    break;
                }
                break;
            }
        }
    }
    HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: ack = %s", __FUNCTION__, ToString( ack.PGNErrorCode ) );
    // else - Not a 'Control Mode' command - Do nothing and leave 'ack' exactly as it is

    // This is a Command - we ALWAYS send an Ack
    return true;
}


bool ControlModeManager::HandleControlSyncCommand( const AVX3Protocol::ControlSyncParameterPairs& fields,
                                                   NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.ControlMode.IsRelevant() )
    {
        // This is for us!
        if ( !MembershipManager::IsOverridden() )
        {
            // Not Overridden - Can't command the Control Mode...
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else
        {
            // All good! Do that thang...
            // Assume success...
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

            switch ( fields.ControlMode.GetValue() )
            {
            case ControlMode::AdvancedControlExternal:
                _controlModeStateMachine.EnterAdvancedControlExternalMode();
                if ( !_controlModeStateMachine.SubstateOfAdvancedControlExternal( _controlModeStateMachine.GetState() ) )
                {
                    // State Machine refused the transition - must be blocked somehow...
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            case ControlMode::ThreeAxisExternal:
                _controlModeStateMachine.EnterThreeAxisExternalMode();
                if ( !_controlModeStateMachine.SubstateOfThreeAxisExternal( _controlModeStateMachine.GetState() ) )
                {
                    // State Machine refused the transition - must be blocked somehow...
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                break;
            default:
                switch ( ControlMode() )
                {
                case ControlMode::AdvancedControlExternal:
                    _controlModeStateMachine.ExitAdvancedControlExternalMode();
                    break;
                case ControlMode::ThreeAxisExternal:
                    _controlModeStateMachine.ExitThrustExternalMode();
                    break;
                default:
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                    break;
                }
                break;
            }
        }
    }
    HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: ack = %s", __FUNCTION__, ToString( ack.PGNErrorCode ) );
    // else - Not a 'Control Mode' command - Do nothing and leave 'ack' exactly as it is

    // This is a Command - we ALWAYS send an Ack
    return true;
}

void ControlModeManager::HandleOverrideCancelled()
{
    _controlModeStateMachine.SystemNotOverridden();
}

void ControlModeManager::HandleNewParametersLoaded()
{
    _advancedControlFunctionsAreAvailable = DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled();
    _controlModeStateMachine.SetAdvancedControlFunctionsAreAvailable( _advancedControlFunctionsAreAvailable );
}

bool ControlModeManager::JETanchorControlModesAreAvailable()
{
    // Available when in Thrust Manoeuvring, Virtual Anchor and Station Keeping
    // NOTE: See #6390 - "If a fault or a propulsion-line is in backup or local the HMI should turn off the availability light"
    //                   Further confirmation from AL - Lamps should not be lit if mode(s) will be unavailable, with the one exception
    //                   being where MBU axes are at non-zero input and the advanced modes are otherwise available, lamps will stay lit
    return ( AutoTuneHasCompleted() &&
             AdvancedControlCriteriaIsMet() &&
             ( ( ( ControlMode() == ControlMode::Thrust ) && ( ControlAction() == ControlAction::Manoeuvring ) ) ||
               ( ControlMode() == ControlMode::VirtualAnchor ) ||
               ( ControlMode() == ControlMode::StationKeeping ) ) );
}
