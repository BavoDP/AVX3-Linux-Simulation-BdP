/// A Battery System Controller in the Corvus ESS Model
///
/// A Battery System Controller (BSC) manages the whole Energy Storage System
///

#pragma once

#include "CorvusESSTypes/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Patterns/Visitor.h"
#include "HamRTime/Collections/Flags.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"


namespace HamJet::Models::System::CorvusESS
{

    class CorvusESSModel;

    using BSCFaults1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Faults1FlagID>;
    using BSCFaults2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Faults2FlagID>;
    using BSCFaults3Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Faults3FlagID>;

    using Gen4BSCFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Gen4FaultsFlagID>;
    using Gen4BSCWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Gen4WarningsFlagID>;
    using PackControllerStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::PackControllerStatusFlagID>;

    class BatterySystemController : public IndexedSystemFunction
    {
    public:
        using Gen1BindingFields = HamJet::Types::CorvusESSTypes::Gen1BatterySystemControllerLayoutBinding::Fields;
        using Gen1LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::CorvusESSTypes::Gen1BatterySystemControllerLayoutBinding>;

        using Gen4BindingFields = HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding::Fields;
        using Gen4FaultsBindingFields = HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerFaultsLayoutBinding::Fields;
        using Gen4LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding>;
        using Gen4FaultsLayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerFaultsLayoutBinding>;

        // Constructor for Gen1 Corvus BSC
        BatterySystemController( uint16_t globalIndex,
                                 const Gen1LayoutBinder& binder,
                                 HamJet::Comms::Modbus::ModbusTCPClient& client )
            :
            IndexedSystemFunction { globalIndex },
            _faults1 { binder.BindRegister( Gen1BindingFields::Faults1Offset ), client },
            _faults2 { binder.BindRegister( Gen1BindingFields::Faults2Offset ), client },
            _faults3 { binder.BindRegister( Gen1BindingFields::Faults3Offset ), client },
            _minStateOfChargeActiveStrings { binder.BindRegister( Gen1BindingFields::MinStateOfChargeConnectedStringsOffset ), client },
            _minStateOfChargeLiveStrings { binder.BindRegister( Gen1BindingFields::MinStateOfChargeVisibleStringsOffset  ), client },
            _stateOfHealth { binder.BindRegister( Gen1BindingFields::StateOfHealthOffset ), client },
            _averageActiveStringVoltage { binder.BindRegister( Gen1BindingFields::AverageConnectedStringVoltageOffset ), client },
            _totalPower { binder.BindRegister( Gen1BindingFields::TotalPowerOffset ), client },
            _totalCurrent { binder.BindRegister( Gen1BindingFields::TotalCurrentOffset ), client },
            _maximumCellTemperature { binder.BindRegister( Gen1BindingFields::MaximumCellTemperatureOffset ), client },
            _minimumCellTemperature { binder.BindRegister( Gen1BindingFields::MinimumCellTemperatureOffset ), client },
            _ambientBatteryTemperature1 { binder.BindRegister( Gen1BindingFields::AmbientBatteryTemperature1Offset ), client },
            _ambientBatteryTemperature2 { binder.BindRegister( Gen1BindingFields::AmbientBatteryTemperature2Offset ), client },
            _availableDischargeEnergy { binder.BindRegister( Gen1BindingFields::AvailableDischargeEnergyOffset ), client },
            _availableChargePower { binder.BindRegister( Gen1BindingFields::AvailableChargePowerOffset ), client },
            _availableDischargePower { binder.BindRegister( Gen1BindingFields::AvailableDischargePowerOffset ), client },
            _numberOfConnectedStrings { binder.BindRegister( Gen1BindingFields::NumberConnectedStringsOffset ), client },
            _busVoltage { binder.BindRegister( Gen1BindingFields::BusVoltageOffset ), client },
            _gen1Heartbeat { binder.BindRegister( Gen1BindingFields::HeartbeatOffset ), client }
        {
        }

        BatterySystemController( uint16_t globalIndex,
                                 const Gen4LayoutBinder& binder,
                                 const Gen4FaultsLayoutBinder& faultsBinder,
                                 HamJet::Comms::Modbus::ModbusTCPClient& client )
            :
            IndexedSystemFunction { globalIndex },
            _minStateOfChargeActiveStrings { binder.BindRegister( Gen4BindingFields::MinStateOfChargeConnectedStringsOffset ), client },
            _totalCurrent { binder.BindRegister( Gen4BindingFields::BusCurrentOffset ), client },
            _availableDischargeEnergy { binder.BindRegister(Gen4BindingFields::AvailableDischargeEnergyOffset), client },
            _numberOfConnectedStrings { binder.BindRegister( Gen4BindingFields::NumberConnectedStringsOffset ), client },
            _busVoltage { binder.BindRegister( Gen4BindingFields::BusVoltageOffset ), client },
            _chargeCurrentLimit { binder.BindRegister( Gen4BindingFields::ChargeCurrentLimitOffset ), client },
            _dischargeCurrentLimit { binder.BindRegister( Gen4BindingFields::DischargeCurrentLimitOffset ), client },
            _gen4Heartbeat{ binder.BindRegister( Gen4BindingFields::HeartbeatOffset ), client },
            _gen4Faults { faultsBinder.BindRegister( Gen4FaultsBindingFields::FaultFlagsOffset ), client },
            _gen4Warnings { faultsBinder.BindRegister( Gen4FaultsBindingFields::WarningFlagsOffset ), client },
            _packControllerStatus{ binder.BindRegister( Gen4BindingFields::PackControllerStatusOffset ), client }
        { }

