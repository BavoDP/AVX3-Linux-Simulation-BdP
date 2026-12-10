
#include "InTechCCLManager.h"
#include "InTechCCLModelManager.h"
#include "InTechSystemModel/CRC.h"
#include "ElectricalSystemDirector.h"
#include "EnergyStorageSystemDirector.h"
#include "ESIUControlInterfaceParameters.h"
#include "InletLED.h"
#include "EthernetMuxManager.h"
#include "ESIUControlInterfaceParameters.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Collections/Span.h"
#include "MembershipManager.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::InTechCCLProtocol;
using namespace HamJet::Types::InTechCCLTypes;
using namespace HamJet::Models::System;

using HamJet::Comms::Network::NetworkService;
using HamJet::RTE::Utilities::WrapCounter;

using HamJet::Types::XCTypes::ShoreChargingPlugState;
using HamJet::Types::HJTypes::ShoreChargingChargeState;
using HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID;

HamJet::RTE::Diagnostics::LevelDiagnostic InTechCCLManager::_totalChargePowerDiagnostic;
HamJet::RTE::Diagnostics::LevelDiagnostic InTechCCLManager::_inletVoltageDemandDiagnostic;
HamJet::RTE::Diagnostics::LevelDiagnostic InTechCCLManager::_chargeCurrentDemandDiagnostic;

namespace
{
    /// Get an iterable span of the Model's Charge Controllers.
    /// If the Model is non-existent, or empty, the result will be an empty span.
    /// If needing by-index access, the caller should still interrogate the model directly.
    HamJet::RTE::Collections::Span<const InTech::ChargeController*> ChargeControllers()
    {
        if ( InTechCCLModelManager::Exists() )
        {
            return InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
        }
        else
        {
            // Empty span
            return {};
        }
    }

    bool NoComms( const InTech::ChargeController& chargeController )
    {
        return chargeController.NoComms();
    }

    bool UnknownPlug( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.SafePlugStates.IsFunctional() &&
                 ( chargeController.SafePlugStates.Value().CCL_PlugState == PlugState::SignalNotAvailable ) );
    }

    bool UnknownLock( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( chargeController.ChargingState.Value().CCL_LockState == LockState::SignalNotAvailable ) );
    }

    bool PlugFault( const InTech::ChargeController& chargeController )
    {
        return chargeController.PlugFault();
    }

    bool LockFault( const InTech::ChargeController& chargeController )
    {
        return chargeController.LockFault();
    }

    bool EVSEFault( const InTech::ChargeController& chargeController )
    {
        return chargeController.EVSEFault();
    }

    bool InErrorState( const InTech::ChargeController& chargeController )
    {
        if ( !chargeController.Shutdown.IsFunctional() )
        {
            return false;
        }
        const auto errorNumber = chargeController.Shutdown.Value().CCL_ErrorNumber;
        return ( ( errorNumber != CCLErrorNumber::NoError ) &&
                 ( errorNumber != CCLErrorNumber::SignalNotAvailable ) );
    }

    bool InSafeState( const InTech::ChargeController& chargeController )
    {
        return chargeController.InSafeState();
    }

    bool PlugConnected( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.SafePlugStates.IsFunctional() &&
                 ( ( chargeController.SafePlugStates.Value().CCL_PlugState == PlugState::PlugPresent ) ||
                   ( chargeController.SafePlugStates.Value().CCL_PlugState == PlugState::ACPlugPresent ) ) );
    }

    bool PlugConnectedAndLocked( const InTech::ChargeController& chargeController )
    {
        return PlugConnected( chargeController ) &&
            ( chargeController.ChargingState.IsFunctional() &&
              chargeController.ChargingState.Value().CCL_LockState == LockState::LockClosed );
    }

    bool PlugConnectedWithLockInProgress( const InTech::ChargeController& chargeController )
    {
        return PlugConnected( chargeController ) &&
            ( chargeController.ChargingState.IsFunctional() &&
              ( chargeController.ChargingState.Value().CCL_LockState == LockState::Moving ) ||
              ( chargeController.ChargingState.Value().CCL_LockState == LockState::Unclear ) );
    }

    bool PlugNotConnected( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.SafePlugStates.IsFunctional() &&
                 ( chargeController.SafePlugStates.Value().CCL_PlugState == PlugState::NoPlug ) );
    }

    bool Charging( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( chargeController.ChargingState.Value().CCL_State == CCLState::Charging ) );
    }

    bool Connected( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( chargeController.ChargingState.Value().CCL_State == CCLState::Connected ) );
    }

    bool HVSwitchIsClosed( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::Closed ) );
    }

    bool HVSwitchIsClosedOrReadyToClose( const InTech::ChargeController& chargeController )
    {
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( ( chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::Closed ) ||
                   ( chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::ReadyToClose ) ) );
    }

    HJTypes::Discrete HVSwitchState( const InTech::ChargeController& chargeController )
    {
        if ( !chargeController.ChargingState.IsFunctional() )
        {
            return HJTypes::Discrete::Error;
        }
        switch ( chargeController.ChargingState.Value().CCL_HVSWState )
        {
            case HighVoltageSwitchState::Closed:
                return HJTypes::Discrete::On;
            case HighVoltageSwitchState::Open:
            case HighVoltageSwitchState::ReadyToClose:
                return HJTypes::Discrete::Off;
            case HighVoltageSwitchState::SignalNotAvailable:
                return HJTypes::Discrete::NotFitted;
            default:
            case HighVoltageSwitchState::Error:
                return HJTypes::Discrete::Error;
        }
    }

    bool HVSwitchesAreUnderconnected( const InTech::ChargeController& chargeController )
    {
        // Callers to this function must check whether this feature (detecting High Voltage Switch Underconnection) is fitted or not first.
        // CCLs without this functionality configured may otherwise result in false positives.
        // PENDING: We do not yet have a Parameter for the Active State of this pin, we depend on the cabinet being wired such that this input is Active High.
        // The CCL has its own Parameter for HVSWState inversion it will use to determine Closed vs Open.
        return ( chargeController.ChargingState.IsFunctional() &&
                 ( chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::Closed ) &&
                 ( chargeController.ChargingState.Value().CCL_HVSWAllClosedFbk != AggregatedSwitchStateFeedback::High ) );
    }

    ChargeControllerManager::InletStatusFlags InletStatusFromChargeController( const InTech::ChargeController& chargeController )
    {
        ChargeControllerManager::InletStatusFlags result{};
        if ( NoComms( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::CommsFault );
        }
        if ( UnknownPlug( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugUnknown );
        }
        if ( UnknownLock( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::LockUnknown );
        }
        if ( LockFault( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::LockFault );
        }
        if ( PlugFault( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugFault );
        }
        if ( PlugConnectedAndLocked( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugLocked );
        }
        if ( PlugConnectedWithLockInProgress( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugLockInProgress );
        }
        if ( PlugConnected( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugConnected );
        }
        if ( PlugNotConnected( chargeController ) )
        {
            result.Add( ShoreChargingInletStatusFlagID::PlugNotPresent );
        }
        // Note: ShoreChargingInletStatusFlagID::ChargingCompleted gets added later

        return result;
    }

    ChargeControllerManager::FaultSummaryFlags FaultSummaryFromChargeController( const InTech::ChargeController& chargeController )
    {
        ChargeControllerManager::FaultSummaryFlags result{};
        if ( LockFault( chargeController ) )
        {
            result.Add( XCTypes::ShoreChargingFaultsFlagID::LockFault );
        }
        if ( PlugFault( chargeController ) )
        {
            result.Add( XCTypes::ShoreChargingFaultsFlagID::PlugFault );
        }
        if ( EVSEFault( chargeController ) )
        {
            result.Add( XCTypes::ShoreChargingFaultsFlagID::EVSEFault );
        }

        return result;
    }

    HJTypes::PreChargingState PreChargingStateFromChargeController( const InTech::ChargeController& chargeController )
    {
        if ( chargeController.ChargingState.IsFunctional() &&
            ( chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::ReadyToClose ||
              chargeController.ChargingState.Value().CCL_HVSWState == HighVoltageSwitchState::Closed ) )
        {
            return HJTypes::PreChargingState::Done;
        }
        else if ( chargeController.EVSEChargingValues1.IsFunctional() &&
                  chargeController.EVSEChargingValues1.Value().EVSE_State == EVSEState::PreCharge )
        {
            return HJTypes::PreChargingState::InProgress;
        }
        else
        {
            return HJTypes::PreChargingState::Off;
        }
    }

    bool EVSEIsActive( const InTech::ChargeController& chargeController )
    {
        // The EVSE is "Active" when it has closed its own contactors, which happens during Pre-Charge and Charging.
        // During the Init/Authentication/Parameter/Isolation stages, the EVSE is not yet "Active".
        // Once charging is completed, the EVSE is no longer "Active", even if it is still connected.
        return PreChargingStateFromChargeController( chargeController ) != HJTypes::PreChargingState::Off;
    }

    bool HasFaultRequiringReset( const InTech::ChargeController& chargeController )
    {
        // Only SafeState actually requires a reset to clear the fault, however other faults
        // may end up healing by performing a reset due to the restorative properties of
        // turning it off and on again.
        // ErrorState includes all Safe States as well as generic Errors that may require resets.
        // Note this is only used for indicating to the user that a reset might help,
        // we do not prevent resets from being attempted based on these criteria.
        return UnknownPlug( chargeController ) ||
               UnknownLock( chargeController ) ||
               PlugFault( chargeController ) ||
               LockFault( chargeController ) ||
               InErrorState( chargeController );
    }

    // Map an optional T from one type to another, preserving the empty case, and handling failures by returning nullopt.
    template<typename ToT, typename FromT>
    std::optional<ToT> ConvertOptionalTo( const std::optional<FromT>& value )
    {
        if ( ToT result{};
             value.has_value() &&
             HamJet::Data::Utilities::Convert::TypeTo<ToT>( value.value(), result, true ) )
        {
            return result;
        }
        else
        {
            return std::nullopt;
        }
    }

    // Map a T from one type to an InTech CCL Type that uses "Signal Not Available" instead of our standard Error/Not Fitted values.
    template<typename ToT, typename FromT>
    ToT ConvertTo( FromT value )
    {
        if ( ToT result{};
             HamJet::Data::Utilities::Convert::TypeTo<ToT>( value, result, true ) )
        {
            return result;
        }
        else
        {
            return ToT::SignalNotAvailable;
        }
    }
}

