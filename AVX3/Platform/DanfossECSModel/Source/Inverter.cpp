/// An inverter in the Danfoss ECS model
///
/// Inverters convert current from AC at one voltage to DC at another and vice-versa.
/// They are used between the DC-link and AC power consumers or sources such as
/// an electric machine, a hotel load, or a shore power connection. For large power consumers,
/// more than one inverter may be required.
///

#include "HamRTime/Collections/UnorderedFlatMap.h"

#include "DanfossECSModel/Inverter.h"
#include "DanfossECSModel/ElectricPropulsionLine.h"
#include "DanfossECSModel/ACHouseLoad.h"
#include "DanfossECSModel/Genset.h"
#include "DanfossECSModel/SystemControl.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "DanfossECSModel/Utilities.h"

using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;

using HamJet::RTE::Collections::UnorderedFlatMap;
using HamJet::Types::HJTypes::Discrete;
using HamJet::Types::HJTypes::SwitchState;
using HamJet::Types::HJTypes::OperationalStatus;
using HamJet::Types::HJTypes::MonitoredStatus;
using HamJet::Types::HJTypes::PropulsionLineLocation;

namespace
{
    // The different Inverter specialisations all have different types of Owners, but they all have a ParentSystem()
    // function in common, that we can use to access the Editron Control System responsible for all Inverters.
    template<typename OwnerT>
    const DanfossECSModel* GetModel( const OwnerT* powner )
    {
        if ( powner != nullptr )
        {
            return powner->ParentSystem();
        }
        return nullptr;
    }

    template<typename OwnerT>
    const EditronControlSystem* GetECS( const OwnerT* powner )
    {
        if ( const auto* pmodel = GetModel( powner );
             pmodel != nullptr )
        {
            static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
            return pmodel->EditronControlSystems().ItemIfExists( 0 );
        }
        return nullptr;
    }

    std::optional<VesselWarningsFlagID> V1RedundantPowerSupplyFaultFlag( HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        switch ( location )
        {
            case PropulsionLineLocation::PortOuter:
                return VesselWarningsFlagID::PSOuterPropInverter24VSupplyRedundancyFailure;
            case PropulsionLineLocation::StarboardOuter:
                return VesselWarningsFlagID::SBOuterPropInverter24VSupplyRedundancyFailure;
            default:
                // Not Supported!
                return {};
        }
    }

    std::optional<ECSWarningWord1FlagID> V2RedundantPowerSupplyFaultFlag( HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                                          HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        // This function assumes the Fullers layout, with a crossover.
        // Other layouts are not currently supported, because we don't know how they look.
        // The way these flags are defined by Danfoss are just not really nice to handle.
        // Note the Danfoss numbering scheme is Starboard->Port, not Port->Starboard like us.
        switch ( scope )
        {
            case HamJet::Types::HJTypes::ElectricalSystemScope::Port:
                // The Port ECS is responsible for Port Outer and Starboard Inner:
                switch ( location )
                {
                    case PropulsionLineLocation::PortOuter:
                        return ECSWarningWord1FlagID::Propulsion1InverterRedundantPowerSupplyFailure;
                    case PropulsionLineLocation::StarboardInner:
                        return ECSWarningWord1FlagID::Propulsion0InverterRedundantPowerSupplyFailure;
                    default:
                        // Not Supported!
                        return {};
                }
            case HamJet::Types::HJTypes::ElectricalSystemScope::Starboard:
                // The Starboard ECS is responsible for Port Inner and Starboard Outer:
                switch ( location )
                {
                    case PropulsionLineLocation::PortInner:
                        return ECSWarningWord1FlagID::Propulsion1InverterRedundantPowerSupplyFailure;
                    case PropulsionLineLocation::StarboardOuter:
                        return ECSWarningWord1FlagID::Propulsion0InverterRedundantPowerSupplyFailure;
                    default:
                        // Not Supported!
                        return {};
                }
            default:
                // Not Supported!
                return {};
        }
    }

    bool V1RedundantPowerSupplyFailure( const ElectricPropulsionLine* ppropulsionLine )
    {
        const auto* pmodel = GetModel( ppropulsionLine );
        if ( pmodel == nullptr )
        {
            return false;
        }

        // ppropulsionLine guaranteed non-null if pmodel is non-null
        const auto location = ppropulsionLine->Location();
        const auto v1Flag = V1RedundantPowerSupplyFaultFlag( location );
        if ( !v1Flag.has_value() )
        {
            // No implementation
            return false;
        }

        if ( const auto* psystemControl = pmodel->SystemControl();
             psystemControl == nullptr )
        {
            return false;
        }
        else
        {
            return psystemControl->VesselWarnings().Contains( v1Flag.value() );
        }
    }

