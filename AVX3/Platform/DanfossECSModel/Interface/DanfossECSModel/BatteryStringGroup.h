/// BatteryStringGroup in the Danfoss ECS model
///
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSTypes/Types.h"
#include "DanfossECSModel/DCDCConverter.h"
#include "DanfossECSModel/ControlModule.h"
#include "DanfossECSModel/SystemConstraints.h"

namespace HamJet::Models::System::DanfossECS
{
    class DanfossECSModel;
    class SystemController;

    class BatteryStringGroup : public IndexedSystemFunction
    {
    public:
        using BindingFields = HamJet::Types::DanfossECSTypes::BatteryStringGroupBinding2::Fields;
        using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::BatteryStringGroupBinding2>;
        using V1BindingFields = HamJet::Types::DanfossECSTypes::V1BatteryStringGroupLayoutBinding::Fields;
        using V2BindingFields = HamJet::Types::DanfossECSTypes::V2BatteryStringGroupLayoutBinding::Fields;
        using V1LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V1BatteryStringGroupLayoutBinding>;
        using V2LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V2BatteryStringGroupLayoutBinding>;

        // V1 layout
        BatteryStringGroup( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                            const V1LayoutBinder& layoutBinder,
                            HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex dcdcConverterGlobalIndex,
                            const DCDCConverter::V1LayoutBinder& dcdcConverterbinder,
                            HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _power{ layoutBinder.BindRegister( V1BindingFields::PowerOffset ), client },
            _stateOfCharge{ layoutBinder.BindRegister( V1BindingFields::StateOfChargeOffset ), client },
            _voltage{ layoutBinder.BindRegister( V1BindingFields::VoltageOffset ), client },
            _connectedStringCount{ layoutBinder.BindRegister( V1BindingFields::ConnectedStringCountOffset ), client },
            _v1ModuleState{ layoutBinder.BindRegister( V1BindingFields::ModuleStateOffset ), client },
            _v1Warnings{ layoutBinder.BindRegister( V1BindingFields::WarningsOffset ), client },
            _v1Faults{ layoutBinder.BindRegister( V1BindingFields::FaultsOffset ), client },
            _coilPackTemperature{ layoutBinder.BindRegister( V1BindingFields::CoilPackTemperatureOffset ), client },
            _dcdcConverter{ dcdcConverterGlobalIndex, dcdcConverterbinder, client },
            _pparentSystem{ nullptr },
            _stringGroupIndexInSystem{ UINT8_MAX }
        {
            _dcdcConverter.SetParent( *this );
        }

        // V2 layout
        BatteryStringGroup( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                            const Binder& binder,
                            const V2LayoutBinder& layoutBinder,
                            HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex dcdcConverterGlobalIndex,
                            const DCDCConverter::V2LayoutBinder& dcdcConverterBinder,
                            HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _power{ layoutBinder.BindRegister( V2BindingFields::PowerOffset ), client },
            _stateOfCharge{ layoutBinder.BindRegister( V2BindingFields::StateOfChargeOffset ), client },
            _voltage{ layoutBinder.BindRegister( V2BindingFields::VoltageOffset ), client },
            _batteryBusVoltage{ layoutBinder.BindRegister( V2BindingFields::BatteryBusVoltageOffset ), client },
            _connectedStringCount{ layoutBinder.BindRegister( V2BindingFields::ConnectedStringCountOffset ), client },
            _v2Status{ layoutBinder.BindRegister( V2BindingFields::StatusOffset ), client },
            _v2ModuleState{ layoutBinder.BindRegister( V2BindingFields::ModuleStateOffset ), client },
            _v2Warnings{ layoutBinder.BindRegister( V2BindingFields::WarningsOffset ), client },
            _v2Faults{ layoutBinder.BindRegister( V2BindingFields::FaultsOffset ), client },
            _inductorUTemperature{ layoutBinder.BindRegister( V2BindingFields::InductorUTemperatureOffset ), client },
            _inductorVTemperature{ layoutBinder.BindRegister( V2BindingFields::InductorVTemperatureOffset ), client },
            _inductorWTemperature{ layoutBinder.BindRegister( V2BindingFields::InductorWTemperatureOffset ), client },
            _estimatedRemainingBatteryTime{ layoutBinder.BindRegister( V2BindingFields::EstimatedRemainingBatteryTimeOffset ), client },
            _dcdcConverter{ dcdcConverterGlobalIndex, dcdcConverterBinder, client },
            _controlModule{ layoutBinder.BindRegister( V2BindingFields::ModuleManualStatusOffset ),
                            binder.BindRegister( BindingFields::ModuleResetCommand ),
                            binder.BindRegister( BindingFields::ModuleManualCommand ),
                            client },
            _pparentSystem{ nullptr },
            _stringGroupIndexInSystem{ UINT8_MAX }

        {
            _dcdcConverter.SetParent( *this );
        }

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override;

        // Properties

        // Sources
        // V1 & V2
        // Power: Danfoss reports positive power *into* the battery.
        auto Power() const { return _power.DiscretionaryValue(); }
        auto BatteryBusVoltage() const { return _batteryBusVoltage.DiscretionaryValue(); }
        auto StateOfCharge() const { return _stateOfCharge.DiscretionaryValue(); }
        auto ConnectedStringCount() const { return _connectedStringCount.DiscretionaryValue(); }

        // V1 Only
        auto V1ModuleState() const { return _v1ModuleState.DiscretionaryValue(); }
        EnergyStorageSystemWarningFlags V1Warnings() const { return _v1Warnings.Value( {} ); }
        EnergyStorageSystemFaultFlags V1Faults() const { return _v1Faults.Value( {} ); }
        auto CoilPackTemperature() const { return _coilPackTemperature.DiscretionaryValue(); }

        // V2 Only
        BatteryStringGroupStatusFlags V2Status() const { return _v2Status.Value( {} ); }
        auto V2ModuleState() const { return _v2ModuleState.DiscretionaryValue(); }
        BatteryStringGroupWarningFlags V2Warnings() const { return _v2Warnings.Value( {} ); }
        BatteryStringGroupFaultFlags V2Faults() const { return _v2Faults.Value( {} ); }
        auto EstimatedRemainingBatteryTime() const { return _estimatedRemainingBatteryTime.DiscretionaryValue(); }
        auto InductorUTemperature() const { return _inductorUTemperature.DiscretionaryValue(); }
        auto InductorVTemperature() const { return _inductorVTemperature.DiscretionaryValue(); }
        auto InductorWTemperature() const { return _inductorWTemperature.DiscretionaryValue(); }

        // Sinks

        // Model
        void SetParent( EnergyStorageSystem& parent );
        EnergyStorageSystem* ParentSystem() const { return _pparentSystem; }
        const DanfossECS::DCDCConverter& DCDCConverter() const { return _dcdcConverter; }
        const DanfossECS::ControlModule& ControlModule() const { return _controlModule; }
        DanfossECS::ControlModule& ControlModule() { return _controlModule; }
        /// Regardless of supplier, this index will conventionally start at 0 and increment Aft->Fore.
        /// This is driven by the data in the model, which needs to be aligned to this convention.
        uint8_t IndexInSystem() const { return _stringGroupIndexInSystem; }

        /// Operational Status of the Battery String Group
        ///
        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;

        /// Does the Battery String Group, or any of it's sub-components (DCDC Converter, Filter etc) have a fault?
        ///
        bool HasFault() const;

        /// Does the filter has a fault?
        ///
        bool FilterHasFault() const;

        /// Does the Battery String Group have a fault that would explain why it isn't connected?
        /// This differs from HasFault in that it excludes the overall ModuleState, and includes certain Status and Warning flags.
        ///
        bool HasConnectionPreventingFault() const;

        /// Is the battery string group in a state where it can be connected?
        /// This means that there are no Connection Preventing Faults, and the Module State is ready for connection.
        /// Will return false if it is already connected, or is in a state where it can't be connected
        /// Will return true if we don't have the means to tell
        ///
        bool CanBeConnected() const;

        /// Has a cooling fault been detected?
        ///
        bool CoolingIsNotOk() const;

        /// Has a cooler fuse fault been detected?
        ///
        bool CoolerFuseIsNotOk() const;

        /// Has a converter fuse fault been detected - for V1 layouts only
        /// For V2, please use the DCDCConverter fault flag directly
        ///
        bool V1ConverterFuseIsNotOk() const;

        HamJet::Types::HJTypes::MonitoredStatus InductorUTemperatureStatus() const;
        HamJet::Types::HJTypes::MonitoredStatus InductorVTemperatureStatus() const;
        HamJet::Types::HJTypes::MonitoredStatus InductorWTemperatureStatus() const;

        bool VoltageSignalIsInvalid() const;
        bool RedundantPowerSupplyFailure() const;

    private:
        HamJet::Types::HJTypes::MonitoredStatus GetStatus( HamJet::Types::DanfossECSTypes::V1ConverterFaultFlagID v1FaultFlag,
                                                           HamJet::Types::DanfossECSTypes::V2DCDCConverterFaultFlagID overTempFault,
                                                           HamJet::Types::DanfossECSTypes::V2DCDCConverterWarningFlagID pt100InvalidFault,
                                                           HamJet::Types::DanfossECSTypes::V2DCDCConverterWarningFlagID overTempWarning ) const;

        const SystemControl* ParentSystemController() const;

        // Properties

        // Sources
        // V1 & V2
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _power;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _stateOfCharge;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _voltage;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _batteryBusVoltage;
        UInt16ModbusSource _connectedStringCount;

        // V1 Only
        EnumModbusSource<HamJet::Types::DanfossECSTypes::V1ModuleState> _v1ModuleState;
        FlagsModbusSource<EnergyStorageSystemWarningFlags> _v1Warnings;
        FlagsModbusSource<EnergyStorageSystemFaultFlags> _v1Faults;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _coilPackTemperature;

        // V2 Only
        FlagsModbusSource<BatteryStringGroupStatusFlags> _v2Status;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::V2StoreModuleState> _v2ModuleState;
        FlagsModbusSource<BatteryStringGroupWarningFlags> _v2Warnings;
        FlagsModbusSource<BatteryStringGroupFaultFlags> _v2Faults;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _inductorUTemperature;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _inductorVTemperature;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _inductorWTemperature;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Time> _estimatedRemainingBatteryTime;

        // Sinks
        // V2 Only

        // Model
        DanfossECS::DCDCConverter _dcdcConverter;
        DanfossECS::ControlModule _controlModule;
        EnergyStorageSystem* _pparentSystem;
        // Note: Strictly less than as we're using UINT8_MAX as a default sentinel value.
        static_assert ( SystemConstraints::MaximumBatteryStringGroupsPerEnergyStorageSystem < UINT8_MAX );
        uint8_t _stringGroupIndexInSystem;
    };
}