InTechCCLManager::InTechCCLManager( HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) :
    _sourceAddress( sourceAddress ),
    _state( State::AwaitingPermission ),
    _lastPermission( false ),
    _inletStatus(),
    _clearOverrides( &_overrides, &ShoreChargingInterfaceOverrides::Clear ),
    _voltageTarget( HJTypes::VoltageVeryHigh::NotFitted ),
    _currentLimit( HJTypes::CurrentBipolarUltraHigh::NotFitted ),
    _contactorsAreUnderconnected( false ),
    _plugWasConnected( false ),
    _lockPermissionDelayTimer()
{
}

void InTechCCLManager::HandleNewParametersLoaded()
{
    // Nothing to do
}

void InTechCCLManager::FastTick()
{
    static_assert( ExpectedFastTickRate == 10, "The comments and scheduling below references the Expected Tick Rate of 10ms" );

    UpdateInletStatus();

    // Update our internal state
    auto stateOfCharge = EnergyStorageSystemDirector::StateOfCharge();

    if ( _state == State::RestartCharging && ChargingIsInProgress() )
    {
        _state = State::PermissionToCharge;
    }
    if ( !IsInRange( stateOfCharge ) || AnyChargeControllerIsRequestingShutdown() )
    {
        StopCharging();
    }
    else if ( _state == State::PermissionToCharge && ( stateOfCharge >= _StopChargingSOC ) )
    {
        _state = State::ChargingCompleted;
    }
    else if ( ( _state == State::ChargingCompleted || _state == State::ChargingStopped ) &&
              !_inletStatus.Contains( ShoreChargingInletStatusFlagID::PlugConnected ) &&
              !_lastPermission )

    {
        // Plug disconnected, and we no longer have permission - return to Awaiting Permission for next time.
        _state = State::AwaitingPermission;
    }

    if ( !MembershipManager::IsOverridden() )
    {
        _overridesTimer.Stop();
    }
    _overridesTimer.Poll();


    // PENDING: Support more than one charge controller per electrical system.
    // Currently the VCU_ChargingPermission is sent globally. We have not tested whether it allows a destination addressed PG.
    // So we assert that we only have one, and always take the first charge controller when checking the plug state below.
    static_assert( ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::MaximumChargeControllerCount == 1 );
    bool plugIsConnected = ( ChargeControllers().Count() > 0 ) ?
                            PlugConnected( *ChargeControllers().begin() ) :
                            false;

    // Provide an optional 'grace time' delay after plug insertion before we allow the lock to be closed.
    if ( plugIsConnected && !_plugWasConnected )
    {
        // Note: An OOR value results in the timer being started with a duration of 0ms, which means the timer will be running but instantly expired.
        _lockPermissionDelayTimer.Start( Convert::ToInteger<uint32_t>( ESIUControlInterfaceParameters::ShoreChargingPlugLockDelayTime(), 1000 ) );
    }
    else if ( !plugIsConnected )
    {
        _lockPermissionDelayTimer.Stop();
    }
    _plugWasConnected = plugIsConnected;

    // Similar to the PeriodicTriggers, however manually scheduled
    constexpr uint_fast8_t messageSlotCount = MessageSlotPeriod / ExpectedFastTickRate;
    static WrapCounter<uint_fast8_t> messageSlot( messageSlotCount - 1 );

    _resetQuietTimer.StopIfExpired();
    if ( !_resetQuietTimer.IsActive() )
    {
        SendMessagesForSlot( messageSlot.Value() );
    }
    // Keep incrementing even if we're quiet: We don't want resets to unnecessarily shift our schedule, just mask it.
    messageSlot.Increment();
}

