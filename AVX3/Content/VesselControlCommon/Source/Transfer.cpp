/// Manages the transfer of Control
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"
#include "HJFileSystem/FileSystemManager.h"

#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "TransferRules.h"
#include "Transfer.h"
#include "RemoteActionMonitor.h"
#include "VesselControlParameters.h"
#include "Synchronisation.h"
#include "ControlModeManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::DataAccess;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;

using AVX3::Transfer;
using HamJet::RTE::Diagnostics::Trace;


// Local Data

AVX3::LatchingButtonStateReceiver<Transfer::ButtonID> Transfer::_takeControlButton;
bool Transfer::_systemModelLoaded = false;
bool Transfer::_controlTransferLocked = false;
bool Transfer::_lockingIsForbidden = false;
bool Transfer::_swayInputIsFitted = false;


// Class Implementation

void Transfer::Tick()
{
    // Usually we don't forbid locking
    bool forbidLocking = false;

    // Just in the following circumstance:
    if ( _pcontrolSetInControl != nullptr )
    {
        const auto* phriu = Caster::Cast<HandheldRemoteInterfaceUnit>( _pcontrolSetInControl->BoundUnit() );
        if ( phriu != nullptr )
        {
            // Check both faults. Even if the HRIU is wrong about being In Control, we have to second-guess it here.
            constexpr HamJet::RTE::Collections::Flags faults(
            {
                AVX3Types::HRIURemoteInterfaceFaultFlagID::FailsafeDisconnected,
                AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlFailsafeDisconnected
            } );

            forbidLocking = phriu->InterfaceNodeA().FaultIsPresent( faults ) ||
                            phriu->InterfaceNodeB().FaultIsPresent( faults );
        }
    }

    _lockingIsForbidden = forbidLocking;

    // Unlock in the case we were locked to this HRJU
    if ( _lockingIsForbidden && _controlTransferLocked )
    {
        SetLockedAndNotify( false );
    }
}

Transfer::ControlSetState Transfer::ControlSetInSafeState( RemoteControlSet& controlSet )
{
    StandardControlSet* pstandard = Caster::Cast<StandardControlSet>( &controlSet );
    ThreeAxisControlSet* pthreeAxis = Caster::Cast<ThreeAxisControlSet>( &controlSet );
    TargetedControlSet* ptargeted = Caster::Cast<TargetedControlSet>( &controlSet );
    NavigationControlSet* pnavigation = Caster::Cast<NavigationControlSet>( &controlSet );

    // Default to 'Unsupported' (the Control Set cannot be Transferred to)
    ControlSetState state = ControlSetState::Unsupported;

    if ( ( pstandard != nullptr ) && pstandard->HasDualInputs() )
    {
        // This is a standard control set - check that any reverse inputs area at zero speed and any throttle inputs are at idle.
        if ( pstandard->ReverseAndThrottleInputsAreCombined() )
        {
            if ( AllCombinedInputsAtZeroSpeedIdle( *pstandard ) )
            {
                state = ControlSetState::Safe;
            }
            else
            {
                state = ControlSetState::Unsafe;
            }
        }
        else
        {
            if ( AllReverseInputsAtZeroSpeed( *pstandard ) && AllThrottleInputsAtIdle( *pstandard ) )
            {
                state = ControlSetState::Safe;
            }
            else
            {
                state = ControlSetState::Unsafe;
            }
        }
    }
    else if ( pthreeAxis != nullptr )
    {
        // PENDING: We may want to check something else instead of the inputs,
        // perhaps run it through the ThreeAxisControlSetProcessor to find out what Demands we'd generate...
        if ( SurgeInputAtCentre( *pthreeAxis ) && SwayInputAtCentre( *pthreeAxis ) && YawInputAtCentre( *pthreeAxis ) )
        {
            state = ControlSetState::Safe;
        }
        else
        {
            state = ControlSetState::Unsafe;
        }
    }
    else if ( ptargeted != nullptr )
    {
        // This is a targeted control set - check that we have valid steering, and any reverse + throttle inputs are at zero speed and idle
        //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      "Any invalid signal will prevent transfer to external control."
        // NOTE that we use AVX Rules - not the blueARROW rules from the XCP spec
        // Refer #7791: http://hamctl/trac/ticket/7791
        if ( AllSteeringInputsOK( *ptargeted ) && AllReverseInputsAtZeroSpeed( *ptargeted ) && AllThrottleInputsAtIdle( *ptargeted ) )
        {
            state = ControlSetState::Safe;
        }
        else
        {
            state = ControlSetState::Unsafe;
        }
    }
    else if ( pnavigation != nullptr )
    {
        // Navigation Control Sets are NEVER inherently 'Safe' - they MUST be 'Matched' (as we cannot have a 'Safe' Heading...) OR transferred to
        // from another Control Set within the same Station.
        state = ControlSetState::Unsafe;
    }
    else
    {
        // PENDING: Add checks for other Control Sets here
        // The RemoteControlSet is not one that is currently supported - leave as 'Unsupported' so that the node can be overridden and
        // updated with a new Node Record, but it cannot be Transferred to.
    }
    return state;
}

bool Transfer::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() )
    {
        SystemModelManager* pmodelManager = SystemModelManager::GetInstance();
        RemoteController* ppeer = pmodelManager->PeerRemoteController();
        if ( ( _pcontrolSetInControl != nullptr ) && ( ppeer != nullptr ) )
        {
            ControlSetContext inControlSetContext( _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->AreaIndex(),
                                                   _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->Index(),
                                                   _pcontrolSetInControl->ParentOperatingPosition()->Index(),
                                                   _pcontrolSetInControl->Index(),
                                                   _pcontrolSetInControl->Type() );

            isSynchronised = Synchronisation::ValueIsAligned( inControlSetContext, ppeer->InControlSetContext().Latched() );
        }
        else
        {
            // We can't compare for Synchronisation
            // PENDING: what to return?
            // Currently returns 'true' as there is nothing to synchronise against, so we
            // should proceed as if all is well.
        }
    }
    return isSynchronised;
}

