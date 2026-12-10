/// An energy storage system in the Danfoss ECS model
///
/// An energy storage system consists of one or more strings of batteries, each
/// managed by a BMS (battery management system), and a DC-DC converter and
/// filter. Some of the documentation refers to a "BSC" which is a "Battery
/// System Controller", i.e. the entity that mananages the BMSes.
///
/// PENDING IPA - This model may only be applicable to Corvus ESSes and may look
/// different for other vendor's systems
///

#pragma once

#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/BatteryStringGroup.h"
#include "DanfossECSTypes/Types.h"

namespace HamJet::Models::System::DanfossECS
{

class DanfossECSModel;

class EnergyStorageSystem : public IndexedSystemFunction
{
public:

    EnergyStorageSystem( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                         HamJet::Comms::Modbus::ModbusTCPClient &client ) :
        IndexedSystemFunction{ globalIndex },
        _pparentSystem{ nullptr }
    {
    }

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override;

    // Properties

    // Sources
    // None! Try looking in Battery String Group.

    // Model
    void SetParentSystem( DanfossECSModel& parentSystem );
    DanfossECSModel* ParentSystem() const { return _pparentSystem; }

    const BatteryStringGroup* FindBatteryStringGroup( uint8_t groupIndex ) const;
    const DanfossECS::BatteryStringGroupVector& BatteryStringGroups() const { return _batteryStringGroups; }
    DanfossECS::BatteryStringGroupVector& BatteryStringGroups() { return _batteryStringGroups; }

    void AddBatteryStringGroup( BatteryStringGroup& bsg ) { _batteryStringGroups.Add( bsg ); }

    bool AnyBatteryStringGroupIsFaultFree() const;
    bool AnyBatteryStringGroupIsOnline() const;
    bool AllConnectableBatteryStringGroupsAreOnline() const;
    bool AllBatteryStringGroupsAreOnline() const;

    HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;
    bool HasFault() const;
    bool IsInLocal() const;

private:

    // Model
    DanfossECSModel* _pparentSystem;
    DanfossECS::BatteryStringGroupVector _batteryStringGroups;
};

}


