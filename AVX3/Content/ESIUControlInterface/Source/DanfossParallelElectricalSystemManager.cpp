#include "AVX3Types/Types.h"

#include "HJDataUtilities/BitArithmetic.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Enum.h"
#include "HJTypes/Convert.h"
#include "HJTypes/Utilities.h"

#include "ErrorList.h"
#include "ElectricalSystemSubCode.h"
#include "DanfossECSModelManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "ESIUControlInterfaceModelManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "Utilities.h"

#include "DanfossParallelElectricalSystemManager.h"
#include "ElectricMachineManager.h"
#include "ChargeControllerDirector.h"
#include "EthernetMuxManager.h"
#include "HJTypes/Convert.h"
#include "ElectricalSystemDirector.h"

using namespace AVX3;
using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data::Utilities::Enum;

namespace AVX3SystemModel = HamJet::Models::SystemModels::AVX3;
using AVX3Types::ElectricalSystemErrorID;
using HJTypes::Discrete;

namespace
{
    // Returns nullopt on Out of Range, rather than 0.
    template<typename T>
    std::optional<uint32_t> TimeIntervalToMilliseconds( T value )
    {
        return IsInRange( value ) ? Convert::ToInteger<uint32_t>( value, 1000 ) :
                                    std::optional<uint32_t>{};
    }

    // Do we have sources fitted to allow us to determine mode availability from the ECS?
    bool ECSReportsElectricMachineModeAvailability( HJTypes::PropulsionLineLocation location )
    {
        const auto& model = DanfossECSModelManager::Instance().SystemModel();
        const auto* ppropulsionLine = model.FindElectricPropulsionLine( location );

        return ( ppropulsionLine != nullptr ) && ppropulsionLine->ModeAvailabilityFeedbackIsFitted();
    }

    // std::identity is available in C++20, for now borrow the name:
    const auto Identity = []( const auto& x ) { return x; };

    // The following lists list errors which would prevent the electric propulsion from operating.
    // We have to do this because when the battery is disconnected Danfoss don't report any modes as available
    // so we make a "best guess". In general we don't want to be any more restrictive than Danfoss is.
    // PENDING - IPA - Need to confirm with Danfoss  exactly what conditions prevent electric propulsion
    constexpr ElectricalSystemErrorID ElectricPropulsionPreventingErrorCodes[] =
    {
        ElectricalSystemErrorID::BatteryConverterCurrentHigh,
        ElectricalSystemErrorID::BatteryConverterEmergencyStop,
        ElectricalSystemErrorID::BatteryConverterIGBT,
        ElectricalSystemErrorID::BatteryConverterShortCircuit,
        ElectricalSystemErrorID::BatteryConverterSoftware,
        ElectricalSystemErrorID::BatteryConverterTemperatureHigh,
        ElectricalSystemErrorID::BatteryConverterVoltageHigh,
        ElectricalSystemErrorID::BatteryControlSystem,
        ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHigh,
        ElectricalSystemErrorID::BatteryInitialisation,
        ElectricalSystemErrorID::DCLinkVoltageLow,
        ElectricalSystemErrorID::DCLinkVoltageHigh,
    };

    constexpr ElectricalSystemErrorID LocationSpecificElectricPropulsionPreventingErrorCodes[] =
    {
        ElectricalSystemErrorID::LostElectricMachineOutput,
        ElectricalSystemErrorID::ACIsolatorsOpen,
        ElectricalSystemErrorID::PropulsionInverterCurrentHigh,
        ElectricalSystemErrorID::PropulsionInverterDCLinkVoltageLow,
        ElectricalSystemErrorID::PropulsionInverterEmergencyStop,
        ElectricalSystemErrorID::PropulsionInverterFrequency,
        ElectricalSystemErrorID::PropulsionInverterIGBT,
        ElectricalSystemErrorID::PropulsionInverterInitialisation,
        ElectricalSystemErrorID::PropulsionInverterShortCircuit,
        ElectricalSystemErrorID::PropulsionInverterSoftware,
        ElectricalSystemErrorID::PropulsionInverterSpeed,
        ElectricalSystemErrorID::PropulsionInverterTemperatureHigh,
        ElectricalSystemErrorID::PropulsionInverterVoltageHigh,
        ElectricalSystemErrorID::PropulsionInverterHardware,
        ElectricalSystemErrorID::PropulsionInverterTripped,
        ElectricalSystemErrorID::PropulsionInverterPhaseLoss,
        ElectricalSystemErrorID::ElectricMachineDEndTemperature,
        ElectricalSystemErrorID::ElectricMachineInitialisation,
        ElectricalSystemErrorID::ElectricMachineNEndTemperature,
        ElectricalSystemErrorID::ElectricMachineWindingTemperature,
        ElectricalSystemErrorID::ElectricMachineUWindingTemperature,
        ElectricalSystemErrorID::ElectricMachineVWindingTemperature,
        ElectricalSystemErrorID::ElectricMachineWWindingTemperature,
        ElectricalSystemErrorID::ElectricMachineDBearingTemperatureSensor,
        ElectricalSystemErrorID::ElectricMachineNBearingTemperatureSensor,
        ElectricalSystemErrorID::ElectricMachineUWindingTemperatureSensor,
        ElectricalSystemErrorID::ElectricMachineVWindingTemperatureSensor,
        ElectricalSystemErrorID::ElectricMachineWWindingTemperatureSensor,
    };
}