void Transfer::HandleSystemModelUpdated()
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                    (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                    (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

    // Reset all stored system model pointers, these are now invalid
    _pcontrolSetInControl = nullptr;

    // Control set In Control has been reset. Unlock now.
    _controlTransferLocked = false;

    if (!_systemModelLoaded)
    {
        // This is the first time we loaded the SystemModel, so try to load the In-Control Set Context from NV.
        // If this was the first ever time we bound, this will fail, which is OK.
        ControlSetContext inControlSet;

        // NOTE: Transfer assumes that there is ALWAYS a NV File System available when this is called!
        // If not it won't work!

        ErrorNo result = ErrorNo::ErrorNotInitialised;
        uint8_t storedFileMajorVersion = 0;
        uint8_t storedFileMinorVersion = 0;

        if ( NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
             pfileSystem != nullptr )
        {
            result = pfileSystem->ReadFile( _NVDirectoryID, _NVInControlSetContextID, sizeof( inControlSet ), &inControlSet,
                                            nullptr, &storedFileMajorVersion, &storedFileMinorVersion );
        }

        // We only have one supported major version right now
        if ( storedFileMajorVersion != _NVFileMajorVersion )
        {
            result = ErrorVersion;
        }
        if ( (result == ErrorTruncated) && (storedFileMinorVersion == 0) )
        {
            // 0.0 had a smaller file that assumed StandardControlSet, correct the error and move on
            inControlSet.SetType( HJTypes::ControlSetType::Standard );
            result = ErrorOK;
        }
        if ( (storedFileMinorVersion == 1) && (inControlSet.Type() == (HJTypes::ControlSetType)HJTypes::DEPRECATEDControlSetType::None) )
        {
            // 0.1 used a smaller ControlSetType.
            // Translate to NEW 'None' Value - everything else is directly translatable.
            inControlSet.SetType( HJTypes::ControlSetType::None );
        }

        if ( result == ErrorOK )
        {
            // Good to go
            UpdateControlSetInControl( inControlSet );

            // The control is not transferred nor re-asserted in this case. This is when we are transferring from nothing to whatever was
            // saved in the NVRAM (which could be nothing as well). This should also "Let any handlers know that control has been reasserted"
            ControlTransferredOrReasserted();
        }
        else
        {
            // No File, leave as is
        }

        // Set the flag so that any subsequent loads will be considered as a hot re-binding
        _systemModelLoaded = true;
    }
    else
    {
        // This is a hot re-binding - clear the InControlSet stored in NV
        // Confirmed with Systems that this is the expected behaviour
        ErrorNo result = ErrorNo::ErrorNotInitialised;
        NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
        if (pfileSystem != nullptr)
        {
            result = pfileSystem->DeleteFile( _NVDirectoryID, _NVInControlSetContextID );
        }

        if ((result == ErrorOK) || (result == ErrorNoEntry))
        {
            // Either we deleted the file, or it didn't exist.
        }
        else
        {
            // Something went wrong. Now what?
            _DEBUG_ASSERT_( false );
        }
    }
}

void Transfer::HandleTakeControlInputUpdated( RemoteControlSet& controlSet, const SourceEvents& eventFlags )
{
    const ButtonID takeControlButtonID = { controlSet.Type(), controlSet.BoundUnit()->DesignReference() };

    // First handle any Updates
    if ( eventFlags.LatchedSourceUpdated && !eventFlags.LatchedSourceInvalidated )
    {
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        // Don't do anything if we are inactive (i.e. not in active or stand down)
        if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            // Don't do anything if we're not active. Nothing below changes class state
            return;
        }

        static bool ignoreNextButtonEvent = true;

        const auto takeControlButtonState = controlSet.TakeControlInput().Value( HJTypes::ButtonState::IsUnknown );
        const HJTypes::ButtonEvent takeControlButtonEvent = _takeControlButton.Update( takeControlButtonState, takeControlButtonID );

        // Enter control when the button is pressed
        if ( ( takeControlButtonEvent == HJTypes::ButtonEvent::ShortPress ) ||
             ( takeControlButtonEvent == HJTypes::ButtonEvent::LongPress ) )
        {
            if ( _pcontrolSetInControl == &controlSet )
            {
                if ( !ignoreNextButtonEvent )
                {
                    // Let any handlers know that control has been reasserted
                    ControlTransferredOrReasserted();
                    // Notify the action monitor
                    RemoteActionMonitor::ControlReasserted( _pcontrolSetInControl );
                    Trace::WriteLineIf( _Trace, "%s: Control Reasserted", __FUNCTION__ );
                }
                else
                {
                    ignoreNextButtonEvent = false;
                }
            }
            else
            {
                // _pcontrolSetInControl != &controlSet - This is a request to Transfer Control!
                bool transferAllowed = false;

                TransferResult state = TransferIsAllowed( controlSet );
                switch ( state )
                {
                case TransferResult::Allowed:
                    transferAllowed = true;
                    break;
                case TransferResult::NeedsZeroSpeedIdle:
                    RemoteActionMonitor::ControlTransferDeniedZeroSpeedIdle( Caster::Cast<StandardControlSet>( &controlSet ) );
                    break;
                case TransferResult::NeedsCentredController:
                    RemoteActionMonitor::ControlTransferDeniedRecentre( Caster::Cast<ThreeAxisControlSet>( &controlSet ) );
                    break;
                case TransferResult::NeedsStandardAlignment:
                    RemoteActionMonitor::ControlTransferDeniedAlign( Caster::Cast<StandardControlSet>( &controlSet ) );
                    break;
                case TransferResult::NeedsUnlock:
                    RemoteActionMonitor::ControlTransferDeniedNeedsUnlock( &controlSet );
                    break;
                case TransferResult::UnAlignable:
                    RemoteActionMonitor::ControlTransferDeniedUnAlignable();
                    break;
                case TransferResult::NeedsNeutralIdle:
                case TransferResult::NeedsNeutralCentredController:
                    RemoteActionMonitor::ControlTransferDeniedNeutralIdle( &controlSet, controlSet.IsExternal() );
                    break;
                case TransferResult::Unsupported:
                default:
                    // Don't transfer or show anything when an unsupported Control Set tries to Take Control.
                    break;
                }

                if ( transferAllowed )
                {
                    Trace::WriteLineIf( _Trace, "%s: Transfer Allowed", __FUNCTION__ );
                    // Transfer to a different station. Unlock if locked.
                    if ( !TargetIsInTheSameStation( controlSet ) && _controlTransferLocked )
                    {
                        SetLockedAndNotify( false );
                    }

                    // Assign new InControl control set
                    _pcontrolSetInControl = &controlSet;

                    // The Control Sync message will notify the Remote System of the new InControl state
                    // and the new locking state the next time it sends

                    // Notify the action monitor
                    RemoteActionMonitor::ControlTransferred( _pcontrolSetInControl );

                    // Let any handlers know that control has been transferred
                    ControlTransferredOrReasserted();

                    // Store InControlSet
                    SaveCurrentState();
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "%s: Transfer NOT Allowed", __FUNCTION__ );
                }
            }
        }
        else if ( takeControlButtonEvent == HJTypes::ButtonEvent::Held )
        {
            // In control and control transfer lock function is enabled
            if ( ( _pcontrolSetInControl == &controlSet ) && DEPRECATEDVesselControlParameters::IsLockable() )
            {
                // Toggle Lock
                SetLockedAndNotify( !_controlTransferLocked );

                // The ButtonEvent::Held is always followed with ButtonEvent::LongPress. The LongPress must be ignored as likely the
                //  user intention is for Held event and not Held then LongPress.
                ignoreNextButtonEvent = true;

                Trace::WriteLineIf( _Trace, "%s: Toggle 'Locked'", __FUNCTION__ );
            }
            else
            {
                // Ignore button event
            }
        }
        else if ( ( takeControlButtonEvent == HJTypes::ButtonEvent::Stuck ) ||
                  ( takeControlButtonState == HJTypes::ButtonState::IsUnknown ) ||
                  ( takeControlButtonState == HJTypes::ButtonState::IsNotFitted ) )
        {
            // The take control button of the in control set is Stuck, Unknown or no longer Fitted.
            // In effect, the button is no longer usable to unlock control transfers, so we must unlock if locked.
            // Note that we need to explicitly handle these button states here as they will fire no Event yet will
            // not render the Source NonFunctional.
            if ( ( _pcontrolSetInControl == &controlSet ) && _controlTransferLocked )
            {
                SetLockedAndNotify( false );
            }
        }
        else
        {
            // Other button events are not handled here. Ignore
        }
    }
    else if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
        // Always handle expiries, no matter what the Operating Condition

        // We lost a Button, update it with IsUnknown so we unlatch if we were latched to it
        (void)_takeControlButton.Update( HJTypes::ButtonState::IsUnknown, takeControlButtonID );

        // The take control button of the in control set is lost. Unlock if locked.
        if ( ( _pcontrolSetInControl == &controlSet ) && _controlTransferLocked )
        {
            SetLockedAndNotify( false );
        }
    }
    else
    {
        // Ignore all other Status Flags
    }
}

