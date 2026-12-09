/// ESIU Control Interface Danfoss ECS Model Manager
///
/// Manages the model of the Danfoss ECS that an DanfossECS has
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJDataUtilities/Utilities.h"
#include "SystemModelBase/LostFunctionalityVisitor.h"

#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "LayoutBinder.h"
#include "OperatingConditionManager.h"

#include "DanfossECSModelManager.h"


using namespace HamJet::Comms::Modbus;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace AVX3;

namespace
{
    // Validate Danfoss ECS Binding (Node Record) to System Constraints. Where possible the Node Record should be statically
    // constrained to be within these constraints, so that when it changes, we know what else needs to change.
    using DanfossECSBinding = ESIUControlInterfaceNodeRecord::BindingSection::DanfossECSSection;
    static_assert( DanfossECSBinding::MaximumEditronControlSystemCount <= SystemConstraints::MaximumEditronControlSystems );

    static_assert( DanfossECSBinding::MaximumElectricPropulsionLineCount <= SystemConstraints::MaximumElectricPropulsionLines );
    static_assert( DanfossECSBinding::ElectricPropulsionLineSection::MaximumInverterCount <= SystemConstraints::MaximumPropulsionInvertersPerOwner );

    static_assert( DanfossECSBinding::MaximumACHouseLoadCount <= SystemConstraints::MaximumHouseLoads );
    static_assert( DanfossECSBinding::ACHouseLoadSection::MaximumInverterCount <= SystemConstraints::MaximumHouseInvertersPerOwner );

    template<typename LayoutT, typename SectionEnumT>
    auto MakeBinder( const LayoutT& layout, SectionEnumT section,
                     HoldingRegisterAddress baseAddress = Zero<HoldingRegisterAddress> )
    {
        // This should only be called if a Node Record exists, but be defensive and check anyway:
        _DEBUG_ASSERT_( ESIUControlInterface::NodeRecordExists() );
        const bool useHoldingRegistersForReadOnly = ESIUControlInterface::NodeRecordExists() &&
                                                    ESIUControlInterface::Binding().DanfossECS.Configuration.UseHoldingRegistersForReadOnly;

        return LayoutBinder<LayoutT>{ layout,
                                      ExternalElectricalSystemFunctionSubSection{ static_cast<ExternalElectricalSystemFunctionSubSection::BaseT>( section ) },
                                      useHoldingRegistersForReadOnly,
                                      baseAddress };
    }
}

void DanfossECSModelManager::HandleNewParametersLoaded()
{
    DanfossECSModelManager::Instance().UpdateSystemModel();
}

void DanfossECSModelManager::Tick()
{
    if ( !Exists() )
    {
        return;
    }
    auto& instance = Instance();
    instance._interface.Tick();

    const EditronControlSystem* pecs = instance._model.FindEditronControlSystem( 0 );
    if ( pecs != nullptr )
    {
        instance._interface.UpdateHeartbeatFromRegister( pecs->LiveCounter() );
    }
    else
    {
        // We haven't built an ECS model. This could be intentional and a valid config, or it
        // could mean we don't have a valid node record. In either case, we can't monitor the
        // Live Counter, so the ECS Timeout Fault shouldn't be raised.
        instance._interface.SetHeartbeatNotFitted();
    }
}

void DanfossECSModelManager::UpdateSystemModel()
{
    if ( ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped ) &&
         ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation ) )
    {
        // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
        _DEBUG_ASSERT_( false );
        return;
    }

    // Clear ourselves out
    ClearModel();
    // Build the new Model...

    if ( ESIUControlInterface::NodeRecordExists() &&
         ESIUControlInterface::Binding().DanfossECSIsFitted )
    {
        _interface =
        {
            _modbusClientHeap,
            ESIUControlInterfaceParameters::ECSIPAddress(),
            ESIUControlInterfaceParameters::ECSModbusTCPPort(),
            ESIUControlInterfaceParameters::ECSModbusTCPMaximumRequestGap(),
            ESIUControlInterfaceParameters::ECSModbusTCPTargetCycleTime()
        };

        _phighRateClient = ModbusTCPClient::BuildModbusTCPClient( _modbusClientHeap,
                                                                  ESIUControlInterfaceParameters::ECSIPAddress(),
                                                                  ESIUControlInterfaceParameters::ECSModbusTCPPort(),
                                                                  ESIUControlInterfaceParameters::ECSModbusTCPMaximumRequestGap(),
                                                                  TimeInterval::FromConstant( 0.1 ) );

        if ( ( _interface.Client() != nullptr ) && ( _phighRateClient != nullptr ) )
        {
            // Build a new Danfoss ECS Model from Binding Data.
            // From here on, these functions all assume the _interface.Client() and _phighRateClient are not null.
            BuildSystemModel();
            _interface.StartPolling();
            _phighRateClient->StartPolling();
        }
    }

    DanfossECSModelUpdated();
}

