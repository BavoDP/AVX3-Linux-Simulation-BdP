using System;
using System.Linq;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Xml.Serialization;


namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType("SystemLayoutMetrics")]
    public class SerialisableSystemLayoutMetrics
    {
        private readonly SystemLayoutMetrics _systemLayoutMetrics;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SerialisableSystemLayoutMetrics()
        {
            _systemLayoutMetrics = new SystemLayoutMetrics(new SystemLayout());
        }

        public SerialisableSystemLayoutMetrics(SystemLayout systemLayout)
        {
            _systemLayoutMetrics = new SystemLayoutMetrics(systemLayout);
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////

        [XmlElement("AreaCount")]
        public int SerialisedAreaCount;

        [XmlElement("ControlStationCount")]
        public int SerialisedControlStationCount;

        [XmlElement("OperatingPositionCount")]
        public int SerialisedOperatingPositionCount;

        [XmlElement("StandardControlSetCount")]
        public int SerialisedStandardControlSetCount;

        [XmlElement("ControlSetCount")]
        public int SerialisedControlSetCount;

        [XmlElement("BackupControlSetCount")]
        public int SerialisedBackupControlSetCount;

        [XmlElement("MixedBusControlStationCount")]
        public uint SerialisedMixedBusControlStationCount;

        [XmlElement("UnnamedControlStationCount")]
        public int SerialisedUnnamedControlStationCount;

        [XmlElement("DuplicateControlStationNameCount")]
        public int SerialisedDuplicateControlStationNameCount;

        [XmlElement("EmptyControlStationCount")]
        public int SerialisedEmptyControlStationCount;

        [XmlElement("MaxOperatingPositionsInControlStationCount")]
        public int SerialisedMaxOperatingPositionsInControlStationCount;

        [XmlElement("MaxControlSetsInOperatingPositionCount")]
        public int SerialisedMaxControlSetsInOperatingPositionCount;

        [XmlElement("MaxThreeAxisControlSetsInOperatingPositionCount")]
        public int SerialisedMaxThreeAxisControlSetsInOperatingPositionCount;

        [XmlElement("HelmWheelCount")]
        public int SerialisedHelmWheelCount;

        [XmlElement("HelmJoystickCount")]
        public int SerialisedHelmJoystickCount;

        [XmlElement("HelmTillerCount")]
        public int SerialisedHelmTillerCount;

        [XmlElement("HelmSteeringJoystickCount")]
        public int SerialisedHelmSteeringJoystickCount;

        [XmlElement("MixedLeverIsFitted")]
        public string SerialisedMixedLeverIsFitted;

        [XmlElement("CombinedLeverIsFitted")]
        public string SerialisedCombinedLeverIsFitted;

        [XmlElement("AdvancedControllerCount")]
        public int SerialisedAdvancedControllerCount;

        [XmlElement("AdvancedControlsIsFitted")]
        public string SerialisedAdvancedControlsIsFitted;

        [XmlElement("GPSIsFitted")]
        public string SerialisedGPSIsFitted;

        [XmlElement("AutopilotInterfaceCount")]
        public int SerialisedAutopilotInterfaceCount;

        [XmlElement("ExternalControlIsFitted")]
        public string SerialisedExternalControlIsFitted;

        [XmlElement("ExternalControlInterfaceCount")]
        public int SerialisedExternalControlInterfaceCount;

        [XmlElement("VoyageDataRecorderInterfaceIsFitted")]
        public string SerialisedVoyageDataRecorderInterfaceIsFitted;

        [XmlElement("OverwatchSystemIsFitted")]
        public string SerialisedOverwatchSystemIsFitted;

        [XmlElement("GearboxInterfaceCount")]
        public int SerialisedGearboxInterfaceCount;

        [XmlElement("ShaftEngagementControlIsFittedOnAnyPropulsionLine")]
        public string SerialisedShaftEngagementControlIsFittedOnAnyPropulsionLine;

        [XmlElement("PropulsionLineCount")]
        public int SerialisedPropulsionLineCount;

        [XmlElement("SharedBackupGearboxButtonsIsSelected")]
        public string SerialisedSharedBackupGearboxButtonsIsSelected;

        [XmlElement("StealthModeIsAllowed")]
        public string SerialisedStealthModeIsAllowed;

        [XmlElement("EmergencyDisengageIsAllowed")]
        public string SerialisedEmergencyDisengageIsAllowed;

        [XmlElement("LocalControlIsRemoved")]
        public string SerialisedLocalControlIsRemoved;

        [XmlElement("ElectricalSystemIsFitted")]
        public string SerialisedElectricalSystemIsFitted;

        [XmlElement("EngineCalibrationIsRequired")]
        public string SerialisedEngineCalibrationIsRequired;

        [XmlElement("IsElectricOnly")]
        public string SerialisedIsElectricOnly;

        [XmlElement("IsParallelHybrid")]
        public string SerialisedIsParallelHybrid;

        [XmlElement("IsExternalHybrid")]
        public string SerialisedIsExternalHybrid;

        [XmlElement("IsSeriesHybrid")]
        public string SerialisedIsSeriesHybrid;

        [XmlElement("IsAutomaticHybrid")]
        public string SerialisedIsAutomaticHybrid;

        [XmlElement("HybridGenerationModeIsFitted")]
        public string SerialisedHybridGenerationModeIsFitted;

        [XmlElement("HybridBoostModeIsFitted")]
        public string SerialisedHybridBoostModeIsFitted;

        [XmlElement("HybridAllowTransitionsAtSpeed")]
        public string SerialisedHybridAllowTransitionsAtSpeed;

        [XmlElement("HybridAutomaticEngineStartStopIsFitted")]
        public string SerialisedHybridAutomaticEngineStartStopIsFitted;

        [XmlElement("ZeroThrustElectricStopIsFitted")]
        public string SerialisedZeroThrustElectricStopIsFitted;

        [XmlElement("DirectPropulsionControlIsFitted")]
        public string SerialisedDirectPropulsionControlIsFitted;

        [XmlElement("GensetWarmUpIsFitted")]
        public string SerialisedGensetWarmUpIsFitted;

        [XmlElement("HasThreeAxisControl")]
        public string SerialisedHasThreeAxisControl;

        [XmlElement("SMJUIsFitted")]
        public string SerialisedSMJUIsFitted;

        [XmlElement("XCPElectricalSystemInterfaceCount")]
        public string SerialisedXCPElectricalSystemInterfaceCount;

        [XmlElement("DanfossEditronElectricalSystemInterfaceCount")]
        public string SerialisedDanfossEditronElectricalSystemInterfaceCount;

        [XmlElement("EnergyStorageSystemInterfaceCount")]
        public string SerialisedEnergyStorageSystemInterfaceCount;

        [XmlElement("ModbusEnergyStorageSystemInterfaceCount")]
        public string SerialisedModbusEnergyStorageSystemInterfaceCount;

        [XmlElement("SystemHasEHDUInterface")]
        public string SerialisedSystemHasEHDUInterface;

        [XmlElement("ShoreChargingInterfaceCount")]
        public string SerialisedShoreChargingInterfaceCount;

        [XmlElement("ImpellerRatingRequired")]
        public string SerialisedImpellerRatingRequired;

        [XmlElement("UsesCombinedControl")]
        public string SerialisedUsesCombinedControl;

        [XmlElement("AnyAssociatedHMIIsFitted")]
        public string SerialisedAnyAssociatedHMIIsFitted;

        [XmlElement("UseBatteryChargeLevelLimits")]
        public string SerialisedUseBatteryChargeLevelLimits;

        [XmlElement("AnyPropulsionLineHasAutomaticShaftEngagement")]
        public string SerialisedAnyPropulsionLineHasAutomaticShaftEngagement;

        [XmlElement("SystemHasFireFightingSystemFitted")]
        public string SerialisedSystemHasFireFightingSystemFitted;

        [XmlElement("BowThrusterIsFitted")]
        public string SerialisedBowThrusterIsFitted;

        [XmlElement("BowThrusterInterfacesCount")]
        public string SerialisedBowThrusterInterfacesCount;

        [XmlElement("NavigationControlSetCount")]
        public string SerialisedNavigationControlSetCount;

        [XmlElement("SystemHasNavigationControl")]
        public string SerialisedSystemHasNavigationControl;

        [XmlElement("VectoredControlIsUsed")]
        public string SerialisedVectoredControlIsUsed;

        [XmlElement("StartInhibitOutputIsFittedIsAvailable")]
        public string SerialisedStartInhibitOutputIsFittedIsAvailable;


        [XmlElement("POPropulsionLineSteeringNozzleIsFitted")]
        public string POPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("PIPropulsionLineSteeringNozzleIsFitted")]
        public string PIPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("CPPropulsionLineSteeringNozzleIsFitted")]
        public string CPPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("CTPropulsionLineSteeringNozzleIsFitted")]
        public string CTPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("CSPropulsionLineSteeringNozzleIsFitted")]
        public string CSPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("SIPropulsionLineSteeringNozzleIsFitted")]
        public string SIPropulsionLineSteeringNozzleIsFitted;

        [XmlElement("SOPropulsionLineSteeringNozzleIsFitted")]
        public string SOPropulsionLineSteeringNozzleIsFitted;


        [XmlElement("POPropulsionLineReverseDuctIsFitted")]
        public string POPropulsionLineReverseDuctIsFitted;

        [XmlElement("PIPropulsionLineReverseDuctIsFitted")]
        public string PIPropulsionLineReverseDuctIsFitted;

        [XmlElement("CPPropulsionLineReverseDuctIsFitted")]
        public string CPPropulsionLineReverseDuctIsFitted;

        [XmlElement("CTPropulsionLineReverseDuctIsFitted")]
        public string CTPropulsionLineReverseDuctIsFitted;

        [XmlElement("CSPropulsionLineReverseDuctIsFitted")]
        public string CSPropulsionLineReverseDuctIsFitted;

        [XmlElement("SIPropulsionLineReverseDuctIsFitted")]
        public string SIPropulsionLineReverseDuctIsFitted;

        [XmlElement("SOPropulsionLineReverseDuctIsFitted")]
        public string SOPropulsionLineReverseDuctIsFitted;


        [XmlElement("POPropulsionLineShaftSpeedIsFitted")]
        public string POPropulsionLineShaftSpeedIsFitted;

        [XmlElement("PIPropulsionLineShaftSpeedIsFitted")]
        public string PIPropulsionLineShaftSpeedIsFitted;

        [XmlElement("CPPropulsionLineShaftSpeedIsFitted")]
        public string CPPropulsionLineShaftSpeedIsFitted;

        [XmlElement("CTPropulsionLineShaftSpeedIsFitted")]
        public string CTPropulsionLineShaftSpeedIsFitted;

        [XmlElement("CSPropulsionLineShaftSpeedIsFitted")]
        public string CSPropulsionLineShaftSpeedIsFitted;

        [XmlElement("SIPropulsionLineShaftSpeedIsFitted")]
        public string SIPropulsionLineShaftSpeedIsFitted;

        [XmlElement("SOPropulsionLineShaftSpeedIsFitted")]
        public string SOPropulsionLineShaftSpeedIsFitted;


        [XmlElement("POPropulsionLineHydraulicOilLevelIsFitted")]
        public string POPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("PIPropulsionLineHydraulicOilLevelIsFitted")]
        public string PIPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("CPPropulsionLineHydraulicOilLevelIsFitted")]
        public string CPPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("CTPropulsionLineHydraulicOilLevelIsFitted")]
        public string CTPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("CSPropulsionLineHydraulicOilLevelIsFitted")]
        public string CSPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("SIPropulsionLineHydraulicOilLevelIsFitted")]
        public string SIPropulsionLineHydraulicOilLevelIsFitted;

        [XmlElement("SOPropulsionLineHydraulicOilLevelIsFitted")]
        public string SOPropulsionLineHydraulicOilLevelIsFitted;


        [XmlElement("POPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string POPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("PIPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string PIPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("CPPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string CPPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("CTPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string CTPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("CSPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string CSPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("SIPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string SIPropulsionLineHydraulicOilTemperatureIsFitted;

        [XmlElement("SOPropulsionLineHydraulicOilTemperatureIsFitted")]
        public string SOPropulsionLineHydraulicOilTemperatureIsFitted;


        [XmlElement("POPropulsionLineHydraulicOilPressureIsFitted")]
        public string POPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("PIPropulsionLineHydraulicOilPressureIsFitted")]
        public string PIPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("CPPropulsionLineHydraulicOilPressureIsFitted")]
        public string CPPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("CTPropulsionLineHydraulicOilPressureIsFitted")]
        public string CTPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("CSPropulsionLineHydraulicOilPressureIsFitted")]
        public string CSPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("SIPropulsionLineHydraulicOilPressureIsFitted")]
        public string SIPropulsionLineHydraulicOilPressureIsFitted;

        [XmlElement("SOPropulsionLineHydraulicOilPressureIsFitted")]
        public string SOPropulsionLineHydraulicOilPressureIsFitted;


        [XmlElement("POPropulsionLineBearingTemperatureIsFitted")]
        public string POPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("PIPropulsionLineBearingTemperatureIsFitted")]
        public string PIPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("CPPropulsionLineBearingTemperatureIsFitted")]
        public string CPPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("CTPropulsionLineBearingTemperatureIsFitted")]
        public string CTPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("CSPropulsionLineBearingTemperatureIsFitted")]
        public string CSPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("SIPropulsionLineBearingTemperatureIsFitted")]
        public string SIPropulsionLineBearingTemperatureIsFitted;

        [XmlElement("SOPropulsionLineBearingTemperatureIsFitted")]
        public string SOPropulsionLineBearingTemperatureIsFitted;


        [XmlElement("POPropulsionLineBearingOilLevelIsFitted")]
        public string POPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("PIPropulsionLineBearingOilLevelIsFitted")]
        public string PIPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("CPPropulsionLineBearingOilLevelIsFitted")]
        public string CPPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("CTPropulsionLineBearingOilLevelIsFitted")]
        public string CTPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("CSPropulsionLineBearingOilLevelIsFitted")]
        public string CSPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("SIPropulsionLineBearingOilLevelIsFitted")]
        public string SIPropulsionLineBearingOilLevelIsFitted;

        [XmlElement("SOPropulsionLineBearingOilLevelIsFitted")]
        public string SOPropulsionLineBearingOilLevelIsFitted;


        [XmlElement("POPropulsionLineBearingOilPressureIsFitted")]
        public string POPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("PIPropulsionLineBearingOilPressureIsFitted")]
        public string PIPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("CPPropulsionLineBearingOilPressureIsFitted")]
        public string CPPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("CTPropulsionLineBearingOilPressureIsFitted")]
        public string CTPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("CSPropulsionLineBearingOilPressureIsFitted")]
        public string CSPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("SIPropulsionLineBearingOilPressureIsFitted")]
        public string SIPropulsionLineBearingOilPressureIsFitted;

        [XmlElement("SOPropulsionLineBearingOilPressureIsFitted")]
        public string SOPropulsionLineBearingOilPressureIsFitted;


        [XmlElement("POPropulsionLineGearboxIsFitted")]
        public string POPropulsionLineGearboxIsFitted;

        [XmlElement("PIPropulsionLineGearboxIsFitted")]
        public string PIPropulsionLineGearboxIsFitted;

        [XmlElement("CPPropulsionLineGearboxIsFitted")]
        public string CPPropulsionLineGearboxIsFitted;

        [XmlElement("CTPropulsionLineGearboxIsFitted")]
        public string CTPropulsionLineGearboxIsFitted;

        [XmlElement("CSPropulsionLineGearboxIsFitted")]
        public string CSPropulsionLineGearboxIsFitted;

        [XmlElement("SIPropulsionLineGearboxIsFitted")]
        public string SIPropulsionLineGearboxIsFitted;

        [XmlElement("SOPropulsionLineGearboxIsFitted")]
        public string SOPropulsionLineGearboxIsFitted;


        [XmlElement("POPropulsionLineShaftEngagementControlIsFitted")]
        public string POPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("PIPropulsionLineShaftEngagementControlIsFitted")]
        public string PIPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("CPPropulsionLineShaftEngagementControlIsFitted")]
        public string CPPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("CTPropulsionLineShaftEngagementControlIsFitted")]
        public string CTPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("CSPropulsionLineShaftEngagementControlIsFitted")]
        public string CSPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("SIPropulsionLineShaftEngagementControlIsFitted")]
        public string SIPropulsionLineShaftEngagementControlIsFitted;

        [XmlElement("SOPropulsionLineShaftEngagementControlIsFitted")]
        public string SOPropulsionLineShaftEngagementControlIsFitted;


        [XmlElement("POPropulsionLineAuxiliaryClutchIsFitted")]
        public string POPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("PIPropulsionLineAuxiliaryClutchIsFitted")]
        public string PIPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("CPPropulsionLineAuxiliaryClutchIsFitted")]
        public string CPPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("CTPropulsionLineAuxiliaryClutchIsFitted")]
        public string CTPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("CSPropulsionLineAuxiliaryClutchIsFitted")]
        public string CSPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("SIPropulsionLineAuxiliaryClutchIsFitted")]
        public string SIPropulsionLineAuxiliaryClutchIsFitted;

        [XmlElement("SOPropulsionLineAuxiliaryClutchIsFitted")]
        public string SOPropulsionLineAuxiliaryClutchIsFitted;


        [XmlElement("POPropulsionLineEngineIsFitted")]
        public string POPropulsionLineEngineIsFitted;

        [XmlElement("PIPropulsionLineEngineIsFitted")]
        public string PIPropulsionLineEngineIsFitted;

        [XmlElement("CPPropulsionLineEngineIsFitted")]
        public string CPPropulsionLineEngineIsFitted;

        [XmlElement("CTPropulsionLineEngineIsFitted")]
        public string CTPropulsionLineEngineIsFitted;

        [XmlElement("CSPropulsionLineEngineIsFitted")]
        public string CSPropulsionLineEngineIsFitted;

        [XmlElement("SIPropulsionLineEngineIsFitted")]
        public string SIPropulsionLineEngineIsFitted;

        [XmlElement("SOPropulsionLineEngineIsFitted")]
        public string SOPropulsionLineEngineIsFitted;


        [XmlElement("POPropulsionLineElectricMachineIsFitted")]
        public string POPropulsionLineElectricMachineIsFitted;

        [XmlElement("PIPropulsionLineElectricMachineIsFitted")]
        public string PIPropulsionLineElectricMachineIsFitted;

        [XmlElement("CPPropulsionLineElectricMachineIsFitted")]
        public string CPPropulsionLineElectricMachineIsFitted;

        [XmlElement("CTPropulsionLineElectricMachineIsFitted")]
        public string CTPropulsionLineElectricMachineIsFitted;

        [XmlElement("CSPropulsionLineElectricMachineIsFitted")]
        public string CSPropulsionLineElectricMachineIsFitted;

        [XmlElement("SIPropulsionLineElectricMachineIsFitted")]
        public string SIPropulsionLineElectricMachineIsFitted;

        [XmlElement("SOPropulsionLineElectricMachineIsFitted")]
        public string SOPropulsionLineElectricMachineIsFitted;


        [XmlElement("POPropulsionLineDirectPropulsionControlIsFitted")]
        public string POPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("PIPropulsionLineDirectPropulsionControlIsFitted")]
        public string PIPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("CPPropulsionLineDirectPropulsionControlIsFitted")]
        public string CPPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("CTPropulsionLineDirectPropulsionControlIsFitted")]
        public string CTPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("CSPropulsionLineDirectPropulsionControlIsFitted")]
        public string CSPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("SIPropulsionLineDirectPropulsionControlIsFitted")]
        public string SIPropulsionLineDirectPropulsionControlIsFitted;

        [XmlElement("SOPropulsionLineDirectPropulsionControlIsFitted")]
        public string SOPropulsionLineDirectPropulsionControlIsFitted;


        [XmlElement("POPropulsionLineGearboxDriveRatioRequired")]
        public string POPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("PIPropulsionLineGearboxDriveRatioRequired")]
        public string PIPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("CPPropulsionLineGearboxDriveRatioRequired")]
        public string CPPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("CTPropulsionLineGearboxDriveRatioRequired")]
        public string CTPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("CSPropulsionLineGearboxDriveRatioRequired")]
        public string CSPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("SIPropulsionLineGearboxDriveRatioRequired")]
        public string SIPropulsionLineGearboxDriveRatioRequired;

        [XmlElement("SOPropulsionLineGearboxDriveRatioRequired")]
        public string SOPropulsionLineGearboxDriveRatioRequired;


        [XmlElement("PODisplayHMIGearboxDriveRatioRequired")]
        public string PODisplayHMIGearboxDriveRatioRequired;

        [XmlElement("PIDisplayHMIGearboxDriveRatioRequired")]
        public string PIDisplayHMIGearboxDriveRatioRequired;

        [XmlElement("CPDisplayHMIGearboxDriveRatioRequired")]
        public string CPDisplayHMIGearboxDriveRatioRequired;

        [XmlElement("CTDisplayHMIGearboxDriveRatioRequired")]
        public string CTDisplayHMIGearboxDriveRatioRequired;

        [XmlElement("CSDisplayHMIGearboxDriveRatioRequired")]
        public string CSDisplayHMIGearboxDriveRatioRequired;

        [XmlElement("SIDisplayHMIGearboxDriveRatioRequired")]
        public string SIDisplayHMIGearboxDriveRatioRequired;

        [XmlElement("SODisplayHMIGearboxDriveRatioRequired")]
        public string SODisplayHMIGearboxDriveRatioRequired;


        [XmlElement("POShaftBrakeConfiguration")]
        public string POShaftBrakeConfiguration;

        [XmlElement("PIShaftBrakeConfiguration")]
        public string PIShaftBrakeConfiguration;

        [XmlElement("CPShaftBrakeConfiguration")]
        public string CPShaftBrakeConfiguration;

        [XmlElement("CTShaftBrakeConfiguration")]
        public string CTShaftBrakeConfiguration;

        [XmlElement("CSShaftBrakeConfiguration")]
        public string CSShaftBrakeConfiguration;

        [XmlElement("SIShaftBrakeConfiguration")]
        public string SIShaftBrakeConfiguration;

        [XmlElement("SOShaftBrakeConfiguration")]
        public string SOShaftBrakeConfiguration;


        [XmlElement("POPropulsionLineIOExpanderIsFitted")]
        public string POPropulsionLineIOExpanderIsFitted;

        [XmlElement("PIPropulsionLineIOExpanderIsFitted")]
        public string PIPropulsionLineIOExpanderIsFitted;

        [XmlElement("CPPropulsionLineIOExpanderIsFitted")]
        public string CPPropulsionLineIOExpanderIsFitted;

        [XmlElement("CTPropulsionLineIOExpanderIsFitted")]
        public string CTPropulsionLineIOExpanderIsFitted;

        [XmlElement("CSPropulsionLineIOExpanderIsFitted")]
        public string CSPropulsionLineIOExpanderIsFitted;

        [XmlElement("SIPropulsionLineIOExpanderIsFitted")]
        public string SIPropulsionLineIOExpanderIsFitted;

        [XmlElement("SOPropulsionLineIOExpanderIsFitted")]
        public string SOPropulsionLineIOExpanderIsFitted;


        [XmlElement("POFireFightingSystemIsFitted")]
        public string POFireFightingSystemIsFitted;

        [XmlElement("PIFireFightingSystemIsFitted")]
        public string PIFireFightingSystemIsFitted;

        [XmlElement("CPFireFightingSystemIsFitted")]
        public string CPFireFightingSystemIsFitted;

        [XmlElement("CTFireFightingSystemIsFitted")]
        public string CTFireFightingSystemIsFitted;

        [XmlElement("CSFireFightingSystemIsFitted")]
        public string CSFireFightingSystemIsFitted;

        [XmlElement("SIFireFightingSystemIsFitted")]
        public string SIFireFightingSystemIsFitted;

        [XmlElement("SOFireFightingSystemIsFitted")]
        public string SOFireFightingSystemIsFitted;


        [XmlElement("POPropulsionLineHasFiFiControlSet")]
        public string POPropulsionLineHasFiFiControlSet;

        [XmlElement("PIPropulsionLineHasFiFiControlSet")]
        public string PIPropulsionLineHasFiFiControlSet;

        [XmlElement("CPPropulsionLineHasFiFiControlSet")]
        public string CPPropulsionLineHasFiFiControlSet;

        [XmlElement("CTPropulsionLineHasFiFiControlSet")]
        public string CTPropulsionLineHasFiFiControlSet;

        [XmlElement("CSPropulsionLineHasFiFiControlSet")]
        public string CSPropulsionLineHasFiFiControlSet;

        [XmlElement("SIPropulsionLineHasFiFiControlSet")]
        public string SIPropulsionLineHasFiFiControlSet;

        [XmlElement("SOPropulsionLineHasFiFiControlSet")]
        public string SOPropulsionLineHasFiFiControlSet;


        [XmlElement("POPlineEngineCalibrationIsRequired")]
        public string POPlineEngineCalibrationIsRequired;

        [XmlElement("PIPlineEngineCalibrationIsRequired")]
        public string PIPlineEngineCalibrationIsRequired;

        [XmlElement("CPPlineEngineCalibrationIsRequired")]
        public string CPPlineEngineCalibrationIsRequired;

        [XmlElement("CTPlineEngineCalibrationIsRequired")]
        public string CTPlineEngineCalibrationIsRequired;

        [XmlElement("CSPlineEngineCalibrationIsRequired")]
        public string CSPlineEngineCalibrationIsRequired;

        [XmlElement("SIPlineEngineCalibrationIsRequired")]
        public string SIPlineEngineCalibrationIsRequired;

        [XmlElement("SOPlineEngineCalibrationIsRequired")]
        public string SOPlineEngineCalibrationIsRequired;
    }

    public class SystemLayoutMetrics
    {
        // Suitable public methods in this class are exposed (via GetMetric()) to the parameters 'IsEnabled' infrastructure.
        // This is extensible - simply add a new public method, with the desired name and it will just work™
        // should you require extra context parameters, add them to the GetLookup call and update the ObjectDictionary
        // passed in by the user to match.

        private readonly SystemLayout _systemLayout;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemLayoutMetrics(SystemLayout systemLayout)
        {
            _systemLayout = systemLayout;

        }

        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////



    }
}