void Transfer::HandleControlTransferLockedUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    // Trying the best to synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
    if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        // Default to unlocked if the Source is not functional
        bool peerControlTransferLocked = remoteController.ControlTransferLocked().Value( false );

        if ( _controlTransferLocked != peerControlTransferLocked )
        {
            SetLockedAndNotify( peerControlTransferLocked );
        }
    }
}

void Transfer::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    // Trying the best to synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
    if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        RemoteControlSet* ppriorInControl = _pcontrolSetInControl;
        _pcontrolSetInControl = remoteController.RemoteControlSetInControl();
        if ( ppriorInControl != _pcontrolSetInControl )
        {
            // Let any handlers know that control has been transferred
            ControlTransferredOrReasserted();

            SaveCurrentState();
        }
    }
}

bool Transfer::AllCombinedInputsAtZeroSpeedIdle( StandardControlSet & controlSet )
{
    // Run through all combined inputs in the StandardControlSet, if any are not at Zero Speed return false immediately
    // If we get to the end then they must all be at Zero Speed
    for ( HJTypes::InputTarget target : _AllTargets )
    {
        const auto* pinput = controlSet.Input( target, HJTypes::ControlSurface::Combined );
        const auto input = ( pinput != nullptr ) ? pinput->Latched() : std::nullopt;
        if ( !input.has_value() )
        {
            // No functionality DOES NOT cause a denial of transfer
            // Just skip this input and count it as "Zero Speed"
            // We need to be able to transfer to a ControlSet even if it has levers missing
        }
        else if ( !TransferRules::CombinedIsAtZeroSpeedIdle( input.value() ) )
        {
            return false;
        }
        else
        {
            // All OK on this combined input, check the next
        }
    }
    return true;
}

bool Transfer::AllReverseInputsAtZeroSpeed( StandardControlSet& controlSet )
{
    // Run through all reverse inputs in the StandardControlSet, if any are not at Zero Speed return false immediately
    // If we get to the end then they must all be at Zero Speed
    for ( HJTypes::InputTarget target : _AllTargets )
    {
        const auto* pinput = controlSet.Input( target, HJTypes::ControlSurface::Reverse );
        const auto input = ( pinput != nullptr ) ? pinput->Latched() : std::nullopt;
        if ( !input.has_value() )
        {
            // No functionality DOES NOT cause a denial of transfer
            // Just skip this input and count it as "Zero Speed"
            // We need to be able to transfer to a ControlSet even if it has levers missing
        }
        else if ( !TransferRules::ReverseIsAtZeroSpeed( input.value() ) )
        {
            return false;
        }
        else
        {
            // All OK on this reverse input, check the next
        }
    }
    return true;
}

bool Transfer::AllThrottleInputsAtIdle( StandardControlSet& controlSet )
{
    // Run through all throttle inputs in the StandardControlSet, if any are not at Idle return false immediately
    // If we get to the end then they must all be at Idle
    for ( HJTypes::InputTarget target : _AllTargets )
    {
        const auto* pinput = controlSet.Input( target, HJTypes::ControlSurface::Throttle );
        const auto input = ( pinput != nullptr ) ? pinput->Latched() : std::nullopt;
        if ( !input.has_value() )
        {
            // No functionality DOES NOT cause a denial of transfer
            // Just skip this input and count it as "Zero Speed"
            // We need to be able to transfer to a ControlSet even if it has levers missing
        }
        else if ( !TransferRules::ThrottleIsAtIdle( input.value() ) )
        {
            return false;
        }
        else
        {
            // All OK on this throttle input, check the next
        }
    }
    return true;
}

