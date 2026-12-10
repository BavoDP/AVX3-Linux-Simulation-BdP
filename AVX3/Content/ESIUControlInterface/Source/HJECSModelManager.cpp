/// ESIU Control Interface HJ ECS Model Manager
///

#include <stdint.h>
#include "HJECSModelManager.h"
#include "BaseOperatingConditionSTM.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJECSModel/Binding.h"
#include "HJECSModel/ClientSide.h"
#include "HJTypes/Types.h"
#include "LayoutBinder.h"
#include "ModbusComms/ModbusTCPClientDiagnostics.h"
#include "OperatingConditionManager.h"
#include "OperatingConditionSTM.h"
#include "SystemModelBase/ModbusModel.h"
#include "SystemModelBase/ModbusSource.h"


using namespace AVX3;
using namespace HamJet::Comms::Modbus;
using namespace HamJet::Models::System;
using namespace HamJet::Models::System::HJECS::Client;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

namespace
{
    // Provide a Modbus IClientBinder that implements a GlobalIndex function,
    // still using the common LayoutBinder for binding Registers.
    // This System Model never uses Holding Registers for read-only, so this can be hard-coded to false.
    template<typename LayoutT>
    class Binder : public IClientBinder<LayoutT>
    {
    public:
        explicit Binder( const LayoutT& layout, ExternalElectricalSystemFunctionSubSection subsection ) :
            _layoutBinder( layout, subsection, false ),
            _layoutBinding( layout )
        {}

        uint16_t GlobalIndex() const override
        {
            const auto* pglobalIndex = _layoutBinding.template GetField<HJTypes::ExternalElectricalSystemFunctionIndex>( LayoutT::Fields::GlobalIndex );
            return ( pglobalIndex != nullptr ) ? pglobalIndex->BaseValue() : static_cast<uint16_t>( HJTypes::ExternalElectricalSystemFunctionIndex::NotFitted );
        }

        HamJet::Models::System::ModbusSourceBinding BindRegister( typename LayoutT::Fields field ) const override
        {
            return _layoutBinder.BindRegister( field );
        }

    private:
        LayoutBinder<LayoutT> _layoutBinder;
        const LayoutT& _layoutBinding;
    };
}

HJECSModelManager::HJECSModelManager() :
    _modelItemHeap( _modelItemMemory, _RequiredSizeOfModelItemHeap ),
    _modbusClientHeap( _modbusClientMemory, _RequiredSizeOfModbusClientHeap ),
    _pelectricalSystemController( nullptr ),
    _scope( ElectricalSystemScope::Unknown )
{
}

void HJECSModelManager::HandleNewParametersLoaded()
{
    HJECSModelManager::Instance().UpdateSystemModel();
}

void HJECSModelManager::Tick()
{
    if ( !Exists() )
    {
        return;
    }

    auto& instance = Instance();
    instance._interface.Tick();

    if ( instance._pelectricalSystemController != nullptr )
    {
        const auto liveCounter = instance._pelectricalSystemController->ECSLiveCounter();
        if ( liveCounter.HasValue() )
        {
            instance._interface.UpdateHeartbeatFromValue( liveCounter.Value().BaseValue() );
        }
    }
    else
    {
        instance._interface.SetHeartbeatNotFitted();
    }
}

void HJECSModelManager::UpdateSystemModel()
{
    if ( ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped ) &&
         ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation ) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    ClearModel();

    if ( ESIUControlInterface::NodeRecordExists() &&
         ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() == ElectricalSystemInterfaceType::HJECS ) )
    {
        _scope = ResolveScope();
        _interface =
        {
            _modbusClientHeap,
            ESIUControlInterfaceParameters::ECSIPAddress(),
            ESIUControlInterfaceParameters::ECSModbusTCPPort(),
            ESIUControlInterfaceParameters::ECSModbusTCPMaximumRequestGap(),
            ESIUControlInterfaceParameters::ECSModbusTCPTargetCycleTime(),
        };

        if ( _interface.Client() != nullptr )
        {
            auto* pelectricalSystem = new ( _modelItemHeap ) ElectricalSystem( _scope );
            if ( pelectricalSystem != nullptr )
            {
                _pelectricalSystemController =
                    new ( _modelItemHeap ) ElectricalSystemController
                    {
                        Binder
                        {
                            HJECS::Binding::Default::ElectricalSystemControllerBinding,
                            ExternalElectricalSystemFunctionSubSection::FromConstant( 0 )
                        },
                        *_interface.Client()
                    };

                if ( _pelectricalSystemController != nullptr )
                {
                    pelectricalSystem->AddElectricalSystemController( *_pelectricalSystemController );
                    _model.AddElectricalSystem( *pelectricalSystem );
                    _interface.StartPolling();
                }
            }
        }
    }
}

bool HJECSModelManager::LostFunctionality() const
{
    return HasTimeoutFault();
}

const ModbusTCPClientDiagnostics* HJECSModelManager::ClientDiagnostics( DiagnosticInstance instance ) const
{
    return ( instance.BaseValue() == 0 ) ? _interface.Client() : nullptr;
}

bool HJECSModelManager::HasCommunicationFault() const
{
    return _interface.HasCommunicationFault().value_or( false );
}

bool HJECSModelManager::HasTimeoutFault() const
{
    return _interface.IsDysfunctional().value_or( false );
}

bool HJECSModelManager::HasConnectionFault() const
{
    return _interface.HasConnectionFault().value_or( false );
}

bool HJECSModelManager::HasIntermittentConnection() const
{
    return _interface.HasIntermittentConnection().value_or( false );
}

void HJECSModelManager::ClearModel()
{
    _model = {};
    _interface = {};
    _modelItemHeap.Clear();
    _modbusClientHeap.Clear();
    _pelectricalSystemController = nullptr;
    _scope = ElectricalSystemScope::Unknown;
}

ElectricalSystemScope HJECSModelManager::ResolveScope() const
{
    if ( !ESIUControlInterface::NodeRecordExists() )
    {
        return ElectricalSystemScope::Unknown;
    }

    const auto scope = ESIUControlInterface::Context().Local.ElectricalSystemInterfaceIdentifier.Position;
    return ( IsValid( scope ) && ( scope != ElectricalSystemScope::None ) ) ? scope : ElectricalSystemScope::Unknown;
}
