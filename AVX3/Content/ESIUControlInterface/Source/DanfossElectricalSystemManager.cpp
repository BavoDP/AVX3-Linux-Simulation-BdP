#include "DanfossECSTypes/Convert.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3Types/Types.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HJTypes/Utilities.h"
#include "DanfossECSModelManager.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

#include "DanfossElectricalSystemManager.h"
#include "ChargeControllerDirector.h"
#include "EthernetMuxManager.h"

using namespace AVX3;
using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data::Utilities::Enum;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::NMEA2000Protocol;

namespace AVX3SystemModel = HamJet::Models::SystemModels::AVX3;
using AVX3Types::ElectricalSystemErrorID;
using AVX3Types::GensetContributionStrategy;
using DanfossECSTypes::RemoteControlStatus;
using HJTypes::Discrete;
using HamJet::Models::System::PropulsionLineSpecific;

namespace
{
    // Returns nullopt on Out of Range, rather than 0.
    template<typename T>
    std::optional<uint32_t> TimeIntervalToMilliseconds( T value )
    {
        return IsInRange( value ) ? Convert::ToInteger<uint32_t>( value, 1000 ) :
            std::optional<uint32_t>{};
    }
    // Note: the fields in ElectricalSystemParametersOutput are intentionally untyped to allow maximum flexibility.
    // This is where we convert them to the type we *know* they should be.
    DanfossECSTypes::Percentage ConvertElectricalSystemParametersOutputToPercentage( uint16_t parameterValue )
    {
        return DanfossECSTypes::Percentage{ static_cast<int16_t>( parameterValue ) };
    }

    constexpr auto DefaultPercentageParameterValue = DanfossECSTypes::Percentage{ INT16_MAX };

    // Do we have sources fitted to allow us to determine mode availability from the ECS?
    bool ECSReportsElectricMachineModeAvailability( HJTypes::PropulsionLineLocation location )
    {
        const auto& model = DanfossECSModelManager::Instance().SystemModel();
        const auto* ppropulsionLine = model.FindElectricPropulsionLine( location );

        return ( ppropulsionLine != nullptr ) ? ppropulsionLine->ModeAvailabilityFeedbackIsFitted() :
            false;
    }

    bool ModuleManualCommandingIsAllowed()
    {
        return MembershipManager::IsOverridden();
    }

    Discrete V1InsulationMonitorStatus( const DanfossECSModel& systemModel )
    {
        // V1 Danfoss (Aria) uses Shore Mode Status.
        const auto* psystemControl = systemModel.SystemControl();
        if ( psystemControl == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return Discrete::NotFitted;
        }
        const auto shoreModeStatus = psystemControl->ShoreModeStatus();
        if ( shoreModeStatus.IsNotFitted() )
        {
            return Discrete::NotFitted;
        }
        if ( shoreModeStatus.IsError() )
        {
            return Discrete::Error;
        }
        // All that Shore Mode Status does right now is disable the insulation monitor.
        // So this is a direct (flipped) comparison
        return shoreModeStatus.Value() == 0 ? Discrete::On : Discrete::Off;
    }

    Discrete V2InsulationMonitorStatus( const DanfossECSModel& systemModel )
    {
        // V2 Danfoss (Fullers) uses an ECS Status flag.
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = systemModel.EditronControlSystems().ItemIfExists( 0 );
        if ( pecs == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return Discrete::NotFitted;
        }
        const auto ecsStatus = pecs->ECSStatusWord();
        if ( ecsStatus.IsError() )
        {
            return Discrete::Error;
        }
        else if ( ecsStatus.IsNotFitted() )
        {
            return Discrete::NotFitted;
        }
        else if ( ecsStatus.Value().Contains( DanfossECSTypes::ECSStatusFlagID::DCLinkBenderDeactivated ) )
        {
            return Discrete::Off;
        }
        else
        {
            return Discrete::On;
        }
    }

