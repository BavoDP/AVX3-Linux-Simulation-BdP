/// BackupUnitMonitor.
/// Own a ListSource for Backup Unit Monitoring.
/// Linked to a PropulsionLine, bound to a PCU and updated from a PCUBackupControl Node.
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
    class BackupUnitMonitor : public UnitMonitor<
        BackupUnitMonitor,
        PropulsionLine,
        PropulsionControlUnit::PCUBackupControlNode,
        SystemConstraints::MaximumNotOKBackupBusUnits>
    {
    public:
        /// Intended only for use by the UnitMonitor via CRTP
        ///
        static BackupUnitMonitor* GetUnitMonitor( PropulsionControlUnit::PCUBackupControlNode* pnode )
        {
            return ( ( pnode != nullptr ) && ( pnode->Unit().PropulsionLine() != nullptr ) ) ?
                   pnode->Unit().PropulsionLine()->BackupUnitMonitor() :
                   nullptr;
        }
    };

}