const ModbusTCPClientDiagnostics* DanfossECSModelManager::ClientDiagnostics( DiagnosticInstance instance ) const
{
    switch( instance.BaseValue() )
    {
        case 0:
            // We designate the standard Modbus client, which accesses the majority of registers, as instance 0.
            return _interface.Client();
        case 1:
            // We designate the high-rate client as instance 1.
            return _phighRateClient;
        default:
            return nullptr;
    }
}

bool DanfossECSModelManager::HasCommunicationFault() const
{
    return _interface.HasCommunicationFault().value_or( false );
}

bool DanfossECSModelManager::HasTimeoutFault() const
{
    return _interface.IsDysfunctional().value_or( false );
}

bool DanfossECSModelManager::HasConnectionFault() const
{
    return _interface.HasConnectionFault().value_or( false );
}

bool DanfossECSModelManager::HasIntermittentConnection() const
{
    return _interface.HasIntermittentConnection().value_or( false );
}

void DanfossECSModelManager::ClearModel()
{
    // Clear all of the SystemModel's Lists
    _model.Clear();
    // Destroy the TCP client - we could be connecting to a different host
    // next
    _interface = {};

    // Destroy the high-rate TCP client.
    if ( _phighRateClient != nullptr )
    {
        _phighRateClient->~ModbusTCPClient();
        _phighRateClient = nullptr;
    }

    // Reset heaps
    _modelItemHeap.Clear();
    _modbusClientHeap.Clear();
}

void DanfossECSModelManager::BuildSystemModel()
{
    _model.SetScope( ESIUControlInterface::Binding().DanfossECS.Context.Scope );

    // Build all of the Editron Control Systems (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( EditronControlSystem* peditronControlSystem = BuildEditronControlSystem( index );
              peditronControlSystem != nullptr;
              peditronControlSystem = BuildEditronControlSystem( ++index ) )
        {
            peditronControlSystem->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add Editron Control System( Index=%u )", index );
        }
    }

    // Build all of the Electric Propulsion-Lines (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( ElectricPropulsionLine* pelectricPropulsionLine = BuildElectricPropulsionLine( index );
              pelectricPropulsionLine != nullptr;
              pelectricPropulsionLine = BuildElectricPropulsionLine( ++index ) )
        {
            pelectricPropulsionLine->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add Electric PropulsionLine( Index=%u )", index );
        }
    }

    // Build all of the AC House Loads (if any)
    {
        uint32_t index = 0;
        for ( ACHouseLoad* pachouseLoad = BuildACHouseLoad( index );
              pachouseLoad != nullptr;
              pachouseLoad = BuildACHouseLoad( ++index ) )
        {
            pachouseLoad->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add AC House Load( Index=%u )", index );
        }
    }

    // Build all of the Energy Storage Systems (if any)
    {
        EnergyStorageSystem* penergyStorageSystem = BuildEnergyStorageSystem();
        if ( penergyStorageSystem != nullptr )
        {
            penergyStorageSystem->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add AC Energy Storage System" );
        }
    }

    // Build SystemControl (if any)
    {

        SystemControl* psystemControl = BuildSystemControl();
        if ( psystemControl != nullptr )
        {
            psystemControl->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add System Controller" );
        }
    }

    // Build DCLink (if any)
    {

        DCLink* pdcLink = BuildDCLink();
        if ( pdcLink != nullptr )
        {
            pdcLink->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add DCLink" );
        }
    }

    // Build Genset (if any)
    {

        Genset* pgenset = BuildGenset();
        if ( pgenset != nullptr )
        {
            pgenset->SetParentSystem( _model );
            Trace::WriteLineIf( _Trace, "Add Genset" );
        }
    }
}

