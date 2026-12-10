/// AC House Load
/// An AC house load consists of an inverter and a transformer with an integrated LC filter
/// We could make a separate Transformer class, but currently only ACHouseLoads have transformers
/// and there's a 1<->1 relationship between them, so there isn't much advantage in doing so.
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/IndexedSystemFunction.h"

#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/Inverter.h"
#include "DanfossECSModel/ControlModule.h"

namespace HamJet::Models::System::DanfossECS
{

class DanfossECSModel;

class ACHouseLoad : public IndexedSystemFunction
{
public:
    using BindingFields = HamJet::Types::DanfossECSTypes::ACHouseLoadBinding2::Fields;
    using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::ACHouseLoadBinding2>;

    ACHouseLoad( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                 const Binder& binder,
                 HamJet::Comms::Modbus::ModbusTCPClient& client ) :
        IndexedSystemFunction{ globalIndex },
        _frequency{ binder.BindRegister( BindingFields::Frequency ), client },
        _acVoltage{ binder.BindRegister( BindingFields::ACVoltage ), client },
        _dcVoltage{ binder.BindRegister( BindingFields::DCVoltage ), client },
        _current{ binder.BindRegister( BindingFields::Current ), client },
        _power{ binder.BindRegister( BindingFields::Power ), client },
        _transformerFaults{ binder.BindRegister( BindingFields::TransformerFaults ), client  },
        _transformerWarnings{ binder.BindRegister( BindingFields::TransformerWarnings ), client  },
        _transformerUWindingTemperature{ binder.BindRegister( BindingFields::TransformerUWindingTemperature ), client },
        _transformerVWindingTemperature{ binder.BindRegister( BindingFields::TransformerVWindingTemperature ), client },
        _transformerWWindingTemperature{ binder.BindRegister( BindingFields::TransformerWWindingTemperature ), client },
        _filterTemperature{ binder.BindRegister( BindingFields::FilterTemperature ), client },
        _moduleState{ binder.BindRegister( BindingFields::ModuleState ), client },
        _inverters{},
        _powner{ nullptr },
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

    bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor );

    // Sources
    auto Frequency() const { return _frequency.DiscretionaryValue(); }
    auto ACVoltage() const { return _acVoltage.DiscretionaryValue(); }
    auto DCVoltage() const { return _dcVoltage.DiscretionaryValue(); }
    auto Current() const { return _current.DiscretionaryValue(); }
    auto Power() const { return _power.DiscretionaryValue(); }
    TransformerWarningFlags TransformerWarnings() const { return _transformerWarnings.Value( {} ); }
    TransformerFaultFlags TransformerFaults() const { return _transformerFaults.Value( {} ); }
    auto TransformerUWindingTemperature() const { return _transformerUWindingTemperature.DiscretionaryValue(); }
    auto TransformerVWindingTemperature() const { return _transformerVWindingTemperature.DiscretionaryValue(); }
    auto TransformerWWindingTemperature() const { return _transformerWWindingTemperature.DiscretionaryValue(); }
    auto FilterTemperature() const { return _filterTemperature.DiscretionaryValue(); }
    auto ModuleState() const { return _moduleState.DiscretionaryValue(); }

    // Sinks

    // Model

    void SetParentSystem( DanfossECSModel& parent );
    DanfossECSModel* ParentSystem() const { return _powner; }

    const DanfossECS::HouseInverterVector& Inverters() const { return _inverters; }
    void AddInverter( HouseInverter& inverter ) { _inverters.Add( inverter ); }

    const DanfossECS::ControlModule& ControlModule() const { return _controlModule; }
    DanfossECS::ControlModule& ControlModule() { return _controlModule; }

    virtual HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;
    bool HasFault() const;
    bool IsInLocal() const;

    bool TransformerHasFault() const;

    bool FilterHasFault() const;

    bool RedundantPowerSupplyFailure() const;

    bool BreakerIsOpen() const;

    HamJet::Types::HJTypes::Discrete BreakerState() const;

    HamJet::Types::HJTypes::MonitoredStatus DCVoltageStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus CurrentStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus FrequencyStatus() const;

    HamJet::Types::HJTypes::MonitoredStatus TransformerUWindingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus TransformerVWindingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus TransformerWWindingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus FilterTemperatureStatus() const;

private:

    // Sources
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Frequency> _frequency;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _acVoltage;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _dcVoltage;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Current> _current;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _power;
    FlagsModbusSource<TransformerFaultFlags> _transformerFaults;
    FlagsModbusSource<TransformerWarningFlags> _transformerWarnings;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _transformerUWindingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _transformerVWindingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _transformerWWindingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _filterTemperature;
    EnumModbusSource<HamJet::Types::DanfossECSTypes::HotelModuleState> _moduleState;

    // Sinks

    // Model
    DanfossECS::HouseInverterVector _inverters;
    DanfossECSModel* _powner;
    DanfossECS::ControlModule _controlModule;
};

}