bool Transfer::AllSteeringInputsOK( TargetedControlSet& controlSet )
{
    // Run through all steering inputs in the TargetedControlSet, if any are Non-Functional return false immediately
    // If we get to the end then they must all be OK
    for ( const auto& inputs : controlSet.Inputs() )
    {
        if ( !IsInRange( inputs.Item().Steering.Value( HJTypes::SignalBipolar::Error ) ) )
        {
            // For TargetedControlSet's, No functionality / out-of-range DOES cause a denial of transfer
            // All Inputs MUST be present AND correct before we Transfer
            //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      "Any invalid signal will prevent transfer to external control."
            return false;
        }
    }
    return true;
}

bool Transfer::AllReverseInputsAtZeroSpeed( TargetedControlSet& controlSet )
{
    // Run through all reverse inputs in the TargetedControlSet, if any are Non-Functional or not at Zero Speed return false immediately
    // If we get to the end then they must all be at Zero Speed
    for ( const auto& inputs : controlSet.Inputs() )
    {
        const auto reverseInput = inputs.Item().Reverse.Latched();
        if ( !reverseInput.has_value() )
        {
            // For TargetedControlSet's, No functionality DOES cause a denial of transfer
            // All Inputs MUST be present AND correct before we Transfer
            //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      "Any invalid signal will prevent transfer to external control."
            return false;
        }
        else if ( !TransferRules::ReverseIsAtZeroSpeed( reverseInput.value() ) )
        {
            return false;
        }
        else
        {
            // All OK on this reverse input, check the next
        }
    }
    return true;
}

bool Transfer::AllThrottleInputsAtIdle( TargetedControlSet& controlSet )
{
    // Run through all throttle inputs in the TargetedControlSet, if any are Non-Functional or not at Idle return false immediately
    // If we get to the end then they must all be at Idle
    for ( const auto& inputs : controlSet.Inputs() )
    {
        const auto input = inputs.Item().Throttle.Latched();
        if ( !input.has_value() )
        {
            // For TargetedControlSet's, No functionality DOES cause a denial of transfer
            // All Inputs MUST be present AND correct before we Transfer
            //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      "Any invalid signal will prevent transfer to external control."
            return false;
        }
        else if ( !TransferRules::ThrottleIsAtIdle( input.value() ) )
        {
            return false;
        }
        else
        {
            // All OK on this throttle input, check the next
        }
    }
    return true;
}

