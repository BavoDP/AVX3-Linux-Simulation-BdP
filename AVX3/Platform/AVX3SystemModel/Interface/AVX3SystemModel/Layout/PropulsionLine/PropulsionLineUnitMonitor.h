/// PropulsionLineUnitMonitor.
/// Own a ListSource for Propulsion-Line Unit Monitoring.
/// Linked to a PropulsionLine, bound to a PCU and updated from a PCUPropulsionLine Node.
/// Note each PropulsionLine Bus (A and B) needs its own Unit Monitor.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/UnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class PropulsionLineUnitMonitor : public UnitMonitor<
        PropulsionLineUnitMonitor,
        PropulsionLine,
        PropulsionControlUnit::PCUPropulsionLineNode,
        SystemConstraints::MaximumNotOKPropulsionLineBusUnits>
    {
    public:
        /// Intended only for use by the UnitMonitor via CRTP
        ///
        static PropulsionLineUnitMonitor* GetUnitMonitor( PropulsionControlUnit::PCUPropulsionLineNode* pnode )
        {
            return ( ( pnode != nullptr ) && ( pnode->Unit().PropulsionLine() != nullptr ) ) ?
                pnode->Unit().PropulsionLine()->PropulsionLineUnitMonitor( pnode->NodeNumber() ) :
                nullptr;
        }
    };

}