void InTechCCLManager::SlowTick()
{
    // Actually required to be on a slow tick to provide a reasonable minimum slew rate:
    UpdateVoltageTarget();
    UpdateCurrentLimit();

    // Doesn't mind how fast it is ticked, but does not need to be on the FastTick:
    // Update level diagnostic messages
    UpdateDiagnostics();

    // Detect underconnected contactors (Error reporting only, control is instantaneous on FastTick)
    DetectUnderconnectedContactors();
}

ChargeControllerManager::InletStatusFlags InTechCCLManager::InletStatus() const
{
    return _inletStatus;
}

ChargeControllerManager::InletStatusFlags InTechCCLManager::InletStatus( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return {};
    }

    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( const auto* pchargeController = chargeControllers.ItemIfExists( inlet );
         pchargeController != nullptr )
    {
        return InletStatusFromChargeController( *pchargeController );
    }
    return {};
}

ChargeControllerManager::FaultSummaryFlags InTechCCLManager::FaultSummary( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return {};
    }

    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( const auto* pchargeController = chargeControllers.ItemIfExists( inlet );
         pchargeController != nullptr )
    {
        return FaultSummaryFromChargeController( *pchargeController );
    }
    return {};
}

HJTypes::PowerUltraHighBipolar InTechCCLManager::TotalChargePower() const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return HJTypes::PowerUltraHighBipolar::Error;
    }

    // Take the sum of the power from all controllers that report an in-range value
    HJTypes::PowerUltraHighBipolar totalPower{ 0 };
    const auto inletCount = InTechCCLModelManager::Instance().SystemModel().ChargeControllers().Count();
    for ( uint32_t i = 0; i < inletCount; i++ )
    {
        const auto inletPower = ChargeQuantities( i ).Power;
        if ( IsInRange( inletPower ) )
        {
            totalPower = totalPower + inletPower;
        }
    }
    return totalPower;
}

HJTypes::CurrentBipolarUltraHigh InTechCCLManager::TargetCurrent() const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return HJTypes::CurrentBipolarUltraHigh::Error;
    }

    // Take the sum of the target current from all controllers that report an in-range value
    HJTypes::CurrentBipolarUltraHigh totalCurrent{ 0 };
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    for ( const auto& controller : chargeControllers )
    {
        if ( controller.ChargingState.IsFunctional() )
        {
            const auto targetCurrent = Convert::TypeTo<HJTypes::CurrentBipolarUltraHigh>( controller.ChargingState.Value().CCL_TargetCurrent );
            if ( IsInRange( targetCurrent ) )
            {
                totalCurrent = totalCurrent + targetCurrent;
            }
        }
    }
    return totalCurrent;
}

ShoreChargingChargeState InTechCCLManager::ChargeState( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return ShoreChargingChargeState::NotFitted;
    }
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( inlet >= chargeControllers.Count() )
    {
        _DEBUG_ASSERT_( false );
        return ShoreChargingChargeState::NotFitted;
    }
    const auto& chargeController = chargeControllers.Item( inlet );
    return ChargeStateFromChargeController( chargeController );
}

ChargeControllerManager::ElectricalQuantities InTechCCLManager::ChargeQuantities( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return {};
    }
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( inlet >= chargeControllers.Count() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }

    const auto& chargeController = chargeControllers.Item( inlet );

    if ( !chargeController.EVSEChargingValues2.IsFunctional() )
    {
        return {};
    }

    const auto& message = chargeController.EVSEChargingValues2.Value();
    const auto current = message.EVSE_PresentCurrent;
    const auto voltage = message.EVSE_PresentVoltage;

    return
    {
        Convert::TypeTo<HJTypes::VoltageVeryHigh>( voltage ),
        Convert::TypeTo<HJTypes::CurrentBipolarUltraHigh>( current ),
        Convert::MultiplyToWithGuaranteedRange<HJTypes::PowerUltraHighBipolar>( current, voltage ).value_or( HJTypes::PowerUltraHighBipolar::Error )
    };
}

ChargeControllerManager::Temperatures InTechCCLManager::TemperatureMeasurements( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return {};
    }
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( inlet >= chargeControllers.Count() )
    {
        _DEBUG_ASSERT_( false );
        return {};
    }

    const auto& chargeController = chargeControllers.Item( inlet );

    if ( !chargeController.Temperature.IsFunctional() )
    {
        return {};
    }

    const auto& message = chargeController.Temperature.Value();

    return
    {
        Convert::TypeTo<HJTypes::TemperatureBipolar>( message.CCL_InletPT1Temperature ),
        Convert::TypeTo<HJTypes::TemperatureBipolar>( message.CCL_InletPT2Temperature )
    };
}

HJTypes::Discrete InTechCCLManager::DisconnectorState( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return HJTypes::Discrete::NotFitted;
    }
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( inlet >= chargeControllers.Count() )
    {
        _DEBUG_ASSERT_( false );
        return HJTypes::Discrete::Error;
    }
    const auto& chargeController = chargeControllers.Item( inlet );
    return HVSwitchState( chargeController );

}

HJTypes::PreChargingState InTechCCLManager::PreChargeState( uint32_t inlet ) const
{
    if ( !InTechCCLModelManager::Exists() )
    {
        return HJTypes::PreChargingState::Off;
    }
    const auto& chargeControllers = InTechCCLModelManager::Instance().SystemModel().ChargeControllers();
    if ( inlet >= chargeControllers.Count() )
    {
        _DEBUG_ASSERT_( false );
        return HJTypes::PreChargingState::Off;
    }
    return PreChargingStateFromChargeController( chargeControllers.Item( inlet ) );
}

void InTechCCLManager::SetLockAndChargePermission( bool permission )
{
    if ( permission )
    {
        auto stateOfCharge = EnergyStorageSystemDirector::StateOfCharge();

        if ( ( _state == State::AwaitingPermission ) &&
             IsInRange( stateOfCharge ) &&
             stateOfCharge < _StopChargingSOC )
        {
            _state = State::PermissionToCharge;
        }
        else if ( !_lastPermission &&
                  ( _state == State::ChargingCompleted ||
                    _state == State::ChargingStopped ) )
        {
            // Only trigger restarts on a F->T change
            _state = State::RestartCharging;
        }
        // else no change needed
    }
    else
    {
        StopCharging();
    }

    _lastPermission = permission;
}

uint32_t AVX3::InTechCCLManager::InletCount() const
{
    return ChargeControllers().Count();
}

bool InTechCCLManager::DisableInsulationMonitoring() const
{
    if ( _overrides.DisableInsulationMonitoring.has_value() )
    {
        return _overrides.DisableInsulationMonitoring.value();
    }

    const auto& chargeControllers = ChargeControllers();
    // As per the chargebyte and our systems docs, we disable insulation monitoring when the HV Switch is Ready to Close,
    // and keep it disabled for the duration of the HV Switch being closed. Once it's open again, we can re-enable it.
    return std::any_of( chargeControllers.begin(), chargeControllers.end(), HVSwitchIsClosedOrReadyToClose );
}

