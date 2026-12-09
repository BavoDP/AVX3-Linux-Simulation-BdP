#include "XCPElectricalSystemModelManager.h"
#include "XCPTypeConvert.h"
#include "OperatingConditionManager.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "SystemModelBase/DysfunctionalVisitor.h"

using namespace AVX3;
using namespace AVX3::XCPElectricalSystemModel;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Diagnostics;

void XCPElectricalSystemModelManager::HandleNewParametersLoaded()
{
    XCPElectricalSystemModelManager::Instance().UpdateSystemModel();
}

void AVX3::XCPElectricalSystemModelManager::Tick()
{
    if ( Exists() )
    {
        Instance()._model.Tick();
    }
}

void XCPElectricalSystemModelManager::UpdateSystemModel()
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
         ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() == HJTypes::ElectricalSystemInterfaceType::XCP ) ||
         ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() == HJTypes::ElectricalSystemInterfaceType::XCPFlagBased ) )
    {
        // Build a new XCP Electrical System Model from Binding Data.
        BuildSystemModel();
    }

    XCPElectricalSystemModelUpdated();
}

bool XCPElectricalSystemModelManager::AnySourceDysfunctional()
{
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the system model
        DysfunctionalVisitor visitor;
        _model.Host( visitor );

        _dyfunctionalSourceID = visitor.DysfunctionalSourceID();

        return visitor.Dyfunctional();
    }
    else
    {
        return false;
    }
}

void XCPElectricalSystemModelManager::HandleElectricMachineFeedback( const XCProtocol::ElectricMachineFeedback& message,
                                                                     NetworkPortReference sourceNetwork,
                                                                     ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if we don't exist
    // Continue to update the model even when stopped as this is useful for support activities
    if ( !Exists() )
    {
        return;
    }
    if ( auto* pelectricPropulsionLine = Instance()._model.FindElectricPropulsionLine( ToLocation( message.Location ) );
         pelectricPropulsionLine != nullptr )
    {
        pelectricPropulsionLine->UpdateElectricMachineSources( message, true );
    }
}

void XCPElectricalSystemModelManager::HandleElectricMachineFeedbackFlagBased( const XCProtocol::ElectricMachineFeedbackFlagBased& message,
                                                                              NetworkPortReference sourceNetwork,
                                                                              ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if we don't exist
    // Continue to update the model even when stopped as this is useful for support activities
    if ( !Exists() )
    {
        return;
    }
    if ( auto* pelectricPropulsionLine = Instance()._model.FindElectricPropulsionLine( ToLocation( message.Location ) );
         pelectricPropulsionLine != nullptr )
    {
        pelectricPropulsionLine->UpdateElectricMachineSources( message, true );
    }
}

void XCPElectricalSystemModelManager::HandleElectricPropulsionFaults( const XCProtocol::ElectricPropulsionFaults& message,
                                                                      NetworkPortReference sourceNetwork,
                                                                      ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if we don't exist
    // Continue to update the model even when stopped as this is useful for support activities
    if ( !Exists() )
    {
        return;
    }
    if ( auto* pelectricPropulsionLine = Instance()._model.FindElectricPropulsionLine( ToLocation( message.Location ) );
         pelectricPropulsionLine != nullptr )
    {
        pelectricPropulsionLine->UpdateElectricPropulsionFaultSources( message, true );
    }
}

void XCPElectricalSystemModelManager::HandleElectricalSystemFaults( const XCProtocol::ElectricalSystemFaults& message,
                                                                    NetworkPortReference sourceNetwork,
                                                                    ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if we don't exist
    // Continue to update the model even when stopped as this is useful for support activities
    if ( !Exists() )
    {
        return;
    }
    if ( auto* pelectricalSystemController = Instance()._model.ElectricalSystemController();
         pelectricalSystemController  != nullptr )
    {
        // Check that the scope matches.
        const auto ourScope = Instance()._model.Scope();
        bool locationMatchesScope = false;
        if ( ourScope == HJTypes::ElectricalSystemScope::Port )
        {
            locationMatchesScope = ( ToLocation( message.Location ) == HJTypes::PropulsionLineLocation::PortOuter );
        }
        else if ( ourScope == HJTypes::ElectricalSystemScope::Starboard )
        {
            locationMatchesScope = ( ToLocation( message.Location ) == HJTypes::PropulsionLineLocation::StarboardOuter );
        }
        else if ( ourScope == HJTypes::ElectricalSystemScope::Vessel )
        {
            // Early versions of the protocol document specified that for Vessel scope electrical systems
            // the Location in the ElectricalSystemFaults message should be set to Engine1 (Port).
            // Later versions specified "Global = 0xFF". Furthermore, for F2459 the Port ESIU receives a message
            // with the Location set to Port and the Starboard ESIU one set to Starboard. On that vessel
            // the ESIUs are set up with Port / Starboard Scope Electrical Systems but Vessel Scope Energy Storage Systems
            // which are no longer supported, so if we ever upgrade that boat we'd set the ESIUs to both be Vessel scope.
            //
            // To avoid any problems, we are totally permissive here - if we're bound with
            // Vessel scope accept ANY value for the Location field as there is
            // only one electrical system.
            locationMatchesScope = true;
        }
        // else invalid scope - leave at false

        if ( locationMatchesScope )
        {
            pelectricalSystemController->UpdateElectricalSystemFaultSources( message, true );
        }
    }
}

