/// The top level Corvus Energy Storage System System Model
///
/// The acronyms used in this space are very confusing!
/// A Corvus Energy Storage System (ESS) consists of one or more battery packs,
/// which is a series string of battery modules. Each module is controlled by a
/// "Battery Management System" (BMS). The modules are controlled at the top
/// level by a Battery System Controller BSC. Corvus refers to an external
/// "Energy Management System" (EMS), which in our system is the ECS.
///
/// Note that other manufacturers and integrators often refer to "Battery
/// String Controllers" (BSC) as what Corvus call a BMS, and to Battery
/// Management System (BMS) as what Corvus call the BSC.
///
/// For the sake of this model though we use the Corvus definitions.
///

#pragma once

#include "HamRTime/Collections/Vector.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/SystemModel.h"
#include "CorvusESSModel/BatteryString.h"
#include "CorvusESSModel/BatteryStack.h"
#include "CorvusESSModel/SystemConstraints.h"

namespace HamJet::Models::System::CorvusESS
{

class CorvusESSModel : public SystemModel
{
public:
    using BatteryStringGroupsVec = HamJet::RTE::Collections::ReferenceVector<BatteryStringGroup, SystemConstraints::MaximumBatteryStringGroups>;
    using BatteryStringsVec = HamJet::RTE::Collections::ReferenceVector<BatteryString, SystemConstraints::MaximumBatteryStrings>;
    using BatteryStacksVec = HamJet::RTE::Collections::ReferenceVector<BatteryStack, SystemConstraints::MaximumBatteryStacks>;

    CorvusESSModel();

    /// Clear the model to an original state (empty all the Lists).
    /// Doesn't have to do anything else - everything is constructed from new every time.
    ///
    void Clear() override;

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// Model items must host Visitors of IndexedSystemFunction& for themselves
    /// and other System Function they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor );

    // Properties
    // PENDING - At some point we may need to support a single Electrical System Interface
    // interfacing to multiple Energy Storage Systems. The overall model has been designed to support this,
    // and we'd support it in this model by having a top-level vector of EnergyStorageSystems each with their own scope.
    // However we don't currently need it, so for now we put Scope as a property at this level
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }
    void SetScope( HamJet::Types::HJTypes::ElectricalSystemScope scope ) { _scope = scope; }

    // Model
    const IModelItem* FindModelItem( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                     HamJet::Types::HJTypes::DiagnosticCode diagnosticCode );

    const BatteryStringGroupsVec& BatteryStringGroups() const { return _batteryStringGroups; }
    BatteryStringGroupsVec& BatteryStringGroups() { return _batteryStringGroups; }
    const BatteryStringsVec& AllBatteryStrings() const { return _allBatteryStrings; }
    const BatteryStacksVec& AllBatteryStacks() const { return _batterystacks; }
    BatteryStacksVec& AllBatteryStacks() { return _batterystacks; }

    const BatteryStringGroup* FindBatteryStringGroup( uint8_t groupIndex ) const;
    BatteryStringGroup* FindBatteryStringGroup( uint8_t groupIndex );
    const BatteryString* FindBatteryStringInGroup( uint8_t groupIndex, uint8_t stringIndex ) const;
    const BatteryStack* FindBatteryStack( uint8_t stackIndex ) const;

    void AddBatteryStringGroup( HamJet::Models::System::CorvusESS::BatteryStringGroup& batteryStringGroup );

    void AddBatteryString( HamJet::Models::System::CorvusESS::BatteryStringGroup& batteryStringGroup,
                           HamJet::Models::System::CorvusESS::BatteryString& batteryString );
    void AddBatteryStack( HamJet::Models::System::CorvusESS::BatteryStack& batteryStack );

    /// Aggregate Operational Status of all Battery String Groups
    /// Will be Online if any is Online
    ///
    HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;

    /// Aggregated fault status of all Battery String Groups and Battery Stacks
    /// Will be true if any has a fault
    ///
    bool HasFault() const;

private:
    BatteryStringGroupsVec _batteryStringGroups;
    BatteryStringsVec _allBatteryStrings;
    BatteryStacksVec _batterystacks;

    HamJet::Types::HJTypes::ElectricalSystemScope _scope;
};

}
