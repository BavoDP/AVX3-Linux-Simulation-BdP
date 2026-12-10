/// A Battery String Group in the Danfoss ECS model
///
/// A Battery String Group (BSG) manages a string of batteries, and in turn is
/// managed by a Battery System Controller (BSC) (great naming huh?)
///

#include "DanfossECSModel/BatteryStringGroup.h"
#include "DanfossECSModel/EnergyStorageSystem.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "DanfossECSModel/Utilities.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::DanfossECSTypes;

using HamJet::Types::HJTypes::MonitoredStatus;
using HamJet::Types::HJTypes::OperationalStatus;

bool BatteryStringGroup::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _power ) &&
        visitor.Visit( _stateOfCharge ) &&
        visitor.Visit( _voltage ) &&
        visitor.Visit( _batteryBusVoltage ) &&
        visitor.Visit( _connectedStringCount ) &&
        visitor.Visit( _v1ModuleState ) &&
        visitor.Visit( _v1Warnings ) &&
        visitor.Visit( _v1Faults ) &&
        visitor.Visit( _coilPackTemperature ) &&
        visitor.Visit( _v2Status ) &&
        visitor.Visit( _v2ModuleState ) &&
        visitor.Visit( _v2Warnings ) &&
        visitor.Visit( _v2Faults ) &&
        visitor.Visit( _inductorUTemperature ) &&
        visitor.Visit( _inductorVTemperature ) &&
        visitor.Visit( _inductorWTemperature ) &&
        visitor.Visit( _estimatedRemainingBatteryTime ) &&
        _dcdcConverter.Host( visitor ) &&
        _controlModule.Host( visitor );
    return keepHosting;
}

bool BatteryStringGroup::Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = visitor.Visit( *this ) &&
        _dcdcConverter.Host( visitor );
    return keepHosting;
}

void BatteryStringGroup::SetParent( EnergyStorageSystem& parent )
{
    _pparentSystem = &parent;
    // Depends on the Battery String Groups being built in Aft->Fore order:
    _stringGroupIndexInSystem = parent.BatteryStringGroups().Count();
    parent.AddBatteryStringGroup( *this );
    if ( parent.ParentSystem() != nullptr &&
         parent.ParentSystem()->SystemControl() )
    {
        _dcdcConverter.SetController( *parent.ParentSystem()->SystemControl() );
    }
}

OperationalStatus BatteryStringGroup::OperationalStatus() const
{
    // V2 Style
    if ( V2ModuleState().HasValue() )
    {
        switch ( V2ModuleState().Value() )
        {
        // PENDING: What is Standby? Should we consider it Offline or Online?
        // I've take a guess that it should be Offline given that there are
        // "Stopping For Standby" and "Starting From Standby" states
        case V2StoreModuleState::Tripped:
        case V2StoreModuleState::Offline:
        case V2StoreModuleState::Standby:
        // PENDING - What is the difference between Offline, Standby and ReadyToStart??
        case V2StoreModuleState::ReadyToStart:
            return OperationalStatus::Offline;

        case V2StoreModuleState::ConverterStarting:
        case V2StoreModuleState::ESSStarting:
        case V2StoreModuleState::ConverterStartingFromStandby:
            return OperationalStatus::PendingOnline;

        case V2StoreModuleState::ConverterStopping:
        case V2StoreModuleState::ConverterStoppingForStandby:
        case V2StoreModuleState::ESSStopping:
        // PENDING - When does "Limit Ramp Down" happen??
        case V2StoreModuleState::LimitRampDownWait:
        case V2StoreModuleState::LimitRampDownWaitForStandby:
            return OperationalStatus::PendingOffline;

        case V2StoreModuleState::Online:
            return OperationalStatus::Online;

        case V2StoreModuleState::Unknown:
            return OperationalStatus::Invalid;
        }
        // Register value does not correspond to a defined entry
        return OperationalStatus::Invalid;
    }

    // V1 Style
    if ( V1ModuleState().HasValue() )
    {
        return Utilities::GetStatus( V1ModuleState().Value() );
    }

    // No way to tell
    return OperationalStatus::Invalid;

}

bool BatteryStringGroup::HasFault() const
{
    // Check sub-systems
    if ( _dcdcConverter.HasFault() ||
         FilterHasFault() )
    {
        return true;
    }

    // V2 Style Local Registers
    if ( V2ModuleState().Equals( V2StoreModuleState::Tripped ) ||
         !V2Faults().IsEmpty() )
    {
        return true;
    }

    // V1 Style Local Registers
    if ( V1ModuleState().Equals( V1ModuleState::Tripped ) ||
         !V1Faults().IsEmpty() )
    {
        return true;
    }

    // All ok, or don't know
    return false;
}

