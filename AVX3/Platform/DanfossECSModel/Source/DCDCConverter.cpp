/// A DC-DC converter in the Danfoss ECS model
///
/// DC-DC converters convert current from DC at one voltage to DC at another.
/// They are used between the DC-link and the batteries and DC house loads.
///

#include "DanfossECSModel/DCDCConverter.h"
#include "DanfossECSModel/BatteryStringGroup.h"
#include "DanfossECSModel/EnergyStorageSystem.h"
#include "DanfossECSModel/SystemControl.h"

#include "DanfossECSModel/Utilities.h"
#include "DanfossECSModel/DanfossECSModel.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::DanfossECSTypes;

using HamJet::Types::HJTypes::MonitoredStatus;
using HamJet::Types::HJTypes::OperationalStatus;
using HamJet::Types::HJTypes::Discrete;

namespace
{
    const EditronControlSystem* GetECS( const BatteryStringGroup* pbatteryStringGroup )
    {
        if ( const auto* pess = pbatteryStringGroup->ParentSystem();
             pess != nullptr )
        {
            if ( const auto pmodel = pess->ParentSystem();
                 pmodel != nullptr )
            {
                static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
                return pmodel->EditronControlSystems().ItemIfExists( 0 );
            }
        }
        return nullptr;
    }

    std::optional<IOWarningWord1FlagID> VoltageSignalInvalidFlagID( uint8_t stringGroupIndexInSystem )
    {
        // The convention we have chosen is that Energy Storage System indices are always Aft->Fore.
        // The naval architect's design for F2569 on the other hand results in the opposite convention when it comes to the Danfoss labels,
        // where the lowest numbers (201/202) are Fore, and the highest (223/224) are Aft.
        // The DanfossECSLayoutMap.xml that is used to build this Model has been created from the Danfoss Signal List with this in mind,
        // so that index=0 corresponds to 223/224 (Aft-most) and index=11 corresponds to 201/202 (Fore-most).
        // The flags in this register are still based on the Danfoss labels, i.e. 201/202"EnergyStorage0" maps to 201/202, and "EnergyStorage11" to 223/224.
        // So we need to invert the meaning here to maintain the consistent Aft->Fore based index convention.
        // PENDING: This may need to become more flexible for future configurations if the Danfoss/ship's architect convention differs.
        switch ( stringGroupIndexInSystem )
        {
            case 0:
                return IOWarningWord1FlagID::EnergyStorage11VoltageSignalInvalid;
            case 1:
                return IOWarningWord1FlagID::EnergyStorage10VoltageSignalInvalid;
            case 2:
                return IOWarningWord1FlagID::EnergyStorage9VoltageSignalInvalid;
            case 3:
                return IOWarningWord1FlagID::EnergyStorage8VoltageSignalInvalid;
            case 4:
                return IOWarningWord1FlagID::EnergyStorage7VoltageSignalInvalid;
            case 5:
                return IOWarningWord1FlagID::EnergyStorage6VoltageSignalInvalid;
            case 6:
                return IOWarningWord1FlagID::EnergyStorage5VoltageSignalInvalid;
            case 7:
                return IOWarningWord1FlagID::EnergyStorage4VoltageSignalInvalid;
            case 8:
                return IOWarningWord1FlagID::EnergyStorage3VoltageSignalInvalid;
            case 9:
                return IOWarningWord1FlagID::EnergyStorage2VoltageSignalInvalid;
            case 10:
                return IOWarningWord1FlagID::EnergyStorage1VoltageSignalInvalid;
            case 11:
                return IOWarningWord1FlagID::EnergyStorage0VoltageSignalInvalid;
            default:
                // Not supported!
                return {};
        }
    }

    std::optional<ECSWarningWord1FlagID> RedundantPowerSupplyFailureFlagID( uint8_t stringGroupIndexInSystem, uint8_t totalStringGroupCount )
    {
        if ( totalStringGroupCount == 12 )
        {
            // Assume Fuller's Layout: This may be generalised or parameterised differently in future, but for now just what we need:
            // Danfoss Numbering and grouping ( Odd numbers are Stbd, Even is Port, can be read as 2[A]/[B], i.e. 201/3 is 1 & 3 )
            // Stbd: <--Fore [201/3, 205/7, 209/11] & [213/15, 217/19, 221/23] Aft -->
            // Port: <--Fore [202/4, 206/8, 210/12] & [214/16, 218/20, 222/24] Aft -->
            // So, the Fore-most 3 are in one group, and the Aft-most 3 are in the other.
            // We have a single redundancy alarm for each group of 3 Local Cabinets (2 converters each), so there are 2 per side of the vessel.
            // Mapped to the Aft->Fore based index convention:
            // Starting from the Fore:
            //    201/203 to indices 11 & 10
            //    205/207 to indices 9 & 8
            //    209/211 to indices 7 & 6
            // and so on, until
            //    221/223 to indices 1 & 0,
            // at the Aft.
            // The same applies to the Port side, just with the even number Danfoss labels.
            // Because the Danfoss type naming for F2569 follows a Fore->Aft convention,
            // "Group 0" the Fore-most set of 3 cabinets/6 string groups, and "Group 1" is the Aft-most set of 6 string groups.
            // This means 0 to 5 (inclusive) corresponds to the Aft-most group of 6, which is "Group 1" according to Danfoss,
            // and 6 to 11 (inclusive) corresponds to the Fore-most "Group 0".
            return ( stringGroupIndexInSystem < 6 ) ?
                ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure :
                ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure;
        }
        // PENDING: Unknown mapping
        return {};
    }
}