DanfossParallelElectricalSystemManager::DanfossParallelElectricalSystemManager() :
    DanfossElectricalSystemManager{},
    _enablePowerplant{ false },
    _moduleManualEnableRequestCount{ 0 },
    _moduleManualDisableRequestCount{ 0 },
    _enableDisableOverrideActive{ false },
    _requiresPowerplant{ false }
{
}

bool DanfossParallelElectricalSystemManager::IsReadyForShoreCharging() const
{
    return ( EnergyStorageSystemStatus() == HJTypes::Discrete::On );
}

void DanfossParallelElectricalSystemManager::TickInstance()
{
    // Ensure that the powerplant is in the correct state of enablement,
    // and that we are requesting control when appropriate.
    //
    // In the case we have redundant ESIUs connected to the same Electrical System, the ESIU without the Ethernet Mux will still
    // execute this code as normal, but will be blocked before writing to the Modbus.
    // When non Operational both ESIUs will attempt to relinquish the Mux, but one will be forced to keep it.
    // This ensures that the Powerplant can still be turned off (unless being commanded).
    // In exchange, the ESIU with the Mux must take into account the state of its peers, and occasionally act on their behalf.
    //
    if ( OperatingConditionManager::IsOperational() || MembershipManager::IsStopped() )
    {
        const bool powerplantIsRequired = PowerplantIsRequired() || EthernetMuxManager::AnyPeerRequiresPowerplant();

        // Automatically enable the powerplant when required if Auto-Connect Is Fitted
        const bool automaticEnablePowerplant = powerplantIsRequired && ESIUControlInterfaceParameters::BatteryAutoConnectIsFitted();

        // Note: optional values operator== is always false for an empty optional.
        // We use this here to avoid checking for .has_value() unnecessarily.
        const auto manualStartStop = CurrentStartStopOperation();
        // Manually enable the powerplant when triggered to (we can assume we only see supported StartStops here):
        const bool manualEnablePowerplant = ( manualStartStop == StartStopType::SwitchboardStart );

        // Keep the powerplant enabled for as long as it is needed.
        // This only makes a difference when auto-connect isn't fitted (otherwise it's always kept online),
        // and there is an auto-disconnect timeout fitted (otherwise it never turns off except for a manual stop).
        // We probably don't need to support this configuration, but it's only an extra line here,
        // and saves us needing extra Parameter validation.
        const bool keepPowerplantEnabled = ( DCLinkStatus() == HJTypes::OperationalStatus::Online ) && powerplantIsRequired;
        const bool enablePowerplant = automaticEnablePowerplant || manualEnablePowerplant || keepPowerplantEnabled;

        if ( MembershipManager::IsStopped() )
        {
            // Do not apply the AutoDisconnectTime delay when disabling when Stopped.
            // We have likely been enabled as the result of a Command, even if it has not been one that we have received.
            // For example, our Peer may have been Commanded to spin up the Electric Machine, in which case they will have told us.
            // This assumes that if we are Stopped then so is our Peer. If our Peer isn't Stopped, then it's possible we are
            // needing to enable on their behalf, which we should do even when Stopped. Ideally we would then actually apply the
            // Auto-disconnect time, however this is a major edge case, and they should have claimed the Mux off us anyway.
            // PENDING - This causes an ESIU that power up with the DC-Link already up to take it down immediately,
            //           which is quite different to what we do in Series Hybrid. Could consider applying the AutoDisconnectTime
            //           even when Stopped.
            _enablePowerplant.Update( enablePowerplant, 0 );
        }
        else if ( ( PowerPlantIsEnabled() == Discrete::Off ) ||
                  ( manualStartStop == StartStopType::Stop ) )
        {
            // If the Powerplant isn't enabled for any reason, or a Stop is requested AND nothing currently requires it,
            // stop requesting enable immediately. In the former case, this will synchronise to the disabled state,
            // so that the pulsing in SetRequiredPowerplantState() will not interfere with a
            // deliberate external disable (e.g. due to a fault, using a local panel, etc.) -  this way the operator needs to "try again" before
            // we will re-enable an externally disabled powerplant.
            // This was originally put in place to prevent http://hamctl/trac/ticket/9106 when the AutoDisconnectTime is NotFitted (or very long, you have to wait),
            // but that is now prevented by toggling the Enable Powerplant command.
            // In the latter case, this is how the manual Stop is actioned.
            _enablePowerplant.Update( enablePowerplant, 0 );
        }
        else
        {
            // Disable the powerplant if the disable timer has expired and nothing needs the powerplant (including our Peers)
            const auto disableDelay = TimeIntervalToMilliseconds( ESIUControlInterfaceParameters::BatteryAutoDisconnectTime() );
            _enablePowerplant.Update( enablePowerplant, disableDelay );
        }

        if ( MembershipManager::IsStopped() && _enableDisableOverrideActive )
        {
            // Leave the Powerplant Enable/Disable flags alone: keep whatever was done by the override
        }
        else if ( _enablePowerplant.Value() && ParametersAreSet() )
        {
            if ( ( GetStartStopOperationStatus() == StartStopOperationStatus::Pending ) &&
                 ( CurrentStartStopOperation().value() == StartStopType::SwitchboardStart ) )
            {
                BeganStartStopCommand();
            }
            SetRequiredPowerplantState( true );
        }
        else
        {
            if ( ( GetStartStopOperationStatus() == StartStopOperationStatus::Pending ) &&
                 ( CurrentStartStopOperation().value() == StartStopType::Stop ) )
            {
                BeganStartStopCommand();
            }
            // Calling DisablePowerplant when it's already disabled is OK
            SetRequiredPowerplantState( false );
        }
    }
    else
    {
        // Not operational and not in Stopped - either we have faults or aren't bound into a system.
        // Ensure the powerplant is disabled and we're not requesting control
        SetRequiredPowerplantState( false );
    }

    if ( _powerplantFollowUpTimer.IsExpired() )
    {
        // Timed out!
        // If this was a start/stop operation, call the concluded handler which will cancel it.
        // We'll take care of resetting the enable/disable request next Tick
        // If this was an automatic enable/disable request, we'll keep on trying so long as the powerplant is required,
        // although we expect that whatever requires the powerplant (i.e. engaging an electric machine) will give up at some point
        // and stop requiring it.
        if ( CurrentStartStopOperation().has_value() )
        {
            EndedStartStopCommand( false );
        }
        // Don't stop the timer - we use the fact it has expired to signal a mode control fault.
        // It will be restarted next time an enable/disable request is made,
    }

        _enableDisablePulse.Tick();
    }

