using System;
using System.Collections.Generic;
using System.Text;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum ProhibitedLayoutConditionType
    {
        CrossSegmentPowerUsageExceeded,
        CrossSegmentCableLengthExceeded,
        UnitsPerCrossSegmentLimitExceeded,
        CrossBusLimitExceeded,
        TotalCrossSegmentUnitLimitExceeded,
        NoControlStations,
        NoStandardControl,
        NoBackupControl,
        UnnamedControlStations,
        DuplicateStationNames,
        EmptyControlStations,
        InvalidSystemContexts,
        NoSupportInterface,
        BackupControlMissing,
        TooManyXCIs,
        NoTargetPackageVersion
    }

    public enum RestrictedLayoutConditionType
    {
        ExtraControlStations,
        ExtraOperatingPositions,
        ExtraControlSets,
        ExtraOperatingPositionsPerStation,
        ExtraControlSetsPerOperatingPosition,
        MixedBusControlStations,
        LocalControlRemoval,
        SharedBackupGearboxInputs,
        StealthMode,
        EmergencyDisengage,
        MultiJetSMJU,
        NoPhysicalStandardControl,
        NoPhysicalBackupControl,
        EmptyCrossBus,
        DualXCIs,
        NoStandarPhysicalControl,
        LimitedScopeSystemPackageSelected
    }
}