EditronControlSystem* DanfossECSModelManager::BuildEditronControlSystem( uint32_t index )
{

    EditronControlSystem* peditronControlSystem = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( index < binding.EditronControlSystemCount )
    {
        const auto& ecsBinding = binding.EditronControlSystem[index].Binding;
        const auto binder = MakeBinder( ecsBinding, 0 );
        peditronControlSystem = new( _modelItemHeap ) EditronControlSystem( ecsBinding.GlobalIndex, binder, *_interface.Client() );
    }
    return peditronControlSystem;
}

ElectricPropulsionLine* DanfossECSModelManager::BuildElectricPropulsionLine( uint32_t index )
{

    ElectricPropulsionLine* ppropulsionLine = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;

    if ( index < binding.ElectricPropulsionLineCount )
    {
        const auto& pline = binding.ElectricPropulsionLine[index];
        const auto& eplBinding = pline.Binding.ElectricPropulsionLine;
        const auto& emBinding = pline.Binding.ElectricMachine;
        const auto eplBinder = MakeBinder( eplBinding, 0 );
        const auto emBinder = MakeBinder( emBinding, 0 );
        ppropulsionLine = new( _modelItemHeap ) ElectricPropulsionLine( eplBinding.GlobalIndex, pline.Binding.Location, eplBinder,
                                                                        emBinding.GlobalIndex, emBinder, *_interface.Client(),
                                                                        *_phighRateClient );
        if ( ppropulsionLine != nullptr )
        {
            PropulsionInverter* pinverter = nullptr;

            if ( binding.V1InverterIsFitted )
            {
                const auto& v1InverterLayout = binding.V1Inverter.Layout;
                for ( uint32_t i = 0; i < pline.InverterCount; i++ )
                {
                    const auto& inverter = pline.Inverter[i];
                    const auto inverterBinder = MakeBinder( v1InverterLayout, DanfossECSTypes::PropulsionInverterSubSections::InverterLayout1,
                                                            inverter.InverterBinding.BaseAddress1 );
                    pinverter = new( _modelItemHeap ) PropulsionInverter( inverter.Binding.GlobalIndex, inverterBinder, *_interface.Client() );
                    if ( pinverter != nullptr )
                    {
                        pinverter->SetParent( *ppropulsionLine );
                    }
                }
            }
            else if ( binding.V2InverterIsFitted )
            {
                for ( uint32_t i = 0; i < pline.InverterCount; i++ )
                {
                    const auto& inverter = pline.Inverter[i];
                    const auto propulsionInverterBinder = MakeBinder( inverter.Binding,
                                                                      DanfossECSTypes::PropulsionInverterSubSections::Binding );
                    const auto inverterBinder1 = MakeBinder( binding.V2Inverter.Layout1,
                                                             DanfossECSTypes::PropulsionInverterSubSections::InverterLayout1,
                                                             inverter.InverterBinding.BaseAddress1 );
                    const auto inverterBinder2 = MakeBinder( binding.V2Inverter.Layout2,
                                                             DanfossECSTypes::PropulsionInverterSubSections::InverterLayout2,
                                                             inverter.InverterBinding.BaseAddress2 );
                    pinverter = new( _modelItemHeap ) PropulsionInverter( inverter.Binding.GlobalIndex, propulsionInverterBinder,
                                                                          inverterBinder1, inverterBinder2, *_interface.Client() );
                    if ( pinverter != nullptr )
                    {
                        pinverter->SetParent( *ppropulsionLine );
                    }
                }
            }
            else
            {
                Trace::WriteLine( "Error: Neither V1Inverter nor V2Inverter is fitted in PropulsionLine." );
                // PENDING - This is valid for an EVM-like setup!
                _DEBUG_ASSERT_( false );
            }
        }
    }
    return ppropulsionLine;
}