bool InTechCCLManager::LockPermissionIsGranted() const
{
    return _overrides.LockPermission.value_or( HasLockAndChargePermission() && _lockPermissionDelayTimer.IsExpired() );
}

bool InTechCCLManager::ChargePermissionIsGranted() const
{
    return _overrides.ChargePermission.value_or( HasLockAndChargePermission() );
}

HJTypes::CurrentBipolarUltraHigh InTechCCLManager::ChargeCurrentDemand() const
{
    return _overrides.CurrentTarget.value_or( _currentLimit.Value() );;
}

HJTypes::VoltageVeryHigh InTechCCLManager::InletVoltageDemand() const
{
    return _overrides.VoltageTarget.value_or( _voltageTarget.Value() );
}

void InTechCCLManager::HandleCommand( const HamJet::Protocols::AVX3Protocol::ShoreChargingInterfaceOverridesParameterPairs& fields,
                                      HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !EthernetMuxManager::HasMux() )
    {
        // We depend on the Commander choosing to command the ESIU with the Mux.
        // We can't just choose to ignore the Mux for Commands as the uncommanded Peer with the Mux may
        // still overwrite what we're commanded to do.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        // We do not require all fields to be specified: we turn off overrides for those that arent.
        _overrides = ShoreChargingInterfaceOverrides{ fields };
        _overridesTimer.Start( _OverrideExpiryTime, _clearOverrides );
    }
}

void InTechCCLManager::SendMessagesForSlot( uint_fast8_t messageSlot )
{
    static_assert( MessageSlotPeriod % 20 == 0, "MessageSlotPeriod must be an exact multiple" );
    constexpr uint32_t TwentyMilliseconds = 20 / ExpectedFastTickRate;

    static_assert( MessageSlotPeriod % 100 == 0, "MessageSlotPeriod must be an exact multiple" );
    constexpr uint32_t OneHundredMilliseconds = 100 / ExpectedFastTickRate;

    static_assert( MessageSlotPeriod % 1000 == 0, "MessageSlotPeriod must be an exact multiple" );
    static_assert( MessageSlotPeriod >= 1000, "MessageSlotPeriod must be long enough to trigger the widest spaced task" );
    constexpr uint32_t OneSecond = 1000 / ExpectedFastTickRate;

    // Send the Safe Signals on every 2nd Tick, for a 20ms rate
    if ( ( messageSlot % TwentyMilliseconds ) == 0 )
    {
        SendSafeSignals();
    }

    // Send the 100ms messages one slot (10ms) apart
    // Note: we send these lower rate messages on odd ticks so that we're not sending on the same tick as the high-rate SafeSignals.
    if ( ( messageSlot % OneHundredMilliseconds ) == 1 )
    {
        SendChargingPermission();
    }
    if ( ( messageSlot % OneHundredMilliseconds ) == 3 )
    {
        SendChargingValues();
    }
    if ( ( messageSlot % OneHundredMilliseconds ) == 5 )
    {
        // If we exist, but not the Model of Charge Controllers we are expecting to be talking to,
        // then we send all the other PGs except this one, as we don't have anything to tell them about LED control.
        // This makes it consistent in the case where there is no Model, or when there is an empty Model.
        if ( InTechCCLModelManager::Exists() )
        {
            // Send all in a burst so that if there are multiple inlets the LEDs remain synchronised:
            for ( const auto& chargeController : ChargeControllers() )
            {
                SendLEDControl( chargeController );
            }
        }
    }

    // Send Limit Settings "at least once", which every 1s achieves even in an environment where the CCL resets
    if ( ( messageSlot % OneSecond ) == 7 )
    {
        SendLimitSettings();
    }
    if ( ( messageSlot % OneSecond ) == 9 )
    {
        // If we exist, but not the Model of Charge Controllers we are expecting to be talking to,
        // then we send all the other PGs not this one, as we don't have anything to tell them about controller ID.
        // This makes it consistent in the case where there is no Model, or when there is an empty Model.
        if ( InTechCCLModelManager::Exists() )
        {
            // PENDING: Send all in a burst for now, may be we can reduce the frequency of sending.
            for ( const auto& chargeController : ChargeControllers() )
            {
                SendEVCCIDIfFitted( chargeController );
            }
        }
    }
}

void InTechCCLManager::SendSafeSignals()
{
    // Part of safety message validation
    // The sequence counter is a 4 bit counter and will be individually increased for every messages.
    // If "F" is reached it continues with "0". If this sequence counter is not increased a stuck at can be detected.
    static WrapCounter<CounterShort> sequenceCounter( CounterShort::Maximum, CounterShort::Minimum );

    // The signal represents the state of VCU controlled HVSW1
    // PENDING: Right now the plan is for the CCL to control the HV switches.
    // For now, we don't need to send it.
    const SwitchStateFeedback hvSwitch1State = SwitchStateFeedback::SignalNotAvailable;

    // The signal represents the state of VCU controlled HVSW2
    // Only necessary if PAR_HVSWSink == VCU_CAN
    // PENDING: Right now the plan is for the CCL to control the HV switches.
    // For now, we don't need to send it.
    const SwitchStateFeedback hvSwitch2State = SwitchStateFeedback::SignalNotAvailable;

    // Optional safety signal if CCL does not measure the vehicle voltage the VCU can provide the measured voltage via this signal
    // Only necessary if PAR_VehicleVoltageSource == VCU_CAN
    // PENDING: Right now the plan is to do this with a third party monitor on VCU_CAN to start, and CHARGING_CAN eventually.
    // Even so, if we can send it, we will, there is no harm in sending it even if the CCL will ignore it.
    Voltage vehicleVoltage = Voltage::SignalNotAvailable;
    if ( ElectricalSystemDirector::Exists() )
    {
        (void)Convert::TypeTo<Voltage>( ElectricalSystemDirector::Instance().DCLinkVoltage(), vehicleVoltage, false );
    }

    // Optional safety signal if CCL does not measure the inlet voltage the VCU can provide the measured voltage via this signal
    // Only necessary if PAR_InletVoltageSource == VCU_CAN
    // PENDING: Right now the plan is to do this with a third party monitor on VCU_CAN to start, and CHARGING_CAN eventually.
    // We don't currently have an inlet voltage measurement available, so we can't send it and will require the CCL to handle
    // this another way.
    const Voltage inletVoltage = Voltage::SignalNotAvailable;

    // Safety signal:(if PAR_FuncEmergencyDisconnect == TRUE) Send cyclic from VCU to the CCL if no FALSE is received, the CCL switches to safe state
    // That is, either sending true, or failing to send at the required rate, will cause the emergency disconnect.
    // PENDING: Q13: When do we set this to true?
    // From Marilyn: "I'm not sure yet. May be vessel moved (by a certain distance) detected while charging"
    const bool emergencySeparation = _overrides.EmergencyStop.value_or( false );

    // Pre-populate with dummy CRC, then update it from the full message afterwards
    VCU_SafeSignals message
    {
        InTech::CRC::Seed,
        sequenceCounter.Value(),
        hvSwitch1State,
        hvSwitch2State,
        vehicleVoltage,
        inletVoltage,
        emergencySeparation
    };

    // CRC for safety message (only necessary if safety is required) <- their words, not mine
    // The CCL checks CRC of received messages if
    // PAR_FuncEmergencyDisconnect == TRUE or
    // PAR_HVSWSink == VCU_CAN
    // Note : Currently CRC Check is disabled for received messages
    message.VCU_CRC = InTech::CRC::HashExcludingFirstByte( message ).value_or( InTech::CRC::Seed );

    // Send without any Rate Limiting, the rate is fixed at 20ms
    if ( SendIfWeHaveTheMux( message ) )
    {
        // PENDING: Check if the CCL minds a jump (potentially backwards) in the sequence counter.
        // If it does, we may need to synchronise it with our Peer.
        sequenceCounter.Increment();
    }
}