HJTypes::OperationalStatus DanfossParallelElectricalSystemManager::DCLinkStatus() const
{
    // We assume the DCLink is up if any Battery String Group is Online.
    // Unlike a Series Hybrid, we can't bring up the DC-Link without Batteries.
    return HJTypes::Convert::ToOperationalStatus( EnergyStorageSystemStatus() );
}

Discrete DanfossParallelElectricalSystemManager::SwitchboardAvailability() const
{
    // PENDING: First cut: The Switchboard is assumed to be available if we can see the ECS is running
    // (i.e. the Electrical System is not powered down)
    return ElectricalSystemDirector::ExternalCommunicationsLost() ? Discrete::Off : Discrete::On;
}

HJTypes::ElectricMachineModeFlags DanfossParallelElectricalSystemManager::AvailableElectricMachineModes( HJTypes::PropulsionLineLocation location )
{
    const auto* ppropulsionLine = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( location );
    const auto* pess = DanfossECSModelManager::Instance().SystemModel().EnergyStorageSystem();

    if ( ppropulsionLine == nullptr )
    {
        return {};
    }

    if ( ESIUControlInterfaceParameters::BatteryAutoConnectIsFitted() )
    {
        // If we haven't yet enabled the powerplant (or we have but we're still
        // waiting for it to come online), the ECS may report
        // PTI/PTO/PTIboost as being unavailable. In the absence of a manual Start request,
        // for Auto Connection to work EHX enables the powerplant the first time a non Diesel-only mode is selected.
        // We need to mark modes as available otherwise we'll never get out of Diesel.
        // So we check conditions ourselves to see if there is any reason
        // why the modes shouldn't be available:
        //   * ECS is visible
        //   * No relevant errors
        //   * At least one battery string group's DC-DC Converter is in an OK state, i.e. not Tripped or otherwise in an error state.
        // Note that DC-DC converters can be tripped without any other error flag being set
        //   * At least one Propulsion-Line Inverter is in an OK state, i.e. not Tripped or otherwise in an error state.
        // Note that inverters converters can be tripped without any other error flag being set.
        //   * AC-Isolators closed (if fitted)
        //   * Remote Control not active (if fitted)
        if ( ElectricalSystemDirector::ExternalCommunicationsLost() ||
            PropulsionPreventingErrorIsPresent( location ) ||
            !pess->AnyBatteryStringGroupIsFaultFree() ||
            ppropulsionLine->HasFault() ||
            ppropulsionLine->IsInLocal() ||
            !ppropulsionLine->AnyACIsolatorClosedOrNotFitted() ||
            IsOffOrError( ppropulsionLine->RemoteControlIsActive() ) ||
            ElectricMachineManager::EnteredModeUnexpectedly( location, HJTypes::ElectricMachineMode::Off ) )
        {
            // The ECS is MIA, or we have detected an Error, inverter/converter fault, or the isolators are open - only Off is available
            // Note that this supersedes even Danfoss telling us what modes are available.
            return { HJTypes::ElectricMachineMode::Off };
        }
        else
        {
            // Allow some grace time after detecting the powerplant is ready before passing on the
            // flags from the ECS. This prevents a race condition where the flags used to determine
            // that the powerplant is ready have been updated but the allowed modes flags have not
            // which can lead to modes being incorrectly advertised as not available causing
            // D -> G/E/H transitions to fail
            // Allow 500 ms

            bool determineModeFromECS = false;
            if ( ECSReportsElectricMachineModeAvailability( location ) )
            {
                static bool electricalSystemWasReady = false;
                switch ( EnergyStorageSystemStatus() )
                {
                    case Discrete::On:
                    {
                        static uint32_t electricalSystemReadyTick = 0;
                        static constexpr uint32_t ElectricalSystemReadyGraceTicks = 500;
                        if ( !electricalSystemWasReady )
                        {
                            electricalSystemWasReady = true;
                            electricalSystemReadyTick = SystemTick::GetTickCount();
                        }
                        determineModeFromECS = ( ( SystemTick::GetTickCount() - electricalSystemReadyTick ) >= ElectricalSystemReadyGraceTicks );
                    }
                    break;
                    case Discrete::Off:
                        electricalSystemWasReady = false;
                        determineModeFromECS = false;
                        break;
                    case Discrete::NotFitted:
                    case Discrete::Error:
                    default:
                        // We can't detect whether the Electrical System Is Ready, just pass on the flags from the ECS directly
                        determineModeFromECS = true;
                        break;
                }
            }
            // else we have no way of determining mode availability from the ECS, so leave determineModeFromECS false

            return determineModeFromECS ? ppropulsionLine->AllowedElectricMachineModes() :
                ppropulsionLine->ControllableElectricMachineModes();
        }
    }
    else
    {
        // No Automatic Connect: Report the ECS values directly
        return ppropulsionLine->AllowedElectricMachineModes();
    }
    return {};
}

