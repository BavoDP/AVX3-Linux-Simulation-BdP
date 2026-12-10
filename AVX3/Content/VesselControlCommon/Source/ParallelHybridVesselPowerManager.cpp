/// The Parallel Hybrid implementation of a Vessel Power Manager.
///
/// This is applicable to both "Parallel Hybrid" and "External Hybrid", as while the actual interface differs,
/// the Vessel Power Modes and behaviours are mostly equivalent.
///

#include "ParallelHybridVesselPowerManager.h"
#include "SystemModelManager.h"
#include "VesselControlParameters.h"
#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "RemoteElectricalSystemController.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HJDataUtilities/Utilities.h"
#include "AVX3Protocol/Protocol.h"
#include "SystemModelBase/SourceHelpers.h"

using namespace AVX3;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;

using HamJet::RTE::Utilities::ChangeDetector;

namespace
{

    bool IsExternalHybridVessel()
    {
        return ( DEPRECATEDVesselControlParameters::PropulsionType() == VesselPropulsionType::ExternalHybrid );
    }

    std::optional<PropulsionLinePowerMode> ManualVesselPowerModeToPropulsionLinePowerMode( VesselPowerMode mode )
    {
        switch ( mode )
        {
        case VesselPowerMode::Diesel:
            return PropulsionLinePowerMode::Diesel;
        case VesselPowerMode::Electric:
            return PropulsionLinePowerMode::Electric;
        case VesselPowerMode::Generation:
            return PropulsionLinePowerMode::Generation;
        case VesselPowerMode::Boost:
            return PropulsionLinePowerMode::Boost;
        case VesselPowerMode::Failsafe:
            return PropulsionLinePowerMode::Failsafe;
        case VesselPowerMode::ElectricOrDieselOrBoost:
        case VesselPowerMode::ElectricOrGenerationOrBoost:
            // Valid but Auto Mode: nullopt
            return {};
        case VesselPowerMode::Invalid:
        default:
            return PropulsionLinePowerMode::Invalid;
        }
    }

    bool PropulsionLineIsFollowingUp( PropulsionLinePowerMode demand, PropulsionLinePowerMode feedback )
    {
        if ( demand == feedback )
        {
            // The obvious case: It has already followed up
            return true;
        }

        // Otherwise, check for the "Engaging" state
        bool isFollowingUp = false;
        switch ( demand )
        {
        case PropulsionLinePowerMode::Diesel:
            isFollowingUp = ( feedback == PropulsionLinePowerMode::EngagingDiesel );
            break;
        case PropulsionLinePowerMode::Electric:
            isFollowingUp = ( feedback == PropulsionLinePowerMode::EngagingElectric );
            break;
        case PropulsionLinePowerMode::Generation:
            isFollowingUp = ( feedback == PropulsionLinePowerMode::EngagingGeneration );
            break;
        case PropulsionLinePowerMode::Boost:
            isFollowingUp = ( feedback == PropulsionLinePowerMode::EngagingBoost );
            break;
        case PropulsionLinePowerMode::Failsafe:
        case PropulsionLinePowerMode::Invalid:
        default:
            // No need to check for follow up in these cases
            isFollowingUp = true;
            break;
        }
        return isFollowingUp;
    }

    bool PropulsionLineIsEngaging( PropulsionLinePowerMode propulsionLinePowerMode )
    {
        return ( propulsionLinePowerMode == PropulsionLinePowerMode::EngagingDiesel ) ||
            ( propulsionLinePowerMode == PropulsionLinePowerMode::EngagingElectric ) ||
            ( propulsionLinePowerMode == PropulsionLinePowerMode::EngagingGeneration ) ||
            ( propulsionLinePowerMode == PropulsionLinePowerMode::EngagingBoost );
    }

    bool PropulsionLineIsNotBlockedByTransitionToAnotherMode( PropulsionLine& propulsionLine, PropulsionLinePowerMode powerMode )
    {
        // External Hybrid Propulsion-Lines will *always* follow up: it's up to the external hybrid integrator
        // to figure out how to cancel or chain transitions to achieve our demands.
        if ( IsExternalHybridVessel() )
        {
            return true;
        }

        // The current implementation of the Parallel Hybrid Output Controller does not support cancelling or chaining
        // transitions, it will instead just ignore the change in demand if it's busy doing something else.
        const auto mode = propulsionLine.PowerMode().Value( PropulsionLinePowerMode::Invalid );
        // If it is already following up, of course it will follow the demand.
        // Otherwise, it will only follow the demand if it isn't already engaging another mode.
        return ( PropulsionLineIsFollowingUp( powerMode, mode ) || !PropulsionLineIsEngaging( mode ) );
    }