void XCPElectricalSystemModelManager::HandleEnergyStorageSystemStatus( const XCProtocol::EnergyStorageSystemStatus& message,
                                                                       NetworkPortReference sourceNetwork,
                                                                       ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if we don't exist
    // Continue to update the model even when stopped as this is useful for support activities
    if ( !Exists() )
    {
        return;
    }
    auto& model = Instance()._model;
    if ( ( model.Scope() == ToScope( message.Location ) ) &&
         model.EnergyStorageSystem() != nullptr )

    {
        model.EnergyStorageSystem()->UpdateEnergyStorageSystemStatusSources( message, true );
    }
}

void XCPElectricalSystemModelManager::ClearModel()
{
    _model.Clear();
    // Reset heap
    _modelItemHeap.Clear();
}

void XCPElectricalSystemModelManager::BuildSystemModel()
{
    _model.SetScope( ESIUControlInterface::Binding().XCPElectricalSystem.Context.Scope );

    {
        // Build the ElectricalSystemController
        ElectricalSystemController* pelectricalSystemController = BuildElectricalSystemController();
        if ( pelectricalSystemController != nullptr )
        {
            pelectricalSystemController->SetParent( _model );

        }

    }

    // Build all of the Electric Propulsion-Lines (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( ElectricPropulsionLine* pelectricPropulsionLine = BuildElectricPropulsionLine( index );
              pelectricPropulsionLine != nullptr;
              pelectricPropulsionLine = BuildElectricPropulsionLine( ++index ) )
        {
            // We got one! Link the Electric Propulsion-Line to the System...
            pelectricPropulsionLine->SetParent( _model );
            Trace::WriteLineIf( _Trace, "Add Electric Propulsion-Line ( Index=%u )", index );
        }
    }

    // Build the Energy Storage Systems (if any)
    {
        if ( EnergyStorageSystem* penergyStorageSystem = BuildEnergyStorageSystem();
              penergyStorageSystem != nullptr )
        {
            // We got one! Link the Energy Storage System to the System...
            penergyStorageSystem->SetParent( _model );
            Trace::WriteLineIf( _Trace, "Add Energy Storage System)" );
        }
    }

}

ElectricalSystemController* XCPElectricalSystemModelManager::BuildElectricalSystemController()
{
    auto binding = ESIUControlInterface::Binding().XCPElectricalSystem.ElectricalSystemController;
    auto* pelectricalSystemController = new( _modelItemHeap ) ElectricalSystemController();
    if ( !binding.AlarmIndicationIsFitted && pelectricalSystemController != nullptr )
    {
        pelectricalSystemController->Faults().SetEnabled( false );
    }
    return pelectricalSystemController;
}

ElectricPropulsionLine* XCPElectricalSystemModelManager::BuildElectricPropulsionLine( uint32_t index )
{
    ElectricPropulsionLine* ppropulsionLine = nullptr;
    if ( index < ESIUControlInterface::Binding().XCPElectricalSystem.ElectricPropulsionLineCount )
    {
        const auto& binding = ESIUControlInterface::Binding().XCPElectricalSystem.ElectricPropulsionLine[index];
        ppropulsionLine = new( _modelItemHeap ) ElectricPropulsionLine( binding.Location );

        if ( ppropulsionLine != nullptr )
        {
            if ( !binding.AlarmIndicationIsFitted )
            {
                ppropulsionLine->Faults().SetEnabled( false );
            }
            if ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() == HJTypes::ElectricalSystemInterfaceType::XCPFlagBased )
            {
                ppropulsionLine->ElectricMachineModeFeedback().SetEnabled( false );
                ppropulsionLine->GearboxInterlock().SetEnabled( false );
            }
            else if ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() == HJTypes::ElectricalSystemInterfaceType::XCP )
            {
                ppropulsionLine->GearboxInterlock().SetEnabled( binding.GearboxInterlockIsFitted );
                ppropulsionLine->PTIModeActive().SetEnabled( false );
                ppropulsionLine->PTOModeActive().SetEnabled( false );
            }
        }
    }
    return ppropulsionLine;
}

EnergyStorageSystem* XCPElectricalSystemModelManager::BuildEnergyStorageSystem()
{
    EnergyStorageSystem* pess = nullptr;
    if ( ESIUControlInterface::Binding().XCPElectricalSystem.EnergyStorageSystemIsFitted )
    {
        pess = new( _modelItemHeap ) EnergyStorageSystem();
    }
    return pess;
}