void InTechCCLManager::SendChargingPermission()
{
    // Permission to close the inlet lock.
    // From Marilyn: "Detect plug connected, vessel 'not moving' (GPS??), jet thrust limit applied for shore charging mode"
    const bool lockPermission = LockPermissionIsGranted();

    // Permission to open the Lock For AC Charging.
    // The charging cable is removable so the closed lock is a kind of thief protection.
    // Can be set permanently to TRUE, CCL decides when to close the unlock
    // False is only needed for thief protection for AC cable
    // PENDING: Q5: Do we want to use the unlock permission flag? We can hard-code to true and let the CCL decide,
    // but perhaps if charging overnight we may want to keep it locked?
    const bool unlockPermission = _overrides.UnlockPermission.value_or( true );

    // To communicate, that the HV-System of the vehicle is started up and measured voltage of HV-Grid is valid.
    // If this goes false during charging, the result is an emergency stop (but not an immediate contactor opening).
    //
    // Note this implementation effectively excludes Electrical System Managers that do not implement IsReadyForShoreCharging
    // from being able to integrate with InTech Charge Controllers.
    // At this point only the Danfoss Parallel and Series Managers with the proper Binding are able to provide this,
    // Danfoss Electric Machine Only and XCP are not yet capable.
    //
    // We are not yet ready if a Genset is running: It's up to the Electrical System Manager to interlock the gensets while the plug is locked.
    //
    // No Override: we instead use Commands to force Danfoss to actually *be* ready
    const bool hvReady = ElectricalSystemDirector::Exists() &&
                         ElectricalSystemDirector::Instance().IsReadyForShoreCharging();

    // Permission to connect EV/ EVSE HV-Systems by closing HV-Switches.
    // Can be set to TRUE if EV is ready to be charged.
    // CCL decides on internal state if switches can be closed.
    // If this goes false during charging, the result is a normal stop.
    //
    // We grant and revoke this permission based on the skipper-controlled "lock and charge permission", in addition to
    // whether the Electrical System is allowing Shore Charging. This includes having the Insulation Monitor disabled, as well
    // as not having any faults from the Electrical System's scope that should prevent shore charging.
    // The Electrical System should automatically disable the Insulation Monitor when the HVSwitch is Ready To Close,
    // which should be triggered when hvReady is true immediately above.
    // Note: we can override our own ChargePermission state, but we do need the Electrical System to actually allow charging!
    const bool allowShoreCharging = ElectricalSystemDirector::Exists() &&
                                    ElectricalSystemDirector::Instance().AllowShoreCharging();

    const bool chargePermission = allowShoreCharging && ChargePermissionIsGranted();

    RestartSignal restart = ( _state == State::RestartCharging ) ? RestartSignal::True : RestartSignal::False;
    bool pause = false;
    if ( const auto& overriddenSignal = _overrides.PauseRestartAbortSignal;
         overriddenSignal.has_value() )
    {
        // Pause:Off, Restart:On, Abort:Error, NOP: Not Fitted
        switch ( overriddenSignal.value() )
        {
            case HJTypes::Discrete::Off:
                pause = true;
                break;
            case HJTypes::Discrete::On:
                restart = RestartSignal::True;
                break;
            case HJTypes::Discrete::Error:
                restart = RestartSignal::Abort;
                break;
            case HJTypes::Discrete::NotFitted:
            default:
                break;
        }
    }

    const bool renegotiate = _overrides.RenegotiateSignal.value_or( false );

    VCU_ChargingPermission message
    {
        lockPermission,
        unlockPermission,
        hvReady,
        chargePermission,
        restart,
        pause,
        renegotiate,
        SleepRequest::SignalNotAvailable,
        SilentRequest::SignalNotAvailable,
        // We don't use the Fake Disconnect functionality. If this changes,
        // consider adding handling for CCL Error Number: EVSE BAB Not Successful
        FakeDisconnectDemand::SignalNotAvailable
    };

    // Send without any Rate Limiting, the rate is fixed at 100ms
    SendIfWeHaveTheMux( message );
}

void InTechCCLManager::SendChargingValues()
{
    // How do we determine the target Current + Voltage?
    // For Aria, the DC "chopper" wants to control the current. All it really wants is a nominal voltage and a power supply
    // it can pull current from. So, to avoid both the charger and the chopper from both attempting to control the current at
    // at the same time, we give the charger a nominal voltage target and limit.
    // Then, we give the charger the current limit, according to Danfoss, as the target current.
    // This pretty much amounts to telling the charger "give me everything I can take, at a fixed voltage".
    // If the charger tries to push more current than the chopper wants to take, it won't be able to without exceeding the voltage
    // limit. We only supply the charge current to the charger so that it can roughly keep up with what the chopper wants to take.

    const CurrentBipolar targetCurrent = ConvertTo<CurrentBipolar>( ChargeCurrentDemand() );

    // Target Voltage requested by EV
    const Voltage targetVoltage = ConvertTo<Voltage> ( InletVoltageDemand() );

    // State of charge of the EV's battery.
    // State of charge is displayed at the SECC to inform the customer.
    // This is not optional, charging won't proceed through the Parameters stage without this, even if the SECC doesn't have a display.
    const StateOfCharge soc = EnergyStorageSystemDirector::Exists() ? ConvertTo<StateOfCharge>( EnergyStorageSystemDirector::Instance().StateOfCharge() )
        : StateOfCharge::SignalNotAvailable;

    // PENDING: Q3: For each VCU Error, how do we detect it?
    // Indicates the EV internal status and errors mandatory for the EVSE
    const VCUErrorNumber error = VCUErrorNumber::NoError;

    // PENDING: Q4: What is the impact of sending the amount of battery energy requested to the EVSE, given that it's optional?
    // Optional Element: Amount of energy the EV requests from the EVSE
    const BatteryEnergyBipolar energyRequest = BatteryEnergyBipolar::SignalNotAvailable;

    VCU_ChargingValues message
    {
        targetCurrent,
        targetVoltage,
        soc,
        error,
        energyRequest
    };

    // Send without any Rate Limiting, the rate is fixed at 100ms
    SendIfWeHaveTheMux( message );
}

