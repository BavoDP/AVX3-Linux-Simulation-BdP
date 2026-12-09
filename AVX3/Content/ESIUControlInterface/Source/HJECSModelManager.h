/// ESIU Control Interface HJ ECS Model Manager
///

#pragma once

#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HJECSModel/ClientSide.h"
#include "HJECSModel/SystemConstraints.h"
#include "HJTypes/Types.h"
#include "ModbusComms/MonitoredModbusInterface.h"

namespace AVX3
{
class HJECSModelManager : public HamJet::RTE::Patterns::Highlander<HJECSModelManager>
{
public:
    HJECSModelManager();

    /// Handle new parameters are loaded - calls UpdateSystemModel.
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// The HJ ECS liveness source is expected to update once a second.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();
    static_assert( HamJet::Comms::Modbus::MonitoredModbusInterface::ExpectedTickPeriod == 1000 );

    void UpdateSystemModel();

    bool LostFunctionality() const;

    bool FailedToAcquire() const
    {
        return _modelItemHeap.FailedToAcquire() || _modbusClientHeap.FailedToAcquire();
    }

    HamJet::Models::System::HJECS::Client::HJECSModel& SystemModel() { return _model; }
    const HamJet::Models::System::HJECS::Client::HJECSModel& SystemModel() const { return _model; }

    const HamJet::Comms::Modbus::ModbusTCPClientDiagnostics* ClientDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance ) const;

    bool HasConnectionFault() const;
    bool HasIntermittentConnection() const;
    bool HasCommunicationFault() const;
    bool HasTimeoutFault() const;

    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }

private:
    void ClearModel();
    HamJet::Types::HJTypes::ElectricalSystemScope ResolveScope() const;

    static constexpr uint32_t _RequiredSizeOfModelItemHeap =
        sizeof( HamJet::Models::System::HJECS::Client::ElectricalSystem ) *
            HamJet::Models::System::HJECS::SystemConstraints::MaximumElectricalSystems +
        sizeof( HamJet::Models::System::HJECS::Client::ElectricalSystemController ) *
            HamJet::Models::System::HJECS::SystemConstraints::MaximumControllersPerElectricalSystem;
    HamJet::RTE::Memory::Heap _modelItemHeap;
    uint8_t _modelItemMemory[_RequiredSizeOfModelItemHeap];

    HamJet::Models::System::HJECS::Client::HJECSModel _model;

    HamJet::RTE::Memory::Heap _modbusClientHeap;
    static constexpr uint32_t _RequiredSizeOfModbusClientHeap =
        HamJet::Comms::Modbus::MonitoredModbusInterface::RequiredSizeOfModbusClientHeap;
    uint8_t _modbusClientMemory[_RequiredSizeOfModbusClientHeap];

    HamJet::Comms::Modbus::MonitoredModbusInterface _interface;
    HamJet::Models::System::HJECS::Client::ElectricalSystemController* _pelectricalSystemController;
    HamJet::Types::HJTypes::ElectricalSystemScope _scope;
};
}