    PropulsionLinePowerMode FirstPropulsionLinePowerMode()
    {
        auto result = PropulsionLinePowerMode::Invalid;
        auto& systemModel = SystemModelManager::Instance().SystemModel();
        if ( auto* pfirstPLine = systemModel.PropulsionLines().ItemIfExists( 0 );
             pfirstPLine != nullptr )
        {
            result = pfirstPLine->PowerMode().Value( result );
        }
        return result;
    }

    // Querying Any/All/None of the Propulsion-Lines meeting some criteria is a common theme throughout this class,
    // so we can avoid repeated boilerplate with these helper functions:
    SystemModel::PropulsionLineVector& PropulsionLines()
    {
        auto& systemModel = SystemModelManager::Instance().SystemModel();
        return systemModel.PropulsionLines();
    }

    using PropulsionLineIterator = HamJet::RTE::Collections::VectorIterator<PropulsionLine>;

    // The predicate F should have an operator() that takes a const PropulsionLineIterator&
    template<typename F>
    bool AnyOf( SystemModel::PropulsionLineVector& propulsionLines, const F& predicate )
    {
        return std::any_of( propulsionLines.begin(), propulsionLines.end(), predicate );
    }

    // The predicate F should have an operator() that takes a const PropulsionLineIterator&
    template<typename F>
    bool AllOf( SystemModel::PropulsionLineVector& propulsionLines, const F& predicate )
    {
        return std::all_of( propulsionLines.begin(), propulsionLines.end(), predicate );
    }

    // The predicate F should have an operator() that takes a const PropulsionLineIterator&
    template<typename F>
    bool NoneOf( SystemModel::PropulsionLineVector& propulsionLines, const F& predicate )
    {
        return std::none_of( propulsionLines.begin(), propulsionLines.end(), predicate );
    }

    // Common predicate function objects for Propulsion-Line checks, provided instead of relying solely on lambdas,
    // because these read nicer at the point of use, and have a code-size advantage with repeated use.
    // The compiler will generate a single AnyOf(PropulsionLineVector, ModeEquals) etc function that handles all modes given,
    // whereas with several repeated lambdas it will generate a separate copy of the function for each use!

    // Strict equality: false on Non-Functional Source as well as when the Mode is not Equal to the value given.
    struct ModeEquals
    {
        PropulsionLinePowerMode PowerMode;
        bool operator()( const PropulsionLineIterator& iterator ) const { return iterator.Item().PowerMode().Equals( PowerMode ); }
    };

    struct ModeIsAvailable
    {
        PropulsionLinePowerMode PowerMode;
        bool operator()( const PropulsionLineIterator& iterator ) const { return iterator.Item().PowerModeIsAvailable( PowerMode ); }
    };

    struct IsFollowingUp
    {
        VesselPowerMode PowerMode;
        bool operator()( const PropulsionLineIterator& iterator ) const
        {
            const auto manualPowerMode = ManualVesselPowerModeToPropulsionLinePowerMode( PowerMode );
            if ( !manualPowerMode.has_value() )
            {
                // We don't need to check for follow up in auto
                return true;
            }
            auto& propulsionLine = iterator.Item();
            const auto mode = propulsionLine.PowerMode().Value( PropulsionLinePowerMode::Invalid );
            return PropulsionLineIsFollowingUp( manualPowerMode.value(), mode );
        };
    };

    struct IsAbleToTransitionTo
    {
        PropulsionLinePowerMode PowerMode;
        bool operator()( const PropulsionLineIterator& iterator ) const
        {
            // To be able to Transition to another Mode, it must be another mode (not one that it's already in!),
            // the other mode must be available, and it must be able to follow the demand.
            auto& propulsionLine = iterator.Item();
            return propulsionLine.PowerMode().NotEquals( PowerMode ) &&
                propulsionLine.PowerModeIsAvailable( PowerMode ) &&
                PropulsionLineIsNotBlockedByTransitionToAnotherMode( propulsionLine, PowerMode );
        }
    };

}

ParallelHybridVesselPowerManager::ParallelHybridVesselPowerManager() :
    _handlePowerModeSTMStateChanged( this, &ParallelHybridVesselPowerManager::HandlePowerModeSTMStateChanged ),
    _powerModeSTM( _powerModeCriteria, _handlePowerModeSTMStateChanged )
{
}