void InTechCCLManager::SendLEDControl( const InTech::ChargeController& chargeController )
{
    // Send to the SourceAddress of the Charge Controller, based on its own status.
    // This means each Inlet LED will be lit appropriately for the actual Inlet.
    const auto [red, green, blue] = ( _overrides.InletLEDTestPattern.has_value() ) ?
                                      InletLED::TestPattern( _overrides.InletLEDTestPattern.value() ) :
                                      InletLED::FromShoreChargeState( ChargeStateFromChargeController( chargeController ) );
    VCU_LEDControl message
    {
        Convert::FloatTo<LEDBrightness>( red, true, Zero<LEDBrightness> ),
        Convert::FloatTo<LEDBrightness>( green, true, Zero<LEDBrightness> ),
        Convert::FloatTo<LEDBrightness>( blue, true, Zero<LEDBrightness> ),
        // The fourth channel is high when permission is granted, as the button will revoke permission even if charging hasn't started.
        // We don't use `ChargePermissionIsGranted()` here because the Stop button won't do anything if it's due to an override.
        HasLockAndChargePermission() ? LEDBrightness::Maximum : LEDBrightness::Minimum
    };

    // Send without any Rate Limiting, the rate is fixed
    SendIfWeHaveTheMux( message, chargeController.Address() );
}

void InTechCCLManager::SendEVCCIDIfFitted( const InTech::ChargeController& chargeController )
{

    if ( const auto& evccid = chargeController.ElectricVesselCommunicationControllerID();
         evccid.has_value() )
    {
        VCU_EVCCID message
        {
            evccid.value()
        };
        SendIfWeHaveTheMux( message, chargeController.Address() );
    }
}

void InTechCCLManager::SendLimitSettings()
{
    // Maximum Current, Power, and Voltage are design-time maximums, not dynamic.
    // These are set via Parameters (unless overridden).
    // These Limits are the limits of the High Voltage DC internal to the vessel.

    // Maximum current supported by the EV
    const CurrentHigh dcMaximumCurrentLimit = ConvertOptionalTo<CurrentHigh>( _overrides.CurrentLimit ).value_or(
        ConvertTo<CurrentHigh>( ESIUControlInterfaceParameters::ShoreChargingCurrentLimit() ) );

    // Optional Element: Maximum power supported by the EV
    // "If MaxVoltage * MaxCurrent is not supported by vehicle the SECC will regulate voltage and current in accordance.
    // Alternative you reduce your current demand."
    const PowerHigh dcMaximumPowerLimit = ConvertOptionalTo<PowerHigh>( _overrides.PowerLimit ).value_or(
        ConvertTo<PowerHigh>( ESIUControlInterfaceParameters::ShoreChargingPowerLimit() ) );

    // Maximum voltage supported by the EV
    const Voltage dcMaximumVoltageLimit = ConvertOptionalTo<Voltage>( _overrides.VoltageLimit ).value_or(
        ConvertTo<Voltage>( ESIUControlInterfaceParameters::ShoreChargingVoltageLimit() ) );

    // Optional Element: Maximum energy capacity supported by the EV
    // PENDING: What is the effect of choosing to supply or not the maximum battery energy capacity?
    // "As far as I know for scheduled charging this parameter will have an influence on the received schedules.
    // But this depends on the SECC (as far as I know none of our customer sends this signal)"
    const BatteryEnergy energyCapacity = BatteryEnergy::SignalNotAvailable;

    VCU_LimitsSettings message
    {
        dcMaximumCurrentLimit,
        dcMaximumPowerLimit,
        dcMaximumVoltageLimit,
        energyCapacity
    };

    // Send without any Rate Limiting, the rate is fixed at 1s
    SendIfWeHaveTheMux( message );
}

// All usage is in this .cpp file, so we can keep these templates here rather than them needing to be in the .h
bool InTechCCLManager::SendIfWeHaveTheMux( HamJet::Protocols::BaseProtocol::IParameterGroup& message )
{
    if ( EthernetMuxManager::HasMux() )
    {
        return NetworkService::SendFrom( &message, _sourceAddress, _networkReference );
    }
    return false;
}

bool InTechCCLManager::SendIfWeHaveTheMux( HamJet::Protocols::BaseProtocol::IParameterGroup& message,
                                           HamJet::Protocols::ISO11783Protocol::Address destinationAddress )
{
    if ( EthernetMuxManager::HasMux() )
    {
        return NetworkService::SendFrom( &message, _sourceAddress, _networkReference, destinationAddress );
    }
    return false;
}

void InTechCCLManager::UpdateInletStatus()
{
    // Take the sum total of all Flags from all Charge Controllers (empty Model, empty flags)
    InletStatusFlags result{};
    for ( const auto& chargeController : ChargeControllers() )
    {
        result.Add( InletStatusFromChargeController( chargeController ) );
    }
    _inletStatus = result;
}

void InTechCCLManager::UpdateDiagnostics()
{
    _totalChargePowerDiagnostic.Update( TotalChargePower(), IsInRange );
    _inletVoltageDemandDiagnostic.Update( InletVoltageDemand(), IsInRange );
    _chargeCurrentDemandDiagnostic.Update( ChargeCurrentDemand(), IsInRange);
}

void InTechCCLManager::UpdateVoltageTarget()
{
    const auto dcLinkVoltage = ElectricalSystemDirector::Exists() ? ElectricalSystemDirector::Instance().DCLinkVoltage() : HJTypes::VoltageVeryHigh::NotFitted;

    if ( const auto chargeControllers = ChargeControllers();
         !IsInRange( dcLinkVoltage ) ||
         std::any_of( chargeControllers.begin(), chargeControllers.end(), HVSwitchIsClosed ) )
    {
        // If we don't know the DC-Link Voltage, there's nothing much we can do, however charging would still be possible if the nominal Voltage Target happens to be within 20V of the DC-Link.
        // If not, the CCL will simply time out, so there's no real harm in trying.
        // If the contactor(s) have closed, the charger is now driving the DC-Link voltage and we need to let it increase to the target for charging.
        // In either case, we will now tell the charger to go to the nominal charge voltage.
        // To be nice to the Vessel-side equipment, we apply a slew rate limit here, which would usually have a starting point of the DC-Link Voltage.
        const auto voltsPerSecond = ESIUControlInterfaceParameters::ShoreChargingVoltageSlewRateLimit();
        // Need to wrap this in an HJType to support DivideTo.
        constexpr auto ticksPerSecond = HJTypes::ValidatedUInt8::FromConstant( 1000 / ExpectedSlowTickRate );

        // Note: ticksPerSecond cannot be OOR, but if voltsPerSecond is OOR (Error/NotFitted/None) then the fallback to NotFitted, along with the IsInRange check below,
        // means these values are treated as no slew limit (instant slew).
        const auto slewPerTick = Convert::DivideTo<HJTypes::VoltageVeryHigh>( voltsPerSecond, ticksPerSecond ).value_or( HJTypes::VoltageVeryHigh::NotFitted );

        if ( const auto chargingVoltage = ESIUControlInterfaceParameters::ShoreChargingVoltageTarget();
             IsInRange( _voltageTarget.Value() ) &&
             IsInRange( chargingVoltage ) &&
             IsInRange( slewPerTick ) )
        {
            _voltageTarget.Update( chargingVoltage, slewPerTick );
        }
        else
        {
            // SlewRateLimiter doesn't check for InRange, so we must protect it here.
            // If _voltageTarget itself were OOR (such as on initialisation), it would start its slew down from the numerical value of the OOR initialiser (6.5kV+).
            // If chargingVoltage were OOR it would try to slew all the way up to the numerical value of the OOR Parameter (6.5kV+).
            // If slewPerTick were OOR it would apply no slew (as desired), but only by convention and numerical chance.
            _voltageTarget.Update( chargingVoltage );
        }
    }
    else
    {
        // We tell the charger to follow the DC-Link, so that the contactors can close once a <20V difference is reached.
        // The DC-Link Voltage here is guaranteed In Range.
        // No slew here, let the charger try and keep up as quickly as it can.
        // The DC-Link and other Vessel side equipment is not exposed to this voltage yet.
        _voltageTarget.Update( dcLinkVoltage );
    }
}

