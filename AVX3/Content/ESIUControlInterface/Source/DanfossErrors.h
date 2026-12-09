/// Functions used internally to the Code-Gen DanfossErrorCheckers implementation.
///

#pragma once

#include "DanfossECSModelManager.h"
#include "Cyclers.h"
#include "DanfossECSTypes/Types.h"

namespace AVX3::DanfossErrors
{
    // The code-gen'd implementation for checking Danfoss errors depends on having a set of functions/overloads satisfying the following:
    // 1) A function to Find the relevant component, based on the Cycler type, for each Cycler
    // 2) An overload set of ContainsAny functions, one per Flag type

    // 1) Find functions to direct the Cycler type to the correct component:
    const HamJet::Models::System::DanfossECS::DanfossECSModel* Find( const ElectricalSystemCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        // We don't intend to support multiple Electrical Systems on a single ESIU, but if we ever did, this code would need to change.
        static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1,
                       "This code doesn't support multiple Electrical Systems per ESIU" );
        if ( cycler.Scope() != electricalSystemModel.Scope() )
        {
            // Should never happen, but just in case:
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
        return &electricalSystemModel;
    }

    const HamJet::Models::System::DanfossECS::DanfossECSModel* Find( const ElectricalControlSystemCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        // We don't intend to support multiple Electrical Systems on a single ESIU, but if we ever did, this code would need to change.
        static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1,
                       "This code doesn't support multiple Electrical Systems per ESIU" );
        if ( cycler.Scope() != electricalSystemModel.Scope() )
        {
            // Should never happen, but just in case:
            _DEBUG_ASSERT_( false );
            return nullptr;
        }

