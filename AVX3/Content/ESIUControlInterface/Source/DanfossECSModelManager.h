/// ESIU Control Interface Danfoss ECS Model Manager
///
/// Manages the model of the Danfoss ECS that a ESIUControlInterface has
///

#pragma once

// Includes
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Patterns/Highlander.h"

#include "DanfossECSModel/DanfossECSModel.h"
#include "DanfossECSModel/EditronControlSystem.h"
#include "DanfossECSModel/ElectricPropulsionLine.h"
#include "DanfossECSModel/Inverter.h"
#include "DanfossECSModel/ElectricMachine.h"
#include "DanfossECSModel/DCDCConverter.h"
#include "DanfossECSModel/BatteryStringGroup.h"

#include "SystemModelBase/IModelItem.h"

#include "HJDataUtilities/Builder.h"
#include "ModbusComms/MonitoredModbusInterface.h"


namespace AVX3
{
class DanfossECSModelManager : public HamJet::RTE::Patterns::Highlander<DanfossECSModelManager>
{
public:
    DanfossECSModelManager() :
        _modelItemHeap( _modelItemMemory, _RequiredSizeOfModelItemHeap ),
        _modbusClientHeap( _modbusClientMemory, _RequiredSizeOfModbusClientHeap ),
        _phighRateClient( nullptr )
    {
    }


    /// Handle new parameters are loaded - calls UpdateSystemModel
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// This only checks the Heartbeats from the ECS, which is only incremented once a second.
    /// There's no need for this to be a fast tick.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();
    static_assert( HamJet::Comms::Modbus::MonitoredModbusInterface::ExpectedTickPeriod == 1000 );

    /// (Re)Build the SystemModel
    ///
    void UpdateSystemModel();

    /// Check if any sources in this Model have lost functionality
    ///
    bool LostFunctionality();

    /// Check all of the Heaps we own to see if any have failed to acquire
    ///
    bool FailedToAcquire() const
    {
        return _modelItemHeap.FailedToAcquire();
    }

    HamJet::Models::System::DanfossECS::DanfossECSModel& SystemModel() { return _model; }

    const HamJet::Comms::Modbus::ModbusTCPClientDiagnostics* ClientDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance ) const;

    bool HasConnectionFault() const;

    bool HasIntermittentConnection() const;

    bool HasCommunicationFault() const;

    // Returns true if the interface for the ECS has timed out (according to the LiveCounter register).
    bool HasTimeoutFault() const;

private:
    static const bool _Trace = true;

    /// Clear the contained model, and reclaim everything it acquired back into
    /// the model item heap. Doesn't have to do anything else - everything is
    /// constructed from new every time.
    ///
    void ClearModel();

    /// Build a model of a control system from Binding Data.
    /// Protected so inheriting classes can decide whether to build directly, or from a Trigger.
    ///
    void BuildSystemModel();

    HamJet::Models::System::DanfossECS::EditronControlSystem* BuildEditronControlSystem( uint32_t index );
    HamJet::Models::System::DanfossECS::ElectricPropulsionLine* BuildElectricPropulsionLine( uint32_t index );
    HamJet::Models::System::DanfossECS::ACHouseLoad* BuildACHouseLoad( uint32_t index );
    HamJet::Models::System::DanfossECS::EnergyStorageSystem* BuildEnergyStorageSystem();
    HamJet::Models::System::DanfossECS::SystemControl* BuildSystemControl();
    HamJet::Models::System::DanfossECS::Genset* BuildGenset();
    HamJet::Models::System::DanfossECS::DCLink* BuildDCLink();

    /// Notify other classes that the System Model this class manages has been updated
    ///
    /// @attribute Trigger(DanfossECSModelUpdated, Function)
    ///
    static void DanfossECSModelUpdated();


    /// Model Item Heap Sizing Helpers.
    /// The Model Item Source Owner Heap for a given inheriting class can be
    /// sized by summing the sizes below for all of the required items
    /// in the particular model.

    static constexpr uint32_t _MaximumEditronControlSystemHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::EditronControlSystem ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumEditronControlSystems );

    static constexpr uint32_t _MaximumPropulsionInverterHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::PropulsionInverter ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumPropulsionInverters );

    static constexpr uint32_t _MaximumGensetInverterHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::GensetInverter ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumGensetInverters );

    static constexpr uint32_t _MaximumHouseInverterHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::HouseInverter ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumHouseInverters );

    static constexpr uint32_t _MaximumElectricPropulsionLineHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::ElectricPropulsionLine ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumElectricPropulsionLines );

    static constexpr uint32_t _MaximumEnergyStorageSystemHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::EnergyStorageSystem ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumEnergyStorageSystems );

    static constexpr uint32_t _MaximumBatteryStringGroupHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::BatteryStringGroup ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumBatteryStringGroupsPerEnergyStorageSystem );

    static constexpr uint32_t _MaximumHouseLoadHeapSize =
        ( sizeof( HamJet::Models::System::DanfossECS::ACHouseLoad ) *
            HamJet::Models::System::DanfossECS::SystemConstraints::MaximumHouseLoads );

    static constexpr uint32_t _MaximumSystemControlHeapSize = sizeof(HamJet::Models::System::DanfossECS::SystemControl);

    static constexpr uint32_t _MaximumDCLinkHeapSize = sizeof(HamJet::Models::System::DanfossECS::DCLink);

    static constexpr uint32_t _MaximumGensetHeapSize = sizeof(HamJet::Models::System::DanfossECS::Genset);

    // Model item heap
    HamJet::RTE::Memory::Heap _modelItemHeap;
    static const uint32_t _RequiredSizeOfModelItemHeap =
        _MaximumEditronControlSystemHeapSize +
        _MaximumPropulsionInverterHeapSize +
        _MaximumElectricPropulsionLineHeapSize +
        _MaximumEnergyStorageSystemHeapSize +
        _MaximumBatteryStringGroupHeapSize +
        _MaximumHouseLoadHeapSize +
        _MaximumSystemControlHeapSize +
        _MaximumDCLinkHeapSize +
        _MaximumGensetInverterHeapSize +
        _MaximumHouseInverterHeapSize +
        _MaximumGensetHeapSize;
    uint8_t _modelItemMemory[_RequiredSizeOfModelItemHeap];

    HamJet::Models::System::DanfossECS::DanfossECSModel _model;

    // Modbus Client Heap
    HamJet::RTE::Memory::Heap _modbusClientHeap;
    static constexpr uint32_t _RequiredSizeOfModbusClientHeap = HamJet::Comms::Modbus::MonitoredModbusInterface::RequiredSizeOfModbusClientHeap +
                                                                    sizeof( HamJet::Comms::Modbus::ModbusTCPClient );
    uint8_t _modbusClientMemory[_RequiredSizeOfModbusClientHeap];

    HamJet::Comms::Modbus::MonitoredModbusInterface _interface;
    HamJet::Comms::Modbus::ModbusTCPClient* _phighRateClient;

    HamJet::Types::HJTypes::DiagnosticCode _dyfunctionalSourceID;
};

}