    bool V2RedundantPowerSupplyFailure( const ElectricPropulsionLine* ppropulsionLine )
    {
        const auto* pmodel = GetModel( ppropulsionLine );
        if ( pmodel == nullptr )
        {
            return false;
        }
        // ppropulsionLine guaranteed non-null if pmodel is non-null
        const auto location = ppropulsionLine->Location();
        const auto v2Flag = V2RedundantPowerSupplyFaultFlag( pmodel->Scope(), location );
        if ( !v2Flag.has_value() )
        {
            // No implementation
            return false;
        }

        if ( const auto* pecs = GetECS( ppropulsionLine );
             pecs != nullptr )
        {
            return pecs->ECSWarningWord1().ValueOr( {} ).Contains( v2Flag.value() );
        }
        return false;
    }

    std::optional<ECSWarningWord2FlagID> LocalControlEStopLineFaultFlag( const ElectricPropulsionLine* ppropulsionLine )
    {
        const DanfossECSModel* pmodel = GetModel( ppropulsionLine );
        if ( pmodel == nullptr )
        {
            return {};
        }
        const auto scope = pmodel->Scope();
        // ppropulsionLine guaranteed non-null if pmodel is non-null
        const auto location = ppropulsionLine->Location();

        // This function assumes the Fullers layout, with a crossover.
        // Other layouts are not currently supported, because we don't know how they look.
        // The way these flags are defined by Danfoss are just not really nice to handle.
        // Note the Danfoss numbering scheme is Starboard->Port, not Port->Starboard like us.
        switch ( scope )
        {
            case HamJet::Types::HJTypes::ElectricalSystemScope::Port:
                // The Port ECS is responsible for Port Outer and Starboard Inner:
                switch ( location )
                {
                    case PropulsionLineLocation::PortOuter:
                        return ECSWarningWord2FlagID::Propulsion1InverterLocalControlEmergencyStopLineFault;
                    case PropulsionLineLocation::StarboardInner:
                        return ECSWarningWord2FlagID::Propulsion0InverterLocalControlEmergencyStopLineFault;
                    default:
                        // Not Supported!
                        return {};
                }
            case HamJet::Types::HJTypes::ElectricalSystemScope::Starboard:
                // The Starboard ECS is responsible for Port Inner and Starboard Outer:
                switch ( location )
                {
                    case PropulsionLineLocation::PortInner:
                        return ECSWarningWord2FlagID::Propulsion1InverterLocalControlEmergencyStopLineFault;
                    case PropulsionLineLocation::StarboardOuter:
                        return ECSWarningWord2FlagID::Propulsion0InverterLocalControlEmergencyStopLineFault;
                    default:
                        // Not Supported!
                        return {};
                }
            default:
                // Not Supported!
                return {};
        }
    }
}
bool Inverter::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _status ) &&
        visitor.Visit( _highestTemperature ) &&
        visitor.Visit( _faults1 ) &&
        visitor.Visit( _faults2 ) &&
        visitor.Visit( _v1warnings ) &&
        visitor.Visit( _junctionTemperature ) &&
        visitor.Visit( _basePlateTemperature ) &&
        visitor.Visit( _state ) &&
        visitor.Visit( _inverterStatus ) &&
        visitor.Visit( _warnings2 ) &&
        visitor.Visit( _warnings1 );

    return keepHosting;
}

OperationalStatus Inverter::OperationalStatus() const
{
    return Utilities::GetStatus( _state.DiscretionaryValue(), _status.DiscretionaryValue() );
}

bool Inverter::HasFault() const
{
    // V1 Style
    // Don't want to report motor faults here
    if ( Faults1().ContainsAnyExcept( V1MotorFaults1 ) ||
         Faults2().ContainsAnyExcept( V1MotorFaults2 ) ||
         Status().Contains( V1ConverterStatusFlagID::Tripped ) )
    {
        return true;
    }

    // V2 Style
    if ( InverterState().Equals( V2ConverterState::Tripped ) )
    {
        return true;
    }

    // Note - derived Inverter classes will also check for
    //        faults in their own function-specific registers

    return false;
}