void DanfossParallelElectricalSystemManager::HandleElectricMachineModeOutputUpdated( HJTypes::PropulsionLineLocation location,
                                                                                     HJTypes::ElectricMachineMode currentMode )
{
    if ( !IsValid( location ) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    bool requiresPowerplant = ( currentMode == HJTypes::ElectricMachineMode::Power ||
                                currentMode == HJTypes::ElectricMachineMode::RPM ||
                                currentMode == HJTypes::ElectricMachineMode::Torque );
    _requiresPowerplant[location] = requiresPowerplant;
}

void DanfossParallelElectricalSystemManager::SetRequiredPowerplantState( bool enablePowerplant )
{
    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        return;
    }
    if ( _lastRequiredPowerplantState != enablePowerplant )
    {
        _lastRequiredPowerplantState = enablePowerplant;
        // Reset any active pulse, so we can start a new one if needed
        _enableDisablePulse.SetIndefinitely( false );

        // Start the follow up timer
        static constexpr auto DefaultCompletionWaitTime = HJTypes::TimeIntervalVeryHighShortFine::FromConstant( 40 );
        uint32_t timeout = Convert::ToInteger<uint32_t>( AVX3::Utilities::InRangeValueOrFallback( ESIUControlInterfaceParameters::ElectricalSystemModeCommandCompletionWaitTime(),
                                                                                                  DefaultCompletionWaitTime ),
                                                         1'000 );


        _powerplantFollowUpTimer.Start( timeout );
    }
    else
    {
        bool dcLinkIsEnergised = ( DCLinkStatus() == HJTypes::OperationalStatus::Online );
        if ( _powerplantFollowUpTimer.IsRunning() &&
             ( enablePowerplant == dcLinkIsEnergised ) )
        {
            _powerplantFollowUpTimer.Stop();
        }
    }

    static const uint16_t enableFlagValue = BIT_ID_VALUE( (uint16_t)DanfossECSTypes::ManualEnableFlagID::EnablePowerplant );
    static const uint16_t disableFlagValue = BIT_ID_VALUE( (uint16_t)DanfossECSTypes::ManualDisableFlagID::DisablePowerplant );

    static_assert( ( PulseInactiveTimeMs / ExpectedTickRate ) <= std::numeric_limits<PulseTimeTickCount>::max() );

    static_assert( std::is_same_v<HJTypes::TimeIntervalHighShortFine, decltype( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime() )>,
                   "Below assumes the type is TimeIntervalHighShortFine" );
    // TimeIntervalHighShortFine is in seconds, with a scale of 1:
    static_assert( HJTypes::TimeIntervalHighShortFine::Scale == 1 );
    static_assert( ( ( HJTypes::TimeIntervalHighShortFine::Maximum * 1000 ) / ExpectedTickRate ) <= std::numeric_limits<PulseTimeTickCount>::max());

    constexpr PulseTimeTickCount inativePulseTimeInTicks = ( PulseInactiveTimeMs / ExpectedTickRate );

    // The ECS responds to rising edges of the enable / disable bits, whichever changed to 1 last is the active one.
    // It mirrors the request acted on in ManualEnableStatus / ManualDisableStatus, so we treat that as an acknowledgement
    // of the command.
    // If the Mode Command Acknowledge Wait Time is fitted, we pulse the Enable/Disable request for a period of time
    // until we see the acknowledgement in ManualEnableStatus / ManualDisableStatus - otherwise we just set indefinitely.
    // Once we see the acknowledgement, we set the Enable/Disable request indefinitely.
    const auto acknowledgeWaitTime = ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime();
    bool requestAcknowledged = ( enablePowerplant ) ?
        psystemControl->ManualEnableStatus().Contains( DanfossECSTypes::ManualEnableFlagID::EnablePowerplant ) :
        psystemControl->ManualDisableStatus().Contains( DanfossECSTypes::ManualDisableFlagID::DisablePowerplant );

    if ( IsInRange( acknowledgeWaitTime ) && !requestAcknowledged )
    {
        const uint32_t pulseActiveTimeMs = Convert::ToInteger<uint32_t>( acknowledgeWaitTime, 1000 ) ;
        const PulseTimeTickCount activePulseTimeInTicks = ( pulseActiveTimeMs / ExpectedTickRate );
        _enableDisablePulse.SetRepeatingPulse( true, activePulseTimeInTicks, inativePulseTimeInTicks );
    }
    else
    {
        _enableDisablePulse.SetIndefinitely( true );
    }

    if ( enablePowerplant )
    {
        SetEnableDisableRequest( _enableDisablePulse.Value() == Discrete::On ? enableFlagValue : 0, 0 );
    }
    else
    {
        SetEnableDisableRequest( 0, _enableDisablePulse.Value() == Discrete::On ? disableFlagValue : 0 );
    }
}

void DanfossParallelElectricalSystemManager::HandleExitedOperational()
{
    // Just left operational - disable the powerplant.
    // Note that commands may override this, i.e., commanding the Electric Machine output will enable the powerplant.
    // The powerplant can be explicitly commanded also.
    _enablePowerplant.Update( false, 0 );
    _requiresPowerplant.SetAll( false );
}

void DanfossParallelElectricalSystemManager::HandleExitedStopped()
{
    // Disable the Powerplant (no effect if it's currently disabled)
    SetRequiredPowerplantState( false );
}

void DanfossParallelElectricalSystemManager::SetEnableDisableOverride( uint16_t enableRequest, uint16_t disableRequest )
{
    _enableDisableOverrideActive = true;
    // Stop any in progress follow up timer to avoid triggering errors, and reset the pulse
    // to prime it for when we resume normal service
    _powerplantFollowUpTimer.Stop();
    _enableDisablePulse.SetIndefinitely( false );
    SetEnableDisableRequest( enableRequest, disableRequest );
}

void DanfossParallelElectricalSystemManager::ClearEnableDisableOverride()
{
    _enableDisableOverrideActive = false;
}

void DanfossParallelElectricalSystemManager::SetEnableDisableRequest( uint16_t enableFlag, uint16_t disableFlag )
{
    if ( !EthernetMuxManager::HasMux() )
    {
        // Assume our Peer is going to action this, as we would for them
        return;
    }

    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        return;
    }

    bool wroteEnable = psystemControl->ModuleManualEnableRequest().WriteIfNeeded( enableFlag );
    bool wroteDisable = psystemControl->ModuleManualDisableRequest().WriteIfNeeded( disableFlag );

    if ( wroteEnable && ( enableFlag != 0 ) )
    {
        _moduleManualEnableRequestCount++;
    }
    if ( wroteDisable && ( disableFlag != 0 ) )
    {
        _moduleManualDisableRequestCount++;
    }
}

