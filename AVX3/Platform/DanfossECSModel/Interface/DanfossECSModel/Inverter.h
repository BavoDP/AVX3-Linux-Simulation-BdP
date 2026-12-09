/// An inverter in the Danfoss ECS model
///
/// Inverters convert current from AC at one voltage to DC at another and vice-versa.
/// They are used between the DC-link and AC power consumers or sources such as
/// an electric machine, a hotel load, or a shore power connection. For large power consumers,
/// more than one inverter may be required.
///

#pragma once

#include "DanfossECSTypes/Types.h"
#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/ISystemFunction.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/IConverter.h"

namespace HamJet::Models::System::DanfossECS
{

    class Genset;

    class Inverter : public IndexedSystemFunction, public IConverter
    {
    public:
        using V1BindingFields = HamJet::Types::DanfossECSTypes::V1InverterLayoutBinding::Fields;
        using V1Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V1InverterLayoutBinding>;

        using V2Binding1Fields = HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding::Fields;
        using V2Binder1 = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V2InverterLayout1Binding>;
        using V2Binding2Fields = HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding::Fields;
        using V2Binder2 = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::V2InverterLayout2Binding>;

        static constexpr HamJet::Types::DanfossECSTypes::InverterFault1FlagID V1MotorFaults1[] =
        {
            HamJet::Types::DanfossECSTypes::InverterFault1FlagID::MotorDEndBearingOverTemperatureFault,
            HamJet::Types::DanfossECSTypes::InverterFault1FlagID::MotorNEndBearingOverTemperatureFault
        };
        static constexpr HamJet::Types::DanfossECSTypes::InverterFault2FlagID  V1MotorFaults2[] =
        {
            HamJet::Types::DanfossECSTypes::InverterFault2FlagID::MotorWindingOverTemperatureFault,
        };

        Inverter( uint16_t globalIndex, const V1Binder& binder,
                  HamJet::Comms::Modbus::ModbusTCPClient& client )
            :
            IndexedSystemFunction{ globalIndex },
            _status{ binder.BindRegister( V1BindingFields::StatusOffset ), client },
            _highestTemperature{ binder.BindRegister( V1BindingFields::HighestTemperatureOffset ), client },
            _faults1{ binder.BindRegister( V1BindingFields::Faults1Offset ), client },
            _faults2{ binder.BindRegister( V1BindingFields::Faults2Offset ), client },
            _v1warnings{ binder.BindRegister( V1BindingFields::WarningOffset ), client }
        {
        }

        Inverter( uint16_t globalIndex,
                  const V2Binder1& binder1,
                  const V2Binder2& binder2,
                  HamJet::Models::System::ModbusSourceBinding inverterStatus,
                  HamJet::Comms::Modbus::ModbusTCPClient& client )
            :
            IndexedSystemFunction{ globalIndex },
            _warnings1{ binder1.BindRegister( V2Binding1Fields::Warning1Offset ), client },
            _junctionTemperature{ binder1.BindRegister( V2Binding1Fields::JunctionTemperatureOffset ), client },
            _basePlateTemperature{ binder1.BindRegister( V2Binding1Fields::BasePlateTemperatureOffset ), client },
            _state{ binder2.BindRegister( V2Binding2Fields::StateOffset ), client },
            _inverterStatus{ inverterStatus, client },
            _warnings2{ binder2.BindRegister( V2Binding2Fields::Warning2Offset ), client }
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
        V1ConverterStatusFlags Status() const { return _status.Value( {} ); }
        DiscretionaryTemperature HighestTemperature() const override { return _highestTemperature.DiscretionaryValue(); }
        InverterFault1Flags Faults1() const { return _faults1.Value( {} ); }
        InverterFault2Flags Faults2() const { return _faults2.Value( {} ); }
        V1InverterWarningFlags V1InverterWarnings() const { return _v1warnings.Value( {} ); }

        // V2 Only
        V2InverterWarning1Flags V2InverterWarnings() const { return _warnings1.Value( {} ); }
        DiscretionaryTemperature JunctionTemperature() const override { return _junctionTemperature.DiscretionaryValue(); }
        DiscretionaryTemperature BasePlateTemperature() const override { return _basePlateTemperature.DiscretionaryValue(); }
        auto InverterState() const { return _state.DiscretionaryValue(); }
        V2InverterStatus1Flags InverterStatus() const { return _inverterStatus.Value( {} ); }
        V2InverterWarning2Flags InverterWarnings2() const { return _warnings2.Value( {} ); }