void ParallelHybridVesselPowerManager::UpdateESS( HamJet::Types::HJTypes::EnergyStorageSystemStatus status,
                                                  HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel )
{
    _powerModeCriteria.BatteryLevel = batteryLevel;
    _powerModeCriteria.BatteryIsEnabled = HamJet::Types::HJTypes::Utilities::IsConnected( status );

    switch ( batteryLevel )
    {
        case BatteryChargeLevel::Full:
            _powerModeSTM.BatteryFull();
            break;
        case BatteryChargeLevel::High:
            _powerModeSTM.BatteryHigh();
            break;
        case BatteryChargeLevel::Medium:
            _powerModeSTM.BatteryMedium();
            break;
        case BatteryChargeLevel::Low:
            _powerModeSTM.BatteryLow();
            break;
        case BatteryChargeLevel::Flat:
            _powerModeSTM.BatteryEmpty();
            break;
        case BatteryChargeLevel::Unknown:
        default:
            _powerModeSTM.BatteryUnknown();
    }
}

void ParallelHybridVesselPowerManager::HandleButtonInputs( const OperatorHMI& operatorHMI, InputSource inputSource )
{
    if ( inputSource >= InputSource::Count )
    {
        // Nonsense, and will TRACE_ASSERT our ButtonMap if we continue
        return;
    }

    const auto buttonSetID = operatorHMI.GlobalIndex();
    if ( inputSource == InputSource::OperatorPositionConsole )
    {
        CheckConsoleButtonEvent( operatorHMI.ParallelHybridAutomaticConsoleInput(), buttonSetID, HybridButton::Automatic );
        CheckConsoleButtonEvent( operatorHMI.ParallelHybridElectricConsoleInput(), buttonSetID, HybridButton::Electric );
        CheckConsoleButtonEvent( operatorHMI.ParallelHybridBoostConsoleInput(), buttonSetID, HybridButton::Boost );
        CheckConsoleButtonEvent( operatorHMI.ParallelHybridDieselConsoleInput(), buttonSetID, HybridButton::Diesel );
        CheckConsoleButtonEvent( operatorHMI.ParallelHybridGenerationConsoleInput(), buttonSetID, HybridButton::Generation );
    }
    else if ( ( inputSource == InputSource::OperatorPositionDisplay ) ||
              ( inputSource == InputSource::Associated ) )
    {
        CheckDiscreteButtonEvent( operatorHMI.ParallelHybridAutomaticInput(), buttonSetID, HybridButton::Automatic );
        CheckDiscreteButtonEvent( operatorHMI.ParallelHybridElectricInput(), buttonSetID, HybridButton::Electric );
        CheckDiscreteButtonEvent( operatorHMI.ParallelHybridBoostInput(), buttonSetID, HybridButton::Boost );
        CheckDiscreteButtonEvent( operatorHMI.ParallelHybridDieselInput(), buttonSetID, HybridButton::Diesel );
        CheckDiscreteButtonEvent( operatorHMI.ParallelHybridGenerationInput(), buttonSetID, HybridButton::Generation );
    }
}

void ParallelHybridVesselPowerManager::CheckConsoleButtonEvent( const Source<ButtonState>& buttonSource, ButtonID buttonID,
                                                                HybridButton button )
{
    if ( button >= HybridButton::Count )
    {
        // Nonsense, and will TRACE_ASSERT our ButtonMap if we continue
        return;
    }

    const auto buttonEvent = _consoleButtonReceivers[button].Update( buttonSource.Value( ButtonState::IsUnknown ), buttonID );

    // Only possible with Console buttons, not Discrete:
    if ( buttonEvent == ButtonEvent::Held )
    {
        if ( ( button == HybridButton::Boost ) &&
             DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold() )
        {
            // NOTE that Boost will work for as long as the button is held, and will revert to Diesel on release. But an Alarm for a
            // Stuck Button will be generated at the "Button Stuck Time" (currently 40 seconds).
            // This code uses a *Latching*ButtonReceiver and that ignores sticking.
            // So the Event sequence is ALWAYS: Pressed => Held => LongPress.
            if ( BoostAvailableToOperator() )
            {
                _powerModeSTM.BoostButtonPressed();
            }
        }
    }
    if ( ( buttonEvent == ButtonEvent::ShortPress ) ||
         ( buttonEvent == ButtonEvent::LongPress ) )
    {
        HandleButtonPress( button );
    }
}