MonitoredStatus Inverter::HighestTemperatureStatus() const
{
    // V1 Only:
    if ( Faults2().Contains( InverterFault2FlagID::InverterOverTemperatureFault ) )
    {
        return MonitoredStatus::Alarm;
    }
    else if ( V1InverterWarnings().Contains( V1InverterWarningFlagID::InverterOverTemperatureWarning ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

bool PropulsionInverter::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    return Inverter::Host( visitor ) &&
           visitor.Visit( _propulsionInverterStatus ) &&
           visitor.Visit( _v2faults );
}

void PropulsionInverter::SetParent( ElectricPropulsionLine& parent )
{
    _powner = &parent;
    parent.AddInverter( *this );
}

bool PropulsionInverter::HasFault() const
{
    // V2 Style
    if ( !V2InverterFaults().IsEmpty() )
    {
        return true;
    }

    // V1 checks handled by the base class

    // Additional checks:
    if ( RedundantPowerSupplyFailure() || EmergencyStopInputFailure() )
    {
        return true;
    }

    return Inverter::HasFault();
}

bool PropulsionInverter::IsInLocal() const
{
    // V2 Style
    if ( PropulsionInverterStatus().Contains( PropulsionInverterStatusFlagID::LocalControl ) )
    {
        return true;
    }

    // V1 Style
    if ( Status().Contains( V1ConverterStatusFlagID::LocalControl ) )
    {
        return true;
    }

    return false;
}

Discrete PropulsionInverter::FuseState() const
{
    Discrete fuse = Discrete::NotFitted;

    UnorderedFlatMap<PropulsionLineLocation, FuseStatusFlagID, 2> v1FlagsMap
    {
        { PropulsionLineLocation::PortOuter, FuseStatusFlagID::PSPropInverterFuseStatus },
        { PropulsionLineLocation::StarboardOuter, FuseStatusFlagID::SBPropInverterFuseStatus }
    };

    // Note - we use status flags here, as the fault flags will latch.
    // http://hamctl/trac/ticket/10507
    // Take care to use the Fault flags if reporting a Fault, rather than re-using the FuseState.

    // V2 Style
    if ( const auto& status = _propulsionInverterStatus.DiscretionaryValue();
         !status.IsNotFitted() )
    {
        if( status.HasValue() )
        {
            fuse = status.Value().Contains( PropulsionInverterStatusFlagID::FuseOK ) ?
                   Discrete::On :
                   Discrete::Off;
        }
        else
        {
            // Should know but we don't
            fuse = Discrete::Error;
        }
    }
    // V1 Style
    else
    {
        fuse = V1FuseState();
    }
    // else leave at NotFitted

    return fuse;
}

Discrete PropulsionInverter::V1FuseState() const
{
    Discrete status = Discrete::NotFitted;

    UnorderedFlatMap<PropulsionLineLocation, FuseStatusFlagID, 2> v1FlagsMap
    {
        { PropulsionLineLocation::PortOuter, FuseStatusFlagID::PSPropInverterFuseStatus },
        { PropulsionLineLocation::StarboardOuter, FuseStatusFlagID::SBPropInverterFuseStatus }
    };

    // For V1 have to look up via System Control registers
    if ( _powner == nullptr || _powner->ParentSystem() == nullptr ||
         _powner->ParentSystem()->SystemControl() == nullptr )
    {
        // Can't find SystemControl - leave as NotFitted
    }
    else if ( const auto& fuseStatus = _powner->ParentSystem()->SystemControl()->FuseStatus();
              !fuseStatus.IsNotFitted() )
    {
        if( const auto* pflag = v1FlagsMap.At( _powner->Location() );
            pflag != nullptr )
        {
            if( fuseStatus.HasValue() )
            {
                // Danfoss asserts the <location>InverterFuseStatus when the fuse is ready to conduct current.
                status = (fuseStatus.Value().Contains( *pflag )) ?
                    Discrete::On :
                    Discrete::Off;
            }
            else
            {
                // Should know but we don't
                status = Discrete::Error;
            }
        }
        // else register is fitted, but we don't havbe a mapping for this location - leave at NotFitted
    }
    // else leave at NotFitted

    return status;
}

SwitchState PropulsionInverter::DisconnectorState() const
{
    // PENDING - FPH - The Error Controller should probably just check this function for a single source of truth...

    if ( _powner == nullptr || _powner->ParentSystem() == nullptr )
    {
        return SwitchState::NotFitted;
    }
    const auto* psystemControl = _powner->ParentSystem()->SystemControl();
    if ( psystemControl == nullptr || !psystemControl->ACIsolatorStatusIsFitted() )
    {
        return SwitchState::NotFitted;
    }

    // No V2 Style as the Fullers vessels do not have AC Isolators

    // V1 Style
    static constexpr UnorderedFlatMap<PropulsionLineLocation, ACIsolatorStatusFlagID, 2> flagsMap
    {
        { PropulsionLineLocation::PortOuter, ACIsolatorStatusFlagID::ECSPSOuterPropACIsolatorClosed },
        { PropulsionLineLocation::StarboardOuter, ACIsolatorStatusFlagID::ECSSBOuterPropACIsolatorClosed }
    };
    // Note: V1 only supports Port Outer and Starboard Outer, and will return NotFitted if asked for other locations

    SwitchState status = SwitchState::NotFitted;
    if ( const auto* pflag = flagsMap.At( _powner->Location() );
        pflag != nullptr )
    {
        status = ( _powner->ParentSystem()->SystemControl()->ACIsolatorStatus().Contains(*pflag) ) ?
                 SwitchState::Closed : SwitchState::Open;
    }

    return status;
}

MonitoredStatus PropulsionInverter::JunctionTemperatureStatus() const
{
    if ( V2InverterFaults().Contains( V2ElectricMachineInverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the junction temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::JunctionOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

MonitoredStatus PropulsionInverter::BasePlateTemperatureStatus() const
{
    if ( V2InverterFaults().Contains( V2ElectricMachineInverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the base plate temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::BasePlateOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

bool PropulsionInverter::RedundantPowerSupplyFailure() const
{
    // We want to access this via the Electric Propulsion-Line Model, but actually the registers are owned elsewhere.
    // Defer to helper functions to access the correct registers elsewhere in the model, based on our Location.
    return V1RedundantPowerSupplyFailure( _powner ) ||
           V2RedundantPowerSupplyFailure( _powner );
}

bool PropulsionInverter::EmergencyStopInputFailure() const
{
    // We want to access this via the Electric Propulsion-Line Model, but actually the registers are owned elsewhere.
    // The flag we need depends on our Location and the Scope of the Electrical System.
    const auto v2Flag = LocalControlEStopLineFaultFlag( _powner );
    if ( !v2Flag.has_value() )
    {
        // No implementation
        return false;
    }

    if ( const auto* pecs = GetECS( _powner );
         pecs != nullptr )
    {
        return pecs->ECSWarningWord2().Contains( v2Flag.value() );
    }
    return false;
}

bool PropulsionInverter::PropulsionPowerLimitIsActive() const
{
    static constexpr V1InverterWarningFlags v1Warnings(
    {
        V1InverterWarningFlags::EnumT::InverterPowerLimitedWarning
    } );
    static constexpr V2InverterWarning1Flags v2Warnings(
    {
        V2InverterWarning1Flags::EnumT::Derating
    } );
    static constexpr PropulsionInverterStatusFlags v2Status(
    {
        PropulsionInverterStatusFlags::EnumT::DCUnderVoltageLimitActive,
        PropulsionInverterStatusFlags::EnumT::ThermalCurrentLimitActive
    } );
    return V1InverterWarnings().ContainsAny( v1Warnings ) ||
           V2InverterWarnings().ContainsAny( v2Warnings ) ||
           PropulsionInverterStatus().ContainsAny( v2Status );
}

void HouseInverter::SetParent( ACHouseLoad& parent )
{
    _powner = &parent;
    parent.AddInverter( *this );
}

bool HouseInverter::Host( IVisitor<IModelItem&>& visitor )
{
    return Inverter::Host( visitor ) &&
        visitor.Visit( _houseInverterStatus ) &&
        visitor.Visit( _v2faults1 ) &&
        visitor.Visit( _v2faults2 );
}

bool HouseInverter::HasFault() const
{
    // V2 Style
    if ( !V2Faults1().IsEmpty() || !V2Faults2().IsEmpty() )
    {
        return true;
    }

    if ( RedundantPowerSupplyFailure() )
    {
        return true;
    }

    return Inverter::HasFault();
}

bool HouseInverter::IsInLocal() const
{
    // V2 Style
    if ( HouseInverterStatus().Contains( HouseInverterStatusFlagID::LocalControl ) )
    {
        return true;
    }

    // V1 Style
    if ( Status().Contains( V1ConverterStatusFlagID::LocalControl ) )
    {
        return true;
    }

    return false;
}

Discrete HouseInverter::FuseState() const
{
    Discrete fuse = Discrete::NotFitted;
    // Note - we use status flags here, as the fault flags will latch.
    // http://hamctl/trac/ticket/10507
    // Take care to use the Fault flags if reporting a Fault, rather than re-using the FuseState.

    // V2 Style
    if ( const auto& status = _houseInverterStatus.DiscretionaryValue();
         !status.IsNotFitted() )
    {
        if ( status.HasValue() )
        {
            fuse = status.Value().Contains( HouseInverterStatusFlagID::FuseOK ) ?
                   Discrete::On :
                   Discrete::Off;
        }
        else
        {
            // Should know but we don't
            fuse = Discrete::Error;
        }
    }
    // else leave at NotFitted

    // No V1 for House

    return fuse;
}

MonitoredStatus HouseInverter::JunctionTemperatureStatus() const
{
    if ( V2Faults1().Contains( V2HouseLoadInverterFault1FlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the junction temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::JunctionOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

MonitoredStatus HouseInverter::BasePlateTemperatureStatus() const
{
    if ( V2Faults1().Contains( V2HouseLoadInverterFault1FlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the base plate temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::BasePlateOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

bool HouseInverter::RedundantPowerSupplyFailure() const
{
    if ( const auto* pecs = GetECS( _powner );
         pecs != nullptr )
    {
        return pecs->ECSWarningWord1().ValueOr( {} ).Contains( ECSWarningWord1FlagID::HotelInverterRedundantPowerSupplyFailure );
    }
    return false;
}

void GensetInverter::SetParent( Genset& parent )
{
    _powner = &parent;
    parent.AddInverter( *this );
}

bool GensetInverter::Host( IVisitor<IModelItem&>& visitor )
{
    return Inverter::Host( visitor ) &&
        visitor.Visit( _gensetInverterStatus ) &&
        visitor.Visit( _v2faults );
}

bool GensetInverter::HasFault() const
{
    // V2 Style
    // #10503 (http://hamctl/trac/ticket/10503)
    if ( !V2InverterFaults().IsEmpty() ||
         GensetInverterStatus().Contains( GensetInverterStatusFlagID::ThermalCurrentLimitActive ) )
    {
        return true;
    }

    if ( RedundantPowerSupplyFailure() || DCCurrentSensorSignalIsInvalid() )
    {
        return true;
    }

    return Inverter::HasFault();
}

bool GensetInverter::IsInLocal() const
{
    // V2 Style
    if ( GensetInverterStatus().Contains( GensetInverterStatusFlagID::LocalControl ) )
    {
        return true;
    }
    // V1 Style
    if ( Status().Contains( V1ConverterStatusFlagID::LocalControl ) )
    {
        return true;
    }
    return false;
}

Discrete GensetInverter::FuseState() const
{
    Discrete fuse = Discrete::NotFitted;

    // Note - we use status flags here, as the fault flags will latch.
    // http://hamctl/trac/ticket/10507
    // Take care to use the Fault flags if reporting a Fault, rather than re-using the FuseState.

    // V2 Style
    if ( const auto& faults = _gensetInverterStatus.DiscretionaryValue();
         !faults.IsNotFitted() )
    {
        if ( faults.HasValue() )
        {
            fuse = faults.Value().Contains( GensetInverterStatusFlagID::FuseOK ) ?
                   Discrete::On :
                   Discrete::Off;
        }
        else
        {
            // Should know but we don't
            fuse = Discrete::Error;
        }
    }
    // else leave at NotFitted

    // No V1 for Genset

    return fuse;
}

MonitoredStatus GensetInverter::JunctionTemperatureStatus() const
{
    if ( V2InverterFaults().Contains( V2ElectricMachineInverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the junction temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::JunctionOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

MonitoredStatus GensetInverter::BasePlateTemperatureStatus() const
{
    if ( V2InverterFaults().Contains( V2ElectricMachineInverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the base plate temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2InverterWarnings().Contains( V2InverterWarning1FlagID::BasePlateOverTemperature ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

bool GensetInverter::RedundantPowerSupplyFailure() const
{
    if ( const auto* pecs = GetECS( _powner );
         pecs != nullptr )
    {
        return pecs->ECSWarningWord1().ValueOr( {} ).Contains( ECSWarningWord1FlagID::GeneratorInverterRedundantPowerSupplyFailure );
    }
    return false;
}

bool GensetInverter::DCCurrentSensorSignalIsInvalid() const
{
    if ( const auto* pecs = GetECS( _powner );
         pecs != nullptr )
    {
        if ( pecs->IOWarningWord2().Contains( IOWarningWord2FlagID::GeneratorDCCurrentSignalInvalid ) )
        {
            return true;
        }
    }
    return false;
}

