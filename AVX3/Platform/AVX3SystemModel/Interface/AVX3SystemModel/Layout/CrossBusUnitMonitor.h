/// CrossBusUnitMonitor.
/// Own a ListSource for Cross Bus Unit Monitoring.
/// Linked to a PropulsionLine, bound to a PCU and updated from a PCUBackupControl Node.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/UnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteNetworkExtender.h"
#include "AVX3SystemModel/Physical/Units/NetworkTeeUnit.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class CrossBusUnitMonitor : public UnitMonitor<
        CrossBusUnitMonitor,
        RemoteNetworkExtender,
        NetworkTeeUnit::NTUMonitorNode,
        SystemConstraints::MaximumNotOKCrossBusUnits>
    {
    public:
        /// Intended only for use by the UnitMonitor via CRTP
        ///
        static CrossBusUnitMonitor* GetUnitMonitor( NetworkTeeUnit::NTUMonitorNode* pnode )
        {
            return ( ( pnode != nullptr ) && ( pnode->Unit().RemoteNetworkExtender() != nullptr ) ) ?
                pnode->Unit().RemoteNetworkExtender()->CrossBusUnitMonitor() :
                nullptr;
        }
    };

}