bool BatteryStringGroup::FilterHasFault() const
{
    static constexpr V2DCDCConverterFaultFlagID filterFaults[] =
    {
        V2DCDCConverterFaultFlagID::InductorUTemperatureFault,
        V2DCDCConverterFaultFlagID::InductorVTemperatureFault,
        V2DCDCConverterFaultFlagID::InductorWTemperatureFault
    };

    // PENDING - Treat these as a fault even though they're in a Warning register?
    static constexpr V2DCDCConverterWarningFlagID filterSensorInvalidWarnings[] =
    {
        V2DCDCConverterWarningFlagID::InductorUPt100Invalid,
        V2DCDCConverterWarningFlagID::InductorVPt100Invalid,
        V2DCDCConverterWarningFlagID::InductorWPt100Invalid,
    };

    // V2 Style
    if ( _dcdcConverter.V2Faults().ContainsAny( filterFaults ) ||
         _dcdcConverter.V2Warnings().ContainsAny( filterSensorInvalidWarnings ) )
    {
        return true;
    }

    // V1 Style
    if ( _dcdcConverter.Faults().Contains( V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault ) )
    {
        return true;
    }

    // OK or don't know
    return false;
}

bool BatteryStringGroup::CoolingIsNotOk() const
{
    if ( const auto* psystemControl = ParentSystemController();
         psystemControl != nullptr )
    {
        // Note - we can only detect this fault at the Electrical System level - and only for V1
        return psystemControl->VesselWarnings().Contains( VesselWarningsFlagID::ECSBatteryCoolingNotOK );
    }
    // Don't know
    return false;
}


bool BatteryStringGroup::CoolerFuseIsNotOk() const
{
    if ( const auto* psystemControl = ParentSystemController();
         psystemControl != nullptr )
    {
        // Note - we can only detect this fault at the Electrical System level - and only for V1
        return psystemControl->FuseWarnings().ValueOr( {} ).Contains( FuseWarningsFlagID::CoolerFuseNotOK );
    }
    // Don't know
    return false;
}

bool BatteryStringGroup::V1ConverterFuseIsNotOk() const
{
    return _dcdcConverter.V1FuseState() == HamJet::Types::HJTypes::Discrete::Off;
}

bool BatteryStringGroup::HasConnectionPreventingFault() const
{
    // V1: Connection prevented if:
    // - Any faults
    // - Any lost comms warnings
    // - The converter is tripped, in local, or has a CAN failure
    {
        static constexpr EnergyStorageSystemWarningFlagID lostCommsWarnings[] =
        {
            EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning,
            EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning
        };
        static constexpr V1ConverterStatusFlagID converterUnavailableFlags[] =
        {
            V1ConverterStatusFlagID::CANFailure,
            V1ConverterStatusFlagID::LocalControl,
            V1ConverterStatusFlagID::Tripped
        };
        if ( !_v1Faults.Value( {} ).IsEmpty() ||
             _v1Warnings.Value( {} ).ContainsAny( lostCommsWarnings ) ||
             _dcdcConverter.V1Status().ContainsAny( converterUnavailableFlags ) )
        {
            return true;
        }
        // else: No V1 connection preventing faults (either OK or NotFitted). Continue.
    }

    // V2: Connection prevented if:
    // PENDING - May need to refine these criteria
    // - Any faults
    // - Any lost comms warnings
    // - The converter is tripped, not ready to run, or has a CAN failure
    // - Comms or fuse are not OK
    {
        static constexpr V2DCDCConverterStatusFlagID converterUnavailableFlags[] =
        {
            V2DCDCConverterStatusFlagID::Tripped,
        };
        static constexpr V2DCDCConverterStatusFlagID converterRequiredFlags[] =
        {
            V2DCDCConverterStatusFlagID::CommunicationOK,
            V2DCDCConverterStatusFlagID::FuseOK,
            V2DCDCConverterStatusFlagID::ReadyToRun,
        };
        static constexpr BatteryStringGroupWarningFlagID lostCommsWarnings[] =
        {
            BatteryStringGroupWarningFlagID::CommunicationTimeout,
        };

        if ( !_v2Faults.Value( {} ).IsEmpty() ||
             _v2Warnings.Value( {} ).ContainsAny( lostCommsWarnings ) ||
             ( _dcdcConverter.V2StatusIsFitted() &&
               ( !_dcdcConverter.V2Status().ContainsAll( converterRequiredFlags ) ||
                 _dcdcConverter.V2Status().ContainsAny( converterUnavailableFlags ) ) ) )
        {
            return true;
        }
        // else: No V2 connection preventing faults (either OK or NotFitted). Continue.
    }

    // No connection preventing faults detected, or we don't know
    return false;
}

