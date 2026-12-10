/// An electric machine in the Danfoss ECS model
///
/// Electric machines may either be used for propulsion, or as part of a genset,
/// and act as either a motor or a genartor, depending on the mode and context.
///
/// Sinks for control of the electric machine are prt of the owner Electric Propulsion Line or Genset
///

#pragma once

#include "DanfossECSTypes/Types.h"
#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"

namespace HamJet::Models::System::DanfossECS
{

class ElectricPropulsionLine;

class ElectricMachine : public IndexedSystemFunction
{
public:
    using BindingFields = HamJet::Types::DanfossECSTypes::ElectricMachineBinding::Fields;
    using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::ElectricMachineBinding>;

    ElectricMachine( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                     const Binder& binder,
                     HamJet::Comms::Modbus::ModbusTCPClient& client )
        :
        IndexedSystemFunction{ globalIndex },
        _bearingTemperatureD{ binder.BindRegister( BindingFields::DEndBearingTemperature ), client },
        _bearingTemperatureN{ binder.BindRegister( BindingFields::NEndBearingTemperature ), client },
        _windingTemperature{ binder.BindRegister( BindingFields::WindingTemperature ), client },
        _uWindingTemperature{ binder.BindRegister( BindingFields::UWindingTemperature ), client },
        _vWindingTemperature{ binder.BindRegister( BindingFields::VWindingTemperature ), client },
        _wWindingTemperature{ binder.BindRegister( BindingFields::WWindingTemperature ), client }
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
    auto DEndBearingTemperature() const { return _bearingTemperatureD.DiscretionaryValue(); }
    auto NEndBearingTemperature() const { return _bearingTemperatureN.DiscretionaryValue(); }
    auto WindingTemperature() const { return _windingTemperature.DiscretionaryValue(); }
    auto UWindingTemperature() const { return _uWindingTemperature.DiscretionaryValue(); }
    auto VWindingTemperature() const { return _vWindingTemperature.DiscretionaryValue(); }
    auto WWindingTemperature() const { return _wWindingTemperature.DiscretionaryValue(); }

    // Model

private:

    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _bearingTemperatureD;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _bearingTemperatureN;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _windingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _uWindingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _vWindingTemperature;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _wWindingTemperature;
};

}