void ParallelHybridVesselPowerManager::CheckDiscreteButtonEvent( const Source<Discrete>& buttonSource, ButtonID buttonID,
                                                                 HybridButton button )
{
    if ( button >= HybridButton::Count )
    {
        // Nonsense, and will TRACE_ASSERT our ButtonMap if we continue
        return;
    }

    const bool buttonEvent = _discreteButtonReceivers[button].Update( buttonSource.Value( Discrete::Error ), buttonID );
    if ( buttonEvent )
    {
        HandleButtonPress( button );
    }
}

void ParallelHybridVesselPowerManager::HandleButtonPress( HybridButton button )
{
    _userWantsDieselEvenThoughBatteryIsFlat = false;
    // PENDING: The PowerMode already does ignore button presses based on mode availability.
    // This doesn't extend to the "ToOperator" availability though.
    // Consider integrating these guards into the STM proper rather than doing it here.
    switch ( button )
    {
        case HybridButton::Automatic:
            if ( AutomaticAvailableToOperator() )
            {
                _powerModeSTM.AutomaticButtonPressed();
            }
            break;
        case HybridButton::Diesel:
            _userWantsDieselEvenThoughBatteryIsFlat = ( _powerModeCriteria.BatteryLevel == HJTypes::BatteryChargeLevel::Flat );
            if ( DieselAvailableToOperator() )
            {
                _powerModeSTM.DieselButtonPressed();
            }
            break;
        case HybridButton::Electric:
            if ( ElectricAvailableToOperator() )
            {
                _powerModeSTM.ElectricButtonPressed();
            }
            break;
        case HybridButton::Generation:
            if ( GenerationAvailableToOperator() )
            {
                _powerModeSTM.GenerationButtonPressed();
            }
            break;
        case HybridButton::Boost:
            if ( DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold() )
            {
                // NOTE that Boost will work for as long as the button is held, and will revert to Diesel on release. But an Alarm for a
                // Stuck Button will be generated at the "Button Stuck Time" (currently 40 seconds).
                // This code uses a *Latching*ButtonReceiver and that ignores sticking.
                // So the Event sequence is ALWAYS: Pressed => Held => LongPress.
                if ( InManualBoost() )
                {
                    // ASSUME we ALWAYS go back to Diesel.
                    // NOTE that this is a little unusual as 'ForceDiesel' is usually for use in error cases - but in this instance we
                    // MUST go back to Diesel and we want to ensure we bypass any Guard conditions that just might get in the way...
                    _powerModeSTM.ForceDiesel();
                }
            }
            else
            {
                if ( BoostAvailableToOperator() )
                {
                    _powerModeSTM.BoostButtonPressed();
                }
            }
            break;
        default:
            _DEBUG_ASSERT_( false );
            break;
    }
}

void ParallelHybridVesselPowerManager::SynchroniseToPeer( RemoteController& remoteController )
{
    // Synchronise the Vessel Power Mode with the active RemoteDemandController if we're in Standby.
    // We have to do this as we may have started up after a button press changed the Active Power Mode.
    // If any of the Sources we need are NonFunctional, just stay where we are.
    const auto ourPowerMode = PowerMode();
    if ( remoteController.InHybridAutomatic().Equals( true ) )
    {
        // Automatic is handled just once, as we should have access to the same information
        // as the Active Leader so should end up in the same Automatic state.
        _powerModeSTM.ForceAutomatic();
    }
    else if ( const auto synchroniseToPowerMode = remoteController.VesselPowerMode().Value( ourPowerMode );
              synchroniseToPowerMode != ourPowerMode )
    {
        // We don't synchronise to a peer that we don't have a Functional Source for, or for one that already matches our own Power Mode.
        // So by defaulting to our own power mode, the above is equivalent to Latched().has_value() && Latched().value() != ourPowerMode.
        if ( const auto propulsionPowerMode = ManualVesselPowerModeToPropulsionLinePowerMode( synchroniseToPowerMode );
             propulsionPowerMode.has_value() )
        {
            SynchroniseTo( propulsionPowerMode.value() );
        }
        else
        {
            // No corresponding manual Propulsion Line Power Mode means it's one of the Auto Modes.
            // We should have handled this already with a check for InHybridAutomatic above
            _DEBUG_ASSERT_( false );
            _powerModeSTM.ForceAutomatic();
        }
    }
    else
    {
        // No Peer Power Mode to synchronise to, or we are already synchronised, do nothing
    }
}

void ParallelHybridVesselPowerManager::HandlePowerModeSTMStateChanged()
{
    _powerModeSequence.Increment();

    _propulsionLineFollowUpGraceTimer.Start( _PropulsionFollowUpTime );
}

