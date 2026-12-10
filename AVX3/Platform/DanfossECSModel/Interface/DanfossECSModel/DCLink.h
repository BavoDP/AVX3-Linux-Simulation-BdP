/// DCLink in the Danfoss ECS model
///
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "HJDataUtilities/Discretionary.h"
#include "HJTypes/Types.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSTypes/Types.h"

namespace HamJet::Models::System::DanfossECS
{
    class DanfossECSModel;

    class DCLink : public IndexedSystemFunction
    {
    public:
        using BindingFields = HamJet::Types::DanfossECSTypes::DCLinkMonitorBinding::Fields;
        using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::DCLinkMonitorBinding>;

        DCLink( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                const Binder& binder,
                HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _voltage{ binder.BindRegister( BindingFields::Voltage ), client },
            _status{ binder.BindRegister( BindingFields::Status ), client},
            _v1Warnings{ binder.BindRegister( BindingFields::Warnings ), client},
            _pparentSystem{ nullptr }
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

        // Properties

        // Sources
        auto Voltage() const { return _voltage.DiscretionaryValue(); }
        DCLinkStatusFlags Status() const { return _status.Value( {} ); }
        DCLinkWarningFlags Warnings() const { return _v1Warnings.Value( {} ); }

        // Model
        void SetParentSystem( DanfossECSModel& parentSystem );
        DanfossECSModel* ParentSystem() const { return _pparentSystem; }

        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;
        bool HasInsulationFault() const;

        /// Excludes the Insulation Fault:
        bool HasFault() const;

    private:
        // Properties

        // Sources
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Voltage> _voltage;
        FlagsModbusSource <DCLinkStatusFlags> _status;
        FlagsModbusSource <DCLinkWarningFlags> _v1Warnings;

        // Model
        DanfossECSModel* _pparentSystem;
    };
}