bool BatteryStringGroup::CanBeConnected() const
{
    // We require Module State as a minimum. Other registers will be checked if fitted.
    if ( _v1ModuleState.IsFitted() )
    {
        return _v1ModuleState.Equals( V1ModuleState::Offline ) &&
               !HasConnectionPreventingFault();
    }
    else if ( _v2ModuleState.IsFitted() )
    {
        // Can be connected if the module is ReadyToStart or Standby, and not under manual control
        // Danfoss told us during commissioning that Converters need to be in "ReadyToStart" before they can be started.
        // This aligns with recent experience where Offline Modules do not connect.
        // PENDING: We possibly could remove the HasConnectionPreventingFault criteria, but would need to
        // double-check how the application code handles a scenario where CanBeConnected and HasConnectionPreventingFault are both true.
        // Note: Current understanding from Danfoss indicates that Standby means the Converter is already online but the contactor is open.
        // Considering it here therefore seems correct, but we aren't currently using this feature.
        const auto moduleState = _v2ModuleState.Value( V2StoreModuleState::Unknown );
        return ( moduleState == V2StoreModuleState::Standby ||
                 moduleState == V2StoreModuleState::ReadyToStart ) &&
                !_controlModule.ManualStatus().Contains( ModuleManualStatusFlagID::ManualControl ) &&
                !HasConnectionPreventingFault();
    }
    else
    {
        // No way to tell
        // Return true
        return true;
    }
}

MonitoredStatus BatteryStringGroup::InductorUTemperatureStatus() const
{
    // For V1, we only have one temperature (and one fault)
    // so report a fault for U/V/W if it is set - this only affects Aria
    return GetStatus( V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault,
                      V2DCDCConverterFaultFlagID::InductorUTemperatureFault,
                      V2DCDCConverterWarningFlagID::InductorUPt100Invalid,
                      V2DCDCConverterWarningFlagID::InductorUOverTemperature );
}

MonitoredStatus BatteryStringGroup::InductorVTemperatureStatus() const
{
    // For V1, we only have one temperature (and one fault)
    // so report a fault for U/V/W if it is set - this only affects Aria
    return GetStatus( V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault,
                      V2DCDCConverterFaultFlagID::InductorVTemperatureFault,
                      V2DCDCConverterWarningFlagID::InductorVPt100Invalid,
                      V2DCDCConverterWarningFlagID::InductorVOverTemperature );
}

MonitoredStatus BatteryStringGroup::InductorWTemperatureStatus() const
{
    // For V1, we only have one temperature (and one fault)
    // so report a fault for U/V/W if it is set - this only affects Aria
    return GetStatus( V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault,
                      V2DCDCConverterFaultFlagID::InductorWTemperatureFault,
                      V2DCDCConverterWarningFlagID::InductorWPt100Invalid,
                      V2DCDCConverterWarningFlagID::InductorWOverTemperature );
}

bool DanfossECS::BatteryStringGroup::VoltageSignalIsInvalid() const
{
    return _dcdcConverter.VoltageSignalIsInvalid();
}

bool DanfossECS::BatteryStringGroup::RedundantPowerSupplyFailure() const
{
    return _dcdcConverter.RedundantPowerSupplyFailure();
}

MonitoredStatus DanfossECS::BatteryStringGroup::GetStatus( V1ConverterFaultFlagID v1FaultFlag,
                                                           V2DCDCConverterFaultFlagID overTempFault,
                                                           V2DCDCConverterWarningFlagID pt100InvalidFault,
                                                           V2DCDCConverterWarningFlagID overTempWarning ) const
{
    if ( _dcdcConverter.Faults().Contains( v1FaultFlag ) ||
         _dcdcConverter.V2Faults().Contains( overTempFault ) ||
         _dcdcConverter.V2Warnings().Contains( pt100InvalidFault ) )
    {
        return MonitoredStatus::Alarm;
    }
    else if ( _dcdcConverter.V2Warnings().Contains( overTempWarning ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK, or we don't know
    return MonitoredStatus::OK;
}

const SystemControl* DanfossECS::BatteryStringGroup::ParentSystemController() const
{
    if ( _pparentSystem != nullptr )
    {
        if ( const auto* pelectricalSystem = _pparentSystem->ParentSystem();
             pelectricalSystem != nullptr )
        {
            return pelectricalSystem->SystemControl();
        }
    }
    return nullptr;
}