void ParallelHybridVesselPowerManager::Tick()
{
    // This requires a mode to be available at just one Propulsion-Line for the corresponding Vessel Power Mode to be achievable.
    // If a Propulsion Power Mode is not achievable by a Propulsion-Line, it will fall back to what it can do (which may be failsafe).
    auto& propulsionLines = PropulsionLines();

    _powerModeCriteria.DieselIsAvailable = AnyOf( propulsionLines, ModeIsAvailable{ PropulsionLinePowerMode::Diesel } );

    _powerModeCriteria.ElectricIsAvailable = AnyOf( propulsionLines, ModeIsAvailable{ PropulsionLinePowerMode::Electric } );

    _powerModeCriteria.GenerationIsAvailable = DEPRECATEDVesselControlParameters::HybridGenerationModeIsFitted() &&
        AnyOf( propulsionLines, ModeIsAvailable{ PropulsionLinePowerMode::Generation } );

    _powerModeCriteria.BoostIsAvailable = DEPRECATEDVesselControlParameters::HybridBoostModeIsFitted() &&
        AnyOf( propulsionLines, ModeIsAvailable{ PropulsionLinePowerMode::Boost } );

    const bool isExternalHybridVessel = IsExternalHybridVessel();
    // These are only needed if this is an External Hybrid vessel, so are only calculated in this case.
    // Be careful not to rely on these values when not an External Hybrid.
    bool anyPowerModeChangedToElectric = false;
    bool anyInFailsafeChanged = false;
    if ( isExternalHybridVessel )
    {
        if ( propulsionLines.Count() == 2 )
        {
            // This could be a loop (with PropulsionLineSpecific<ChangeDetector>), but the we assume that External Hybrids only support 2 Jets.
            // So, here is an "unrolled" loop:
            {
                const auto powerMode = propulsionLines.Item( 0 ).PowerMode().Value( PropulsionLinePowerMode::Invalid );
                bool changed = false;
                _portPlinePowerMode.DetectChange( changed, powerMode );
                anyPowerModeChangedToElectric = ( changed && ( _portPlinePowerMode == PropulsionLinePowerMode::Electric ) );
            }
            // No early break: keep the ChangeDetector primed even if Port just went into Electric.
            // This probably doesn't matter as it will only skip a single tick, but I would prefer to not
            // be the one debugging it for the edge case that exposes a bug.
            {
                const auto powerMode = propulsionLines.Item( 1 ).PowerMode().Value( PropulsionLinePowerMode::Invalid );
                bool changed = false;
                _stbdPlinePowerMode.DetectChange( changed, powerMode );
                anyPowerModeChangedToElectric = anyPowerModeChangedToElectric ||
                    ( changed && ( _stbdPlinePowerMode == PropulsionLinePowerMode::Electric ) );
            }
        }
        else
        {
            _DEBUG_ASSERT_( false );
        }

        _anyInFailsafe.DetectChange( anyInFailsafeChanged, AnyOf( propulsionLines, ModeEquals{ PropulsionLinePowerMode::Failsafe } ) );
    }

    const auto currentPowerMode = PowerMode();
    // PENDING - Add support for multiple electrical systems.
    // Given a system with a port and stbd electrical system, both sides are forced into diesel mode.
    // Going via 'AvailableElectricMachineModes' would be an option.
    // http://hamctl-reviewboard/reviews/r/9827/
    if ( RemoteElectricalSystemController::StopIsInProgress() && currentPowerMode == VesselPowerMode::Electric )
    {
        _powerModeSTM.ForceDiesel();
    }
    // PENDING - FBA3 - Automatic Modes e.g. if all possibilities for the current Automatic Mode are impossible,
    // we should also reset to another possible automatic state.
    if ( ( currentPowerMode == VesselPowerMode::Diesel && !_powerModeCriteria.DieselIsAvailable ) ||
         ( currentPowerMode == VesselPowerMode::Electric && !_powerModeCriteria.ElectricIsAvailable ) ||
         ( currentPowerMode == VesselPowerMode::Generation && !_powerModeCriteria.GenerationIsAvailable ) ||
         ( currentPowerMode == VesselPowerMode::Boost && !_powerModeCriteria.BoostIsAvailable ) )
    {
        // None of the Propulsion Lines support the Power Mode we're currently in!
        // Let the STM find somewhere to go within the new constraints
        // This behaviour also occurs in the individual PCUs, so we should end up demanding
        // what the PCUs have already done independently.
        _powerModeSTM.Reset();
    }
    else if ( isExternalHybridVessel && _anyInFailsafe )
    {
        // has to stay here when in Failsafe mode. Otherwise it will attempt forcing into diesel.
        if ( anyInFailsafeChanged )
        {
            _powerModeSTM.ForceFailsafe();
        }
    }
    else if ( PowerMode() == VesselPowerMode::Failsafe )
    {
        if ( !isExternalHybridVessel )
        {
            // For non-External Hybrid, Reset to see if we can exit Failsafe.
            // Currently Diesel is always available at Propulsion-Line level, so
            // the only case where the system enters failsafe is if the VCU can't
            // see ANY propulsion line. This can happen at startup because Reset is
            // called before the propulsion-line sources become functional so
            // diesel appears to be unavailable. Calling this here prevents the
            // system getting stuck in Failsafe at startup.
            // PENDING - IPA - If there are more conditions placed on Diesel
            // availability we need to think a bit about whether it is desirable
            // to automatically exit failsafe.

            _powerModeSTM.Reset();
        }
        else
        {
            // For External Hybrid Vessel:
            // This happens when the current VesselPowerMode is Failsafe while the PropulsionLines Power mode transition from Failsafe into another
            // mode. This is the case when the TF emulator has come out of 'NoControl' to a valid PropulsionLine power mode.
            // Now determine the most appropriate manual mode based on the current reported Propulsion-Line power modes.
            const auto firstPowerMode = FirstPropulsionLinePowerMode();
            if ( AllOf( propulsionLines, ModeEquals{ firstPowerMode } ) )
            {
                if ( _powerModeCriteria.ElectricIsAvailable && ( firstPowerMode == PropulsionLinePowerMode::Electric ) )
                {
                    _powerModeSTM.ForceElectric();
                }
                else if ( _powerModeCriteria.DieselIsAvailable && ( firstPowerMode == PropulsionLinePowerMode::Diesel ) )
                {
                    _powerModeSTM.ForceDiesel();
                }
                else
                {
                    // Cannot follow the Power Mode, either because it's not available, or it's a power mode that is not expected from Failsafe.
                    // This can happen as when the vessel enters backup, its PropulsionLinePowerModes are forced to diesel.
                    // However none of the PowerMode is available ( e.g HybridDieselIsAvailable, HybridElectricIsAvailable...
                    // will all be false ) as indicated by the ExternalHybridFeedback message (from XCIU).
                    // When Diesel is not available, should stay in Failsafe to avoid cycling between Failsafe then Diesel.
                    // PENDING: So what should we do if it's a power mode that is not expected from Failsafe?
                    // Prior behaviour is to do nothing and stay in Failsafe, so that's what I'll maintain.
                }
            }
            else
            {
                // A mix of modes: We need to choose the Mode that is likely the intended new Mode.
                // We assume that the only Power Modes it could be when recovering from NoControl/Failsafe are Diesel and Electric.
                // We also assume that there are only two Propulsion Lines.
                // Therefore, if none are in Failsafe (verified earlier with anyInFailsafe), but they're also not all in the same mode,
                // then one must be in Electric and the other Diesel.
                if ( anyPowerModeChangedToElectric )
                {
                    // The port or starboard Propulsion Line Power Mode changed from 'NoControl' to Electric. This assumes that the other Propulsion
                    // Line is currently in diesel, and the external system intends to transition both Propulsion Lines into Electric mode.
                    // Force Electric even if it's not available: otherwise we will have missed our chance, the change detector will re-set
                    // by the next call and we would stay in Failsafe until Diesel is available, or all transition to one mode or the other.
                    _powerModeSTM.ForceElectric();
                }
                else if ( _powerModeCriteria.DieselIsAvailable )
                {
                    _powerModeSTM.ForceDiesel();
                }
                else
                {
                    // Stay in Failsafe
                }
            }
        }
    }
    else if ( _powerModeSTM.InManual() && _propulsionLineFollowUpGraceTimer.IsExpired() )
    {
        // Check that at least one propulsion-line is either in the correct mode, or transitioning towards it
        // If not, we will force the mode back to the mode that the majority of the propulsion-lines are in
        const auto firstPowerMode = FirstPropulsionLinePowerMode();
        if ( NoneOf( propulsionLines, IsFollowingUp{ PowerMode() } ) && AllOf( propulsionLines, ModeEquals{ firstPowerMode } ) )
        {
            // NONE of the propulsion-lines are in the desired mode or making any attempt to enter it,
            // and they are all in the same mode.
            // We will return the Vessel Power Mode to the one that the propulsion-lines are in.
            // Unless something really weird has happened, this will be the previous mode, but we don't enforce that here -
            // the aim is to make the current mode match reality.
            // We don't change anything here if the propulsion-lines are not all in the same power mode, as that would cause
            // an uncommanded change on at least one of the propulsion-lines: http://hamctl/trac/ticket/8599

            // All the propulsion-lines are in the same mode, so we can use the mode of the first one here.
            // We do not need to second guess based on availability, as non-External Hybrids can't be in a Mode without it being available.
            SynchroniseTo( firstPowerMode );
        }
    }
    // else no action required
}