bool Transfer::SurgeInputAtCentre( ThreeAxisControlSet& controlSet )
{
    const auto input = controlSet.SurgeInput().Latched();
    if ( !input.has_value() )
    {
        // PENDING: What does an expired/invalid ThreeAxis input mean for transfers?
        // For External ones - it means DO NOT TRANSFER!!!
        // All Inputs MUST be present AND correct before we Transfer
        //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      "Any invalid signal will prevent transfer to external control."
        if ( controlSet.IsExternal() )
        {
            return false;
        }
        // This is what we have been doing for normal Remote System ThreeAxis inputs
        return true;
    }
    else
    {
        return TransferRules::ThreeAxisInputIsAtCenter( input.value(),
                                                        DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
    }
}

bool Transfer::SwayInputAtCentre( ThreeAxisControlSet& controlSet )
{
    const auto input = controlSet.SwayInput().Latched();
    if ( !_swayInputIsFitted || !input.has_value() )
    {
        // PENDING: What does an expired/invalid ThreeAxis input mean for transfers?
        // For External ones - it means DO NOT TRANSFER!!!
        // All Inputs MUST be present AND correct before we Transfer
        //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      "Any invalid signal will prevent transfer to external control."
        if ( controlSet.IsExternal() )
        {
            return false;
        }
        // This is what we have been doing for normal Remote System ThreeAxis inputs
        return true;
    }
    else
    {
        return TransferRules::ThreeAxisInputIsAtCenter( input.value(),
                                                        DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
    }
}

bool Transfer::YawInputAtCentre( ThreeAxisControlSet& controlSet )
{
    const auto input = controlSet.SwayInput().Latched();
    if ( !input.has_value() )
    {
        // PENDING: What does an expired/invalid ThreeAxis input mean for transfers?
        // For External ones - it means DO NOT TRANSFER!!!
        // All Inputs MUST be present AND correct before we Transfer
        //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      "Any invalid signal will prevent transfer to external control."
        if ( controlSet.IsExternal() )
        {
            return false;
        }
        // This is what we have been doing for normal Remote System ThreeAxis inputs
        return true;
    }
    else
    {
        return TransferRules::ThreeAxisInputIsAtCenter( input.value(),
                                                        DEPRECATEDVesselControlParameters::ZeroInputDeadband() );
    }
}

Transfer::TransferResult Transfer::TransferIsAllowed( RemoteControlSet& toControlSet )
{
    // Default to 'Unsupported' - We never allow an unsupported Control Set to Take Control.
    TransferResult result = TransferResult::Unsupported;

    // Control transfer is not locked OR control transfer request is within the same control station OR ignore lock
    if ( !_controlTransferLocked ||
         TargetIsInTheSameStation( toControlSet ) ||
         toControlSet.ParentOperatingPosition()->ParentControlStation()->IgnoreLock() )
    {
        StandardControlSet* pstandardInControl = Caster::Cast<StandardControlSet>( _pcontrolSetInControl );
        StandardControlSet* pstandardGoingTo = Caster::Cast<StandardControlSet>( &toControlSet );

        // PENDING: Parameterize, so that the External, Standard Control Set can be used on non-Transfluid
        // vessels, without the NeutralIdle constraint
        if ( pstandardInControl != nullptr && pstandardInControl->IsExternal() )
        {
            // Transfer is _from_ the External, Standard Control Set (i.e. Transfluid)
            // NOTE: We could get away with using ControlSetInSafeState() for ALL Control-Set types here, but we will
            // be explicit about the Transfluid requirements. We reserve the right to change our minds later...
            if ( AllGearboxesInNeutral() &&
                 ( ( pstandardGoingTo != nullptr ) ? AllThrottleInputsAtIdle( *pstandardGoingTo )
                                                   : ( ControlSetInSafeState( toControlSet ) == ControlSetState::Safe) ) )
            {
                result = TransferResult::Allowed;
            }
            else
            {
                // We use a slightly different Notification depending on whether we need to "Reduce Throttle" or "Centre Controller"...
                result = (pstandardGoingTo != nullptr) ? TransferResult::NeedsNeutralIdle
                                                       : TransferResult::NeedsNeutralCentredController;
            }

            Trace::WriteLineIf( _Trace, "%s: IsExternal - 'from'", __FUNCTION__ );
        }
        else if ( ControlSetInSafeState( toControlSet ) == ControlSetState::Safe )
        {
            // 'Safe' State is always allowed...
            result = TransferResult::Allowed;

            Trace::WriteLineIf( _Trace, "%s: InSafeState", __FUNCTION__ );
        }
        else
        {
            ThreeAxisControlSet* pthreeAxisGoingTo = Caster::Cast<ThreeAxisControlSet>( &toControlSet );
            TargetedControlSet* ptargetedGoingTo = Caster::Cast<TargetedControlSet>( &toControlSet );
            NavigationControlSet* pnavigationGoingTo = Caster::Cast<NavigationControlSet>( &toControlSet );

            if ( ( pstandardGoingTo != nullptr ) && pstandardGoingTo->HasDualInputs() )
            {
                // PENDING: Parameterize, so that the External, Standard Control Set can be used on non-Transfluid
                // vessels, without the NeutralIdle constraint
                if ( pstandardGoingTo->IsExternal() )
                {
                    // Transfer is _to_ the External, Standard Control Set (i.e. Transfluid)
                    if ( AllThrottleInputsAtIdle( *pstandardGoingTo ) && AllGearboxesInNeutral() )
                    {
                        result = TransferResult::Allowed;
                    }
                    else
                    {
                        result = TransferResult::NeedsNeutralIdle;
                    }
                    Trace::WriteLineIf( _Trace, "%s: IsExternal - 'to'", __FUNCTION__ );
                }
                else
                {
                    if ( _pcontrolSetInControl == nullptr )
                    {
                        // Nothing in Control!
                        // We can't align with nothing, only allow ZeroSpeedIdle transfers
                        result = TransferResult::NeedsZeroSpeedIdle;
                    }
                    else if ( pstandardInControl == nullptr )
                    {
                        // Only allow Zero Speed Idle transfers from non-standard control sets
                        result = TransferResult::NeedsZeroSpeedIdle;
                    }
                    else
                    {
                        if ( pstandardGoingTo->ReverseAndThrottleInputsAreCombined() )
                        {
                            // A Transfer to a combined-lever Standard Control Set
                            AlignmentResult combinedAlignment = AllCombinedInputsAligned( *pstandardGoingTo, *pstandardInControl );
                            if ( combinedAlignment == AlignmentResult::NotPossible )
                            {
                                result = TransferResult::NeedsZeroSpeedIdle;
                            }
                            else if ( combinedAlignment == AlignmentResult::NotAligned )
                            {
                                result = TransferResult::NeedsStandardAlignment;
                            }
                            else
                            {
                                result = TransferResult::Allowed;
                            }
                        }
                        else
                        {
                            // A Transfer to a separate-level Standard Control Sets
                            AlignmentResult reverseAlignment = AllReverseInputsAligned( *pstandardGoingTo, *pstandardInControl );
                            AlignmentResult throttleAlignment = AllThrottleInputsAligned( *pstandardGoingTo, *pstandardInControl );
                            // The final result will be the worst case out of reverse and throttle alignment
                            if ( ( reverseAlignment == AlignmentResult::NotPossible ) || ( throttleAlignment == AlignmentResult::NotPossible ) )
                            {
                                result = TransferResult::NeedsZeroSpeedIdle;
                            }
                            else if ( ( reverseAlignment == AlignmentResult::NotAligned ) || ( throttleAlignment == AlignmentResult::NotAligned ) )
                            {
                                result = TransferResult::NeedsStandardAlignment;
                            }
                            else
                            {
                                result = TransferResult::Allowed;
                            }
                        }
                    }
                }
            }
            else if ( pthreeAxisGoingTo != nullptr )
            {
                if ( pthreeAxisGoingTo->IsExternal() )
                {
                    // Free Transfer between Control Sets is allowed for External Control Stations - this is the same as blueARROW and MECS.
                    // See #7793: http://hamctl/trac/ticket/7793
                    // NOTE however that demand 'Ramp's are still incurred...
                    result = TargetIsInTheSameStation( toControlSet ) ? result = TransferResult::Allowed
                                                                      // Don't use Guidance for External Three-Axis Control Sets
                                                                      : result = TransferResult::UnAlignable;
                }
                else
                {
                    // Only allow Centred transfers to three axis controllers
                    result = TransferResult::NeedsCentredController;
                }
            }
            else if ( ptargetedGoingTo != nullptr )
            {
                if ( ptargetedGoingTo->IsExternal() && TargetIsInTheSameStation( toControlSet ) )
                {
                    // Free Transfer between Control Sets is allowed for External Control Stations - this is the same as blueARROW and MECS.
                    // See #7793: http://hamctl/trac/ticket/7793
                    // NOTE however that demand 'Ramp's are still incurred...
                    result = TransferResult::Allowed;
                }
                else
                {
                    // A Transfer FROM ANY kind of Control Set TO a TargetedControlSet
                    // NOTE that this is done by matching to FEEDBACK!!! NOT Input - regardless of what the blueARROW XCP Spec says...
                    // In several places the spec talks about matching external demands to the in-control station.
                    // HOWEVER, the Application Notes and advice to customers suggests something slightly different.
                    //  '86216_c HamiltonJet External Control Protocol - J1939 Binding' : 14.6 How can I transfer while moving ?
                    //      You can transfer to external controls at any time providing the system is unlocked and
                    //      either :
                    //          - The external demands are for zero speed, or
                    //          - The external demands match the current demands
                    //      So to transfer while moving the external controller should take the steering, reverse, and
                    //      throttle status, send those as demands, and then perform a matched transfer.
                    //      Note that while steering and reverse status and demands are in percent, the throttle demand
                    //      is a percentage and the status is in RPM. The external controller must send the percentage
                    //      demand that matches the current RPM.
                    //
                    // Steering, Reverse, and Throttle Status all come from FEEDBACK - NOT the demands of the in-control station. Most times they will
                    // match, but not always. As the external controller has no visibility whatsoever on the demands of the in-control station (we
                    // cannot do Alignment Notifications), matching to the FEEDBACK is the sanest course of action.
                    //
                    // ALSO note that we must have valid steering inputs
                    //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
                    //      "Any invalid signal will prevent transfer to external control."
                    auto reverseAlignment = AllReverseInputsAlignedToFeedback( *ptargetedGoingTo );
                    auto throttleAlignment = AllThrottleInputsAlignedToFeedback( *ptargetedGoingTo );
                    // NOTE that Targeted Control Sets are by their very nature "Un-Alignable"...
                    result = AllSteeringInputsOK( *ptargetedGoingTo ) &&
                             ( reverseAlignment == AlignmentResult::Aligned ) &&
                             ( throttleAlignment == AlignmentResult::Aligned ) ? TransferResult::Allowed
                                                                               : TransferResult::UnAlignable;
                }
            }
            else if ( pnavigationGoingTo != nullptr )
            {
                if ( pnavigationGoingTo->IsExternal() && TargetIsInTheSameStation( toControlSet ) )
                {
                    // Free Transfer between Control Sets is allowed for External Control Stations - this is the same as blueARROW and MECS.
                    // See #7793: http://hamctl/trac/ticket/7793
                    // NOTE however that demand 'Ramp's are still incurred...
                    result = TransferResult::Allowed;
                }
                else
                {
                    if ( !ControlModeManager::NavigationControlCriteriaIsMet() || !ControlModeManager::AutoTuneHasCompleted() )
                    {
                        // Thou shalt not pass
                        result = TransferResult::UnAlignable;
                    }
                    // For a Navigation Control Set this means we must 'Match' the Vessel's current Heading & Velocity (within a tolerance)
                    else if ( pnavigationGoingTo->ControlModeInput().Equals( HJTypes::ControlMode::HeadingAndVelocity ) &&
                              (HeadingAndVelocityInputsAlignedToFeedback( *pnavigationGoingTo ) == AlignmentResult::Aligned) )
                    {
                        result = TransferResult::Allowed;
                    }
                    else
                    {
                        result = TransferResult::UnAlignable;
                    }
                }
            }
            else
            {
                // PENDING: Add checks for other Control Sets here
                // For now leave as 'Unsupported' - i.e. never allow an unsupported Control Set to Take Control.
            }
        }
    }
    else
    {
        result = TransferResult::NeedsUnlock;
    }
    Trace::WriteLineIf( _Trace, "%s: returned '%s'", __FUNCTION__, (uint32_t)result < NUM_ELEMS(_TransferResultStrings) ?
                                                                                _TransferResultStrings[(uint32_t)result] : "<INVALID>" );
    return result;
}

bool Transfer::TargetIsInTheSameStation( RemoteControlSet& toControlSet )
{
    bool inTheSameStation = true;
    if ( _pcontrolSetInControl != nullptr )
    {
        inTheSameStation = ( ( _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index() ==
                                    toControlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index() ) &&
                             ( _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->Index() ==
                                    toControlSet.ParentOperatingPosition()->ParentControlStation()->Index() ) );
    }
    else
    {
        // No control set is in control. Act as though we're in Control.
    }
    return inTheSameStation;
}

bool Transfer::AllGearboxesInNeutral()
{
    for ( auto& pline : SystemModelManager::Instance().SystemModel().PropulsionLines() )
    {
        auto& propulsionLine = pline.Item();

        if ( propulsionLine.ShaftEngagementControlIsFitted() )
        {
            if ( propulsionLine.ControlShaftEngagementFeedback().Equals( HJTypes::GearboxState::Neutral ) )
            {
                auto poutputController = propulsionLine.PropulsionOutputController();
                if ( poutputController == nullptr ||
                     !poutputController->ShaftEngagementOutput().Equals( HJTypes::GearboxState::Neutral ) )
                {
                    // Not neutral, or we've lost functionality
                    return false;
                }
            }
            else
            {
                // Not neutral, or we've lost functionality
                return false;
            }
        }
    }

    return true;
}


Transfer::AlignmentResult Transfer::AllReverseInputsAligned( StandardControlSet& toControlSet, StandardControlSet& inControl )
{
    if ( inControl.ReverseAndThrottleInputsAreCombined() )
    {
        // Cannot perform aligned transfers between combined/non-combined Control Sets
        return AlignmentResult::NotPossible;
    }

    return AllInputsAlignedForSurface( HJTypes::ControlSurface::Reverse, toControlSet, inControl );
}

Transfer::AlignmentResult Transfer::AllThrottleInputsAligned( StandardControlSet& toControlSet, StandardControlSet& inControl )
{
    if ( inControl.ReverseAndThrottleInputsAreCombined() )
    {
        // Cannot perform aligned transfers between combined/non-combined Control Sets
        return AlignmentResult::NotPossible;
    }

    return AllInputsAlignedForSurface( HJTypes::ControlSurface::Throttle, toControlSet, inControl );
}

Transfer::AlignmentResult Transfer::AllCombinedInputsAligned( StandardControlSet& toControlSet, StandardControlSet& inControl )
{
    if ( !inControl.ReverseAndThrottleInputsAreCombined() )
    {
        // Cannot perform aligned transfers between combined/non-combined Control Sets
        return AlignmentResult::NotPossible;
    }

    return AllInputsAlignedForSurface( HJTypes::ControlSurface::Combined, toControlSet, inControl );
}

Transfer::AlignmentResult Transfer::AllInputsAlignedForSurface( HJTypes::ControlSurface surface,
                                                                StandardControlSet& toControlSet,
                                                                StandardControlSet& inControl )
{
    if ( surface == HJTypes::ControlSurface::Steering )
    {
        // Not expected to call this function with Steering, but Steering is always aligned.
        _DEBUG_ASSERT_( false );
        return AlignmentResult::Aligned;
    }

    // Run through all combined inputs in the StandardControlSet, if any are not aligned with their counterparts at the In-Control
    // StandardControlSet, return false immediately
    // If we get to the end then they must all be aligned
    for ( HJTypes::InputTarget stdControlTarget : _AllTargets )
    {
        InputTargetedSignalBipolarSource* pinput = toControlSet.Input( stdControlTarget, surface );
        if ( pinput != nullptr )
        {
            // If we hit the end of the next 'for' loop without finding a counterpart at the Control Set In-Control, we can't transfer
            bool inputHasCounterpart = false;
            // Find the corresponding Combined Input at the StandardControlSet we're trying to align with
            for ( HJTypes::InputTarget inControlTarget : _AllTargets )
            {
                InputTargetedSignalBipolarSource* pinputToAlign = inControl.Input( inControlTarget, surface );
                if ( pinputToAlign == nullptr )
                {
                    // No such input to align. Ignore.
                }
                else if ( ( pinputToAlign->Target() == pinput->Target() ) || ( pinputToAlign->Target() == HJTypes::InputTarget::All ) )
                {
                    inputHasCounterpart = true;
                    const auto inputToAlign = pinputToAlign->Latched();
                    const auto input = pinput->Latched();

                    if ( !inputToAlign.has_value() )
                    {
                        // Even though we allow alignment transfers TO a Control Set with missing inputs, we do not
                        // allow alignment transfers FROM a Control Set with missing inputs, ever.
                        // This is true even if both Control Sets are missing the same inputs
                        return AlignmentResult::NotPossible;
                    }
                    else if ( !input.has_value() )
                    {
                        // We need to be able to transfer to a ControlSet even if it has inputs missing
                        // Skip this input and count it as aligned
                    }
                    else
                    {

                        if ( ( surface == HJTypes::ControlSurface::Reverse &&
                               !TransferRules::ReverseIsAligned( input.value(), inputToAlign.value() ) ) ||
                             ( surface == HJTypes::ControlSurface::Throttle &&
                               !TransferRules::ThrottleIsAligned( input.value(), inputToAlign.value() ) ) ||
                             ( surface == HJTypes::ControlSurface::Combined &&
                               !TransferRules::CombinedIsAligned( input.value(), inputToAlign.value() ) ) )

                        {
                            return AlignmentResult::NotAligned;
                        }
                        else
                        {
                            // This combined lever is aligned with its counterpart at the InControl StandardControlSet
                            break;
                        }
                    }
                }
                else
                {
                    // This input's target doesn't match, try the next one
                }
            }
            if ( !inputHasCounterpart )
            {
                // No input at the Control Set In-Control with the same target as this input
                // Only allow ZeroSpeed/Idle transfers
                return AlignmentResult::NotPossible;
            }
        }
        else
        {
            // No such input. Ignore.
        }
    }
    return AlignmentResult::Aligned;
}

Transfer::AlignmentResult Transfer::AllReverseInputsAlignedToFeedback( TargetedControlSet& toControlSet )
{
    // Run through all reverse inputs in the target TargetedControlSet, if any are not aligned with the Propulsion-Line FEEDBACK,
    // return false immediately.
    // If we get to the end then they must all be aligned
    for ( const auto& inputs : toControlSet.Inputs() )
    {
        auto inputValue = inputs.Item().Reverse.Value( HJTypes::SignalBipolar::Error );
        if ( !IsInRange( inputValue ) )
        {
            // For External Control Sets - ALL inputs MUST be Functional and aligned to allow Transfer
            // Refer to the blueARROW XCP Spec:
            //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      "Any invalid signal will prevent transfer to external control."
            return AlignmentResult::NotPossible;
        }
        else
        {
            auto* palignmentTarget = SystemModelManager::Instance().SystemModel().FindPropulsionLine( inputs.Item().Target );
            if ( palignmentTarget != nullptr )
            {
                // Use 'Indication' Reverse Feedback as that is ALWAYS available - regardless of Control Mode
                // Note that this requires converting 14-bit (0.05 % resolution) up to 16-bit feedback (0.005 % resolution)
                // But given that the threshold for matching is 33 %, and the feedback sensors are only 12-bit anyway, this is considered OK
                auto alignmentValue = Convert::TypeTo<HJTypes::SignalBipolar>( palignmentTarget->IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error ) );
                if ( !IsInRange( alignmentValue ) )
                {
                    // Non-functional Feedback doesn't stop Transfer - only Non-functional INPUT - carry on...
                }
                // NOTE that we use AVX Rules - not the blueARROW rules from the XCP spec
                // Refer #7791: http://hamctl/trac/ticket/7791
                else if ( TransferRules::ReverseIsAligned( inputValue, alignmentValue ) )
                {
                    // Input is aligned with Feedback - carry on...
                }
                else
                {
                    return AlignmentResult::NotAligned;
                }
            }
            // else - should never happen, but if it does - don't block Transfer - carry on...
        }
    }
    return AlignmentResult::Aligned;
}

Transfer::AlignmentResult Transfer::AllThrottleInputsAlignedToFeedback( TargetedControlSet& toControlSet )
{
    // Run through all throttle inputs in the target TargetedControlSet, if any are not aligned with the Propulsion-Line FEEDBACK,
    // return false immediately.
    // If we get to the end then they must all be aligned
    for ( const auto& inputs : toControlSet.Inputs() )
    {
        // Depolarise the Input Demand to match to the Throttle Feedback (which is a Signal)
        auto inputValue = Convert::Depolarise<HJTypes::Signal>( inputs.Item().Throttle.Value( HJTypes::SignalBipolar::Error ) );
        if ( !IsInRange( inputValue ) )
        {
            // For External Control Sets - ALL inputs MUST be Functional and aligned to allow Transfer
            // Refer to the blueARROW XCP Spec:
            //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      "Any invalid signal will prevent transfer to external control."
            return AlignmentResult::NotPossible;
        }
        else
        {
            auto* palignmentTarget = SystemModelManager::Instance().SystemModel().FindPropulsionLine( inputs.Item().Target );
            if ( palignmentTarget != nullptr )
            {
                // 'Control' Throttle Feedback is ALWAYS available - regardless of Control Mode - and is in % form rather than RPM
                auto alignmentValue = palignmentTarget->ControlThrottleFeedback().Value( HJTypes::Signal::Error );
                if ( !IsInRange( alignmentValue ) )
                {
                    // Non-functional Feedback doesn't stop Transfer - only Non-functional INPUT - carry on...
                }
                else if ( TransferRules::ThrottleIsAligned( inputValue, alignmentValue ) )
                {
                    // Input is aligned with Feedback - carry on...
                }
                else
                {
                    return AlignmentResult::NotAligned;
                }
            }
            // else - should never happen, but if it does - don't block Transfer - carry on...
        }
    }
    return AlignmentResult::Aligned;
}

Transfer::AlignmentResult Transfer::HeadingAndVelocityInputsAlignedToFeedback( NavigationControlSet& toControlSet )
{
    auto headingInput = toControlSet.HeadingInput().Value( HJTypes::AngleDegrees::Error );
    auto velocityInput = toControlSet.VelocityInput().Value( HJTypes::VelocityBipolar::Error );

    // Find our ONE-AND-ONLY (PENDING) Advanced Controller...
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( auto* padvancedController = systemModel.AdvancedControllers().ItemIfExists( 0 );
         (padvancedController != nullptr) &&
         IsInRange( headingInput ) && IsInRange( velocityInput ) )
    {
        auto vesselHeading = padvancedController->Heading().Value( HJTypes::AngleDegreesShortish::Error );
        auto vesselVelocity = padvancedController->SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );

        if ( IsInRange( vesselHeading ) && IsInRange( vesselVelocity ) &&
             TransferRules::VelocityIsAligned( velocityInput, vesselVelocity ) &&
             // This also allows for the 'wrap' from 360.0<->0.0...
             TransferRules::HeadingIsAligned( headingInput, vesselHeading ) )
        {
            return AlignmentResult::Aligned;
        }
    }
    return AlignmentResult::NotPossible;
}