        void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client );

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
        {
            return visitor.Visit( *this );
        }

        // Common Sources
        // Active Strings are strings which are connected to the DC-Link
        auto MinStateOfChargeActiveStrings() const { return _minStateOfChargeActiveStrings.DiscretionaryValue(); }
        // Live Strings are strings which are "online" but may or may not be connected to the DC-Link
        // PENDING - Determine under what fault conditions a string is considered to be "Live" vs "Dead"
        auto MinStateOfChargeLiveStrings() const { return _minStateOfChargeLiveStrings.DiscretionaryValue(); }
        auto AverageActiveStringVoltage() const { return _averageActiveStringVoltage.DiscretionaryValue(); }
        auto TotalCurrent() const { return _totalCurrent.DiscretionaryValue(); }
        auto AvailableDischargeEnergy() const { return _availableDischargeEnergy.DiscretionaryValue(); }
        auto NumberOfConnectedStrings() const { return _numberOfConnectedStrings.DiscretionaryValue(); }
        auto BusVoltage() const { return _busVoltage.DiscretionaryValue(); }

        // Gen1-only Sources
        auto Faults1() const { return _faults1.DiscretionaryValue(); }
        auto Faults2() const { return _faults2.DiscretionaryValue(); }
        auto Faults3() const { return _faults3.DiscretionaryValue(); }
        auto TotalPower() const { return _totalPower.DiscretionaryValue(); }
        auto AmbientBatteryTemperature1() const { return _ambientBatteryTemperature1.DiscretionaryValue(); }
        auto AvailableChargePower() const { return _availableChargePower.DiscretionaryValue(); }
        auto AvailableDischargePower() const { return _availableDischargePower.DiscretionaryValue(); }
        auto Gen1Heartbeat() const { return _gen1Heartbeat.DiscretionaryValue(); }

        // Gen4-only Sources
        auto Gen4Faults() const { return _gen4Faults.DiscretionaryValue(); }
        auto Gen4Warnings() const { return _gen4Warnings.DiscretionaryValue(); }
        auto ChargeCurrentLimit() const { return _chargeCurrentLimit.DiscretionaryValue(); }
        auto DischargeCurrentLimit() const { return _dischargeCurrentLimit.DiscretionaryValue(); }
        auto Gen4Heartbeat() const { return _gen4Heartbeat.DiscretionaryValue(); }
        auto PackControllerStatus() const { return _packControllerStatus.DiscretionaryValue(); }

        // PENDING: These sources are not currently used, perhaps we should remove?
        auto StateOfHealth() const { return _stateOfHealth.DiscretionaryValue(); }
        auto MaximumCellTemperature() const { return _maximumCellTemperature.DiscretionaryValue(); }
        auto MinimumCellTemperature() const { return _minimumCellTemperature.DiscretionaryValue(); }
        auto AmbientBatteryTemperature2() const { return _ambientBatteryTemperature2.DiscretionaryValue(); }

        // Model

        /// Does the Battery System Controller have a fault
        /// Will only return true if we have the necessary sources fitted and they are functional
        ///
        bool HasFault() const;

        // Returns true if the controller is reporting a loss of redundancy, i.e., it has lost comms on one of its
        // Modbus interfaces.
        bool HasLossOfRedundancy() const;

    private:
        // Sources
        FlagsModbusSource<BSCFaults1Flags> _faults1;
        FlagsModbusSource<BSCFaults2Flags> _faults2;
        FlagsModbusSource<BSCFaults3Flags> _faults3;

        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _minStateOfChargeActiveStrings;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _minStateOfChargeLiveStrings;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _stateOfHealth;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Voltage> _averageActiveStringVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Power> _totalPower;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Current> _totalCurrent;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _maximumCellTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _minimumCellTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _ambientBatteryTemperature1;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _ambientBatteryTemperature2;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Energy> _availableDischargeEnergy;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Power> _availableChargePower;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Power> _availableDischargePower;
        UInt16ModbusSource _numberOfConnectedStrings;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Voltage> _busVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TimeFine> _gen1Heartbeat;

        // Gen4 only-fields
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Current> _chargeCurrentLimit;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Current> _dischargeCurrentLimit;
        // PENDING: DiagnosticValue() will truncate to 16 bits (65535 seconds, or roughly 18 hours, 12 minutes).
        // It will still be useful as a heartbeat, just not as a total uptime diagnostic.
        // If we do want a total uptime diagnostic, we could either implement the enhancement ticket,
        // or create some specific ValueDiagnostics (e.g. Longest BSC Uptime, Shortest BSC Uptime).
        // http://hamctl/trac/ticket/9749
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TimeLong> _gen4Heartbeat;

        FlagsModbusSource<Gen4BSCFaultFlags> _gen4Faults;
        FlagsModbusSource<Gen4BSCWarningFlags> _gen4Warnings;
        FlagsModbusSource<PackControllerStatusFlags>_packControllerStatus;

    };

}