    std::optional<DanfossECSTypes::Power> ShoreChargingESSPowerLimit( HJTypes::VoltageVeryHigh voltage )
    {
        // Note that while Power is bipolar, the Parameter is unsigned, so we can ignore the possibility of negative margins here.
        DanfossECSTypes::Power powerControlMargin{};
        const bool marginIsFitted = Convert::TypeTo( ESIUControlInterfaceParameters::ShoreChargingBatteryChargePowerControlMargin(), powerControlMargin, true );
        if ( !marginIsFitted )
        {
            // No margin means we don't apply any limit at all.
            // The value of 0kW is intended to be used to represent a 0kW margin instead.
            return {};
        }

        if ( !ChargeControllerDirector::Exists() )
        {
            return {};
        }

        const auto& instance = ChargeControllerDirector::Instance();
        if ( instance.EVSEIsActive() )
        {
            // The contactors are closed, or about to close.
            // This is when the Power Limit needs to apply.
            const auto targetCurrent = instance.TargetCurrent();

            // We can't use MultiplyToWithGuaranteedRange, because the Power type is not large enough to guarantee InRange.
            // However, in practice the Danfoss ECS Power type is sized for charging we will actually see,
            // and we won't see 32.766MW for a long time yet
            const auto power = Convert::MultiplyTo<DanfossECSTypes::Power>( targetCurrent, voltage, true );

            if ( !power.has_value() )
            {
                // Out of range, so don't perform any further mathematics, just return it now.
                return {};
            }
            else
            {
                // Subtract a margin from the calculated power so that the limit we provide is some amount below the target the Shore Charger is working with.
                // This attempts to ensure that the DC-DC converters will always end up controlling the charge current, rather than the Shore Charger.
                // This should prevent instability introduced by control bouncing between being DC-DC limited and Shore Charger limited.
                return DanfossECSTypes::Power{ HamJet::RTE::Math::SubtractOnlyToZero( power.value().BaseValue(), powerControlMargin.BaseValue() ) };
            }
        }
        else
        {
            // The contactors are open and not intending to close soon, no need to limit the power.
            return {};
        }
    }

    bool ShoreChargingDeratingWarningIsPresent()
    {
        // PENDING: V2 only at this stage.
        // Just consider the ECS Warnings here: Contactor underconnection is handled in the Charge Controller manager
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = DanfossECSModelManager::Instance().SystemModel().EditronControlSystems().ItemIfExists( 0 );
        if ( pecs == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }

        // We need to de-rate (but don't stop, yet) shore charging if the Diode temperature exceeds the warning limit.
        // Hopefully, reducing the current will be enough to prevent the temperature from rising any further.
        // If not, we will eventually exceed the fault limit and stop charging before damage occurs.
        constexpr ECSWarningWord1Flags shoreChargingWarnings(
        {
            ECSWarningWord1Flags::EnumT::DiodeOverTemperature,
        } );

        return pecs->ECSWarningWord1().ValueOr( {} ).ContainsAny( shoreChargingWarnings );
    }

    bool ShoreChargingPreventingFaultIsPresent()
    {
        // PENDING: V2 only at this stage.
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = DanfossECSModelManager::Instance().SystemModel().EditronControlSystems().ItemIfExists( 0 );
        if ( pecs == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }

        // For Battery Space Gas Detected, the ECS needs to disconnect the batteries, but not necessarily immediately.
        // Stopping shore charging nicely first allows the batteries to be disconnected in a controlled manner.
        // Exiting shore charging also allows the ECS on a series hybrid to be used to attempt to avoid a DC-Link blackout.
        // We also need to stop shore charging if the Diode temperature exceeds the fault limit, or the sensors fail.
        constexpr ECSFaultFlags shoreChargingFaults(
        {
            ECSFaultFlags::EnumT::BatterySpaceGasDetected,
            ECSFaultFlags::EnumT::DiodeOverTemperature
        } );

        constexpr IOWarningWord1Flags ioWarnings1(
        {
            IOWarningWord1Flags::EnumT::Diode0CoolingModuleSignalInvalid
        } );

        constexpr IOWarningWord2Flags ioWarnings2(
        {
            IOWarningWord2Flags::EnumT::Diode1CoolingModuleSignalInvalid,
            IOWarningWord2Flags::EnumT::Diode2CoolingModuleSignalInvalid,
            IOWarningWord2Flags::EnumT::Diode3CoolingModuleSignalInvalid,
        } );

        return pecs->ECSFaultWord().ContainsAny( shoreChargingFaults ) ||
               pecs->IOWarningWord1().ContainsAny( ioWarnings1 ) ||
               pecs->IOWarningWord2().ContainsAny( ioWarnings2 );
    }
}


DanfossElectricalSystemManager::DanfossElectricalSystemManager() :
    _pelectricalSystemController( nullptr ),
    _clearControlOutputCommand{ this, &DanfossElectricalSystemManager::ClearElectricalSystemControlOutputCommand },
    _clearParametersOutputCommand{ this, &DanfossElectricalSystemManager::WriteParameters },
    _avxLiveCounter( 0 ),
    _moduleManager(),
    _startStopStatus( StartStopOperationStatus::None )
{
}