void Transfer::UpdateControlSetInControl( const ControlSetContext& inControl )
{
    // PENDING: Code duplication from RemoteController
    _pcontrolSetInControl = nullptr;
    // Find what should be in-control according to the new data
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    switch ( inControl.Type() )
    {
    case HJTypes::ControlSetType::Standard:
        _pcontrolSetInControl = systemModel.FindStandardControlSet( inControl.AreaIndex(),
                                                                    inControl.ControlStationIndex(),
                                                                    inControl.OperatingPositionIndex(),
                                                                    inControl.ControlSetIndex() );
        break;
    case HJTypes::ControlSetType::ThreeAxis:
        _pcontrolSetInControl = systemModel.FindThreeAxisControlSet( inControl.AreaIndex(),
                                                                     inControl.ControlStationIndex(),
                                                                     inControl.OperatingPositionIndex(),
                                                                     inControl.ControlSetIndex() );
        break;
    case HJTypes::ControlSetType::Targeted:
        _pcontrolSetInControl = systemModel.FindTargetedControlSet( inControl.AreaIndex(),
                                                                    inControl.ControlStationIndex(),
                                                                    inControl.OperatingPositionIndex() );
        break;
    case HJTypes::ControlSetType::Navigation:
        _pcontrolSetInControl = systemModel.FindNavigationControlSet( inControl.AreaIndex(),
                                                                      inControl.ControlStationIndex(),
                                                                      inControl.OperatingPositionIndex() );
        break;
    case HJTypes::ControlSetType::None:
        // Leave _pcontrolSetInControl as `nullptr`
        break;
    default:
        // Some other (unknown) Control Set Type!
        _DEBUG_ASSERT_INFO_( false, "Handle other Control Set Types" );
        break;
    }
}