bool ParallelHybridVesselPowerManager::InAutomatic() const
{
    return _powerModeSTM.InAutomatic();
}

bool ParallelHybridVesselPowerManager::InManualBoost() const
{
    return ( _powerModeSTM.GetState() == ParallelHybridVesselPowerModeSTM::State::ManualBoost );
}

bool ParallelHybridVesselPowerManager::AutomaticAvailableToOperator() const
{
    // We don't need to check Propulsion-Lines for this, it's just a Parameter and a re-assert check:
    const bool automaticIsAvailable = DEPRECATEDVesselControlParameters::HybridAutomaticModeIsFitted() && !InAutomatic();
    // Unknown or Unknown: Yes it's redundant, yes it will still do the right thing, no it's not worth writing another function for (imho)
    return automaticIsAvailable && AllowHybridPowerModeUnlessBatteryIs( HJTypes::BatteryChargeLevel::Unknown );
}

bool ParallelHybridVesselPowerManager::ElectricAvailableToOperator() const
{
    // _electricIsAvailable is somewhat redundant with IsAbleToTransitionTo (if the former is false the latter will be also).
    // However it is very cheap to check, and if it is false can short-circuit us out of checking any of the more expensive checks.
    // So even though this could be re-ordered and still be logically equivalent, just always check it as the first condition.
    return _powerModeCriteria.ElectricIsAvailable &&
        AllowHybridPowerModeUnlessBatteryIs( HJTypes::BatteryChargeLevel::Flat ) &&
        ( InAutomatic() || AnyOf( PropulsionLines(), IsAbleToTransitionTo{ PropulsionLinePowerMode::Electric } ) );
}

