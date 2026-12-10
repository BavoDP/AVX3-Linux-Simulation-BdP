/// The top level Danfoss ECS System Model
///

#pragma once

#include "AVX3Types/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/SystemModel.h"

#include "DanfossECSModel/ACHouseLoad.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/EditronControlSystem.h"
#include "DanfossECSModel/ElectricPropulsionLine.h"
#include "DanfossECSModel/EnergyStorageSystem.h"
#include "DanfossECSModel/SystemConstraints.h"
#include "DanfossECSModel/Genset.h"
#include "DanfossECSModel/DCLink.h"
#include "DanfossECSModel/SystemControl.h"


namespace HamJet::Models::System::DanfossECS
{

class DanfossECSModel : public SystemModel
{
public:
    DanfossECSModel();

    /// Clear the model to an original state (empty all the Lists).
    /// Doesn't have to do anything else - everything is constructed from new every time.
    ///
    void Clear() override;

    /// Model items must host Visitors of IModelItem& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    // Properties
    // PENDING - At some point we may need to support a single Electrical System Interface
    // interfacing to multiple Energy Storage Systems. The overall model has been designed to support this,
    // and we'd support it in this model by having a top-level vector of EnergyStorageSystems each with their own scope.
    // However we don't currently need it, so for now we put Scope as a property at this level
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }
    void SetScope( HamJet::Types::HJTypes::ElectricalSystemScope scope ) { _scope = scope; }

    /// Model items must host Visitors of IndexedSystemFunction& for themselves
    /// and other System Function they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor );

    // Accessors
    ElectricPropulsionLine* FindElectricPropulsionLine( uint32_t index );
    const ElectricPropulsionLine* FindElectricPropulsionLine( uint32_t index ) const;
    ElectricPropulsionLine* FindElectricPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );
    const ElectricPropulsionLine* FindElectricPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
    ElectricMachine* FindElectricMachine( uint32_t electricPropulsionLineIndex, uint32_t index );
    const ElectricMachine* FindElectricMachine( uint32_t electricPropulsionLineIndex, uint32_t index ) const;
    EditronControlSystem* FindEditronControlSystem( uint32_t index );
    const EditronControlSystem* FindEditronControlSystem( uint32_t index ) const;
    const ACHouseLoad* FindACHouseLoad( uint32_t index ) const;
    const BatteryStringGroup* FindBatteryStringGroup( uint32_t index ) const;
    Inverter* FindInverter( HamJet::Types::HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index );
    const Inverter* FindInverter( HamJet::Types::HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index ) const;
    DCDCConverter* FindDCDCConverter( HamJet::Types::HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index);
    const DCDCConverter* FindDCDCConverter( HamJet::Types::HJTypes::ElectricalSystemFunction ownerFunction, uint32_t ownerIndex, uint32_t index) const;

    const IModelItem* FindModelItem( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                     HamJet::Types::HJTypes::DiagnosticCode diagnosticCode );

    // Model
    const ElectricPropulsionLineVector& ElectricPropulsionLines() const { return _electricPropulsionLines; }
    ElectricPropulsionLineVector& ElectricPropulsionLines() { return _electricPropulsionLines; }
    const DanfossECS::EnergyStorageSystem* EnergyStorageSystem() const { return _penergyStorageSystem; }
    DanfossECS::EnergyStorageSystem* EnergyStorageSystem() { return _penergyStorageSystem; }
    const EditronControlSystemVector& EditronControlSystems() const { return _editronControlSystems; }
    const ACHouseLoadVector& ACHouseLoads() const { return _acHouseLoads; }
    ACHouseLoadVector& ACHouseLoads() { return _acHouseLoads; }
    const DanfossECS::Genset* Genset() const { return _pgenset; }
    DanfossECS::Genset* Genset() { return _pgenset; }
    const DanfossECS::DCLink* DCLink() const { return _pdcLink; }
    const DanfossECS::SystemControl* SystemControl() const { return _psystemControl; }
    DanfossECS::SystemControl* SystemControl() { return _psystemControl; }

    void AddElectricPropulsionLine( ElectricPropulsionLine& pline );
    void SetEnergyStorageSystem( DanfossECS::EnergyStorageSystem& energyStorageSystem ) { _penergyStorageSystem = &energyStorageSystem; }
    void AddEditronControlSystem( EditronControlSystem& editronControlSystem ) { _editronControlSystems.Add( editronControlSystem ); }
    void AddACHouseLoad( ACHouseLoad& acHouseLoad ) { _acHouseLoads.Add( acHouseLoad ); }
    void SetGenset( DanfossECS::Genset& genset ) { _pgenset = &genset; }
    void SetDCLink( DanfossECS::DCLink& dcLink ) { _pdcLink = &dcLink; }
    void SetSystemControl( DanfossECS::SystemControl& systemControl ) { _psystemControl = &systemControl; }

private:
    ElectricPropulsionLineMap _electricPropulsionLineMap;
    ElectricPropulsionLineVector _electricPropulsionLines;
    DanfossECS::EnergyStorageSystem* _penergyStorageSystem;
    EditronControlSystemVector _editronControlSystems;
    ACHouseLoadVector _acHouseLoads;
    DanfossECS::Genset* _pgenset;
    DanfossECS::DCLink* _pdcLink;
    DanfossECS::SystemControl* _psystemControl;

    HamJet::Types::HJTypes::ElectricalSystemScope _scope;
};

}