void DanfossElectricalSystemManager::Tick()
{
    if ( !OperatingConditionManager::IsOperational() && !MembershipManager::IsStopped() )
    {
        // Not Operational or Not Stopped - don't do anything
        // This only happens if we don't have a valid Node Record, or can't see our leader
        return;
    }
    // In the case we have redundant ESIUs connected to the same Electrical System, the ESIU without the Ethernet Mux will still
    // execute this code as normal, but will be blocked before writing to the Modbus.
    // When non Operational both ESIUs will attempt to relinquish the Mux, but one will be forced to keep it.
    // This ensures that the Powerplant can still be turned off (unless being commanded).
    // In exchange, the ESIU with the Mux must take into account the state of its peers, and occasionally act on their behalf.

    _moduleManager.Tick( ModuleManualCommandingIsAllowed() );

    CheckDCLinkStatus();

    if ( _waitingForHouseLoad.IsActive() )
    {
        if ( HouseLoadStatus() == HJTypes::OperationalStatus::Online )
        {
            _waitingForHouseLoad.Stop();
            EndedStartStopCommand( true );
        }
    }
    else if ( _waitingForHouseLoad.IsExpired() )
    {
        _waitingForHouseLoad.Stop();
        EndedStartStopCommand( false );
    }
    else
    {
        // Not waiting for house load, see if we can end a Start/Stop command:
        const auto operation = CurrentStartStopOperation();
        if ( operation.has_value() && DCLinkHasFollowedUp( operation.value() ) )
        {
            Trace::WriteLineIf( _Debug, "%s DCLink has followed up, concluding command", __FUNCTION__ );
            EndedStartStopCommand( true );
        }
    }

    static uint32_t tickCounter = 0;
    if ( ( tickCounter % 5 ) == 0 )
    {
        IncrementAVXLiveCounter();
    }
    tickCounter++;

    UpdateChargingRegisters();

    if ( MembershipManager::IsStopped() )
    {
        _controlOutputCommandTimer.Poll();
        _parametersOutputCommandTimer.Poll();
    }
    else if ( !ParametersAreSet() )
    {
        WriteParameters();
    }

    TickInstance();
}

void DanfossElectricalSystemManager::IncrementAVXLiveCounter()
{
    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        return;
    }

    if ( !EthernetMuxManager::HasMux() )
    {
        // Assume our Peer is going to action this.
        // We attempt to synchronise the counter with the latest value our Peer has written, so if we do take over it is likely
        // Danfoss won't even notice.
        // We have not yet confirmed with Danfoss that if we did not do this, and instead caused a jump backwards,
        // whether it would be handled OK. We do not know whether they only look for changes or require strictly monotonic increments.
        _avxLiveCounter = psystemControl->IASLiveCounter().Value( 0 );
        return;
    }

    _avxLiveCounter++;

    psystemControl->IASLiveCounter().Write( _avxLiveCounter );
}

AVX3Types::ElectricalSystemStartStopStatus DanfossElectricalSystemManager::StartStopStatus() const
{
    if ( _currentlyActiveStartStop.has_value() )
    {
        const auto house = HouseLoadStatus();
        switch ( _currentlyActiveStartStop.value() )
        {
            case StartStopType::SwitchboardStart:
            {
                const auto dcLink = DCLinkStatus();
                if ( house == HJTypes::OperationalStatus::Online )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline;
                }
                else if ( house == HJTypes::OperationalStatus::PendingOnline )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting;
                }
                else if ( dcLink == HJTypes::OperationalStatus::Online )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline;
                }
                else
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartInitiated;
                }
            }
            case StartStopType::GensetStart:
            {
                const auto gensetEngine = GensetEngineStatus();
                const auto gensetInverter = GensetInverterStatus();
                if ( house == HJTypes::OperationalStatus::Online )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelOnline;
                }
                else if ( house == HJTypes::OperationalStatus::PendingOnline )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelStarting;
                }
                else if ( gensetInverter == HJTypes::OperationalStatus::Online )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetOnline;
                }
                else if ( gensetEngine == HJTypes::OperationalStatus::Online )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad;
                }
                else if ( gensetEngine == HJTypes::OperationalStatus::PendingOnline )
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp;
                }
                else
                {
                    return AVX3Types::ElectricalSystemStartStopStatus::GensetStartInitiated;
                }
            }
            case StartStopType::Stop:
                return AVX3Types::ElectricalSystemStartStopStatus::StopInProgress;
            // No default: We want this switch to be exhaustive
        }
    }
    return AVX3Types::ElectricalSystemStartStopStatus::None;
}

HJTypes::ElectricalSystemScope DanfossElectricalSystemManager::Scope() const
{
    if ( !DanfossECSModelManager::Exists() )
    {
        return HJTypes::ElectricalSystemScope::Unknown;
    }
    return DanfossECSModelManager::Instance().SystemModel().Scope();
}

Discrete DanfossElectricalSystemManager::InsulationMonitorState() const
{
    const auto& systemModel = DanfossECSModelManager::Instance().SystemModel();
    const auto v1Status = V1InsulationMonitorStatus( systemModel );
    const auto v2Status = V2InsulationMonitorStatus( systemModel );
    // Prefer the v2Status, unless it's not definitive
    return HJTypes::Utilities::IsOffOrOn( v2Status ) ? v2Status : v1Status;
}

void DanfossElectricalSystemManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                              OperatingConditionSTM::State previous,
                                                                              OperatingConditionSTM::State current )
{
    if ( psignallingSTM != nullptr &&
         !psignallingSTM->SubstateOfOperational( previous ) &&
         psignallingSTM->SubstateOfOperational( current ) )
    {
        // Let derived classes do anything they need to do on entering Operational
        HandleEnteredOperational();
        // Note that entering Operational neither implies nor precludes Exiting Stopped
    }
    if ( ( previous == OperatingConditionSTM::State::Stopped ) &&
         ( current != OperatingConditionSTM::State::Stopped ) )
    {
        // Just left stopped
        // Clear any commanded outputs, reset parameters back to the correct values
        _controlOutputCommandTimer.Stop();
        _parametersOutputCommandTimer.Stop();
        // Let derived classes do anything they need to do on exiting Stopped
        HandleExitedStopped();
    }
    else if ( psignallingSTM != nullptr &&
              psignallingSTM->SubstateOfOperational( previous ) &&
              !OperatingConditionManager::IsOperational() )
    {
        // Just became non-operational
        // Let derived classes do anything they need to do on entering non-operational
        HandleExitedOperational();
    }

}

bool DanfossElectricalSystemManager::HandleResetRequest( const ResetRequest& request )
{
    if ( request.Scope == Scope() )
    {
        const auto component = request.Component;
        switch ( component )
        {
        case HJTypes::ElectricalSystemComponent::ElectricalSystem:
        case HJTypes::ElectricalSystemComponent::ElectricalControlSystem:
        case HJTypes::ElectricalSystemComponent::EnergyStorageSystem:
        case HJTypes::ElectricalSystemComponent::BatteryStringArray:
        case HJTypes::ElectricalSystemComponent::BatteryStringGroup:
        case HJTypes::ElectricalSystemComponent::BatteryString:
        case HJTypes::ElectricalSystemComponent::BatteryConverter:
            // Any reset related to the Energy Storage System for this side:
            HandleEnergyStorageSystemReset();
            break;
        default:
            break;
        }
    }
    return _moduleManager.HandleResetRequest( request );
}

void DanfossElectricalSystemManager::HandleStartStopRequest( const StartStopRequest& request )
{
    // If we support more than whole Electrical System Start/Stop we may benefit from a DanfossStartStopManager,
    // in the same design as the Danfoss Reset Manager above. For now, we take care of this ourselves.
    if ( Scope() != request.Scope )
    {
        // Not for us to action
        return;
    }

    // We only allow handling requests if the ECS is online
    if ( !ECSTimeout() )
    {
        Trace::WriteLineIf( _Debug, "%s: Handling %u", __FUNCTION__, (uint32_t)request.Type );

        if ( DCLinkHasFollowedUp( request.Type ) && ( !_currentlyActiveStartStop.has_value() ) )
        {
            // Conclude immediately if we're already in the right state and not already starting/stopping
            // Shouldn't really happen, but if it does and we don't do this
            // the operation may never complete
            Trace::WriteLineIf( _Debug, "%s: Immediate completion!", __FUNCTION__ );
            ElectricalSystemManager::StartStopOperationConcluded( true );
        }
        else
        {
            _currentlyActiveStartStop = request.Type;
            _startStopStatus = StartStopOperationStatus::Pending;
        }
    }
    else
    {
        Trace::WriteLineIf( _Debug, "%s: Disallowed, ECS Offline", __FUNCTION__ );

        // Conclude the operation immediately so that the operation controller can clean up its state.
        ElectricalSystemManager::StartStopOperationConcluded( false );
    }
}

bool DanfossElectricalSystemManager::SystemResetIsRequired() const
{
    auto& model = DanfossECSModelManager::Instance().SystemModel();

    if ( model.SystemControl() != nullptr )
    {
        // Gen1 Danfoss systems (Aria) have fuse status flags fitted on the System Controller. The FuseWarnings register
        // contains the latched status of the fuse faults. If any of these are set then a global reset is required.
        const auto fuseWarnings = model.SystemControl()->FuseWarnings();
        if (!fuseWarnings.ValueOr( {} ).IsEmpty() )
        {
            return true;
        }
    }

    for ( const auto& iter : model.ElectricPropulsionLines() )
    {
        if ( const auto& pline = iter.Item();
             pline.HasFault() )
        {
            return true;
        }
    }

    if ( model.EnergyStorageSystem() != nullptr )
    {
        for ( const auto& iter : model.EnergyStorageSystem()->BatteryStringGroups() )
        {
            const auto& stringGroup = iter.Item();
            if ( stringGroup.HasFault() )
            {
                return true;
            }
        }
    }

    if ( model.Genset() != nullptr &&
         model.Genset()->HasFault() )
    {
        return true;
    }

    for ( const auto& iter : model.ACHouseLoads() )
    {
        if ( const auto& houseLoad = iter.Item();
             houseLoad.HasFault() )
        {
            return true;
        }
    }

    if ( ChargeControllerDirector::Exists() &&
         ChargeControllerDirector::Instance().ResetIsRequired() )
    {
        return true;
    }

    return false;
}

