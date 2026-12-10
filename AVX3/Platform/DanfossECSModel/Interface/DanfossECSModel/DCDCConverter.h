/// A DC-DC converter in the Danfoss ECS model
///
/// DC-DC converters convert current from DC at one voltage to DC at another.
/// They are used between the DC-link and the batteries and DC house loads.
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/IConverter.h"
#include "DanfossECSTypes/Types.h"

namespace HamJet::Models::System::DanfossECS
{
    class BatteryStringGroup;
    class SystemControl;

    class DCDCConverter : public IndexedSystemFunction, public IConverter
    {
    public:

        using V1BindingFields = HamJet::Types::DanfossECSTypes::V1DCDCConverterLayoutBinding::Fields;
        using V1LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V1DCDCConverterLayoutBinding>;

        using V2BindingFields = HamJet::Types::DanfossECSTypes::V2DCDCConverterLayoutBinding::Fields;
        using V2LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V2DCDCConverterLayoutBinding>;

        // V1
        DCDCConverter( uint16_t globalIndex, const V1LayoutBinder& binder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _v1Status{ binder.BindRegister( V1BindingFields::StatusOffset ), client },
            _highestTemperature{ binder.BindRegister( V1BindingFields::HighestTemperatureOffset ), client },
            _v1Faults{ binder.BindRegister( V1BindingFields::FaultsOffset ), client },
            _pbatteryStringGroup{ nullptr },
            _psystemControl{ nullptr }
        {
        }

        // V2
        DCDCConverter( uint16_t globalIndex, const V2LayoutBinder& binder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _junctionTemperature{ binder.BindRegister( V2BindingFields::JunctionTemperatureOffset ), client },
            _basePlateTemperature{ binder.BindRegister( V2BindingFields::BasePlateTemperatureOffset ), client },
            _v2status{ binder.BindRegister( V2BindingFields::StatusOffset ), client },
            _v2faults{ binder.BindRegister( V2BindingFields::FaultsOffset ), client },
            _v2warnings{ binder.BindRegister( V2BindingFields::WarningsOffset ), client },
            _state{ binder.BindRegister( V2BindingFields::StateOffset ), client },
            _pbatteryStringGroup{ nullptr },
            _psystemControl{ nullptr }
        {
        }

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
        {
            return visitor.Visit( *this );
        }

        // Sources

        // V1 Only
        V1ConverterStatusFlags V1Status() const { return _v1Status.Value( {} ); }
        DiscretionaryTemperature HighestTemperature() const override { return _highestTemperature.DiscretionaryValue(); }
        V1ConverterFaultFlags Faults() const { return _v1Faults.Value( {} ); }

        // V2 Only
        DiscretionaryTemperature JunctionTemperature() const override { return _junctionTemperature.DiscretionaryValue(); }
        DiscretionaryTemperature BasePlateTemperature() const override { return _basePlateTemperature.DiscretionaryValue(); }
        bool V2StatusIsFitted() const { return _v2status.IsFitted(); }
        V2DCDCConverterStatusFlags V2Status() const { return _v2status.Value( {} ); }
        V2DCDCConverterFaultFlags V2Faults() const { return _v2faults.Value( {} ); }
        V2DCDCConverterWarningFlags V2Warnings() const { return _v2warnings.Value( {} ); }
        auto State() const { return _state.DiscretionaryValue(); }

        // Model

        // For V1, we need these to access faults and warnings
        void SetParent( BatteryStringGroup& batteryStringGroup ) { _pbatteryStringGroup = &batteryStringGroup; }
        void SetController( SystemControl& systemControl) { _psystemControl = &systemControl; }

        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const override;
        bool HasFault() const override;
        bool IsInLocal() const override;

        /// @see IConverter::FuseState
        ///
        HamJet::Types::HJTypes::Discrete FuseState() const override;

        /// This checks V1 only - use FuseState if you just want to check whichever is fitted
        ///
        HamJet::Types::HJTypes::Discrete V1FuseState() const;

        HamJet::Types::HJTypes::MonitoredStatus JunctionTemperatureStatus() const override;
        HamJet::Types::HJTypes::MonitoredStatus BasePlateTemperatureStatus() const override;
        HamJet::Types::HJTypes::MonitoredStatus HighestTemperatureStatus() const override;

        bool VoltageSignalIsInvalid() const;
        bool RedundantPowerSupplyFailure() const;

    private:

        // Sources

        // V1 & V2

        // V1 Only
        FlagsModbusSource<V1ConverterStatusFlags> _v1Status;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _highestTemperature;
        FlagsModbusSource<V1ConverterFaultFlags> _v1Faults;

        // V2 Only
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _junctionTemperature;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _basePlateTemperature;
        FlagsModbusSource<V2DCDCConverterStatusFlags> _v2status;
        FlagsModbusSource<V2DCDCConverterFaultFlags> _v2faults;
        FlagsModbusSource<V2DCDCConverterWarningFlags> _v2warnings;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _voltage;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::V2ConverterState> _state;

        // Model
        BatteryStringGroup* _pbatteryStringGroup;
        SystemControl* _psystemControl;

    };

}
