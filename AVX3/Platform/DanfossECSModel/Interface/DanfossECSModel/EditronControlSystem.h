/// An Editron control system in the Danfoss ECS model
///
/// An Editron control system consists of a PLC which is responsible for
/// controlling the electrical system
///

#pragma once

#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Patterns/Visitor.h"
#include "HJDataUtilities/Discretionary.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSTypes/Types.h"

namespace HamJet::Models::System::DanfossECS
{
    class DanfossECSModel;

    class EditronControlSystem : public IndexedSystemFunction
    {
    public:
        using BindingFields = HamJet::Types::DanfossECSTypes::EditronControlSystemBinding2::Fields;
        using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::EditronControlSystemBinding2>;

        EditronControlSystem( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                              const Binder& binder,
                              HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            IndexedSystemFunction{ globalIndex },
            _liveCounter{ binder.BindRegister( BindingFields::LiveCounter ), client },
            _ioWarningWord1{ binder.BindRegister( BindingFields::IOWarningWord1 ), client },
            _ioWarningWord2{ binder.BindRegister( BindingFields::IOWarningWord2 ), client },
            _ecsStatusWord{ binder.BindRegister( BindingFields::ECSStatusWord ), client },
            _ecsWarningWord1{ binder.BindRegister( BindingFields::ECSWarningWord1 ), client },
            _ecsWarningWord2{ binder.BindRegister( BindingFields::ECSWarningWord2 ), client },
            _ecsFaultWord{ binder.BindRegister( BindingFields::ECSFaultWord ), client },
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
        auto LiveCounter() const { return _liveCounter.DiscretionaryValue(); }
        IOWarningWord1Flags IOWarningWord1() const { return _ioWarningWord1.Value( {} ); }
        IOWarningWord2Flags IOWarningWord2() const { return _ioWarningWord2.Value( {} ); }
        auto ECSStatusWord() const { return _ecsStatusWord.DiscretionaryValue(); }
        auto ECSWarningWord1() const { return _ecsWarningWord1.DiscretionaryValue(); }
        ECSWarningWord2Flags ECSWarningWord2() const { return _ecsWarningWord2.Value( {} ); }
        ECSFaultFlags ECSFaultWord() const { return _ecsFaultWord.Value( {} ); }

        // Sinks
        // NOTE - these are the commands associated with ManualEnableStatus /
        // ManualDisableStatus. The slight difference in naming reflects the names
        // used in the Danfsoss signal list

        // Model
        void SetParentSystem( DanfossECSModel& parentSystem );
        DanfossECSModel* ParentSystem() const { return _pparentSystem; }

    private:
        // Properties

        // Sources
        UInt16ModbusSource _liveCounter;
        FlagsModbusSource<IOWarningWord1Flags> _ioWarningWord1;
        FlagsModbusSource<IOWarningWord2Flags> _ioWarningWord2;
        FlagsModbusSource<ECSStatusFlags> _ecsStatusWord;
        FlagsModbusSource<ECSWarningWord1Flags> _ecsWarningWord1;
        FlagsModbusSource<ECSWarningWord2Flags> _ecsWarningWord2;
        FlagsModbusSource<ECSFaultFlags> _ecsFaultWord;
        // Model
        DanfossECSModel* _pparentSystem;
    };
}