void InTechCCLManager::UpdateCurrentLimit()
{
    auto currentLimit = ( ElectricalSystemDirector::Exists() ) ? ElectricalSystemDirector::Instance().ShoreChargingCurrentLimit()
                                                               : HJTypes::CurrentBipolarUltraHigh::Error;

    // We need to keep what we send as a target below the limit we have told the CCL. The CCL doesn't do this for us.
    // Note that this is done before the Overrides are taken into account: Overrides can still do whatever they like.
    if ( const auto currentLimitParameter = ESIUControlInterfaceParameters::ShoreChargingCurrentLimit();
         IsInRange( currentLimitParameter ) )
    {
        if ( IsInRange( currentLimit ) )
        {
            // Dynamic current target, provided by the Electrical System
            currentLimit = HamJet::RTE::Math::Min( currentLimit, currentLimitParameter );
        }
        else
        {
            // Fixed current target
            currentLimit = currentLimitParameter;
        }

        // If the High Voltage Contactors are Underconnected, we need to apply an additional limit.
        // If this Parameter is NotFitted, we disable this behaviour completely (including the Error detection).
        if ( const auto underconnectedMaximumCurrentPercentage = ESIUControlInterfaceParameters::ShoreChargingMaximumUnderconnectedCurrent();
             IsInRange( underconnectedMaximumCurrentPercentage ) )
        {
            // PENDING: To apply this on a per-CCL basis, we would need to refactor this logic.
            // Checking the Charge Controller directly here rather than using _contactorsAreUnderconnected as we don't want any delay on control.
            const auto chargeControllers = ChargeControllers();
            if ( std::any_of( chargeControllers.begin(), chargeControllers.end(), HVSwitchesAreUnderconnected ) )
            {
                // The usage of ScaleTo here assumes a full-range, unipolar, percentage based type:
                using ParameterT = decltype( underconnectedMaximumCurrentPercentage );
                static_assert( ParameterT::NominalMinimum == Zero<ParameterT> );
                static_assert( ParameterT::NominalMaximum == ParameterT::FromConstant( 100 ) );

                const auto underconnectedCurrentLimit = Convert::ScaleTo( underconnectedMaximumCurrentPercentage,
                                                                            Zero<HJTypes::CurrentBipolarUltraHigh>,
                                                                            currentLimitParameter );
                currentLimit = HamJet::RTE::Math::Min( currentLimit, underconnectedCurrentLimit );
            }
        }
    }

    if ( !IsInRange( currentLimit ) )
    {
        // An OOR Current Limit can be handled here, the following branches no longer need to consider this edge case
        _currentLimit.Update( currentLimit );
    }
    else if ( const auto chargeControllers = ChargeControllers();
              std::any_of( chargeControllers.begin(), chargeControllers.end(), HVSwitchIsClosed ) )
    {
        // We are currently charging, so we apply a slew rate limit (if configured) to any increases from here on out to increase stability.
        // This is a one-way slew: we still immediately respond to reduction in the limit, or going from/to OOR.
        const auto ampsPerSecond = ESIUControlInterfaceParameters::ShoreChargingCurrentSlewRateLimit();
        // Need to wrap this in an HJType to support DivideTo.
        constexpr auto ticksPerSecond = HJTypes::ValidatedUInt8::FromConstant( 1000 / ExpectedSlowTickRate );

        // Note: ticksPerSecond cannot be OOR, but if ampsPerSecond is OOR (Error/NotFitted/None) then the fallback to NotFitted, along with the IsInRange check below,
        // means these values are treated as no slew limit (instant slew).
        const auto slewPerTick = Convert::DivideTo<HJTypes::CurrentBipolarUltraHigh>( ampsPerSecond, ticksPerSecond ).value_or( HJTypes::CurrentBipolarUltraHigh::NotFitted );

        if ( !IsInRange( _currentLimit.Value() ) ||
             !IsInRange( slewPerTick ) ||
             ( currentLimit < _currentLimit.Value() ) )
        {
            _currentLimit.Update( currentLimit );
        }
        else
        {
            _currentLimit.Update( currentLimit, slewPerTick );
        }
    }
    else
    {
        // Not yet charging: the charge controller will actually be ignoring our value, but we still need to seed the slew rate limiter here.
        // If we are configured with an initial current, that will be the starting point for our ramp.
        // Otherwise, we fall back to the normal current limit, which results in no ramp on beginning charging.
        const auto initialCurrent = Utilities::InRangeValueOrFallback( ESIUControlInterfaceParameters::ShoreChargingInitialCurrent(), currentLimit );
        // Do not allow the initial current to exceed the current limit
        _currentLimit.Update( Minimum( currentLimit, initialCurrent ) );
    }
}

void InTechCCLManager::DetectUnderconnectedContactors()
{
    // If this Parameter is NotFitted, we disable this behaviour completely (including the Error detection).
    // PENDING: To apply this on a per-CCL basis, we would need to refactor this logic.
    const auto chargeControllers = ChargeControllers();
    if ( IsInRange( ESIUControlInterfaceParameters::ShoreChargingMaximumUnderconnectedCurrent() ) &&
         std::any_of( chargeControllers.begin(), chargeControllers.end(), HVSwitchesAreUnderconnected ) )
    {
        if ( !_contactorsAreUnderconnected )
        {
            _contactorsUnderconnectedMaskTimer.StartIfNotAlreadyRunning( _ContactorsUnderconnectedMaskTime );

            if ( _contactorsUnderconnectedMaskTimer.IsExpired() )
            {
                _contactorsUnderconnectedMaskTimer.Stop();
                _contactorsAreUnderconnected = true;
            }
        }
    }
    else
    {
        _contactorsUnderconnectedMaskTimer.Stop();
        _contactorsAreUnderconnected = false;
    }
}