        // Model
        virtual HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const override;
        virtual bool HasFault() const override;

        virtual HamJet::Types::HJTypes::MonitoredStatus HighestTemperatureStatus() const;

    private:

        // Sources

        // V1 Only
        FlagsModbusSource<V1ConverterStatusFlags> _status;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _highestTemperature;
        FlagsModbusSource<InverterFault1Flags> _faults1;
        FlagsModbusSource<InverterFault2Flags> _faults2;
        FlagsModbusSource<V1InverterWarningFlags> _v1warnings;

        // V2 Only
        FlagsModbusSource<V2InverterWarning1Flags> _warnings1;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _junctionTemperature;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Temperature> _basePlateTemperature;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::V2ConverterState> _state;
        FlagsModbusSource<V2InverterStatus1Flags> _inverterStatus;
        FlagsModbusSource<V2InverterWarning2Flags> _warnings2;
    };

    class PropulsionInverter : public Inverter
    {
    public:
        using PropulsionBindingFields = HamJet::Types::DanfossECSTypes::PropulsionInverterBinding::Fields;
        using PropulsionBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::PropulsionInverterBinding>;

        // V1
        PropulsionInverter( const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                            const V1Binder& binder,
                            HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            Inverter{ globalIndex, binder, client },
            _powner{ nullptr }
        {}

        // V2
        PropulsionInverter( const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                            const PropulsionBinder& propulsionBinder,
                            const V2Binder1& binder1,
                            const V2Binder2& binder2,
                            HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            Inverter{ globalIndex, binder1, binder2,
                      propulsionBinder.BindRegister( PropulsionBindingFields::Status ),
                      client },
            _propulsionInverterStatus{ binder1.BindRegister( V2Binding1Fields::StatusOffset ), client },
            _v2faults{ propulsionBinder.BindRegister( PropulsionBindingFields::Faults ), client },
            _powner{ nullptr }
        {}

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor )
        {
            return visitor.Visit( *this );
        }

        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor );

        /// Sources

        // V2 Only
        PropulsionInverterStatusFlags PropulsionInverterStatus() const { return _propulsionInverterStatus.Value( {} ); }
        V2ElectricMachineInverterFaultFlags V2InverterFaults() const { return _v2faults.Value( {} ); }

        /// Model
        ///
        void SetParent( ElectricPropulsionLine& parent );
        ElectricPropulsionLine* ParentPropulsionLine() const { return _powner; }

        bool HasFault() const override;
        bool IsInLocal() const override;

        /// @see IConverter::FuseState
        ///
        HamJet::Types::HJTypes::Discrete FuseState() const override;

        /// This checks V1 only - use FuseState if you just want to check whichever is fitted
        ///
        HamJet::Types::HJTypes::Discrete V1FuseState() const;

        HamJet::Types::HJTypes::SwitchState DisconnectorState() const override;
        HamJet::Types::HJTypes::MonitoredStatus JunctionTemperatureStatus() const override;
        HamJet::Types::HJTypes::MonitoredStatus BasePlateTemperatureStatus() const override;

        /// Has a converter fuse fault been detected - for V1 layouts only
        /// For V2, please use the V2InverterFaults fault flag directly
        ///
        bool V1FuseIsNotOk() const { return V1FuseState() == HamJet::Types::HJTypes::Discrete::Off; }

        bool RedundantPowerSupplyFailure() const;
        bool EmergencyStopInputFailure() const;
        bool PropulsionPowerLimitIsActive() const;

    private:
        // V2 Only
        FlagsModbusSource<PropulsionInverterStatusFlags> _propulsionInverterStatus;
        FlagsModbusSource<V2ElectricMachineInverterFaultFlags> _v2faults;

        // Model
        ElectricPropulsionLine* _powner;
    };

    class GensetInverter : public Inverter
    {
    public:
        using GensetInverterBindingFields = HamJet::Types::DanfossECSTypes::GensetInverterBinding::Fields;
        using GensetInverterBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::GensetInverterBinding>;

