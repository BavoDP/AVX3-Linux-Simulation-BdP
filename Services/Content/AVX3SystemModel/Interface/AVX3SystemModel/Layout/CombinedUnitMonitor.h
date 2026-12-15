/// CombinedUnitMonitor.
/// Own a ListSource for Combined Unit Monitoring
/// Linked to a RemoteController, bound to a CCU and updated from a CCUControl Node.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/UnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class CombinedUnitMonitor : public UnitMonitor<
        CombinedUnitMonitor,
        RemoteController,
        CombinedControlUnit::CCUControlNode,
        SystemConstraints::MaximumNotOKDistributorSystemUnits>
        // PENDING: HLDM #591 - good enough for EMC rig
    {
    public:
        /// Intended only for use by the UnitMonitor via CRTP
        ///
        static CombinedUnitMonitor* GetUnitMonitor( CombinedControlUnit::CCUControlNode* pnode )
        {
            return ( ( pnode != nullptr ) && ( pnode->Unit().RemoteController() != nullptr ) ) ?
                pnode->Unit().RemoteController()->CombinedUnitMonitor() :
                nullptr;
        }
    };

}