HJTypes::ElectricMachineModeFlags DanfossElectricalSystemManager::AvailableElectricMachineModes( HJTypes::PropulsionLineLocation location )
{
    if ( const auto* ppline = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( location );
         ppline != nullptr )
    {
         return ppline->AllowedElectricMachineModes();
    }
    return {};
}

void DanfossElectricalSystemManager::HandleElectricalSystemDemandUpdated( AVX3SystemModel::ElectricalSystemController& electricalSystemController,
                                                                          const AVX3SystemModel::SourceEvents& eventFlags )
{
    if ( !eventFlags.LatchedSourceUpdated )
    {
        // Only interested in updates
        return;
    }

    // Should only receive these updates whilst Operational
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    // Store the controller for later updates on Tick
    _pelectricalSystemController = &electricalSystemController;
}

bool DanfossElectricalSystemManager::HandleCommand( const ElectricalSystemControlOutputParameterPairs& fields,
    AcknowledgeGroupFunction& ack )
{
    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsStopped() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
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

        psystemControl->IASStatusWord().WriteIfNeeded( fields.IASStatus.GetValue() );
        psystemControl->VesselResetFaultsRequest().WriteIfNeeded( fields.VesselResetFaultsRequest.GetValue() );

        SetEnableDisableOverride( fields.ModuleManualEnableRequest.GetValue(), fields.ModuleManualDisableRequest.GetValue() );
        _controlOutputCommandTimer.Start( _CommandExpiryTime, _clearControlOutputCommand );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool DanfossElectricalSystemManager::HandleCommand( const ElectricalSystemParametersOutputParameterPairs& fields,
    AcknowledgeGroupFunction& ack )
{
    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsStopped() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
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

        // We don't check any of the values - just blindly write them!
        psystemControl->SOCHighLimitCommand().WriteIfNeeded( ConvertElectricalSystemParametersOutputToPercentage( fields.BatterySOCFullLimit.GetValue() ) );
        psystemControl->SOCLowLimitCommand().WriteIfNeeded( ConvertElectricalSystemParametersOutputToPercentage( fields.BatterySOCLowLimit.GetValue() ) );
        psystemControl->SOCLowLowLimitCommand().WriteIfNeeded( ConvertElectricalSystemParametersOutputToPercentage( fields.BatterySOCLowLowLimit.GetValue() ) );

        psystemControl->BatteryConnectionModeCommand().WriteIfNeeded( (DanfossECSTypes::BatteryConnectionMode)fields.BatteryConnectionMode.GetValue() );

        _parametersOutputCommandTimer.Start( _CommandExpiryTime, _clearParametersOutputCommand );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool DanfossElectricalSystemManager::HandleCommand( const ElectricalSystemModuleManualControlOutputParameterPairs& fields,
                                                    AcknowledgeGroupFunction& ack )
{
    auto& systemModel = DanfossECSModelManager::Instance().SystemModel();

    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !ModuleManualCommandingIsAllowed() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    // Note - we don't check the MuxManager here, because some modules (e.g. Propulsion) are not
    // shared. We rely on the module manager to check the Mux state as appropriate, and return
    // an appropriate error code
    else
    {
        ack.PGNErrorCode = _moduleManager.HandleOverrideCommand( fields.ModuleFunction.GetValue(),
                                                                 fields.Scope.GetValue(),
                                                                 fields.ModuleInstance.GetValue(),
                                                                 fields.ModuleResetCommand.GetValue(),
                                                                 fields.ModuleManualControlCommand.GetValue() );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool DanfossElectricalSystemManager::DCLinkLowVoltageWarningIsPresent() const
{
    auto limit = ESIUControlInterfaceParameters::DCLinkLowVoltageWarningLimit();
    if ( !IsInRange( limit ) || !ExpectNominalDCLinkVoltage() )
    {
        return false;
    }
    auto dcLinkVoltage = DCLinkVoltage();
    if ( !IsInRange( dcLinkVoltage ) )
    {
        // Don't flag a fault on an invalid reading - there's a separate fault for that
        return false;
    }
    return ( dcLinkVoltage < limit );
}

bool DanfossElectricalSystemManager::DCLinkLowVoltageIsPresent() const
{
    auto limit = ESIUControlInterfaceParameters::DCLinkLowVoltageLimit();
    if ( !IsInRange( limit ) || !ExpectNominalDCLinkVoltage() )
    {
        return false;
    }
    auto dcLinkVoltage = DCLinkVoltage();
    if ( !IsInRange( dcLinkVoltage ) )
    {
        // Don't flag a fault on an invalid reading - there's a separate fault for that
        return false;
    }
    return ( dcLinkVoltage < limit );
}

bool DanfossElectricalSystemManager::DCLinkHighVoltageWarningIsPresent() const
{
    auto limit = ESIUControlInterfaceParameters::DCLinkHighVoltageWarningLimit();
    if ( !IsInRange( limit ) || !ExpectNominalDCLinkVoltage() )
    {
        return false;
    }
    auto dcLinkVoltage = DCLinkVoltage();
    if ( !IsInRange( dcLinkVoltage ) )
    {
        // Don't flag a fault on an invalid reading - there's a separate fault for that
        return false;
    }
    return ( dcLinkVoltage > limit );
}

bool DanfossElectricalSystemManager::DCLinkHighVoltageIsPresent() const
{
    auto limit = ESIUControlInterfaceParameters::DCLinkHighVoltageLimit();
    if ( !IsInRange( limit ) || !ExpectNominalDCLinkVoltage() )
    {
        return false;
    }
    auto dcLinkVoltage = DCLinkVoltage();
    if ( !IsInRange( dcLinkVoltage ) )
    {
        // Don't flag a fault on an invalid reading - there's a separate fault for that
        return false;
    }
    return ( dcLinkVoltage > limit );
}

bool DanfossElectricalSystemManager::DCLinkVoltageMeasurementFaultIsPresent() const
{
    return ( ExpectNominalDCLinkVoltage() && !IsValid( DCLinkVoltage() ) );
}

bool DanfossElectricalSystemManager::ExpectNominalDCLinkVoltage() const
{
    return _expectNominalDCLinkVoltageTimer.IsExpired();
}

HJTypes::VoltageVeryHigh DanfossElectricalSystemManager::DCLinkVoltage() const
{
    auto* pdcLink = DanfossECSModelManager::Instance().SystemModel().DCLink();
    if ( ( pdcLink == nullptr ) )
    {
        return HJTypes::VoltageVeryHigh::Error;
    }

    return pdcLink->Voltage().ValueAs<HJTypes::VoltageVeryHigh>();
}

bool DanfossElectricalSystemManager::AllowShoreCharging() const
{
    return ( InsulationMonitorState() == HJTypes::Discrete::Off ) &&
           !ShoreChargingPreventingFaultIsPresent();
}

HJTypes::CurrentBipolarUltraHigh DanfossElectricalSystemManager::ShoreChargingCurrentLimit() const
{
    HJTypes::CurrentBipolarUltraHigh limit = HJTypes::CurrentBipolarUltraHigh::Error;

    const SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( psystemControl != nullptr )
    {
        // Note: It is valid for this register to not be fitted, and for this function to return NotFitted.
        limit = psystemControl->StoreDCCurrentLimitBuck().ValueAs<HJTypes::CurrentBipolarUltraHigh>();
    }

    if ( ShoreChargingDeratingWarningIsPresent() )
    {
        // PENDING: Parameterise. For now, hard code to F2569's 1000A limit.
        constexpr auto deratedCurrent = HJTypes::CurrentBipolarUltraHigh::FromConstant( 1000 );
        limit = ( IsInRange( limit ) ) ? Minimum( limit, deratedCurrent ) : deratedCurrent;
    }

    return limit;
}

bool DanfossElectricalSystemManager::ParametersAreSet() const
{
    SystemControl* pSystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( pSystemControl == nullptr )
    {
        return false;
    }
    const auto isSet = []( HJTypes::PercentageBipolar parameter, Discretionary<DanfossECSTypes::Percentage> feedback )
    {
        DanfossECSTypes::Percentage limitParameter{};
        if ( Convert::TypeTo( parameter, limitParameter ) )
        {
            return feedback.Equals( limitParameter );
        }
        else
        {
            // Parameter is Not Fitted
            return false;
        }
    };

    // PENDING - FBA1 - Don't check BatteryConnectionMode is set here because the ECS doesn't currently
    //           report it's value correctly.. and apparently it's not used for the type of batteries we have.
    //           Either remove or make it so the AVX param can be set to NotFitted in which case it isn't set/checked.
    return ( isSet( ESIUControlInterfaceParameters::SOCFullLimit(), pSystemControl->SOCHighLimit() ) &&
             isSet( ESIUControlInterfaceParameters::SOCLowLimit(), pSystemControl->SOCLowLimit() ) &&
             isSet( ESIUControlInterfaceParameters::SOCLowLowLimit(), pSystemControl->SOCLowLowLimit() ) );
}

void DanfossElectricalSystemManager::BeganStartStopCommand()
{
    Trace::WriteLineIf( _Debug, "%s", __FUNCTION__ );
    _startStopStatus = StartStopOperationStatus::CommandInProgress;

    const auto operation = CurrentStartStopOperation();
    _DEBUG_ASSERT_( operation.has_value() );

    // This handles the case where we've issued a start or stop command, but we're already in the expected mode.
    // In this case, rather than going to the CommandingMode state, we short circuit the state machine. We expect
    // to end up in the InDesiredMode state on next update.
    if ( operation.has_value() && DCLinkHasFollowedUp( operation.value() ) )
    {
        Trace::WriteLineIf( _Debug, "%s DCLink has already followed up, concluding command", __FUNCTION__ );
        EndedStartStopCommand( true );
    }
}

void DanfossElectricalSystemManager::EndedStartStopCommand( bool succeeded )
{
    Trace::WriteLineIf( _Debug, "%s %s", __FUNCTION__, succeeded ? "success" : "failed" );
    _DEBUG_ASSERT_( _currentlyActiveStartStop.has_value() );

    const bool isStart = ( _currentlyActiveStartStop == StartStopType::SwitchboardStart ) ||
                         ( _currentlyActiveStartStop == StartStopType::GensetStart );
    const auto houseLoadWaitTime = TimeIntervalToMilliseconds( ESIUControlInterfaceParameters::HouseLoadStartupWaitTime() );
    const bool waitForHouseAfterSuccess = ( HouseLoadStatus() != HJTypes::OperationalStatus::Online ) &&
                                          houseLoadWaitTime.has_value();

    if ( succeeded && isStart && waitForHouseAfterSuccess )
    {
        // The DC-Link is now up, but we need to wait for house to be up before we're done.
        // If the parameter is OOR, we assume there isn't a house load fitted or that we don't need to wait for it.
        _waitingForHouseLoad.StartIfNotAlreadyRunning( houseLoadWaitTime.value() );
        // Note: The WaitingForHouse enum value is never actually checked directly, however it does prevent checks for other states
        // (Pending, CommandInProgress) from re-triggering while we are waiting for the house.
        _startStopStatus = StartStopOperationStatus::WaitingForHouse;
    }
    else
    {

        // Either a stop, in which case we don't need to wait on the house,
        // or a start where we failed to bring the DC-Link and house up (in which case we're done trying)
        // or a start and the house is running (if applicable)
        _currentlyActiveStartStop = {};
        _startStopStatus = StartStopOperationStatus::None;
        _waitingForHouseLoad.Stop();
        ElectricalSystemManager::StartStopOperationConcluded( succeeded );
    }
}

bool DanfossElectricalSystemManager::DCLinkHasFollowedUp( StartStopType operation ) const
{
    // We don't care about whether we have the right producers online based on the type of start.
    // A Genset Start with the DCLink already online is unnecessary, even if the Gensets are Off.
    // The DC-Link has only followed up when it is in a final Online/Offline state: Pending states are not counted.
    const auto dcLinkStatus = DCLinkStatus();
    if ( operation != StartStopType::Stop )
    {
        return ( dcLinkStatus == HJTypes::OperationalStatus::Online );
    }
    else
    {
        return ( dcLinkStatus == HJTypes::OperationalStatus::Offline );
    }
}

void DanfossElectricalSystemManager::WriteParameters()
{
    if ( !ESIUControlInterface::NodeRecordExists() || !EthernetMuxManager::HasMux() )
    {
        // If we don't have the Mux, we assume our Peer is going to take care of this for us.
        // Because this comes from the Node Record, we should always have the same values.
        return;
    }
    SystemControl* pSystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( pSystemControl == nullptr )
    {
        // Not configured with an ECS to Write Parameters to
        return;
    }

    DanfossECSTypes::Percentage socFullLimitParameter{ };
    DanfossECSTypes::Percentage socLowLimitParameter{ };
    DanfossECSTypes::Percentage socLowLowLimitParameter{ };

    Convert::TypeTo<DanfossECSTypes::Percentage>( ESIUControlInterfaceParameters::SOCFullLimit(), socFullLimitParameter );
    Convert::TypeTo<DanfossECSTypes::Percentage>( ESIUControlInterfaceParameters::SOCLowLimit(), socLowLimitParameter );
    Convert::TypeTo<DanfossECSTypes::Percentage>( ESIUControlInterfaceParameters::SOCLowLowLimit(), socLowLowLimitParameter );

    auto batteryConnectionModeParameter = DanfossECSTypes::Convert::ToBatteryConnectionMode( ESIUControlInterfaceParameters::BatteryConnectionMode() );

    pSystemControl->SOCHighLimitCommand().WriteIfNeeded( pSystemControl->SOCHighLimit(), socFullLimitParameter );
    pSystemControl->SOCLowLimitCommand().WriteIfNeeded( pSystemControl->SOCLowLimit(), socLowLimitParameter );
    pSystemControl->SOCLowLowLimitCommand().WriteIfNeeded( pSystemControl->SOCLowLowLimit(), socLowLowLimitParameter );
    pSystemControl->BatteryConnectionModeCommand().WriteIfNeeded( pSystemControl->BatteryConnectionMode(), batteryConnectionModeParameter );
}

void DanfossElectricalSystemManager::ClearElectricalSystemControlOutputCommand()
{
    if ( !EthernetMuxManager::HasMux() )
    {
        // We will have refused any Commands if we didn't have the Mux.
        // If we were in the middle of doing something when the Mux switched over, assume that our Peer is doing The Right Thing,
        // rather than trying to clobber it now.
        return;
    }

    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( psystemControl == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    psystemControl->VesselResetFaultsRequest().Write( 0 );
    psystemControl->IASStatusWord().Write( 0 );

    ClearEnableDisableOverride();
}

void DanfossElectricalSystemManager::UpdateChargingRegisters()
{
    // Charging functions (Shore Charging, Charge Limits) may occur when Stopped.
    // It will require Commanding other Danfoss Registers to actually work.
    if ( !EthernetMuxManager::HasMux() )
    {
        // Assume our Peer is going to action this, as they should have seen the same signal from the Charge Controller as we did.
        return;
    }

    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( psystemControl == nullptr )
    {
        // Some systems legitimately lack System Control - but in that case they
        // don't support these functions (Shore Charging, Charge Limits)
        return;
    }

    // Shore Charging:
    {
        // All that Shore Charging mode does (in this implementation) is disable the insulation monitor,
        // as it will interfere with the charger's insulation monitor. So these conditions are equivalent.
        const bool disableInsulationMonitoring = ChargeControllerDirector::Exists() &&
                                                 ChargeControllerDirector::Instance().DisableInsulationMonitoring();

        psystemControl->ShoreModeRequest().WriteIfNeeded( disableInsulationMonitoring ? 1 : 0 );
    }

    // Charge Limit:
    {
        // Default to Maximum if the Parameter isn't fitted.
        // This shouldn't happen due to Parameter validity checks, but it's a sensible fallback.
        DanfossECSTypes::Power totalESSChargePowerLimit = DanfossECSTypes::Power::Maximum;
        Convert::TypeTo<DanfossECSTypes::Power>(
            ESIUControlInterfaceParameters::TotalEnergyStorageSystemChargePowerLimit(),
            totalESSChargePowerLimit
        );

        // During Shore Charging we send the ESS Current Limit as the target to the Charge Controller,
        // but this value may be adjusted or de-rated before it is presented to the Shore.
        // Feeding a Power Limit based on the actual target current back into the Danfoss ECS prevents the DC-DC converters
        // from trying to pull more current than agreed from the Shore.
        if ( const auto shoreChargingPowerLimit = ShoreChargingESSPowerLimit( DCLinkVoltage() );
             shoreChargingPowerLimit.has_value() )
        {
            // Take the Minimum, so we don't allow Shore Charging to override the Parameter if it is lower.
            // Parameters will usually be configured so that this won't be an issue, but it's difficult to create a robust check.
            totalESSChargePowerLimit = Minimum( shoreChargingPowerLimit.value(), totalESSChargePowerLimit );
        }

        psystemControl->TotalESSChargePowerLimit().WriteIfNeeded( totalESSChargePowerLimit );
    }
}

void DanfossElectricalSystemManager::CheckDCLinkStatus()
{
    const auto dcLinkRiseTime = ESIUControlInterfaceParameters::DCLinkVoltageRiseTime();
    if ( IsInRange( dcLinkRiseTime ) && ( DCLinkStatus() == HJTypes::OperationalStatus::Online ) )
    {
        _expectNominalDCLinkVoltageTimer.StartIfNotAlreadyRunning( Convert::ToInteger( dcLinkRiseTime, 1000 ) );
    }
    else
    {
        _expectNominalDCLinkVoltageTimer.Stop();
    }
}

Discrete DanfossElectricalSystemManager::EnergyStorageSystemStatus() const
{
    const auto& systemModel = DanfossECSModelManager::Instance().SystemModel();
    const auto* pess = systemModel.EnergyStorageSystem();
    if ( pess == nullptr )
    {
        return Discrete::NotFitted;
    }

    // PENDING: Is an ESS online if ANY Battery String Group is Online or do ALL modules need to be online?
    const bool essIsOnline = pess->AnyBatteryStringGroupIsOnline();

    return ( essIsOnline ) ? Discrete::On : Discrete::Off;
}

bool DanfossElectricalSystemManager::EnergyStorageSystemHasFault() const
{
    const auto& systemModel = DanfossECSModelManager::Instance().SystemModel();
    const auto* pess = systemModel.EnergyStorageSystem();
    return ( pess !=nullptr ) && pess->HasFault();
}