        return &electricalSystemModel;
    }

    const HamJet::Models::System::DanfossECS::DanfossECSModel* Find( const ShoreChargingSystemCycler& cycler )
    {
        // This function overload is not required for the desired functionality: this up-cast would already be performed automatically.
        // However, this is only logically valid as long as there is only one Shore Charging System per Electrical System.
        // So this function just provides a place for this comment and a static_assert.
        static_assert( ShoreChargingSystemCycler::MaximumCountPerInterface == ElectricalSystemCycler::MaximumCountPerInterface );
        return Find( static_cast<const ElectricalSystemCycler&>( cycler ) );
    }

    const HamJet::Models::System::DanfossECS::PropulsionInverter* Find( const PropulsionInverterCycler& cycler )
    {
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        if ( const auto* ppline = electricalSystemModel.FindElectricPropulsionLine( cycler.Location() );
             ppline != nullptr )
        {
            return ppline->Inverters().ItemIfExists( cycler.Instance() );
        }

        return nullptr;
    }

    const HamJet::Models::System::DanfossECS::ElectricPropulsionLine* Find( const ElectricPropulsionLineCycler& cycler )
    {
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        return electricalSystemModel.FindElectricPropulsionLine( cycler.Location() );
    }

    const HamJet::Models::System::DanfossECS::Genset* Find( const GensetCycler& cycler )
    {
        // Note: The GensetCycler Genset() instance is currently being ignored: It's always going to be 0 or None.
        // The Danfoss Model currently only supports up to a single Genset.
        const auto scope = cycler.Scope();
        if ( !HamJet::Types::IsValid( scope ) )
        {
            return nullptr;
        }
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        // PENDING - FBA2: For multiple Electrical System per ESIU support we'd need to find the Electrical System
        //           with the correct scope here.
        static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1,
                       "This code doesn't support multiple Electrical Systems per ESIU" );
        _DEBUG_ASSERT_( scope == electricalSystemModel.Scope() );

        return electricalSystemModel.Genset();
    }

    const HamJet::Models::System::DanfossECS::GensetInverter* Find( const GensetInverterCycler& cycler )
    {
        if ( const auto* pgenset = Find( static_cast<const GensetCycler&>( cycler ) );
             pgenset != nullptr )
        {
            return pgenset->Inverters().ItemIfExists( cycler.Inverter() );
        }
        return nullptr;
    }

    const HamJet::Models::System::DanfossECS::BatteryStringGroup* Find( const BatteryStringGroupCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        // PENDING - FBA2 - Use scope to determine which Electrical System to query
        static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1,
                       "This code doesn't support multiple Electrical Systems per ESIU" );
        _DEBUG_ASSERT_( cycler.Scope() == electricalSystemModel.Scope() );

        if ( const auto* pess = electricalSystemModel.EnergyStorageSystem();
             pess != nullptr )
        {
            return pess->BatteryStringGroups().ItemIfExists( cycler.StringGroup() );
        }
        return nullptr;
    }

    const HamJet::Models::System::DanfossECS::ACHouseLoad* Find( const HouseLoadCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }
        auto& electricalSystemModel = DanfossECSModelManager::Instance().SystemModel();
        return electricalSystemModel.ACHouseLoads().ItemIfExists( cycler.HouseLoad() );
    }

    const HamJet::Models::System::DanfossECS::HouseInverter* Find( const HouseLoadInverterCycler& cycler )
    {
        if ( const auto* phouseLoad = Find( static_cast<const HouseLoadCycler&>( cycler ) );
             phouseLoad != nullptr )
        {
            return phouseLoad->Inverters().ItemIfExists( cycler.Inverter() );
        }

        return nullptr;
    }

    // 2) ContainsAny functions to direct the Flags to the correct accessor function:
    bool ContainsAny( const HamJet::Models::System::DanfossECS::SystemControl& systemControl,
                      HamJet::Models::System::DanfossECS::VesselWarningsFlags flags )
    {
        return systemControl.VesselWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::SystemControl& systemControl,
                      HamJet::Models::System::DanfossECS::FuseWarningsFlags flags )
    {
        return systemControl.FuseWarnings().ValueOr( {} ).ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::EditronControlSystem& ecs,
                      HamJet::Models::System::DanfossECS::IOWarningWord1Flags flags )
    {
        return ecs.IOWarningWord1().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::EditronControlSystem& ecs,
                      HamJet::Models::System::DanfossECS::IOWarningWord2Flags flags )
    {
        return ecs.IOWarningWord2().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::EditronControlSystem& ecs,
                      HamJet::Models::System::DanfossECS::ECSWarningWord1Flags flags )
    {
        return ecs.ECSWarningWord1().ValueOr( {} ).ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::EditronControlSystem& ecs,
                      HamJet::Models::System::DanfossECS::ECSFaultFlags flags )
    {
        return ecs.ECSFaultWord().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset,
                      HamJet::Models::System::DanfossECS::EngineWarningFlags flags )
    {
        return genset.EngineWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset,
                      HamJet::Models::System::DanfossECS::EngineFaultFlags flags )
    {
        return genset.EngineFaults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset,
                      HamJet::Models::System::DanfossECS::GensetFaultFlags flags )
    {
        return genset.GeneratorFaults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset,
                      HamJet::Models::System::DanfossECS::GensetWarningFlags flags )
    {
        return genset.GeneratorWarnings().ContainsAny( flags );
    }

    // In this case, we actually check the Module State, not Flags, to direct a single Module State to the correct accessor function.
    // The Module State is not a Flags type, but we can write functions here and let generated code use them in basically the same way.
    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset,
                      HamJet::Types::DanfossECSTypes::GensetModuleState state )
    {
        return genset.ModuleState().Equals( state );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::GensetInverter& inverter,
                      HamJet::Models::System::DanfossECS::V2ElectricMachineInverterFaultFlags flags )
    {
        return inverter.V2InverterFaults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::GensetInverter& inverter,
                      HamJet::Models::System::DanfossECS::GensetInverterStatusFlags flags )
    {
        return inverter.GensetInverterStatus().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::InverterFault1Flags flags )
    {
        return inverter.Faults1().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::InverterFault2Flags flags )
    {
        return inverter.Faults2().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::V1InverterWarningFlags flags )
    {
        return inverter.V1InverterWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::V1ConverterStatusFlags flags )
    {
        return inverter.Status().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::V2InverterWarning1Flags flags )
    {
        return inverter.V2InverterWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::Inverter& inverter,
                      HamJet::Models::System::DanfossECS::V2InverterWarning2Flags flags )
    {
        return inverter.InverterWarnings2().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::PropulsionInverter& inverter,
                      HamJet::Models::System::DanfossECS::V2ElectricMachineInverterFaultFlags flags )
    {
        return inverter.V2InverterFaults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::PropulsionInverter& inverter,
                      HamJet::Models::System::DanfossECS::PropulsionInverterStatusFlags flags )
    {
        return inverter.PropulsionInverterStatus().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& propulsionLine,
                      HamJet::Models::System::DanfossECS::MotorFaultFlags flags )
    {
        return propulsionLine.MotorFaults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& propulsionLine,
                      HamJet::Models::System::DanfossECS::MotorWarningFlags flags )
    {
        return propulsionLine.MotorWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& propulsionLine,
                      HamJet::Models::System::DanfossECS::VesselRequirementsFlags flags )
    {
        return propulsionLine.VesselRequirements().ContainsAny( flags );
    }

    // In this case, we actually check the Module State, not Flags, to direct a single Module State to the correct accessor function.
    // The Module State is not a Flags type, but we can write functions here and let generated code use them in basically the same way.
    bool ContainsAny( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& propulsionLine,
                      HamJet::Types::DanfossECSTypes::PropulsionModuleState state )
    {
        return propulsionLine.V2ModuleState().Equals( state );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::ACHouseLoad& acHouseLoad,
                      HamJet::Models::System::DanfossECS::TransformerWarningFlags flags )
    {
        return acHouseLoad.TransformerWarnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::ACHouseLoad& acHouseLoad,
                      HamJet::Models::System::DanfossECS::TransformerFaultFlags flags )
    {
        return acHouseLoad.TransformerFaults().ContainsAny( flags );
    }

    // In this case, we actually check the Module State, not Flags, to direct a single Module State to the correct accessor function.
    // The Module State is not a Flags type, but we can write functions here and let generated code use them in basically the same way.
    bool ContainsAny( const HamJet::Models::System::DanfossECS::ACHouseLoad& acHouseLoad,
                      HamJet::Types::DanfossECSTypes::HotelModuleState state )
    {
        return acHouseLoad.ModuleState().Equals( state );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::HouseInverter& inverter,
                      HamJet::Models::System::DanfossECS::HouseInverterStatusFlags flags )
    {
        return inverter.HouseInverterStatus().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::HouseInverter& inverter,
                      HamJet::Models::System::DanfossECS::V2HouseLoadInverterFault1Flags flags )
    {
        return inverter.V2Faults1().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::HouseInverter& inverter,
                      HamJet::Models::System::DanfossECS::V2HouseLoadInverterFault2Flags flags )
    {
        return inverter.V2Faults2().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::EnergyStorageSystemWarningFlags flags )
    {
        return batteryStringGroup.V1Warnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,\
                      HamJet::Models::System::DanfossECS::EnergyStorageSystemFaultFlags flags )
    {
        return batteryStringGroup.V1Faults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::V1ConverterFaultFlags flags )
    {
        return batteryStringGroup.DCDCConverter().Faults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::V2DCDCConverterFaultFlags flags )
    {
        return batteryStringGroup.DCDCConverter().V2Faults().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::V2DCDCConverterWarningFlags flags )
    {
        return batteryStringGroup.DCDCConverter().V2Warnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::V2DCDCConverterStatusFlags flags )
    {
        return batteryStringGroup.DCDCConverter().V2Status().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::BatteryStringGroupWarningFlags flags )
    {
        return batteryStringGroup.V2Warnings().ContainsAny( flags );
    }

    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Models::System::DanfossECS::BatteryStringGroupFaultFlags flags )
    {
        return batteryStringGroup.V2Faults().ContainsAny( flags );
    }

    // In this case, we actually check the Module State, not Flags, to direct a single Module State to the correct accessor function.
    // The Module State is not a Flags type, but we can write functions here and let generated code use them in basically the same way.
    bool ContainsAny( const HamJet::Models::System::DanfossECS::BatteryStringGroup& batteryStringGroup,
                      HamJet::Types::DanfossECSTypes::V2StoreModuleState state )
    {
        return batteryStringGroup.V2ModuleState().Equals( state );
    }

    // We can check an Electric Propulsion-Line for any of the Inverter flags, by performing an `any_of`
    // across all of the Inverters it owns.
    // We don't want to enable this function for Flags that aren't owned by Propulsion-Line Inverters.
    template<typename FlagsT>
    bool ContainsAny( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& propulsionLine, FlagsT flags )
    {
        static_assert( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::InverterFault1Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::InverterFault2Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::V1InverterWarningFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::PropulsionInverterStatusFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::V2ElectricMachineInverterFaultFlags>,
                       "The provided Flag ID is not currently supported here" );
        return std::any_of( propulsionLine.Inverters().begin(),
                            propulsionLine.Inverters().end(),
                            [flags]( const auto& iterator )
                            {
                                return ContainsAny( iterator.Item(), flags );
                            } );
    }

    // We can check a Genset for any of the Inverter flags, by performing an `any_of`
    // across all of the Inverters it owns.
    // We don't want to enable this function for Flags that aren't owned by Genset Inverters.
    template<typename FlagsT>
    bool ContainsAny( const HamJet::Models::System::DanfossECS::Genset& genset, FlagsT flags )
    {
        static_assert( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::GensetInverterStatusFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::V2ElectricMachineInverterFaultFlags>,
                       "The provided Flag ID is not currently supported here" );
        return std::any_of( genset.Inverters().begin(),
                            genset.Inverters().end(),
                            [flags]( const auto& iterator )
                            {
                                return ContainsAny( iterator.Item(), flags );
                            } );
    }

    // We can check a House Load for any of the Inverter flags, by performing an `any_of`
    // across all of the Inverters it owns.
    // We don't want to enable this function for Flags that aren't owned by House Load Inverters.
    template<typename FlagsT>
    bool ContainsAny( const HamJet::Models::System::DanfossECS::ACHouseLoad& house, FlagsT flags )
    {
        static_assert( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::HouseInverterStatusFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::V2HouseLoadInverterFault1Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::V2HouseLoadInverterFault2Flags>,
                       "The provided Flag ID is not currently supported here" );
        return std::any_of( house.Inverters().begin(),
                            house.Inverters().end(),
                            [flags]( const auto& iterator )
                            {
                                return ContainsAny( iterator.Item(), flags );
                            } );
    }

    template<typename FlagsT>
    bool ContainsAny( const HamJet::Models::System::DanfossECS::DanfossECSModel& ecsModel, FlagsT flags )
    {
        static_assert( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::VesselWarningsFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::FuseWarningsFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::EnergyStorageSystemWarningFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::IOWarningWord1Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::IOWarningWord2Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::ECSWarningWord1Flags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::PowerplantNotificationFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::ECSFaultFlags>,
                       "Not yet implemented, or unsupported Flags type" );

        if constexpr ( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::VesselWarningsFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::FuseWarningsFlags> ||
                       std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::PowerplantNotificationFlags> )
        {
            const auto* psystemControl = ecsModel.SystemControl();
            if ( psystemControl != nullptr )
            {
                return ContainsAny( *psystemControl, flags );
            }
        }
        else if constexpr ( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::EnergyStorageSystemWarningFlags> )
        {
            // Backwards compatibility support only.
            // For Aria, the vessel-wide Battery Comms flag is lumped in with the ESS Warning flag.
            // So we need to allow access to the first (only) BSC's flags directly from the top-level Model.
            auto* pess = ecsModel.EnergyStorageSystem();
            if ( pess == nullptr || pess->BatteryStringGroups().Count() == 0 )
            {
                return false;
            }
            return ContainsAny( pess->BatteryStringGroups().Item( 0 ), flags );
        }
        else if constexpr ( std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::IOWarningWord1Flags> ||
                            std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::IOWarningWord2Flags> ||
                            std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::ECSWarningWord1Flags> ||
                            std::is_same_v<FlagsT, HamJet::Models::System::DanfossECS::ECSFaultFlags> )
        {
            // ECSWarnings2Flag could be supported here too, but is currently unnecessary.
            static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumEditronControlSystems == 1 );
            const auto* pecs = ecsModel.EditronControlSystems().ItemIfExists( 0 );
            if ( pecs == nullptr )
            {
                return false;
            }
            return ContainsAny( *pecs, flags );
        }
        // else: static_assert

        return false;
    }
}