void Transfer::SetLockedAndNotify( bool locked )
{
    // If locking is forbidden, only allow unlocking.
    if ( _lockingIsForbidden && locked )
    {
        // Ignore this function call.
    }
    else
    {
        _controlTransferLocked = locked;
        RemoteActionMonitor::ControlTransferLocked( _pcontrolSetInControl, _controlTransferLocked );
    }
}

void Transfer::SaveCurrentState()
{
    HJTypes::AreaIndex areaIndex = HJTypes::AreaIndex::None;
    HJTypes::ControlStationIndex controlStationIndex = HJTypes::ControlStationIndex::None;
    HJTypes::OperatingPositionIndex operationPositionIndex = HJTypes::OperatingPositionIndex::None;
    HJTypes::ControlSetIndex controlSetIndex = HJTypes::ControlSetIndex::None;
    HJTypes::ControlSetType controlSetType = HJTypes::ControlSetType::None;
    HJTypes::Discrete isAftFacing = HJTypes::Discrete::NotFitted;

    if ( _pcontrolSetInControl != nullptr )
    {
        areaIndex = _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index();
        controlStationIndex = _pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->Index();
        operationPositionIndex = _pcontrolSetInControl->ParentOperatingPosition()->Index();
        controlSetIndex = _pcontrolSetInControl->Index();
        controlSetType = _pcontrolSetInControl->Type();
    }

    ControlSetContext inControlSet( areaIndex, controlStationIndex, operationPositionIndex, controlSetIndex, controlSetType );

    NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
    if ( pfileSystem != nullptr )
    {
        if ( pfileSystem->WriteFile( _NVDirectoryID, _NVInControlSetContextID, sizeof( inControlSet ), &inControlSet,
                                     _NVFileMajorVersion, _NVFileMinorVersion ) == ErrorNoEntry )
        {
            // The file doesn't exist yet - create it NOW
            pfileSystem->CreateFile( _NVDirectoryID, _NVInControlSetContextID, sizeof( inControlSet ), &inControlSet,
                                     _NVFileMajorVersion, _NVFileMinorVersion );
        }
    }
    // Either it all went OK, OR we have no FileSystem or there was an unrecoverable error.
    // We can't do anything about these last two...
}