ACHouseLoad* DanfossECSModelManager::BuildACHouseLoad( uint32_t index )
{
    ACHouseLoad* pachouseLoad = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( index < binding.ACHouseLoadCount )
    {
        const auto& acHouseLoad = binding.ACHouseLoad[index];
        const auto& acHouseLoadBinding = acHouseLoad.Binding.ACHouseLoad;
        const auto binder = MakeBinder( acHouseLoadBinding, 0 );
        pachouseLoad = new( _modelItemHeap ) ACHouseLoad( acHouseLoadBinding.GlobalIndex, binder, *_interface.Client() );

        if ( pachouseLoad != nullptr )
        {
            HouseInverter* pinverter = nullptr;

            for ( uint32_t i = 0; i < acHouseLoad.InverterCount; i++ )
            {
                const auto& inverter = acHouseLoad.Inverter[i];
                if ( binding.V1InverterIsFitted )
                {
                    const auto houseInveterBinder = MakeBinder( binding.V1Inverter.Layout,
                                                                DanfossECSTypes::HouseInverterSubSections::InverterLayout1,
                                                                inverter.InverterBinding.BaseAddress1 );
                    pinverter = new( _modelItemHeap ) HouseInverter( inverter.Binding.GlobalIndex, houseInveterBinder, *_interface.Client() );
                }
                else if ( binding.V2InverterIsFitted )
                {
                    const auto houseInverterBinder = MakeBinder( inverter.Binding, DanfossECSTypes::HouseInverterSubSections::Binding );
                    const auto inverterBinder1 = MakeBinder( binding.V2HouseInverter.Layout1,
                                                             DanfossECSTypes::HouseInverterSubSections::InverterLayout1,
                                                             inverter.InverterBinding.BaseAddress1 );
                    const auto inverterBinder2 = MakeBinder( binding.V2HouseInverter.Layout2,
                                                             DanfossECSTypes::HouseInverterSubSections::InverterLayout2,
                                                             inverter.InverterBinding.BaseAddress2 );
                    pinverter = new( _modelItemHeap ) HouseInverter( inverter.Binding.GlobalIndex, houseInverterBinder,
                                                                     inverterBinder1, inverterBinder2,
                                                                     *_interface.Client() );
                }
                else
                {
                    Trace::WriteLine( "Error: Neither V1Inverter nor V2Inverter is fitted in AC House Load." );
                    _DEBUG_ASSERT_( false );
                }
                if ( pinverter != nullptr )
                {
                    pinverter->SetParent( *pachouseLoad );
                }
            }
        }
    }
    return pachouseLoad;
}

EnergyStorageSystem* DanfossECSModelManager::BuildEnergyStorageSystem()
{
    EnergyStorageSystem* penergyStorageSystem = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( binding.EnergyStorageSystemIsFitted )
    {
        const auto& ess = binding.EnergyStorageSystem;
        penergyStorageSystem = new( _modelItemHeap ) EnergyStorageSystem( ess.Binding.EnergyStorageSystem.GlobalIndex,
                                                                          *_interface.Client() );
        if ( penergyStorageSystem != nullptr )
        {
            // Building Battery String Group
            for ( uint32_t i = 0; i < ess.BatteryStringGroupCount; i++ )
            {
                const auto& bsg = ess.BatteryStringGroup[i];
                BatteryStringGroup* pbsg = nullptr;
                const auto binder = MakeBinder( bsg.Binding, DanfossECSTypes::BatteryStringGroupSubSections::Binding );

                if ( binding.V1BatteryStringGroupIsFitted && binding.V1DCDCConverterIsFitted )
                {
                    const auto layoutBinder = MakeBinder( binding.V1BatteryStringGroup.Layout, DanfossECSTypes::BatteryStringGroupSubSections::Layout,
                                                          bsg.Binding.BaseAddress );
                    const auto dcdcConverterBinder = MakeBinder( binding.V1DCDCConverter.Layout, DanfossECSTypes::DCDCConverterSubSections::Layout,
                                                                 bsg.DCDCConverter.BaseAddress );
                    pbsg = new( _modelItemHeap ) BatteryStringGroup( bsg.Binding.GlobalIndex,
                                                                     layoutBinder,
                                                                     bsg.DCDCConverter.GlobalIndex, dcdcConverterBinder,
                                                                     *_interface.Client() );
                }
                else if ( binding.V2BatteryStringGroupIsFitted && binding.V2DCDCConverterIsFitted )
                {
                    const auto layoutBinder = MakeBinder( binding.V2BatteryStringGroup.Layout, DanfossECSTypes::BatteryStringGroupSubSections::Layout,
                                                          bsg.Binding.BaseAddress );
                    const auto dcdcConverterBinder = MakeBinder( binding.V2DCDCConverter.Layout, DanfossECSTypes::DCDCConverterSubSections::Layout,
                                                                 bsg.DCDCConverter.BaseAddress );
                    pbsg = new( _modelItemHeap ) BatteryStringGroup( bsg.Binding.GlobalIndex, binder, layoutBinder,
                                                                     bsg.DCDCConverter.GlobalIndex, dcdcConverterBinder,
                                                                     *_interface.Client() );
                }
                else
                {
                    Trace::WriteLine( "Error: Either BatteryStringGroup or DCDCConverter is not fitted in Battery String Group." );
                    _DEBUG_ASSERT_( false );
                }
                if ( pbsg != nullptr )
                {
                    pbsg->SetParent( *penergyStorageSystem );
                }
            }
        }
    }
    return penergyStorageSystem;
}