        // V2
        GensetInverter( const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                        const GensetInverterBinder& gensetBinder,
                        const V2Binder1& binder1,
                        const V2Binder2& binder2,
                        HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            Inverter{ globalIndex, binder1, binder2,
                      gensetBinder.BindRegister( GensetInverterBindingFields::Status ),
                      client },
            _gensetInverterStatus{ binder1.BindRegister( V2Binding1Fields::StatusOffset ), client },
            _v2faults{ gensetBinder.BindRegister( GensetInverterBindingFields::Faults ), client },
            _powner{ nullptr }
        {}

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor )
        {
            return visitor.Visit( *this );
        }
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor );

        /// Sources
        ///

        // V2 Only
        bool GensetInverterStatusIsFitted() const { return _gensetInverterStatus.IsFitted(); }
        GensetInverterStatusFlags GensetInverterStatus() const { return _gensetInverterStatus.Value( {} ); }
        V2ElectricMachineInverterFaultFlags V2InverterFaults() const { return _v2faults.Value( {} ); }

        /// Model
        ///
        void SetParent( Genset& parent );
        Genset* ParentSystem() const { return _powner; }

        bool HasFault() const override;
        bool IsInLocal() const override;

        /// @see IConverter::FuseState
        ///
        HamJet::Types::HJTypes::Discrete FuseState() const override;

        HamJet::Types::HJTypes::MonitoredStatus JunctionTemperatureStatus() const override;
        HamJet::Types::HJTypes::MonitoredStatus BasePlateTemperatureStatus() const override;

        bool RedundantPowerSupplyFailure() const;
        bool DCCurrentSensorSignalIsInvalid() const;

    private:
        FlagsModbusSource<GensetInverterStatusFlags> _gensetInverterStatus;
        FlagsModbusSource<V2ElectricMachineInverterFaultFlags> _v2faults;
        // Model
        Genset* _powner;
    };

    class HouseInverter : public Inverter
    {
    public:
        using HouseInverterBinder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::HouseInverterBinding>;

        // V1
        HouseInverter( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                       const V1Binder& inverterBinder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            Inverter( globalIndex, inverterBinder, client ),
            _powner { nullptr }
        {}

        // V2
        HouseInverter( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                       const HouseInverterBinder& binder,
                       const V2Binder1& binder1,
                       const V2Binder2& binder2,
                       HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            Inverter{ globalIndex, binder1, binder2,
                      binder.BindRegister( HamJet::Types::DanfossECSTypes::HouseInverterBinding::Fields::Status ),
                      client },
            _powner{ nullptr },
            _houseInverterStatus{ binder1.BindRegister( V2Binding1Fields::StatusOffset ), client },
            _v2faults1{ binder.BindRegister( HamJet::Types::DanfossECSTypes::HouseInverterBinding::Fields::Faults1 ), client },
            _v2faults2{ binder.BindRegister( HamJet::Types::DanfossECSTypes::HouseInverterBinding::Fields::Faults2 ), client }
        {}

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor )
        {
            return visitor.Visit( *this );
        }
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor );

        /// Sources
        ///

        // V2 Only
        HouseInverterStatusFlags HouseInverterStatus() const { return _houseInverterStatus.Value( {} ); }
        V2HouseLoadInverterFault1Flags V2Faults1() const { return _v2faults1.Value( {} ); }
        V2HouseLoadInverterFault2Flags V2Faults2() const { return _v2faults2.Value( {} ); }

        /// Model
        ///
        void SetParent( ACHouseLoad& parent );
        ACHouseLoad* ParentSystem() const { return _powner; }

        bool HasFault() const override;
        bool IsInLocal() const override;

        /// @see IConverter::FuseState
        ///
        HamJet::Types::HJTypes::Discrete FuseState() const override;

        HamJet::Types::HJTypes::MonitoredStatus JunctionTemperatureStatus() const override;
        HamJet::Types::HJTypes::MonitoredStatus BasePlateTemperatureStatus() const override;

        bool RedundantPowerSupplyFailure() const;

    private:
        // Model
        ACHouseLoad* _powner;
        FlagsModbusSource<HouseInverterStatusFlags> _houseInverterStatus;
        FlagsModbusSource<V2HouseLoadInverterFault1Flags> _v2faults1;
        FlagsModbusSource<V2HouseLoadInverterFault2Flags> _v2faults2;
    };
}