bool ParallelHybridVesselPowerManager::BoostAvailableToOperator() const
{
    // _boostIsAvailable is somewhat redundant with IsAbleToTransitionTo (if the former is false the latter will be also).
    // However it is very cheap to check, and if it is false can short-circuit us out of checking any of the more expensive checks.
    // So even though this could be re-ordered and still be logically equivalent, just always check it as the first condition.
    //
    // The InManualBoost() && HybridBoostModeRequiresButtonHold() is here to ensure the Boost button remains available whilst it is being
    // held down, even once all Propulsion-Lines have followed up.
    return _powerModeCriteria.BoostIsAvailable &&
        AllowHybridPowerModeUnlessBatteryIs( HJTypes::BatteryChargeLevel::Flat ) &&
        ( ( InManualBoost() && DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold() ) ||
          ( InAutomatic() || AnyOf( PropulsionLines(), IsAbleToTransitionTo{ PropulsionLinePowerMode::Boost } ) ) );
}

bool ParallelHybridVesselPowerManager::DieselAvailableToOperator() const
{
    // _dieselIsAvailable is somewhat redundant with IsAbleToTransitionTo (if the former is false the latter will be also).
    // However it is very cheap to check, and if it is false can short-circuit us out of checking any of the more expensive checks.
    // So even though this could be re-ordered and still be logically equivalent, just always check it as the first condition.
    //
    // Previously we forced Generation and disallowed Diesel if the
    // battery is flat, however this can cause the vessel to be stuck in
    // electric with a flat battery if transitions to generate fail (which can
    // occur even if GenerationIsAvailable is true). This could cause damage to
    // the battery or loss of propulsion. Also, there may be circumstances
    // outside EHX's control that mean the skipper has reason not to generate
    // even if the battery is flat (e.g. low Diesel, engine issues that require
    // keeping the load as low as possible).
    // So instead we still automatically change the power mode to Generation on a flat battery,
    // but don't disallow Diesel if that's what the operator wants
    return _powerModeCriteria.DieselIsAvailable &&
        ( InAutomatic() || AnyOf( PropulsionLines(), IsAbleToTransitionTo{ PropulsionLinePowerMode::Diesel } ) );
}