bool DCDCConverter::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _v1Status ) &&
        visitor.Visit( _highestTemperature ) &&
        visitor.Visit( _v1Faults ) &&
        visitor.Visit( _junctionTemperature ) &&
        visitor.Visit( _basePlateTemperature ) &&
        visitor.Visit( _v2status ) &&
        visitor.Visit( _v2faults ) &&
        visitor.Visit( _v2warnings ) &&
        visitor.Visit( _voltage ) &&
        visitor.Visit( _state );

    return keepHosting;
}

OperationalStatus DCDCConverter::OperationalStatus() const
{
    return Utilities::GetStatus( _state.DiscretionaryValue(), _v1Status.DiscretionaryValue() );
}

bool DCDCConverter::HasFault() const
{
    // V1 Style
    if ( !Faults().IsEmpty() ||
         V1Status().Contains( V1ConverterStatusFlagID::Tripped ) )
    {
        return true;
    }

    // V2 Style
    if ( !V2Faults().IsEmpty() ||
         State().Equals( V2ConverterState::Tripped ) )
    {
        return true;
    }

    if ( VoltageSignalIsInvalid() || RedundantPowerSupplyFailure() )
    {
        return true;
    }

    return false;
}

bool DCDCConverter::IsInLocal() const
{
    // No local control for Danfoss DC-DC Converters
    return false;
}

Discrete DCDCConverter::FuseState() const
{
    Discrete fuse = Discrete::NotFitted;

    // Note - we use status flags here, as the fault flags will latch.
    // http://hamctl/trac/ticket/10507
    // Take care to use the Fault flags if reporting a Fault, rather than re-using the FuseState.

    // V2 Style
    if ( const auto& status = _v2status.DiscretionaryValue();
         !status.IsNotFitted() )
    {
        if ( status.HasValue() )
        {
            fuse = status.Value().Contains( V2DCDCConverterStatusFlagID::FuseOK ) ?
                   Discrete::On :
                   Discrete::Off;
        }
        else
        {
            // Should know but we don't
            fuse = Discrete::Error;
        }
    }
    else
    {
        fuse = V1FuseState();
    }

    return fuse;
}

Discrete DCDCConverter::V1FuseState() const
{
    Discrete status = Discrete::NotFitted;

    if ( _psystemControl == nullptr )
    {
        // Leave as NotFitted
    }
    else if ( const auto& fuseWarnings = _psystemControl->FuseWarnings();
              !fuseWarnings.IsNotFitted() )
    {
        if ( fuseWarnings.HasValue() )
        {
            status = ( fuseWarnings.Value().Contains( FuseWarningsFlagID::BatteryFuseNotOK ) ) ?
                Discrete::Off :
                Discrete::On;
        }
        else
        {
            // Should know but we don't
            status = Discrete::Error;
        }
    }
    return status;
}

MonitoredStatus DCDCConverter::JunctionTemperatureStatus() const
{
    if ( V2Faults().Contains( V2DCDCConverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the junction temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2Warnings().Contains( V2DCDCConverterWarningFlagID::JunctionTemperatureWarning ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

MonitoredStatus DCDCConverter::BasePlateTemperatureStatus() const
{
    if ( V2Faults().Contains( V2DCDCConverterFaultFlagID::OverTemperature ) )
    {
        // PENDING - annoyingly Danfoss don't provide us with a separate flag for the base plate temperature fault
        // even though they do provide separate warnings. Either need to persuade Danfoss to add these
        // or add parameters.
        return MonitoredStatus::Alarm;
    }
    else if ( V2Warnings().Contains( V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

MonitoredStatus DCDCConverter::HighestTemperatureStatus() const
{
    // V1 Only:
    if ( Faults().Contains( V1ConverterFaultFlagID::ConverterOverTemperatureFault ) )
    {
        return MonitoredStatus::Alarm;
    }
    else if ( _pbatteryStringGroup != nullptr &&
              _pbatteryStringGroup->V1Warnings().Contains( EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK or no relevant registers fitted
    return MonitoredStatus::OK;
}

bool DCDCConverter::VoltageSignalIsInvalid() const
{
    if ( const auto* pecs = GetECS( _pbatteryStringGroup );
         pecs != nullptr )
    {
        // If pecs is non-null, _pbatteryStringGroup is guaranteed to be non-null
        if ( const auto flagID = VoltageSignalInvalidFlagID( _pbatteryStringGroup->IndexInSystem() );
             flagID.has_value() )
        {
            return pecs->IOWarningWord1().Contains( flagID.value() );
        }
    }
    return false;
}

bool DCDCConverter::RedundantPowerSupplyFailure() const
{
    if ( const auto* pecs = GetECS( _pbatteryStringGroup );
         pecs != nullptr )
    {
        // If pecs is non-null, _pbatteryStringGroup and ParentSystem() are both guaranteed to be non-null
        if ( const auto flagID = RedundantPowerSupplyFailureFlagID( _pbatteryStringGroup->IndexInSystem(),
                                                                    _pbatteryStringGroup->ParentSystem()->BatteryStringGroups().Count() );
             flagID.has_value() )
        {
            return pecs->ECSWarningWord1().ValueOr( {} ).Contains( flagID.value() );
        }
    }
    return false;
}
