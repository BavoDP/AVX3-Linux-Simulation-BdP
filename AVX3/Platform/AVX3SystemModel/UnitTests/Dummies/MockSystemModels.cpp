
#include "MockSystemModels.h"

namespace HamJet::Models::SystemModels::AVX3::MockSystemModels
{
    void AddArea( SystemModel& systemModel,
                  Area& area )
    {
        area.SetParentSystem( systemModel );
    }

    void AddControlStation( ControlStation& controlStation,
                            Area& area )
    {
        controlStation.SetParentArea( area );
    }

    void AddOperatingPosition( OperatingPosition& operatingPosition,
                               ControlStation& controlStation )
    {
        operatingPosition.SetParentControlStation( controlStation );
    }

    void AddControlSet( StandardControlSet& controlSet,
                        OperatingPosition& operatingPosition )
    {
        controlSet.SetParentOperatingPosition( operatingPosition );
    }

    void AddControlSet( ThreeAxisControlSet& controlSet,
                        OperatingPosition& operatingPosition )
    {
        controlSet.SetParentOperatingPosition( operatingPosition );
    }

    void AddOperatorHMI( SystemModel& systemModel,
                         OperatorHMI& operatorHMI,
                         OperatingPosition& operatingPosition )
    {
        if ( operatorHMI.Role == HamJet::Types::AVX3Types::OperatorHMIRole::ExternalAssociated )
        {
            operatingPosition.SetAssociatedOperatorHMI( operatorHMI );
            operatingPosition.SetAssociatedOperatorHMIIsFitted( true );
        }
        else
        {
            operatingPosition.AddOperatorHMI( operatorHMI );
        }
        operatorHMI.AddToModel( systemModel );
    }

    void AddFireFightingControlSet( FireFightingControlSet& fifiControlSet,
        ControlStation& controlStation,
        HamJet::Types::HJTypes::PropulsionLineLocation targetLocation )
    {
        fifiControlSet.SetParentControlStation( controlStation );
        fifiControlSet.SetTargetPropulsionLine( targetLocation );
    }

    void AddPropulsionLine( SystemModel& systemModel, PropulsionLine& pline,
                            HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        pline.SetParentSystem( systemModel );
        pline.SetBoundLocation( location );
    }

    void AddElectricMachineInterface( PropulsionLine& pline,
                                      ElectricMachineInterface& emInterface,
                                      HamJet::Types::HJTypes::CountShorter inverterCount,
                                      ElectricalSystemInterface* providerInterface )
    {
        pline.AddElectricMachineInterface( emInterface );
        emInterface.SetProviderElectricalSystemInterface( providerInterface );
        emInterface.SetInverterCount( inverterCount );
    }

    void AddElectricalSystemInterface( SystemModel& systemModel,
                                       ElectricalSystemInterface& electricalSystemInterface )
    {
        electricalSystemInterface.SetParentSystem( systemModel );
    }

    void AddElectricalSystem( ElectricalSystemInterface& electricalSystemInterface,
                              ElectricalSystem& electricalSystem,
                              uint8_t ecsCount )
    {
        electricalSystem.SetElectricalControlSystemCount( ecsCount );
        electricalSystemInterface.LinkSourceOwner( electricalSystem );
    }

    void AddEnergyStorageSystem( ElectricalSystem& electricalSystem,
                                 EnergyStorageSystem& energyStorageSystem,
                                 uint8_t stringGroupCount,
                                 uint8_t totalStringCount,
                                 uint8_t nominalStringCountPerGroup )
    {
        electricalSystem.LinkSourceOwner( energyStorageSystem );
        energyStorageSystem.SetStringGroupCount( stringGroupCount );
        energyStorageSystem.SetTotalStringCount( totalStringCount );
        energyStorageSystem.SetNominalStringCountPerGroup( nominalStringCountPerGroup );
    }
}