SystemControl* DanfossECSModelManager::BuildSystemControl()
{
    SystemControl* psystemControl = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( binding.SystemControlIsFitted )
    {
        const auto& systemControlBinding = binding.SystemControl.Binding.SystemControl;
        const auto binder = MakeBinder( systemControlBinding, 0 );
        psystemControl = new( _modelItemHeap ) SystemControl( systemControlBinding.GlobalIndex, binder, *_interface.Client(), *_phighRateClient );
    }
    return psystemControl;
}

Genset* DanfossECSModelManager::BuildGenset()
{
    Genset* pgenset = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( binding.GensetIsFitted )
    {
        const auto& genset = binding.Genset;
        const auto& emBinding = genset.Binding.ElectricMachine;
        const auto binder = MakeBinder( genset.Binding.Genset, 0 );
        const auto emBinder = MakeBinder( emBinding, 0 );
        pgenset = new( _modelItemHeap ) Genset( genset.Binding.Genset.GlobalIndex, binder,
                                                emBinding.GlobalIndex, emBinder,
                                                *_interface.Client() );
        if ( pgenset != nullptr )
        {
            GensetInverter* pinverter = nullptr;
            if ( binding.V2InverterIsFitted )
            {
                for ( uint32_t i = 0; i < genset.InverterCount; i++ )
                {
                    const auto& inverter = genset.Inverter[i];
                    auto gensetInverterBinder = MakeBinder( inverter.Binding, DanfossECSTypes::GensetInverterSubSections::Binding );
                    auto inverterBinder1 = MakeBinder( binding.V2Inverter.Layout1, DanfossECSTypes::GensetInverterSubSections::InverterLayout1,
                                                       inverter.InverterBinding.BaseAddress1 );
                    auto inverterBinder2 = MakeBinder( binding.V2Inverter.Layout2, DanfossECSTypes::GensetInverterSubSections::InverterLayout2,
                                                       inverter.InverterBinding.BaseAddress2 );
                    pinverter = new( _modelItemHeap ) GensetInverter( inverter.Binding.GlobalIndex, gensetInverterBinder,
                                                                      inverterBinder1, inverterBinder2, *_interface.Client() );
                    if ( pinverter != nullptr )
                    {
                        pinverter->SetParent( *pgenset );
                    }
                }
            }
            else
            {
                Trace::WriteLine( "Error: Only V2 Inverter is supported for Gensets, but it is not fitted" );
                // Should be protected by a Node Record Check, so getting here is a programming error
                _DEBUG_ASSERT_( false );
            }
        }

    }
    return pgenset;
}

DCLink* DanfossECSModelManager::BuildDCLink()
{
    DCLink* pdcLink = nullptr;
    const auto& binding = ESIUControlInterface::Binding().DanfossECS;
    if ( binding.DCLinkIsFitted )
    {
        const auto& dcLinkBinding = binding.DCLink.Binding;
        const auto binder = MakeBinder( dcLinkBinding.DCLink, 0 );
        pdcLink = new( _modelItemHeap ) DCLink( dcLinkBinding.DCLink.GlobalIndex, binder, *_interface.Client() );
    }
    return pdcLink;

}

bool DanfossECSModelManager::LostFunctionality()
{
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the system model
        LostFunctionalityVisitor visitor;
        _model.Host( visitor );

        _dyfunctionalSourceID = visitor.LostSourceID();

        return visitor.LostFunctionality();
    }
    else
    {
        return false;
    }
}

