/// Genset in the Danfoss ECS model
///
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "HamRTime/Collections/Vector.h"
#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/ElectricMachine.h"
#include "DanfossECSModel/Inverter.h"
#include "DanfossECSModel/ControlModule.h"

namespace HamJet::Models::System::DanfossECS
{
    class DanfossECSModel;

    class Genset : public IndexedSystemFunction
    {
    public:
        using BindingFields = HamJet::Types::DanfossECSTypes::GensetBinding2::Fields;
        using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::GensetBinding2>;

        Genset( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                const Binder& binder,
                HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex electricMachineIndex,
                const ElectricMachine::Binder& electricMachineBinder,
                HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _powerFeedback{ binder.BindRegister( BindingFields::PowerFeedback ), client },
            _moduleState{ binder.BindRegister( BindingFields::ModuleState ), client },
            _torque{ binder.BindRegister( BindingFields::Torque ), client },
            _torquePercentage{ binder.BindRegister( BindingFields::TorquePercent ), client },
            _engineStatus{ binder.BindRegister( BindingFields::EngineStatus ), client },
            _engineFaults{ binder.BindRegister( BindingFields::EngineFaults ), client },
            _engineWarnings{ binder.BindRegister( BindingFields::EngineWarnings ), client },
            _engineSpeed{ binder.BindRegister( BindingFields::EngineSpeed ), client },
            _generatorFaults{ binder.BindRegister( BindingFields::GeneratorFaults ), client },
            _generatorWarnings{ binder.BindRegister( BindingFields::GeneratorWarnings ), client },
            _pparentSystem{ nullptr },
            _electricMachine{ electricMachineIndex, electricMachineBinder, client },
            _controlModule{ binder.BindRegister( BindingFields::ModuleManualStatus ),
                            binder.BindRegister( BindingFields::ModuleResetCommand ),
                            binder.BindRegister( BindingFields::ModuleManualCommand ),
                            client }
        {
        }

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override;

        // Properties

        // Sources
        auto PowerFeedback() const { return _powerFeedback.DiscretionaryValue(); }
        auto ModuleState() const { return _moduleState.DiscretionaryValue(); }
        auto Torque() const { return _torque.DiscretionaryValue(); }
        auto TorquePercentage() const { return _torquePercentage.DiscretionaryValue(); }
        EngineStatusFlags EngineStatus() const { return _engineStatus.Value( {} ); }
        EngineFaultFlags EngineFaults() const { return _engineFaults.Value( {} ); }
        EngineWarningFlags EngineWarnings() const { return _engineWarnings.Value( {} ); }
        auto EngineSpeed() const { return _engineSpeed.DiscretionaryValue(); }
        GensetFaultFlags GeneratorFaults() const { return _generatorFaults.Value( {} ); }
        GensetWarningFlags GeneratorWarnings() const { return _generatorWarnings.Value( {} ); }

        // Model
        void SetParentSystem( DanfossECSModel& parentSystem );
        DanfossECSModel* ParentSystem() const { return _pparentSystem; }

        void AddInverter( GensetInverter& inverter ) { _inverters.Add( inverter ); }
        const GensetInverterVector& Inverters() const { return _inverters; }

        const DanfossECS::ElectricMachine& ElectricMachine() const { return _electricMachine; }
        const DanfossECS::ControlModule& ControlModule() const { return _controlModule; }
        DanfossECS::ControlModule& ControlModule() { return _controlModule; }

        /// Overall status of the genset system
        ///
        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;
        bool HasFault() const;
        bool IsInLocal() const;

        /// Can the Genset be started?
        /// Will return false if the Genset is already running, or if the Genset is in a state
        /// where it can't be started
        ///
        bool CanBeStarted() const;

        /// This Operational Status considers the Inverters as a collective, not individually.
        /// This means it can also be used as a proxy for the Electric Machine status.
        ///
        HamJet::Types::HJTypes::OperationalStatus InverterOperationalStatus() const;
        bool ElectricMachineHasFault() const;

        HamJet::Types::HJTypes::OperationalStatus EngineOperationalStatus() const;
        bool EngineHasFault() const;
        bool EngineIsInLocal() const;

        HamJet::Types::HJTypes::MonitoredStatus EMUWindingTemperatureStatus() const;
        HamJet::Types::HJTypes::MonitoredStatus EMVWindingTemperatureStatus() const;
        HamJet::Types::HJTypes::MonitoredStatus EMWWindingTemperatureStatus() const;

        bool RedundantPowerSupplyFailure() const;
        bool EngineRPMFeedbackSignalIsInvalid() const;
        bool DCCurrentSensorSignalIsInvalid() const;

    private:
        // Properties

        // Sources
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _powerFeedback;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::GensetModuleState> _moduleState;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Torque> _torque;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _torquePercentage;
        FlagsModbusSource<EngineStatusFlags> _engineStatus;
        FlagsModbusSource<EngineFaultFlags> _engineFaults;
        FlagsModbusSource<EngineWarningFlags> _engineWarnings;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::RPM> _engineSpeed;
        FlagsModbusSource<GensetFaultFlags> _generatorFaults;
        FlagsModbusSource<GensetWarningFlags> _generatorWarnings;

        // Sinks
        WriteableUInt16ModbusSource _resetCommand;
        WriteableUInt16ModbusSource _manualCommand;

        // Model
        DanfossECSModel* _pparentSystem;
        GensetInverterVector _inverters;
        DanfossECS::ElectricMachine _electricMachine;
        DanfossECS::ControlModule _controlModule;
    };
}

