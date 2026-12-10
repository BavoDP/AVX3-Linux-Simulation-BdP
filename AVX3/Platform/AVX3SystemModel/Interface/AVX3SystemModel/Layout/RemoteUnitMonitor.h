/// RemoteUnitMonitor.
/// Own a ListSource for Remote Unit Monitoring
/// Linked to a RemoteController, bound to a VCU and updated from a VCUControl Node.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/UnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Physical/Units/VesselControlUnit.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class RemoteUnitMonitor : public UnitMonitor<
        RemoteUnitMonitor,
        RemoteController,
        VesselControlUnit::VCUControlNode,
        SystemConstraints::MaximumNotOKRingBusUnits +
        SystemConstraints::MaximumNotOKExtensionBusUnits>
    {
    public:
        /// Intended only for use by the UnitMonitor via CRTP
        ///
        static RemoteUnitMonitor* GetUnitMonitor( VesselControlUnit::VCUControlNode* pnode )
        {
            return ( ( pnode != nullptr ) && ( pnode->Unit().RemoteController() != nullptr ) ) ?
                pnode->Unit().RemoteController()->RemoteUnitMonitor() :
                nullptr;
        }
    };

}