bool ParallelHybridVesselPowerManager::GenerationAvailableToOperator() const
{
    // _generationIsAvailable is somewhat redundant with IsAbleToTransitionTo (if the former is false the latter will be also).
    // However it is very cheap to check, and if it is false can short-circuit us out of checking any of the more expensive checks.
    // So even though this could be re-ordered and still be logically equivalent, just always check it as the first condition.
    //
    // When the battery is Full we will automatically kick the STM into Manual Diesel
    // when in Generation. So disallow transitions into Generation in this case.
    return _powerModeCriteria.GenerationIsAvailable &&
        AllowHybridPowerModeUnlessBatteryIs( HJTypes::BatteryChargeLevel::Full ) &&
        ( InAutomatic() || AnyOf( PropulsionLines(), IsAbleToTransitionTo{ PropulsionLinePowerMode::Generation } ) );
}

VesselPowerManager::PowerModeInputAvailability ParallelHybridVesselPowerManager::InputsAvailableToOperator() const
{
    return
    {
        AutomaticAvailableToOperator(),
        ElectricAvailableToOperator(),
        BoostAvailableToOperator(),
        DieselAvailableToOperator(),
        GenerationAvailableToOperator(),
    };
}

bool ParallelHybridVesselPowerManager::ConserveEnergyInThreeAxisControl() const
{
    // We don't apply gain to the minimum throttle for electric vessels to maximise efficiency.
    // PENDING: This will need to be rethought if/when we properly support advanced controls for hybrid vessels. Currently
    // gain will be applied when VesselPowerMode is "automatic", which we might not want for auto/electric.
    return PowerMode() == AVX3Types::VesselPowerMode::Electric;
}

VesselPowerMode ParallelHybridVesselPowerManager::PowerMode() const
{
    auto mode = VesselPowerMode::Invalid;
    using State = ParallelHybridVesselPowerModeSTM::State;
    switch ( _powerModeSTM.GetState() )
    {
        case State::ManualDiesel:
            mode = VesselPowerMode::Diesel;
            break;
        case State::ManualElectric:
            mode = VesselPowerMode::Electric;
            break;
        case State::ManualBoost:
            mode = VesselPowerMode::Boost;
            break;
        case State::ManualGeneration:
        case State::AutomaticGeneration:
            mode = VesselPowerMode::Generation;
            break;
        case State::AutomaticElectricDieselBoost:
            mode = VesselPowerMode::ElectricOrDieselOrBoost;
            break;
        case State::AutomaticElectricGenerationBoost:
            mode = VesselPowerMode::ElectricOrGenerationOrBoost;
            break;
        case State::ManualFailsafe:
            mode = VesselPowerMode::Failsafe;
            break;
        case State::Invalid:
        default:
            // Leave as Invalid
            break;
    }
    return mode;
}

void ParallelHybridVesselPowerManager::SynchroniseTo( PropulsionLinePowerMode powerMode )
{
    switch ( powerMode )
    {
        case PropulsionLinePowerMode::Diesel:
            _powerModeSTM.ForceDiesel();
            break;
        case PropulsionLinePowerMode::Electric:
            _powerModeSTM.ForceElectric();
            break;
        case PropulsionLinePowerMode::Generation:
            _powerModeSTM.ForceGeneration();
            break;
        case PropulsionLinePowerMode::Boost:
            _powerModeSTM.ForceBoost();
            break;
        case PropulsionLinePowerMode::Failsafe:
            _powerModeSTM.ForceFailsafe();
            break;
        case PropulsionLinePowerMode::EngagingDiesel:
        case PropulsionLinePowerMode::EngagingElectric:
        case PropulsionLinePowerMode::EngagingGeneration:
        case PropulsionLinePowerMode::EngagingBoost:
            // All propulsion-lines are transitioning
            // Do nothing for now
            break;
        default:
            // Shouldn't happen
            _DEBUG_ASSERT_( false );
            break;
    }
}

bool ParallelHybridVesselPowerManager::AllowHybridPowerModeUnlessBatteryIs( HJTypes::BatteryChargeLevel level ) const
{
    if ( !DEPRECATEDVesselControlParameters::HybridPowerModeDependsOnBatterySOC() )
    {
        // Always allowed, no matter what the State of Charge
        return true;
    }
    return ( _powerModeCriteria.BatteryLevel != HJTypes::BatteryChargeLevel::Unknown ) && ( _powerModeCriteria.BatteryLevel != level );
}

