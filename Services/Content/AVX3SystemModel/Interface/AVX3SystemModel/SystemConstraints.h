/// The constraints on the system.
///
/// Refer to Systems Docs:
///  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_008_LayoutModel.xmind"
///  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_009_Layout Rules.xmind"
///  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_010_SystemModel.xmind"
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/DataHelpers.h"
#include "AVX3Protocol/Protocol.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "ISO11783Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class SystemConstraints
    {
    public:

        // Layout Constraints (taken from Layout Model system document)
        // Refer to Systems Docs:
        //  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_008_LayoutModel.xmind"
        //  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_009_Layout Rules.xmind"
        //  - "\AVX\03 ...\01 ...\02 Systems Models (SYSML)\AVX3_R1_PKG_010_SystemModel.xmind"

        static constexpr uint32_t MaximumRemoteControllers = 2;
        static constexpr uint32_t MaximumPropulsionLines = 6;
        static_assert( MaximumPropulsionLines <= HamJet::Models::System::PropulsionLineMap::MaximumPropulsionLines, "Propulsion-Line map not appropriately sized" );

        /// The SDU UI can only support up to 4 icons per Softkey, so can only have up to 4 Power Modes => only 4 Hybrid Propulsion-Lines
        static constexpr uint32_t MaximumHybridPropulsionLines = 4;

        // NOTE: Hard-coded to Twin-Jet ONLY (PortOuter + StarboardOuter)
        // External Hybrid Control Interface is feasible to be per-Propulsion-Line. We are currently restricting
        // to '2' only as that's all the Transfluid implementation requires.
        static constexpr uint32_t MaximumExternalHybridControlInterfaces = 2;

        // We expect AVX DS <insert name here> to be up to 4 Propulsion-Lines ONLY!
        static constexpr uint32_t MaximumCombinedControlPropulsionLines = 4;
        static constexpr uint32_t MaximumAreas = 6;
        static constexpr uint32_t MaximumControlStations = 6;
        static constexpr uint32_t MaximumExternalControlInterfaces = 2;
        static constexpr uint32_t MaximumTotalControlStations = MaximumControlStations + MaximumExternalControlInterfaces;
        // NOTE that we can't have 8 (MaximumTotalControlStations) 'cos of 3-bit Control Station Index - so in the very unlikely event that
        // we have a vessel with 6 Stations and 2 ExternalControlInterfaces, we MUST have more than one Area...
        static constexpr uint32_t MaximumControlStationsPerArea = 7;
        // There can be 1 Engineering Station per Jet, plus one for the Vessel, plus one for Hybrid
        static constexpr uint32_t MaximumEngineeringStations = MaximumPropulsionLines + 1 + 1;
        // And they can be assigned to any Area, including all in the same Area
        static constexpr uint32_t MaximumEngineeringStationsPerArea = MaximumEngineeringStations;
        static constexpr uint32_t MaximumFireFightingStations = 4;
        static constexpr uint32_t MaximumOperatingPositions = 15;
        static constexpr uint32_t MaximumOperatingPositionsPerControlStation = 4;
        // Original Design constraint that #StandardControlSets + #3AxisControlSets <= 4 per Operating Position
        // HLDM 572 Change to allow binding EMC AVX-DS rig: allow up to 4 of both StandardControlSets and 3AxisControlSets:
        static constexpr uint32_t MaximumStandardControlSetsPerOperatingPosition = 4;
        static constexpr uint32_t MaximumThreeAxisControlSetsPerOperatingPosition = 4;
        // NOTE that an External Control Interface has at most ONE of each type of Control Set - and this is hard-coded
        static constexpr uint32_t MaximumTargetedControlSetsPerOperatingPosition = 1;
        static constexpr uint32_t MaximumNavigationControlSetsPerOperatingPosition = 1;
        static constexpr uint32_t MaximumRemoteControlSetsPerOperatingPosition = ( MaximumStandardControlSetsPerOperatingPosition +
                                                                                   MaximumThreeAxisControlSetsPerOperatingPosition );
        static constexpr uint32_t MaximumGearboxInputsPerOperatingPosition = MaximumPropulsionLines;
        static constexpr uint32_t MaximumBackupControlSetsPerControlStation = MaximumPropulsionLines;
        static constexpr uint32_t MaximumBackupControlSetsPerPropulsionLine = MaximumControlStations;
        // Each Fire-Fighting Station has ONE Fi-Fi Control Set per P-Line
        static constexpr uint32_t MaximumFireFightingControlSetsPerControlStation = MaximumPropulsionLines;
        static constexpr uint32_t MaximumAutopilots = 1;
        // There are outstanding design questions for this to be increased to more than 1,
        // but care has been taken to anticipate that we may wish to do this in future, and not preclude it.
        // See L:\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2024-10 Vessel IO Expander
        static constexpr uint32_t MaximumVesselIOExpanders = 1;
        static constexpr uint32_t MaximumAdvancedControllers = 2;
        // A DualInput belongs to a StandardControlSet, and may also be shared with any number of the other StandardControlSets in the same
        // OperatingPosition. It will therefore always have a Primary Parent, and may have a limited number of Secondary Parents.
        static constexpr uint32_t MaximumSharedDualInputParents = MaximumStandardControlSetsPerOperatingPosition;
        static constexpr uint32_t MaximumSharedDualInputSecondaryParents = MaximumSharedDualInputParents - 1;

        // There can be up to 2 OperatorHMIs per Operating Position, but usually only one.
        // This does NOT include external OperatorHMIs or associated external OperatorHMIs
        // HLDM #1045: However, the total number of OperatorHMIs will not exceed the maximum number of Operating Positions
        // If a System has multiple OperatorHMIs per OperatingPosition, it will need to limit the number of Operating Positions.
        static constexpr uint32_t MaximumOperatorHMIsPerOperatingPosition = 2;
        static constexpr uint32_t MaximumOperatorHMIs = MaximumOperatingPositions;

        // There can be up to 2 NotificationIndicators per Operating Position, but usually only one.
        // HLDM #1045: However, the total number of NotificationIndicators will not exceed the maximum number of Operating Positions
        // If a System has multiple NotificationIndicators per OperatingPosition, it will need to limit the number of Operating Positions.
        static constexpr uint32_t MaximumNotificationIndicatorsPerOperatingPosition = 2;
        static constexpr uint32_t MaximumNotificationIndicators = MaximumOperatingPositions;

        // Up to 1 associated (external) OperatorHMI per control-station
        static constexpr uint32_t MaximumAssociatedOperatorHMIsPerControlStation = 1;
        static constexpr uint32_t MaximumAssociatedOperatorHMIs = MaximumControlStations * MaximumAssociatedOperatorHMIsPerControlStation;

        // In the current System Model, there can only be one EngineerHMI per Engineering Station. This may need to change later.
        static constexpr uint32_t MaximumEngineerHMIsPerEngineeringStation = 1;
        static constexpr uint32_t MaximumEngineerHMIs = MaximumEngineeringStations * MaximumEngineerHMIsPerEngineeringStation;

        // OperatorHMI or an EngineerHMI are both types of UserHMI, so the maximum possible UserHMIs is the
        // sum of the MaximumOperatorHMIs and the MaximumEngineerHMIs.
        static constexpr uint32_t MaximumUserHMIs = MaximumOperatorHMIs + MaximumEngineerHMIs;
        // There is allowance for one Support Interface (WiFi connection) per UserHMI
        static constexpr uint32_t MaximumSupportInterfaces = MaximumUserHMIs;

        static constexpr uint32_t MaximumBackupControlSets = MaximumBackupControlSetsPerPropulsionLine * MaximumPropulsionLines;
        static constexpr uint32_t MaximumRemoteControlSets = 15;
        static constexpr uint32_t MaximumStandardControlSets = MaximumRemoteControlSets;
        // NOTE: Must have at least 1 Standard Control Set - all the rest can be Three-Axis
        static constexpr uint32_t MaximumThreeAxisControlSets = MaximumRemoteControlSets - 1;
        // ONE per XCIU
        static constexpr uint32_t MaximumTargetedControlSets = MaximumExternalControlInterfaces;
        // CURRENTLY ONE per XCIU
        static constexpr uint32_t MaximumNavigationControlSets = MaximumExternalControlInterfaces;
        // Each Fire-Fighting Station currently has ONE Control Set per P-Line
        static constexpr uint32_t MaximumFireFightingControlSets = MaximumFireFightingStations * MaximumFireFightingControlSetsPerControlStation;
        // There can be 10 Network Extenders, each providing one side of a Cross Bus.
        static constexpr uint32_t MaximumRemoteNetworkExtendersPerExtensionBus = 5;
        static constexpr uint32_t MaximumRemoteNetworkExtenders = MaximumRemoteNetworkExtendersPerExtensionBus * 2;
        // We currently support up to two Electrical Systems on a vessel, (i.e. either a single "Vessel Scope" one, or "Port" and "Starboard" ones)
        static constexpr uint32_t MaximumElectricalSystems = 2;
        /// The design anticipates the possibility of interfacing to multiple ECSs for the same Electrical System, but this has not yet eventuated.
        static constexpr uint32_t MaximumElectricalControlSystemPerElectricalSystem = 1;
        static constexpr uint32_t MaximumElectricalControlSystems = MaximumElectricalSystems * MaximumElectricalControlSystemPerElectricalSystem;
        // We currently support up to four Electrical System Interfaces, each of which can only interface to a single Electrical System
        // Note that multiple Electrical System Interfaces can interface to the same Electrical System
        static constexpr uint32_t MaximumElectricalSystemInterfaces = 4;
        static constexpr uint32_t MaximumElectricalSystemsPerElectricalSystemInterface = 1;
        static constexpr uint32_t MaximumElectricMachineInterfacesPerPropulsionLine = 1;
        static constexpr uint32_t MaximumElectricalControlSystemsPerElectricalSystemInterface = MaximumElectricalSystemsPerElectricalSystemInterface * MaximumElectricalControlSystemPerElectricalSystem;
        // The InTech CCL Model currently supports up to 2 inlets per Electrical System, and the design intent is to not preclude supporting multiple in future,
        // but only 1 inlet per Electrical System is currently supported in AVX3Protocol/SystemModel.
        static constexpr uint32_t MaximumShoreChargingInletsPerElectricalSystem = 1;
        static constexpr uint32_t MaximumOnBoardChargersPerElectricalSystem = 1;
        // These Electrical System Component constraints reflect the current largest system (F2569) rather than a hard limit.
        // There are other, harder limits (higher than these) based on Types/Protocol, Node Record, and System Model constraints.
        static constexpr uint32_t MaximumInvertersPerPropulsionLine = 4;
        static constexpr uint32_t MaximumBatteryStringGroupsPerElectricalSystem = 12;
        static constexpr uint32_t MaximumBatteryStacksPerElectricalSystem = 12;
        static constexpr uint32_t MaximumBatteryStringsPerElectricalSystem = 12;
        static constexpr uint32_t MaximumGensetsPerElectricalSystem = 1;
        static constexpr uint32_t MaximumInvertersPerGenset = 4;
        static constexpr uint32_t MaximumHouseLoadsPerElectricalSystem = 1;
        static constexpr uint32_t MaximumInvertersPerHouseLoad = 1;
        static constexpr uint32_t MaximumConvertersPerHouseLoad = 1;
        // Can be either linked to a RemoteController or a Propulsion-Line. On a Propulsion-Line it is assumed that only the local one is linked.
        static constexpr uint32_t MaximumRemoteElectricalSystemControllers = MaximumRemoteControllers;
        static constexpr uint32_t MaximumPropulsionLineElectricalSystemControllers = 1;
        // Physical Constraints (AVX3_R1_PKG_010_SystemModel.xmind)
        // The Ring Bus consists of a cross-segment and the propulsion-segment,
        // whilst each cross-bus (defined by a pair of NTUs) also has a single cross-segment
        static constexpr uint32_t MaximumCrossBuses = MaximumRemoteNetworkExtendersPerExtensionBus;
        static constexpr uint32_t MaximumCrossSegments = MaximumCrossBuses + 1;
        static constexpr uint32_t MaximumVCUs = MaximumRemoteControllers;
        static constexpr uint32_t MaximumNTUs = MaximumRemoteNetworkExtenders;
        static constexpr uint32_t MaximumCCUs = MaximumCombinedControlPropulsionLines;
        static constexpr uint32_t MaximumACUs = 2;
        static constexpr uint32_t MaximumBIUs = MaximumBackupControlSets;
        static constexpr uint32_t MaximumFFCUs = MaximumFireFightingControlSets;
        // HJU, HTU, HWU, MBU, SJU, (S)MJU and HRIU are all grouped into "TakeControlUnits" as there can only be one per Remote Control Set
        static constexpr uint32_t MaximumTakeControlUnits = MaximumRemoteControlSets;
        static constexpr uint32_t MaximumDLUs = MaximumStandardControlSets * 2;
        static constexpr uint32_t MaximumHRJUs = MaximumThreeAxisControlSets;
        static constexpr uint32_t MaximumESIUs = 4;
        static constexpr uint32_t MaximumSDUs = MaximumUserHMIs;
        // Maximum XIUs is one per area (as they can be used for illumination control)
        static constexpr uint32_t MaximumXIUs = MaximumAreas;
        static constexpr uint32_t MaximumXCIUs = MaximumExternalControlInterfaces;
        static constexpr uint32_t MaximumVDRIUs = 2;
        // Chosen on the basis that, given the 20w cross segment power limit, we're unlikely to reach this number
        static constexpr uint32_t MaximumUnitsPerCrossSegment = 15;
        // HLDM 656 -> Set at 28.  Chosen on the basis that, given the 35w cross segment power limit for CCU
        // and to stay within the CCU's MaximumAnnounceableNotOKUnits
        static constexpr uint32_t MaximumCrossBusUnitsPerBridgedRingBus = 28;
        // Chosen on the basis that, given a maximal contingent of MaximumXIUs + MaximumXCIUs + MaximumVDRIUs +
        // MaximumACUs + MaximumFFCUs + MaximumTakeControlUnits, there should still be plenty of space for SDUs and Levers
        static constexpr uint32_t MaximumCrossSegmentUnitsPerSystem = 50;
        // From Acheron onwards, there can be 2 JCUs per PCU...
        static constexpr uint32_t MaximumJCUsPerPropulsionLineBus = 2;
        static constexpr uint32_t MaximumDPUnitsPerPropulsionLineBus = 3;
        static constexpr uint32_t MaximumPCXUsPerPropulsionLineBus = 1;
        static constexpr uint32_t MaximumESIUsPerPropulsionLineBus = 1;
        static constexpr uint32_t MaximumPCUs = MaximumPropulsionLines;
        static constexpr uint32_t MaximumLCUs = MaximumPropulsionLines;
        static constexpr uint32_t MaximumJCUs = MaximumPropulsionLines * MaximumJCUsPerPropulsionLineBus;
        static constexpr uint32_t MaximumDPIUs = MaximumPropulsionLines * MaximumDPUnitsPerPropulsionLineBus;
        static constexpr uint32_t MaximumPCXUs = MaximumPropulsionLines * MaximumPCXUsPerPropulsionLineBus;
        static constexpr uint32_t MaximumSTUs = 1;

        static constexpr uint32_t MaximumUnitsPerPropulsionLineBus = MaximumJCUsPerPropulsionLineBus +
                                                                     MaximumDPUnitsPerPropulsionLineBus +
                                                                     MaximumPCXUsPerPropulsionLineBus +
                                                                     MaximumESIUsPerPropulsionLineBus;
        static constexpr uint32_t MaximumPropulsionLineBusUnitsPerSystem = (MaximumUnitsPerPropulsionLineBus * MaximumPropulsionLines);
        // We can have 1 BIU per Control Station on each Backup Bus
        static constexpr uint32_t MaximumUnitsPerBackupBus = MaximumControlStations;
        static constexpr uint32_t MaximumUnitsPerExtensionBus = MaximumRemoteNetworkExtendersPerExtensionBus;

        static constexpr uint32_t MaximumUnitsPerSystem = MaximumVCUs + MaximumNTUs + MaximumCrossSegmentUnitsPerSystem + MaximumESIUs +
                                                          MaximumPCUs + MaximumBIUs + MaximumLCUs + MaximumPropulsionLineBusUnitsPerSystem;

        static_assert( MaximumUnitsPerSystem <= UINT8_MAX, "There is a lot of code that depends on unit index fitting into a byte ... good luck!" );

        // The following xxUNodeRecordsPerUnit constants represent the unique node records required for that unit type.
        // This is generally a node record for each node _type_ in the unit - nodes that are part of an AB pair have
        // only one node record serving both nodes (e.g. JCU has 2 nodes, both of the same JCUControl type, and therefore 1 node record)
        // The one exception is the SDUSupport node, which doesn't have a node record, so each SDU requires 3 node
        // records: 1 for SDUDisplay, 1 for SDUAPI and 1 for both of the SDUConsole nodes.

        static constexpr uint32_t xJUNodesPerUnit = 2;
        static constexpr uint32_t xJUNodesPerNetwork = 1;
        static constexpr uint32_t xJUNodeRecordsPerUnit = 1;
        static constexpr uint32_t GPIUNodesPerUnit = 2;
        static constexpr uint32_t GPIUNodesPerNetwork = 1;
        static constexpr uint32_t GPIUNodeRecordsPerUnit = 1;
        static constexpr uint32_t EIUNodesPerUnit = 3;
        static constexpr uint32_t EIUNodesPerNetwork = 2;
        static constexpr uint32_t EIUNodeRecordsPerUnit = 2;

        static constexpr uint32_t SDUNodesPerUnit = 5;
        static constexpr uint32_t SDUNodesPerNetwork = 4;
        static constexpr uint32_t SDUNodeRecordsPerUnit = 3;
        static constexpr uint32_t ACUNodesPerUnit = 3;
        static constexpr uint32_t ACUNodesPerNetwork = 2;
        static constexpr uint32_t ACUNodeRecordsPerUnit = 2;
        static constexpr uint32_t XIUNodesPerUnit = 3;
        static constexpr uint32_t XIUNodesPerNetwork = 2;
        static constexpr uint32_t XIUNodeRecordsPerUnit = 2;
        static constexpr uint32_t XCIUNodesPerUnit = EIUNodesPerUnit;
        static constexpr uint32_t XCIUNodesPerNetwork = EIUNodesPerNetwork;
        static constexpr uint32_t XCIUNodeRecordsPerUnit = EIUNodeRecordsPerUnit;
        static constexpr uint32_t ESIUNodesPerUnit = EIUNodesPerUnit;
        static constexpr uint32_t ESIUNodesPerNetwork = EIUNodesPerNetwork;
        static constexpr uint32_t ESIUNodeRecordsPerUnit = EIUNodeRecordsPerUnit;
        // VDRIU uses ACU hardware
        static constexpr uint32_t VDRIUNodesPerUnit = ACUNodesPerUnit;
        static constexpr uint32_t VDRIUNodesPerNetwork = ACUNodesPerNetwork;
        static constexpr uint32_t VDRIUNodeRecordsPerUnit = ACUNodeRecordsPerUnit;
        static constexpr uint32_t CIUNodesPerUnit = 2;
        static constexpr uint32_t CIUNodesPerNetwork = 1;
        static constexpr uint32_t CIUNodeRecordsPerUnit = 1;
        static constexpr uint32_t FFCUNodesPerUnit = xJUNodesPerUnit;
        static constexpr uint32_t FFCUNodesPerNetwork = xJUNodesPerNetwork;
        static constexpr uint32_t FFCUNodeRecordsPerUnit = xJUNodeRecordsPerUnit;
        static constexpr uint32_t MBUNodesPerUnit = 2;
        static constexpr uint32_t MBUNodesPerNetwork = 1;
        static constexpr uint32_t MBUNodeRecordsPerUnit = 1;
        static constexpr uint32_t MJUNodesPerUnit = xJUNodesPerUnit;
        static constexpr uint32_t MJUNodesPerNetwork = xJUNodesPerNetwork;
        static constexpr uint32_t MJUNodeRecordsPerUnit = xJUNodeRecordsPerUnit;
        static constexpr uint32_t SJUNodesPerUnit = xJUNodesPerUnit;
        static constexpr uint32_t SJUNodesPerNetwork = xJUNodesPerNetwork;
        static constexpr uint32_t SJUNodeRecordsPerUnit = xJUNodeRecordsPerUnit;
        static constexpr uint32_t HRIUNodesPerUnit = 2;
        static constexpr uint32_t HRIUNodesPerNetwork = 1;
        static constexpr uint32_t HRIUNodeRecordsPerUnit = 1;
        static constexpr uint32_t HRJUNodesPerUnit = xJUNodesPerUnit;
        static constexpr uint32_t HRJUNodesPerNetwork = xJUNodesPerNetwork;
        // HRJUs have no Node Record - special case..
        static constexpr uint32_t HRJUNodeRecordsPerUnit = 0;
        static constexpr uint32_t VCUNodesPerUnit = 2;
        static constexpr uint32_t VCURemoteControlNodesPerUnit = 1;
        // Take care when using VCUNodesPerNetwork as there is a total of 3 addresses per network for the _2_ VCUs
        static constexpr uint32_t VCUNodesPerNetwork = 2;
        static constexpr uint32_t VCUNodeRecordsPerUnit = 2;
        static constexpr uint32_t NTUNodesPerUnit = 1;
        // Take care when using NTUNodesPerNetwork as only half the NTUs will appear on each network
        static constexpr uint32_t NTUNodesPerNetwork = 1;
        static constexpr uint32_t NTUNodeRecordsPerUnit = 1;
        static constexpr uint32_t PCUNodesPerUnit = 3;
        static constexpr uint32_t PCUNodesPerNetwork = 3;
        static constexpr uint32_t PCUNodeRecordsPerUnit = 2;
        static constexpr uint32_t LCUNodesPerUnit = 1;
        static constexpr uint32_t LCUNodesPerNetwork = 1;
        static constexpr uint32_t LCUNodeRecordsPerUnit = 1;
        static constexpr uint32_t BIUNodesPerUnit = 1;
        static constexpr uint32_t BIUNodesPerNetwork = 1;
        static constexpr uint32_t BIUNodeRecordsPerUnit = 1;
        static constexpr uint32_t JCUNodesPerUnit = 2;
        static constexpr uint32_t JCUNodesPerNetwork = 1;
        static constexpr uint32_t JCUNodeRecordsPerUnit = 1;
        static constexpr uint32_t PCXUNodesPerUnit = GPIUNodesPerUnit;
        static constexpr uint32_t PCXUNodesPerNetwork = GPIUNodesPerNetwork;
        static constexpr uint32_t PCXUNodeRecordsPerUnit = GPIUNodeRecordsPerUnit;
        static constexpr uint32_t STUNodesPerUnit = 1;
        static constexpr uint32_t STUNodesPerNetwork = 1;
        // The Support Tool has no Node Record
        static constexpr uint32_t STUNodeRecordsPerUnit = 0;
        static constexpr uint32_t DPIUNodesPerUnit = GPIUNodesPerUnit;
        static constexpr uint32_t DPIUNodesPerNetwork = GPIUNodesPerNetwork;
        static constexpr uint32_t DPIUNodeRecordsPerUnit = GPIUNodeRecordsPerUnit;
        static constexpr uint32_t CCUNodesPerUnit = 2;
        static constexpr uint32_t CCUNodesPerNetwork = 2;
        static constexpr uint32_t CCUNodeRecordsPerUnit = 1;
        static constexpr uint32_t CCURemoteControlNodesPerUnit = 2;
        // Winner is the SDU which has 2 x SDUConsole + SDUAPI + SDUDisplay + SDUSupport
        static constexpr uint32_t MaximumNodesPerUnit = 5;

        // Note that in the below calculations MBU/(S)MJU/SJU/HRIU are not included in this as they
        // are equivalent in terms of NodesPerNetwork and exchangeable in application with CIUs,
        // so don't contribute anything extra to the worst case:

        // The maximum number of node addresses that should be seen on any single bus is on the ring bus
        // with six jets and a full cross segment
        static constexpr uint32_t MaximumNodeAddressesPerBus = MaximumPCUs * PCUNodesPerNetwork +
                                                               MaximumLCUs * LCUNodesPerNetwork +
                                                               MaximumJCUs * JCUNodesPerNetwork +
                                                               MaximumBIUs * BIUNodesPerNetwork +
                                                               MaximumDPIUs * DPIUNodesPerNetwork +
                                                               MaximumPCXUs * PCXUNodesPerNetwork +
                                                               MaximumVCUs * VCUNodesPerNetwork +
                                                               MaximumSTUs * STUNodesPerNetwork +
                                                               2 * SDUNodesPerNetwork +
                                                               1 * ACUNodesPerNetwork +
                                                               1 * VDRIUNodesPerNetwork +
                                                               1 * XCIUNodesPerNetwork +
                                                               1 * XIUNodesPerNetwork +
                                                               9 * CIUNodesPerNetwork +
                                                               // There must be at least ONE Standard Control Set, which is a minimum of 2 CIUs (a
                                                               // Helm and a Lever) - the other 7 could be HRIUs with HRJUs attached
                                                               7 * HRJUNodesPerNetwork;

        // This is the maximum nodes on Network0 or Network1, given that:
        //     Unit   | Nodes | Nodes/Net | Single Network Nodes  | Dual Network Nodes
        //     -------|-------|-----------|-----------------------|-----------------------------------------------
        //      SDU   |   5   |     4     | SDUConsole (x2)       | SDUDisplay, SDUAPI, SDUSupport
        //      ACU   |   3   |     2     | ACUBusGuardian (x2)   | ACUControl
        //      XIU   |   3   |     2     | XIUBusGuardian (x2)   | XIUExternalInterface
        //      XCIU  |   3   |     2     | XCIUBusGuardian (x2)  | XCIUControlInterface
        //      VDRIU |   3   |     2     | VDRIUBusGuardian (x2) | VDRIUExternalInterface
        //      CIU   |   2   |     1     | CIUConsole (x2)       |
        //      HRJU  |   2   |     1     | HRJUConsole (x2)      |
        //      VCU   |   2   |  2 or 1   | VCUGateKeeper         | VCUControl
        //      NTU   |   1   |    0.5    | NTUMonitor            |
        //      PCU   |   3   |     3     |                       | PCUPropulsionLine (x2), PCUBackup
        //      LCU   |   1   |     1     |                       | LCULocalControl
        //      BIU   |   1   |     1     |                       | BIUConsole - PCUBackup will claim addresses for its BIUs,
        //            |       |           |                       |              so each (single node) BIU appears on each network
        //      JCU   |   2   |     1     | JCUControl (x2)       |
        //      DPIU  |   2   |     1     | DPIUControl (x2)      |
        //      DPIU  |   2   |     1     | PCXUInputOutput (x2)  |
        //      STU   |   1   |     1     |                       | STUSupport
        // Notes:
        //   - This is a worst case estimate, so we calculate the cross segments on the basis of a maximal contingent of SDUs,
        //     ACUs, XIUs, XCIUs and VDRIUs as they have a higher node count than CIUs
        //   - A VCU will claim 2 (VCUNodesPerNetwork) addresses on one network (VCUControl+VCUGateKeeper) and
        //     1 (( MaximumVCUs - 1 )*( VCUNodesPerNetwork - 1 )) address on the other (VCUControl).
        //     In total, for both VCUs, this amounts to 3 addresses on each network. It is not obvious what >2 VCUs will look like
        //     in terms of network connectivity, so the ( MaximumVCUs - 1 )*( VCUNodesPerNetwork - 1 ) term may need to change.
        //   - Also note, each NTU only appears on one bus, hence the (MaximumNTUs / 2) entry in the nodes per network calculation.
        //
        static constexpr uint32_t WorstCaseMaximumNodesPerNetwork = MaximumSDUs * SDUNodesPerNetwork +
                                                           MaximumACUs * ACUNodesPerNetwork +
                                                           MaximumXIUs * XIUNodesPerNetwork +
                                                           MaximumXCIUs * XCIUNodesPerNetwork +
                                                           MaximumVDRIUs * VDRIUNodesPerNetwork +
                                                           ( MaximumCrossSegmentUnitsPerSystem - MaximumSDUs
                                                                                               - MaximumACUs
                                                                                               - MaximumXIUs
                                                                                               - MaximumXCIUs
                                                                                               - MaximumVDRIUs ) * CIUNodesPerNetwork +
                                                           // There must be at least ONE Standard Control Set, which is a minimum of 2 CIUs (a
                                                           // Helm and a Lever) - the other 7 could be HRIUs with HRJUs attached
                                                           ( MaximumCrossSegmentUnitsPerSystem - MaximumSDUs
                                                                                               - MaximumACUs
                                                                                               - MaximumXIUs
                                                                                               - MaximumXCIUs
                                                                                               - MaximumVDRIUs - 2 ) * HRJUNodesPerNetwork +
                                                           VCUNodesPerNetwork + ( MaximumVCUs - 1 )*( VCUNodesPerNetwork - 1 ) +
                                                           MaximumNTUs / 2 * NTUNodesPerNetwork +
                                                           MaximumPCUs * PCUNodesPerNetwork +
                                                           MaximumLCUs * LCUNodesPerNetwork +
                                                           MaximumBIUs * BIUNodesPerNetwork +
                                                           MaximumJCUs * JCUNodesPerNetwork +
                                                           MaximumDPIUs * DPIUNodesPerNetwork +
                                                           MaximumPCXUs * PCXUNodesPerNetwork +
                                                           MaximumSTUs * STUNodesPerNetwork;
        static_assert( MaximumVCUs == 2 && VCUNodesPerNetwork == 2, "Check above calculation and update above comment" );

        // If/when the "Worst Case" is actually untenable... allocate enough for the full Address space and call it a day.
        // Blame this comment to restore that allocation. For now, we're just under that threshold.
        static constexpr uint32_t MaximumNodesPerNetwork = WorstCaseMaximumNodesPerNetwork;

        // Check the maximal system requires less than ISO11783Protocol::Address::AddressLast node addresses
        static_assert( MaximumNodesPerNetwork < HamJet::Protocols::ISO11783Protocol::Address::AddressLast, "Exceeded ISO11783 address availability" );

        // PENDING: This excludes the nodes from the PCU and LCU. Should this include the
        //          PCUPropulsionLine and LCULocalControl nodes and be named "MaximumNodesPerPropulsionLineNetworkSegment"?
        static constexpr uint32_t MaximumNodesPerPropulsionLineBus = MaximumJCUsPerPropulsionLineBus * JCUNodesPerUnit +
                                                                     MaximumDPUnitsPerPropulsionLineBus * DPIUNodesPerUnit +
                                                                     MaximumPCXUsPerPropulsionLineBus * PCXUNodesPerUnit +
                                                                     MaximumESIUsPerPropulsionLineBus * ESIUNodesPerUnit;

        // We can have 1 BIU per Control Station on each Backup Bus
        // PENDING: This excludes the PCUBackupControl node from the PCU. Should this include the
        //          PCUBackupControl node and be named "MaximumNodesPerBackupNetworkSegment"?
        static constexpr uint32_t MaximumNodesPerBackupBus = MaximumUnitsPerBackupBus * BIUNodesPerUnit;

        static constexpr uint32_t MaximumNodesPerSystem = MaximumSDUs * SDUNodesPerUnit +
                                                          MaximumACUs * ACUNodesPerUnit +
                                                          MaximumXIUs * XIUNodesPerUnit +
                                                          MaximumXCIUs * XCIUNodesPerUnit +
                                                          MaximumVDRIUs * VDRIUNodesPerUnit +
                                                          ( MaximumCrossSegmentUnitsPerSystem - MaximumSDUs
                                                                                              - MaximumACUs
                                                                                              - MaximumXIUs
                                                                                              - MaximumXCIUs
                                                                                              - MaximumVDRIUs ) * CIUNodesPerUnit +
                                                          // There must be at least ONE Standard Control Set, which is a minimum of 2 CIUs (a
                                                          // Helm and a Lever) - the other 7 could be HRIUs with HRJUs attached
                                                          ( MaximumCrossSegmentUnitsPerSystem - MaximumSDUs
                                                                                              - MaximumACUs
                                                                                              - MaximumXIUs
                                                                                              - MaximumXCIUs
                                                                                              - MaximumVDRIUs - 2) * HRJUNodesPerUnit +
                                                          MaximumVCUs * VCUNodesPerUnit +
                                                          MaximumNTUs * NTUNodesPerUnit +
                                                          MaximumPCUs * PCUNodesPerUnit +
                                                          MaximumLCUs * LCUNodesPerUnit +
                                                          MaximumBIUs * BIUNodesPerUnit +
                                                          MaximumJCUs * JCUNodesPerUnit +
                                                          MaximumDPIUs * DPIUNodesPerUnit +
                                                          MaximumPCXUs * PCXUNodesPerUnit +
                                                          MaximumSTUs * STUNodesPerUnit;

        // NOTE that with the addition of PCXUs and DPIUs we have breached the UINT8_MAX limit! Well, theoretically anyway...
        // HOWEVER, since the Address space is artificially limited (to simply what the Protocol allows) then this should be too.
        // We currently only have *1* Node Record per Node, so the maximum really is the maximum number of Nodes we might be able to see.
        // So we are limiting this to UINT8_MAX (255) until we have such a need to do such a stupidly big boat (or we allow multiple
        // Node Records per Node). So this now becomes a limitation of the AVX3 System - it can currently only handle <= 255 Node Records.
        // This should be written into AVX PD as a check.
        // Yes, there are a bunch of places checking this is <= UINT8_MAX so we now have a nice bit of circular reasoning, but we're leaving
        // them there so we know what has to change if we ever increase this number. Expanding to allow >255 Node Records is quite straightforward
        // *BUT* it will invalidate all Member Maps currently in the field.
        // See HLDM:951.
        static constexpr uint32_t MaximumNodeRecordsPerSystem = UINT8_MAX;
        // Not actually used - just here for information...
        static constexpr uint32_t TheoreticalMaximumNodeRecordsPerSystem = MaximumSDUs * SDUNodeRecordsPerUnit +
                                                                MaximumACUs * ACUNodeRecordsPerUnit +
                                                                MaximumXIUs * XIUNodeRecordsPerUnit +
                                                                MaximumXCIUs * XCIUNodeRecordsPerUnit +
                                                                MaximumVDRIUs * VDRIUNodeRecordsPerUnit +
                                                                ( MaximumCrossSegmentUnitsPerSystem - MaximumSDUs
                                                                                                    - MaximumACUs
                                                                                                    - MaximumXIUs
                                                                                                    - MaximumXCIUs
                                                                                                    - MaximumVDRIUs ) * CIUNodeRecordsPerUnit +
                                                                MaximumVCUs * VCUNodeRecordsPerUnit +
                                                                MaximumNTUs * NTUNodeRecordsPerUnit +
                                                                MaximumPCUs * PCUNodeRecordsPerUnit +
                                                                MaximumLCUs * LCUNodeRecordsPerUnit +
                                                                MaximumBIUs * BIUNodeRecordsPerUnit +
                                                                MaximumJCUs * JCUNodeRecordsPerUnit +
                                                                MaximumDPIUs * DPIUNodeRecordsPerUnit +
                                                                MaximumPCXUs * PCXUNodeRecordsPerUnit +
                                                                MaximumSTUs * STUNodeRecordsPerUnit;

        // Timing Constraints

        // We expect the ControlSync messages to be sent every 50ms,
        // and most sources (Feedback/Demand/Input/Output) are sent every 2nd ControlSync, on DemandSync() or
        // FeedbackSync() triggers.
        // The term 'Fast rate' refers to messages that are sent every 100ms.
        // The term 'Slow rate' refers to messages that are sent every second, or on change, but are rate-limited
        // to 100ms (see RateLimitedSender.h).
        //
        // LeadershipStatusInterval = 50ms, is the rate that an active or standdown leader will send LeadershipStatus messages.
        // A standby leader will send LeadershipStatus messages on-change/every second

        // LeadershipExpiryTime is the time-frame we will mark a latched leader as invalid
        // It is set to 3 x LeadershipStatusInterval
        static const uint32_t LeadershipExpiryTime = 150;

        // A LeadershipManager will expect to see a LeadershipStatus message from its peer every 50ms
        // Upon leader-failure, leadership will expire (in the standby node) after 150ms in the 10ms
        // LeadershipManager::Tick() so that the leadership failure response is 160ms.
        //
        // The standby node will then send a LeadershipStatus message on the next (50ms) SendLeadershipStatus() Tick,
        // Giving a worst case leader-failure-to-standby-takeover of 210ms.
        //
        // Given the worst case leader-failure-to-standby-takeover of 210ms, the next control-sync may
        // be up to 50ms later and, therefore, the next DemandSync() or FeedbackSync() up to 100ms later.
        // So, source expiry+overtime should be > 310ms.
        //
        // We also require an additional allowance for the PG to be sent by the source-node, received,
        // and the relevant system-model source updated.
        //
        // For fast-rate messages, we use a source expiry of 300ms (3x rate), and overtime of 150ms; 150 being
        // sufficient to allow 2x transmissions and giving us a working source expiry+overtime = 450ms.
        //
        // FYI: the term 'overtime' is described in PotentialSource.h

        static constexpr uint16_t FastRateExpiryTime = 300;
        static constexpr uint16_t FastRateOvertime = 150;
        static constexpr uint16_t SlowRateExpiryTime = 3000;
        static constexpr uint16_t SlowRateOvertime = 0;

        // Additional info - some messages will change rate under certain conditions:
        // * Remote Control Sets will change depending on the control set being in-control (fast-rate) or
        //   not (slow-rate)
        // * Backup message will change depending on 'requesting backup' (fast-rate) or not (slow-rate)

        // Derived Unit Monitor constraints
        // Taken from the "worst case" being every unit on a bus replaced (1x missing + 1x unexpected).
        static constexpr uint32_t MaximumNotOKBackupBusUnits = MaximumUnitsPerBackupBus * 2;
        static constexpr uint32_t MaximumNotOKExtensionBusUnits = MaximumUnitsPerExtensionBus * 2;
        static constexpr uint32_t MaximumNotOKCrossBusUnits = MaximumUnitsPerCrossSegment * 2;
        static constexpr uint32_t MaximumNotOKRingBusUnits = ( MaximumUnitsPerCrossSegment + MaximumPropulsionLines ) * 2;
        static constexpr uint32_t MaximumNotOKPropulsionLineBusUnits = MaximumUnitsPerPropulsionLineBus * 2;

        //PENDING: HLDM #591/656 - (MaximumCrossBusUnitsPerBridgedRingBus) 28 Bridged Ring Bus Units + 2 CCUs = 17, x2 = 34 Not OK Units
        static constexpr uint32_t MaximumEMCCombinedControlPropulsionLines = 2;
        static constexpr uint32_t MaximumNotOKDistributorSystemUnits = ( SystemConstraints::MaximumCrossBusUnitsPerBridgedRingBus  +
                                                                         SystemConstraints::MaximumEMCCombinedControlPropulsionLines ) * 2;

        static constexpr uint32_t MaximumNotOKUnitsOnAnyBus = HamJet::Data::Utilities::Maximum(
            MaximumNotOKBackupBusUnits,
            MaximumNotOKExtensionBusUnits,
            MaximumNotOKCrossBusUnits,
            MaximumNotOKRingBusUnits,
            MaximumNotOKPropulsionLineBusUnits );

        static constexpr uint32_t MaximumMissingUnitsPerSystem = MaximumUnitsPerSystem;
        static constexpr uint32_t MaximumUnexpectedUnitsPerSystem = MaximumUnitsPerSystem;
    };

}