ShoreChargingChargeState InTechCCLManager::ChargeStateFromChargeController( const InTech::ChargeController& chargeController ) const
{
    if ( NoComms( chargeController ) )
    {
        // This will deliberately trigger a Dysfunctional Source: This means consumers can use FirstFunctionalValue and it will
        // choose the best value it can, treating equivalently both the single ESIU<->CCL comms loss and single ESIU<->AVX comms loss cases.
        return ShoreChargingChargeState::Error;
    }
    else if ( PlugFault( chargeController ) ||
              LockFault( chargeController ) ||
              InErrorState( chargeController ) ||
              InSafeState( chargeController ) )
    {
        return ShoreChargingChargeState::ChargingFault;
    }
    // Check ChargingStopped and ChargingCompleted before HasLockAndChargePermission,
    // as we could be in a state where we have stopped charging
    // but still have permission as another system is still charging.
    else if ( _state == State::ChargingStopped )
    {
        if ( PlugConnectedAndLocked( chargeController ) )
        {
            return ShoreChargingChargeState::LockedAndStopCharging;
        }
        else if ( PlugConnected( chargeController ) )
        {
            return ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped;
        }
        else
        {
            return ShoreChargingChargeState::IdlePostCharge;
        }
    }
    else if ( _state == State::ChargingCompleted )
    {
        if ( PlugConnectedAndLocked( chargeController ) )
        {
            return ShoreChargingChargeState::LockedAndChargingComplete;
        }
        else if ( PlugConnected( chargeController ) )
        {
            return ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete;
        }
        else
        {
            return ShoreChargingChargeState::IdlePostCharge;
        }
    }
    else if ( HasLockAndChargePermission() )
    {
        if ( PlugNotConnected( chargeController ) )
        {
            return ShoreChargingChargeState::SignalToConnectPlug;
        }
        else if ( PlugConnectedAndLocked( chargeController ) )
        {
            return Charging( chargeController ) ? ShoreChargingChargeState::LockedAndCharging : ShoreChargingChargeState::LockedAndStartCharging;
        }
        else
        {
            return ShoreChargingChargeState::ConnectedWithPermissionToCharge;
        }
    }
    else if ( _state == State::AwaitingPermission )
    {
        if ( PlugConnectedAndLocked( chargeController ) )
        {
            return ShoreChargingChargeState::LockedAndStopCharging;
        }
        else if ( PlugConnected( chargeController ) )
        {
            return ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge;
        }
        else
        {
            return ShoreChargingChargeState::IdlePreCharge;
        }
    }
    else
    {
        // Unhandled state:
        _DEBUG_ASSERT_( false );
        return ShoreChargingChargeState::IdlePreCharge;
    }
}

bool InTechCCLManager::HandleResetRequest( const ResetRequest& request )
{
    switch ( request.Component )
    {
        case HJTypes::ElectricalSystemComponent::ElectricalSystem:
        case HJTypes::ElectricalSystemComponent::ShoreChargingSystem:
        case HJTypes::ElectricalSystemComponent::ShoreChargingInlet:
            // This implementation is tightly coupled to the Electrical System already.
            // Its Scope is our Scope, there's no current need to add any extra Node Record Configuration.
            if ( ( request.Scope == ElectricalSystemDirector::Scope() ) &&
                   ResetIsAvailable() )
            {
                // We can't actually do per-Inlet resets, so we'll just reset the entire System.
                // Any Charge Controllers that are unable to Reset simply won't.
                // PENDING: If/when we do support per-Inlet resets, check the Instance too.
                _resetQuietTimer.Start( _ResetQuietTime );
                InTechCCLModelManager::HandleCCLResetStarted();

                // If we have stopped charging (due to a fault, reaching desired SOC, or otherwise) we also need to reset our own internal state.
                if ( _state == State::ChargingCompleted ||
                     _state == State::ChargingStopped )
                {
                    _state = State::AwaitingPermission;
                    // There's not really any need to reset _lastPermission: when we're in AwaitingPermission _lastPermission is never used for anything,
                    // and to go from AwaitingPermission to PermissionToCharge requires us seeing permission from outside.
                    // But at the same time it shouldn't hurt either, and keeps the state internally consistent:
                    _lastPermission = false;
                }
                return true;
            }
            break;
        default:
            // Not supported
            _DEBUG_ASSERT_INFO_( false, "Attempted to Reset an unsupported component" );
            break;
    }
    return false;
}

bool InTechCCLManager::ResetIsAvailable() const
{
    // http://hamctl/trac/ticket/10634: Don't reset where it would result in an E-Stop for the charger
    return !EVSEIsActive();
}

bool InTechCCLManager::ResetIsRequired() const
{
    if ( !ResetIsAvailable() )
    {
        return false;
    }

    const auto& chargeControllers = ChargeControllers();
    return std::any_of( chargeControllers.begin(), chargeControllers.end(), HasFaultRequiringReset );
}

const HamJet::RTE::Diagnostics::LevelDiagnostic& InTechCCLManager::TotalChargePowerDiagnostic() const
{
    return _totalChargePowerDiagnostic;
}

const HamJet::RTE::Diagnostics::LevelDiagnostic& InTechCCLManager::InletVoltageDemandDiagnostic() const
{
    return _inletVoltageDemandDiagnostic;
}

const HamJet::RTE::Diagnostics::LevelDiagnostic& InTechCCLManager::ChargeCurrentDemandDiagnostic() const
{
    return _chargeCurrentDemandDiagnostic;
}

bool InTechCCLManager::ChargingIsInProgress() const
{
    const auto& chargeControllers = ChargeControllers();
    return std::any_of( chargeControllers.begin(), chargeControllers.end(), Charging );
}

bool InTechCCLManager::EVSEIsActive() const
{
    const auto& chargeControllers = ChargeControllers();
    return std::any_of( chargeControllers.begin(), chargeControllers.end(), ::EVSEIsActive );
}

bool InTechCCLManager::AnyChargeControllerIsRequestingShutdown() const
{
    const auto& chargeControllers = ChargeControllers();
    return std::any_of( chargeControllers.begin(), chargeControllers.end(),
                        []( const InTech::ChargeController& controller )
                        {
                            if ( !controller.Shutdown.IsFunctional() )
                            {
                                return false;
                            }
                            const auto& shutdown = controller.Shutdown.Value();
                            return ( shutdown.CCL_ShutdownRequest ||
                                     ( shutdown.CCL_ButtonState == ButtonState::Pressed ) );
                        } );

}

bool InTechCCLManager::HasLockAndChargePermission() const
{
    // This is definitely *not* _lastPermission, which is set in SetChargePermission:
    // that's just a variable to implement the rising edge trigger.
    // We need to use our own state here to account for the cases where we've completed/stopped charging
    // even while we still had permission, and are therefore ignoring the external permission until the next rising edge.
    return ( _state == State::PermissionToCharge ) ||
           ( _state == State::RestartCharging );
}

void InTechCCLManager::StopCharging()
{
    if ( HasLockAndChargePermission() )
    {
        _state = State::ChargingStopped;
    }
}