HJTypes::Discrete DanfossParallelElectricalSystemManager::PowerPlantIsEnabled()
{
    SystemControl* pSystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( pSystemControl == nullptr )
    {
        return HJTypes::Discrete::NotFitted;
    }

    return pSystemControl->ManualEnableStatus().Contains( DanfossECSTypes::ManualEnableFlagID::EnablePowerplant ) ?
                                                          HJTypes::Discrete::On : HJTypes::Discrete::Off;
}

bool DanfossParallelElectricalSystemManager::PowerplantIsRequired() const
{
    bool shoreChargingRequiresPowerplant = ChargeControllerDirector::Exists() &&
        ChargeControllerDirector::Instance().InletStatus().Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugConnected );
    return ( _requiresPowerplant.Any( Identity ) || shoreChargingRequiresPowerplant );
}


bool DanfossParallelElectricalSystemManager::PropulsionPreventingErrorIsPresent( HJTypes::PropulsionLineLocation location )
{
    auto* pelectricalSystemErrorController = static_cast<ESIUControlInterfaceModelManager&>( ESIUControlInterfaceModelManager::Instance() ).LocalElectricalSystemErrorController();

    // Default to true... i.e. count not having a SystemModel, or the Electrical System Error list
    // being dysfunctional, as a propulsion preventing error!
    bool propulsionPreventingErrorIsPresent = true;
    if ( pelectricalSystemErrorController != nullptr &&
        !pelectricalSystemErrorController->ElectricalSystemErrorList().IsDysfunctional() )
    {
        // We want to check for any Errors that are subcoded on a Scope that matches this Location, disregarding anything else the SubCode may contain.
        auto locationMatchesScope = [location]( uint16_t subCode )
        {
            // Note: This assumes that all error sub-codes that we check here are system + instance codes. If we inadvertently try to read a subcode with a
            // different variant then bad things may happen!
            constexpr auto SubCodeVariant = ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance;

            return ( ElectricalSystemSubCode{ subCode, SubCodeVariant }.Scope() == HJTypes::Convert::ToLocationBasedElectricalSystemScope( location ) );
        };

        const auto& errorList = pelectricalSystemErrorController->ElectricalSystemErrorList().Value();
        propulsionPreventingErrorIsPresent =
            ErrorList::CheckForErrors( errorList, Span<const ElectricalSystemErrorID*>{ ElectricPropulsionPreventingErrorCodes } ) ||
            ErrorList::CheckForErrors( errorList, Span<const ElectricalSystemErrorID*>{ LocationSpecificElectricPropulsionPreventingErrorCodes }, locationMatchesScope );
    }
    return propulsionPreventingErrorIsPresent;
}
