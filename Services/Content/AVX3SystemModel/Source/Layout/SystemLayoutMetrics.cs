using System;
using System.Linq;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "SystemLayoutMetrics" )]
    public class SerialisableSystemLayoutMetrics
    {
        private readonly SystemLayoutMetrics _systemLayoutMetrics;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SerialisableSystemLayoutMetrics()
        {
            _systemLayoutMetrics = new SystemLayoutMetrics( new SystemLayout() );
        }

        public SerialisableSystemLayoutMetrics( SystemLayout systemLayout )
        {
            _systemLayoutMetrics = new SystemLayoutMetrics( systemLayout );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "AreaCount" )]
        public int SerialisedAreaCount { get => _systemLayoutMetrics.AreaCount(); set { } }

        [XmlElement( "ControlStationCount" )]
        public int SerialisedControlStationCount { get => _systemLayoutMetrics.ControlStationCount(); set { } }

        [XmlElement( "OperatingPositionCount" )]
        public int SerialisedOperatingPositionCount { get => _systemLayoutMetrics.OperatingPositionCount(); set { } }

        [XmlElement( "StandardControlSetCount" )]
        public int SerialisedStandardControlSetCount { get => _systemLayoutMetrics.StandardControlSetCount(); set { } }

        [XmlElement( "ControlSetCount" )]
        public int SerialisedControlSetCount { get => _systemLayoutMetrics.ControlSetCount(); set { } }

        [XmlElement( "BackupControlSetCount" )]
        public int SerialisedBackupControlSetCount { get => _systemLayoutMetrics.BackupControlSetCount(); set { } }

        [XmlElement( "MixedBusControlStationCount" )]
        public uint SerialisedMixedBusControlStationCount { get => _systemLayoutMetrics.MixedBusControlStationCount(); set { } }

        [XmlElement( "UnnamedControlStationCount" )]
        public int SerialisedUnnamedControlStationCount { get => _systemLayoutMetrics.UnnamedControlStationCount(); set { } }

        [XmlElement( "DuplicateControlStationNameCount" )]
        public int SerialisedDuplicateControlStationNameCount { get => _systemLayoutMetrics.DuplicateControlStationNameCount(); set { } }

        [XmlElement( "EmptyControlStationCount" )]
        public int SerialisedEmptyControlStationCount { get => _systemLayoutMetrics.EmptyControlStationCount(); set { } }

        [XmlElement( "MaxOperatingPositionsInControlStationCount" )]
        public int SerialisedMaxOperatingPositionsInControlStationCount { get => _systemLayoutMetrics.MaxOperatingPositionsInControlStationCount(); set { } }

        [XmlElement( "MaxControlSetsInOperatingPositionCount" )]
        public int SerialisedMaxControlSetsInOperatingPositionCount { get => _systemLayoutMetrics.MaxControlSetsInOperatingPositionCount(); set { } }

        [XmlElement( "MaxThreeAxisControlSetsInOperatingPositionCount" )]
        public int SerialisedMaxThreeAxisControlSetsInOperatingPositionCount { get => _systemLayoutMetrics.MaxThreeAxisControlSetsInOperatingPositionCount(); set { } }

        [XmlElement( "HelmWheelCount" )]
        public int SerialisedHelmWheelCount { get => _systemLayoutMetrics.HelmWheelCount(); set { } }

        [XmlElement( "HelmJoystickCount" )]
        public int SerialisedHelmJoystickCount { get => _systemLayoutMetrics.HelmJoystickCount(); set { } }

        [XmlElement( "HelmTillerCount" )]
        public int SerialisedHelmTillerCount { get => _systemLayoutMetrics.HelmTillerCount(); set { } }

        [XmlElement( "HelmSteeringJoystickCount" )]
        public int SerialisedHelmSteeringJoystickCount { get => _systemLayoutMetrics.HelmSteeringJoystickCount(); set { } }

        [XmlElement( "MixedLeverIsFitted" )]
        public bool SerialisedMixedLeverIsFitted { get => _systemLayoutMetrics.MixedLeverIsFitted(); set { } }

        [XmlElement( "CombinedLeverIsFitted" )]
        public bool SerialisedCombinedLeverIsFitted { get => _systemLayoutMetrics.CombinedLeverIsFitted(); set { } }

        [XmlElement( "AdvancedControllerCount" )]
        public int SerialisedAdvancedControllerCount { get => _systemLayoutMetrics.AdvancedControllerCount(); set { } }

        [XmlElement( "AdvancedControlsIsFitted" )]
        public bool SerialisedAdvancedControlsIsFitted { get => _systemLayoutMetrics.AdvancedControlsIsFitted(); set { } }

        [XmlElement( "GPSIsFitted" )]
        public bool SerialisedGPSIsFitted { get => _systemLayoutMetrics.GPSIsFitted(); set { } }

        [XmlElement( "AutopilotInterfaceCount" )]
        public int SerialisedAutopilotInterfaceCount { get => _systemLayoutMetrics.AutopilotInterfaceCount(); set { } }

        [XmlElement( "ExternalControlIsFitted" )]
        public bool SerialisedExternalControlIsFitted { get => _systemLayoutMetrics.ExternalControlIsFitted(); set { } }

        [XmlElement( "ExternalControlInterfaceCount" )]
        public int SerialisedExternalControlInterfaceCount { get => _systemLayoutMetrics.ExternalControlInterfaceCount(); set { } }

        [XmlElement( "VoyageDataRecorderInterfaceIsFitted" )]
        public bool SerialisedVoyageDataRecorderInterfaceIsFitted { get => _systemLayoutMetrics.VoyageDataRecorderInterfaceIsFitted(); set { } }

        [XmlElement( "OverwatchSystemIsFitted" )]
        public bool SerialisedOverwatchSystemIsFitted { get => _systemLayoutMetrics.OverwatchSystemIsFitted(); set { } }

        [XmlElement( "GearboxInterfaceCount" )]
        public int SerialisedGearboxInterfaceCount { get => _systemLayoutMetrics.GearboxInterfaceCount(); set { } }

        [XmlElement( "ShaftEngagementControlIsFittedOnAnyPropulsionLine" )]
        public bool SerialisedShaftEngagementControlIsFittedOnAnyPropulsionLine { get => _systemLayoutMetrics.ShaftEngagementControlIsFittedOnAnyPropulsionLine(); set { } }

        [XmlElement( "PropulsionLineCount" )]
        public int SerialisedPropulsionLineCount { get => _systemLayoutMetrics.PropulsionLineCount(); set { } }

        [XmlElement( "SharedBackupGearboxButtonsIsSelected" )]
        public bool SerialisedSharedBackupGearboxButtonsIsSelected { get => _systemLayoutMetrics.SharedBackupGearboxButtonsIsSelected(); set { } }

        [XmlElement( "StealthModeIsAllowed" )]
        public bool SerialisedStealthModeIsAllowed { get => _systemLayoutMetrics.StealthModeIsAllowed(); set { } }

        [XmlElement( "EmergencyDisengageIsAllowed" )]
        public bool SerialisedEmergencyDisengageIsAllowed { get => _systemLayoutMetrics.EmergencyDisengageIsAllowed(); set { } }

        [XmlElement( "LocalControlIsRemoved" )]
        public bool SerialisedLocalControlIsRemoved { get => _systemLayoutMetrics.LocalControlIsRemoved(); set { } }

        [XmlElement( "ElectricalSystemIsFitted" )]
        public bool SerialisedElectricalSystemIsFitted { get => _systemLayoutMetrics.ElectricalSystemIsFitted(); set { } }

        [XmlElement( "EngineCalibrationIsRequired" )]
        public bool SerialisedEngineCalibrationIsRequired { get => _systemLayoutMetrics.EngineCalibrationIsRequired(); set { } }

        [XmlElement( "IsElectricOnly" )]
        public bool SerialisedIsElectricOnly { get => _systemLayoutMetrics.IsElectricOnly(); set { } }

        [XmlElement( "IsParallelHybrid" )]
        public bool SerialisedIsParallelHybrid { get => _systemLayoutMetrics.IsParallelHybrid(); set { } }

        [XmlElement( "IsExternalHybrid" )]
        public bool SerialisedIsExternalHybrid { get => _systemLayoutMetrics.IsExternalHybrid(); set { } }

        [XmlElement( "IsSeriesHybrid" )]
        public bool SerialisedIsSeriesHybrid { get => _systemLayoutMetrics.IsSeriesHybrid(); set { } }

        [XmlElement( "IsAutomaticHybrid" )]
        public bool SerialisedIsAutomaticHybrid { get => _systemLayoutMetrics.IsAutomaticHybrid(); set { } }

        [XmlElement( "HybridGenerationModeIsFitted" )]
        public bool SerialisedHybridGenerationModeIsFitted { get => _systemLayoutMetrics.HybridGenerationModeIsFitted(); set { } }

        [XmlElement( "HybridBoostModeIsFitted" )]
        public bool SerialisedHybridBoostModeIsFitted { get => _systemLayoutMetrics.HybridBoostModeIsFitted(); set { } }

        [XmlElement( "HybridAllowTransitionsAtSpeed" )]
        public bool SerialisedHybridAllowTransitionsAtSpeed { get => _systemLayoutMetrics.HybridAllowTransitionsAtSpeed(); set { } }

        [XmlElement( "HybridAutomaticEngineStartStopIsFitted" )]
        public bool SerialisedHybridAutomaticEngineStartStopIsFitted { get => _systemLayoutMetrics.HybridAutomaticEngineStartStopIsFitted(); set { } }

        [XmlElement( "ZeroThrustElectricStopIsFitted" )]
        public bool SerialisedZeroThrustElectricStopIsFitted { get => _systemLayoutMetrics.ZeroThrustElectricStopIsFitted(); set { } }

        [XmlElement( "DirectPropulsionControlIsFitted" )]
        public bool SerialisedDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.DirectPropulsionControlIsFitted(); set { } }

        [XmlElement( "GensetWarmUpIsFitted" )]
        public bool SerialisedGensetWarmUpIsFitted { get => _systemLayoutMetrics.GensetWarmUpIsFitted(); set { } }

        [XmlElement( "HasThreeAxisControl" )]
        public bool SerialisedHasThreeAxisControl { get => _systemLayoutMetrics.HasThreeAxisControl(); set { } }

        [XmlElement( "SMJUIsFitted" )]
        public bool SerialisedSMJUIsFitted { get => _systemLayoutMetrics.SMJUIsFitted(); set { } }

        [XmlElement( "XCPElectricalSystemInterfaceCount" )]
        public int SerialisedXCPElectricalSystemInterfaceCount { get => _systemLayoutMetrics.XCPElectricalSystemInterfaceCount(); set { } }

        [XmlElement( "DanfossEditronElectricalSystemInterfaceCount" )]
        public int SerialisedDanfossEditronElectricalSystemInterfaceCount { get => _systemLayoutMetrics.DanfossEditronElectricalSystemInterfaceCount(); set { } }

        [XmlElement( "EnergyStorageSystemInterfaceCount" )]
        public int SerialisedEnergyStorageSystemInterfaceCount { get => _systemLayoutMetrics.EnergyStorageSystemInterfaceCount(); set { } }

        [XmlElement( "ModbusEnergyStorageSystemInterfaceCount" )]
        public int SerialisedModbusEnergyStorageSystemInterfaceCount { get => _systemLayoutMetrics.ModbusEnergyStorageSystemInterfaceCount(); set { } }

        [XmlElement( "SystemHasEHDUInterface" )]
        public bool SerialisedSystemHasEHDUInterface { get => _systemLayoutMetrics.SystemHasEHDUInterface(); set { } }

        [XmlElement( "ShoreChargingInterfaceCount" )]
        public int SerialisedShoreChargingInterfaceCount { get => _systemLayoutMetrics.ShoreChargingInterfaceCount(); set { } }

        [XmlElement( "ImpellerRatingRequired" )]
        public bool SerialisedImpellerRatingRequired { get => _systemLayoutMetrics.ImpellerRatingRequired(); set { } }

        [XmlElement( "UsesCombinedControl" )]
        public bool SerialisedUsesCombinedControl { get => _systemLayoutMetrics.UsesCombinedControl(); set { } }

        [XmlElement( "AnyAssociatedHMIIsFitted" )]
        public bool SerialisedAnyAssociatedHMIIsFitted { get => _systemLayoutMetrics.AnyAssociatedHMIIsFitted(); set { } }

        [XmlElement( "UseBatteryChargeLevelLimits" )]
        public bool SerialisedUseBatteryChargeLevelLimits { get => _systemLayoutMetrics.UseBatteryChargeLevelLimits(); set { } }

        [XmlElement( "AnyPropulsionLineHasAutomaticShaftEngagement" )]
        public bool SerialisedAnyPropulsionLineHasAutomaticShaftEngagement { get => _systemLayoutMetrics.AnyPropulsionLineHasAutomaticShaftEngagement(); set { } }

        [XmlElement( "SystemHasFireFightingSystemFitted" )]
        public bool SerialisedSystemHasFireFightingSystemFitted { get => _systemLayoutMetrics.SystemHasFireFightingSystemFitted(); set { } }

        [XmlElement( "BowThrusterIsFitted" )]
        public bool SerialisedBowThrusterIsFitted { get => _systemLayoutMetrics.BowThrusterIsFitted(); set { } }

        [XmlElement( "BowThrusterInterfacesCount" )]
        public int SerialisedBowThrusterInterfacesCount { get => _systemLayoutMetrics.BowThrusterInterfacesCount(); set { } }

        [XmlElement( "NavigationControlSetCount" )]
        public int SerialisedNavigationControlSetCount { get => _systemLayoutMetrics.NavigationControlSetCount(); set { } }

        [XmlElement( "SystemHasNavigationControl" )]
        public bool SerialisedSystemHasNavigationControl { get => _systemLayoutMetrics.SystemHasNavigationControl(); set { } }

        [XmlElement( "VectoredControlIsUsed" )]
        public bool SerialisedVectoredControlIsUsed { get => _systemLayoutMetrics.VectoredControlIsUsed(); set { } }

        [XmlElement( "StartInhibitOutputIsFittedIsAvailable" )]
        public bool SerialisedStartInhibitOutputIsFittedIsAvailable { get => _systemLayoutMetrics.StartInhibitOutputIsFittedIsAvailable(); set { } }


        [XmlElement( "POPropulsionLineSteeringNozzleIsFitted" )]
        public bool POPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineSteeringNozzleIsFitted" )]
        public bool PIPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineSteeringNozzleIsFitted" )]
        public bool CPPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineSteeringNozzleIsFitted" )]
        public bool CTPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineSteeringNozzleIsFitted" )]
        public bool CSPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineSteeringNozzleIsFitted" )]
        public bool SIPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineSteeringNozzleIsFitted" )]
        public bool SOPropulsionLineSteeringNozzleIsFitted { get => _systemLayoutMetrics.PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineReverseDuctIsFitted" )]
        public bool POPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineReverseDuctIsFitted" )]
        public bool PIPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineReverseDuctIsFitted" )]
        public bool CPPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineReverseDuctIsFitted" )]
        public bool CTPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineReverseDuctIsFitted" )]
        public bool CSPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineReverseDuctIsFitted" )]
        public bool SIPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineReverseDuctIsFitted" )]
        public bool SOPropulsionLineReverseDuctIsFitted { get => _systemLayoutMetrics.PropulsionLineReverseDuctIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineShaftSpeedIsFitted" )]
        public bool POPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineShaftSpeedIsFitted" )]
        public bool PIPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineShaftSpeedIsFitted" )]
        public bool CPPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineShaftSpeedIsFitted" )]
        public bool CTPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineShaftSpeedIsFitted" )]
        public bool CSPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineShaftSpeedIsFitted" )]
        public bool SIPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineShaftSpeedIsFitted" )]
        public bool SOPropulsionLineShaftSpeedIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool POPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool PIPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool CPPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool CTPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool CSPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool SIPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineHydraulicOilLevelIsFitted" )]
        public bool SOPropulsionLineHydraulicOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool POPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool PIPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool CPPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool CTPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool CSPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool SIPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineHydraulicOilTemperatureIsFitted" )]
        public bool SOPropulsionLineHydraulicOilTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool POPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool PIPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool CPPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool CTPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool CSPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool SIPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineHydraulicOilPressureIsFitted" )]
        public bool SOPropulsionLineHydraulicOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineBearingTemperatureIsFitted" )]
        public bool POPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineBearingTemperatureIsFitted" )]
        public bool PIPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineBearingTemperatureIsFitted" )]
        public bool CPPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineBearingTemperatureIsFitted" )]
        public bool CTPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineBearingTemperatureIsFitted" )]
        public bool CSPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineBearingTemperatureIsFitted" )]
        public bool SIPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineBearingTemperatureIsFitted" )]
        public bool SOPropulsionLineBearingTemperatureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineBearingOilLevelIsFitted" )]
        public bool POPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineBearingOilLevelIsFitted" )]
        public bool PIPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineBearingOilLevelIsFitted" )]
        public bool CPPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineBearingOilLevelIsFitted" )]
        public bool CTPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineBearingOilLevelIsFitted" )]
        public bool CSPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineBearingOilLevelIsFitted" )]
        public bool SIPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineBearingOilLevelIsFitted" )]
        public bool SOPropulsionLineBearingOilLevelIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineBearingOilPressureIsFitted" )]
        public bool POPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineBearingOilPressureIsFitted" )]
        public bool PIPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineBearingOilPressureIsFitted" )]
        public bool CPPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineBearingOilPressureIsFitted" )]
        public bool CTPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineBearingOilPressureIsFitted" )]
        public bool CSPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineBearingOilPressureIsFitted" )]
        public bool SIPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineBearingOilPressureIsFitted" )]
        public bool SOPropulsionLineBearingOilPressureIsFitted { get => _systemLayoutMetrics.PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineGearboxIsFitted" )]
        public bool POPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineGearboxIsFitted" )]
        public bool PIPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineGearboxIsFitted" )]
        public bool CPPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineGearboxIsFitted" )]
        public bool CTPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineGearboxIsFitted" )]
        public bool CSPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineGearboxIsFitted" )]
        public bool SIPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineGearboxIsFitted" )]
        public bool SOPropulsionLineGearboxIsFitted { get => _systemLayoutMetrics.PropulsionLineGearboxIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineShaftEngagementControlIsFitted" )]
        public bool POPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineShaftEngagementControlIsFitted" )]
        public bool PIPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineShaftEngagementControlIsFitted" )]
        public bool CPPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineShaftEngagementControlIsFitted" )]
        public bool CTPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineShaftEngagementControlIsFitted" )]
        public bool CSPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineShaftEngagementControlIsFitted" )]
        public bool SIPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineShaftEngagementControlIsFitted" )]
        public bool SOPropulsionLineShaftEngagementControlIsFitted { get => _systemLayoutMetrics.PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool POPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool PIPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool CPPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool CTPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool CSPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool SIPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineAuxiliaryClutchIsFitted" )]
        public bool SOPropulsionLineAuxiliaryClutchIsFitted { get => _systemLayoutMetrics.PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineEngineIsFitted" )]
        public bool POPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineEngineIsFitted" )]
        public bool PIPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineEngineIsFitted" )]
        public bool CPPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineEngineIsFitted" )]
        public bool CTPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineEngineIsFitted" )]
        public bool CSPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineEngineIsFitted" )]
        public bool SIPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineEngineIsFitted" )]
        public bool SOPropulsionLineEngineIsFitted { get => _systemLayoutMetrics.PropulsionLineEngineIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineElectricMachineIsFitted" )]
        public bool POPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineElectricMachineIsFitted" )]
        public bool PIPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineElectricMachineIsFitted" )]
        public bool CPPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineElectricMachineIsFitted" )]
        public bool CTPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineElectricMachineIsFitted" )]
        public bool CSPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineElectricMachineIsFitted" )]
        public bool SIPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineElectricMachineIsFitted" )]
        public bool SOPropulsionLineElectricMachineIsFitted { get => _systemLayoutMetrics.PropulsionLineElectricMachineIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool POPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool PIPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool CPPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool CTPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool CSPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool SIPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineDirectPropulsionControlIsFitted" )]
        public bool SOPropulsionLineDirectPropulsionControlIsFitted { get => _systemLayoutMetrics.PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineGearboxDriveRatioRequired" )]
        public bool POPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineGearboxDriveRatioRequired" )]
        public bool PIPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineGearboxDriveRatioRequired" )]
        public bool CPPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineGearboxDriveRatioRequired" )]
        public bool CTPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineGearboxDriveRatioRequired" )]
        public bool CSPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineGearboxDriveRatioRequired" )]
        public bool SIPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineGearboxDriveRatioRequired" )]
        public bool SOPropulsionLineGearboxDriveRatioRequired { get => _systemLayoutMetrics.PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "PODisplayHMIGearboxDriveRatioRequired" )]
        public bool PODisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIDisplayHMIGearboxDriveRatioRequired" )]
        public bool PIDisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPDisplayHMIGearboxDriveRatioRequired" )]
        public bool CPDisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTDisplayHMIGearboxDriveRatioRequired" )]
        public bool CTDisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSDisplayHMIGearboxDriveRatioRequired" )]
        public bool CSDisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIDisplayHMIGearboxDriveRatioRequired" )]
        public bool SIDisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SODisplayHMIGearboxDriveRatioRequired" )]
        public bool SODisplayHMIGearboxDriveRatioRequired { get => _systemLayoutMetrics.DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POShaftBrakeConfiguration" )]
        public string POShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIShaftBrakeConfiguration" )]
        public string PIShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPShaftBrakeConfiguration" )]
        public string CPShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTShaftBrakeConfiguration" )]
        public string CTShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSShaftBrakeConfiguration" )]
        public string CSShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIShaftBrakeConfiguration" )]
        public string SIShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOShaftBrakeConfiguration" )]
        public string SOShaftBrakeConfiguration { get => _systemLayoutMetrics.ShaftBrakeConfiguration( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineIOExpanderIsFitted" )]
        public bool POPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineIOExpanderIsFitted" )]
        public bool PIPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineIOExpanderIsFitted" )]
        public bool CPPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineIOExpanderIsFitted" )]
        public bool CTPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineIOExpanderIsFitted" )]
        public bool CSPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineIOExpanderIsFitted" )]
        public bool SIPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineIOExpanderIsFitted" )]
        public bool SOPropulsionLineIOExpanderIsFitted { get => _systemLayoutMetrics.PropulsionLineIOExpanderIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POFireFightingSystemIsFitted" )]
        public bool POFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIFireFightingSystemIsFitted" )]
        public bool PIFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPFireFightingSystemIsFitted" )]
        public bool CPFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTFireFightingSystemIsFitted" )]
        public bool CTFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSFireFightingSystemIsFitted" )]
        public bool CSFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIFireFightingSystemIsFitted" )]
        public bool SIFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOFireFightingSystemIsFitted" )]
        public bool SOFireFightingSystemIsFitted { get => _systemLayoutMetrics.FireFightingSystemIsFitted( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPropulsionLineHasFiFiControlSet" )]
        public bool POPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPropulsionLineHasFiFiControlSet" )]
        public bool PIPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPropulsionLineHasFiFiControlSet" )]
        public bool CPPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPropulsionLineHasFiFiControlSet" )]
        public bool CTPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPropulsionLineHasFiFiControlSet" )]
        public bool CSPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPropulsionLineHasFiFiControlSet" )]
        public bool SIPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPropulsionLineHasFiFiControlSet" )]
        public bool SOPropulsionLineHasFiFiControlSet { get => _systemLayoutMetrics.PropulsionLineHasFiFiControlSet( PropulsionLineLocation.StarboardOuter ); set { } }


        [XmlElement( "POPlineEngineCalibrationIsRequired" )]
        public bool POPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.PortOuter ); set { } }

        [XmlElement( "PIPlineEngineCalibrationIsRequired" )]
        public bool PIPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.PortInner ); set { } }

        [XmlElement( "CPPlineEngineCalibrationIsRequired" )]
        public bool CPPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.CentrePort ); set { } }

        [XmlElement( "CTPlineEngineCalibrationIsRequired" )]
        public bool CTPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.Centre ); set { } }

        [XmlElement( "CSPlineEngineCalibrationIsRequired" )]
        public bool CSPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.CentreStarboard ); set { } }

        [XmlElement( "SIPlineEngineCalibrationIsRequired" )]
        public bool SIPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.StarboardInner ); set { } }

        [XmlElement( "SOPlineEngineCalibrationIsRequired" )]
        public bool SOPlineEngineCalibrationIsRequired { get => _systemLayoutMetrics.PlineEngineCalibrationIsRequired( PropulsionLineLocation.StarboardOuter ); set { } }
    }

    public class SystemLayoutMetrics : BaseMetricProvider
    {
        // Suitable public methods in this class are exposed (via GetMetric()) to the parameters 'IsEnabled' infrastructure.
        // This is extensible - simply add a new public method, with the desired name and it will just work™
        // should you require extra context parameters, add them to the GetLookup call and update the ObjectDictionary
        // passed in by the user to match.

        private readonly SystemLayout _systemLayout;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemLayoutMetrics( SystemLayout systemLayout )
        {
            _systemLayout = systemLayout;

            base.InitialiseLookup( new List<Type>
                                   {
                                       // LayoutLocation is presented as string
                                       typeof( string ),
                                       typeof( PropulsionLineLocation ),
                                       typeof( ElectricalSystemScope ),
                                       typeof( int ),
                                   } );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////
        public override string Name => "AVX";

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public bool StealthModeIsEnabled()
        {
            return _systemLayout.Parameters.HMIParameters.IlluminationOffIsAllowed.IsTrue &&
                   _systemLayout.Parameters.HMIParameters.SoundersAreDisabled.IsTrue;
        }

        public int AreaCount()
        {
            return _systemLayout.Areas.Count;
        }

        public int ControlStationCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .Count();
        }

        public int OperatingPositionCount()
        {
            return this.OperatingPositions.Count();
        }

        public int StandardControlSetCount()
        {
            return this.StandardControlSets.Count();
        }

        // NOTE that this counts *ALL* Standard + 3-Axis Control Sets - INCLUDING External ones (XCP-based)
        public int ControlSetCount()
        {
            return ( this.StandardControlSetCount() + this.ThreeAxisControlSets.Count() );
        }

        public int BackupControlSetCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .SelectMany( controlStation => controlStation.BackupControlSets )
                                      .Count();
        }

        public uint MixedBusControlStationCount()
        {
            uint mixedBusControlStationCount = 0;

            foreach ( var controlStation in _systemLayout.Areas.SelectMany( area => area.ControlStations ) )
            {
                var controlStationBuses = new Collection<Bus>();

                foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                {
                    var designedSDUs = operatingPosition.OperatorHMIs.Select( ( hmi ) => hmi.ProviderReference.Item as SDU );
                    foreach ( var designedSDU in designedSDUs )
                    {
                        if ( designedSDU?.BusReference != null )
                        {
                            controlStationBuses.Add( designedSDU.BusReference.Item );
                        }
                    }

                    foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
                    {
                        if ( standardControlSet.Helm.ProviderReference?.Item?.BusReference != null )
                        {
                            controlStationBuses.Add( standardControlSet.Helm.ProviderReference.Item.BusReference.Item );
                        }

                        foreach ( TargetedInput combinedInput in standardControlSet.CombinedInputs )
                        {
                            if ( combinedInput.ProviderReference?.Item?.BusReference != null )
                            {
                                controlStationBuses.Add( combinedInput.ProviderReference.Item.BusReference.Item );
                            }
                        }

                        foreach ( TargetedInput throttleInput in standardControlSet.ThrottleInputs )
                        {
                            if ( throttleInput.ProviderReference?.Item?.BusReference != null )
                            {
                                controlStationBuses.Add( throttleInput.ProviderReference.Item.BusReference.Item );
                            }
                        }

                        foreach ( TargetedInput reverseInput in standardControlSet.ReverseInputs )
                        {
                            if ( reverseInput.ProviderReference?.Item?.BusReference != null )
                            {
                                controlStationBuses.Add( reverseInput.ProviderReference.Item.BusReference.Item );
                            }
                        }
                    }

                    foreach ( ThreeAxisControlSet threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
                    {
                        if ( threeAxisControlSet.ProviderReference?.Item?.BusReference != null )
                        {
                            controlStationBuses.Add( threeAxisControlSet.ProviderReference.Item.BusReference.Item );
                        }
                    }
                }

                if ( controlStationBuses.GroupBy( bus => bus.ReferenceKey ).Count() > 1 )
                {
                    mixedBusControlStationCount += 1;
                }
            }

            return mixedBusControlStationCount;
        }

        public int UnnamedControlStationCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .Where( controlStation => ( controlStation.Name.Value == ControlStationName.Unknown ) )
                                      .Count();
        }

        public int DuplicateControlStationNameCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .GroupBy( controlStation => controlStation.Name.Value )
                                      .Where( group => group.Count() > 1 )
                                      .Count();
        }

        public int EmptyControlStationCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .Where( controlStation => !controlStation.OperatingPositions.Any() )
                                      .Count();
        }

        public int MaxOperatingPositionsInControlStationCount()
        {
            return _systemLayout.Areas.SelectMany( area => area.ControlStations )
                                      .Select( controlStation => controlStation.OperatingPositions.Count() )
                                      .DefaultIfEmpty()
                                      .Max();
        }

        public int MaxControlSetsInOperatingPositionCount()
        {
            return this.OperatingPositions.Select( operatingPosition => operatingPosition.StandardControlSets.Count() +
                                                                        operatingPosition.ThreeAxisControlSets.Count() )
                                          .DefaultIfEmpty()
                                          .Max();
        }

        public int MaxThreeAxisControlSetsInOperatingPositionCount()
        {
            return this.OperatingPositions.Select( operatingPosition => operatingPosition.ThreeAxisControlSets.Count() )
                                          .DefaultIfEmpty()
                                          .Max();
        }

        public int HelmWheelCount()
        {
            return this.StandardControlSets.Count( standardControlSet => ( standardControlSet.Helm.Type.Value == HelmType.Wheel ) );
        }

        public int HelmJoystickCount()
        {
            return this.StandardControlSets.Count( standardControlSet => ( standardControlSet.Helm.Type.Value == HelmType.Joystick ) );
        }

        public int HelmTillerCount()
        {
            return this.StandardControlSets.Count( standardControlSet => ( standardControlSet.Helm.Type.Value == HelmType.Tiller ) );
        }

        public int HelmSteeringJoystickCount()
        {
            return this.StandardControlSets.Count( standardControlSet => ( standardControlSet.Helm.Type.Value == HelmType.SteeringJoystick ) );
        }

        public bool MixedLeverIsFitted()
        {
            return this.StandardControlSets.Any( c => c.LeverType == LeverType.Mixed );
        }

        public bool CombinedLeverIsFitted()
        {
            return this.StandardControlSets.Any( c => c.LeverType == LeverType.Combined );
        }

        public bool OperatingPositionSeparateLeverIsFitted( string layoutLocation )
        {
            return this.OperatingPositions.Where( o => o.LayoutLocation == layoutLocation )
                                          .SelectMany( o => o.StandardControlSets )
                                          .Any( c => c.LeverType == LeverType.Separate );
        }

        public int AdvancedControllerCount()
        {
            return _systemLayout.AdvancedControllers.Count;
        }

        public bool AdvancedControlsIsFitted()
        {
            return _systemLayout.AdvancedControllers.Any();
        }

        public int SupportInterfaceCount()
        {
            return this.ControlStations.SelectMany( cs => cs.SupportInterfaces ).Count();
        }

        public int ControlStationsWithMissingBackupControlCount()
        {
            var physicalControlStations = this.ControlStations.Where( cs => cs.HasPhysicalOperatingPosition );

            return this.UsesCombinedControl() ? 0 : physicalControlStations.Count( pcs => !pcs.BackupControlSets.Any() );
        }

        public bool HasPhysicalStandardControlSet()
        {
            return this.OperatingPositions.Any( op => op.HasPhysicalStandardControlSet );
        }

        public bool GPSIsFitted()
        {
            return _systemLayout.GPSInterfaces.Any();
        }

        public static string AutopilotInterfaceProviderLocation( SystemLayout systemLayout )
        {
            string layoutLocation = string.Empty;
            if ( systemLayout.AutopilotInterface != null )
            {
                var operatorHMI = systemLayout.Areas.SelectMany( a => a.ControlStations )
                                                    .SelectMany( cs => cs.OperatingPositions )
                                                    .SelectMany( op => op.OperatorHMIs )
                                                    .FirstOrDefault( operatorHMIs => operatorHMIs.ProviderReference.Key == systemLayout.AutopilotInterface.ProviderReference.Key );

                var operatingPosition = operatorHMI?.ParentOperatingPosition;
                var controlStation = operatingPosition?.ParentControlStation;
                var area = controlStation?.ParentArea;

                if ( ( area != null ) && ( controlStation != null ) && ( operatingPosition != null ) )
                {
                    layoutLocation = SystemLayout.GenerateLayoutLocation( area.Index,
                                                                          controlStation.Index,
                                                                          operatingPosition.Index );
                }
            }

            return layoutLocation;
        }

        public bool HasBeenSetByAutopilotInterface( string layoutLocation )
        {
            var setter = _systemLayout.SystemOptions.FindSetter( "Autopilot", ParameterInstance.None, SetterCategory.Autopilot );

            if ( setter == null )
            {
                return false;
            }

            return ( setter.SerialisedIntendedValue != "Custom_Custom" ) && ( layoutLocation == AutopilotInterfaceProviderLocation( _systemLayout ) );
        }

        public int AutopilotInterfaceCount()
        {
            return ( _systemLayout.AutopilotIsFitted.Value == true ) ? 1 : 0;
        }

        public bool ExternalControlIsFitted()
        {
            return _systemLayout.ExternalControlInterfaces.Any();
        }

        public int ExternalControlInterfaceCount()
        {
            return _systemLayout.ExternalControlInterfaces.Count;
        }

        public bool VoyageDataRecorderInterfaceIsFitted()
        {
            return _systemLayout.VoyageDataRecorderIsFitted.Value;
        }

        public bool OverwatchSystemIsFitted()
        {
            return _systemLayout.Loggers.Any( l => l.ProviderReference.Key.ToLowerInvariant().Contains( "dmiu" ) );
        }

        public int GearboxInterfaceCount()
        {
            return _systemLayout.PropulsionLines.Where( propulsionLine => ( propulsionLine.GearboxIsFitted.Value == true ) )
                                                .Count();
        }

        public bool ShaftEngagementControlIsFittedOnAnyPropulsionLine()
        {
            return _systemLayout.IsElectricOnly || _systemLayout.IsSeriesHybrid || _systemLayout.PropulsionLines.Any( p => p.GearboxIsFitted.Value );
        }

        public int PropulsionLineCount()
        {
            return _systemLayout.PropulsionLines.Count;
        }

        public bool SharedBackupGearboxButtonsIsSelected()
        {
            return _systemLayout.PropulsionLines.Any( propulsionLine => ( propulsionLine.GearboxInputsAreShared.Value == true ) );
        }

        public bool StealthModeIsAllowed()
        {
            return _systemLayout.StealthModeIsAllowed.Value;
        }

        public bool EmergencyDisengageIsAllowed()
        {
            return _systemLayout.EmergencyDisengageIsAllowed.Value;
        }

        public bool LocalControlIsRemoved()
        {
            return _systemLayout.PropulsionLines.Any( propulsionLine => ( propulsionLine.LocalControlIsFitted.Value == false ) );
        }

        public bool ElectricalSystemIsFitted()
        {
            return _systemLayout.ElectricalSystemInterfaces.Any();
        }

        public bool EngineCalibrationIsRequired()
        {
            return _systemLayout.PropulsionLines.Any( propulsionLine => propulsionLine.EngineIsFitted.Value ) &&
                   // Now that 3-Axis uses Vectored Control we need Engine Calibration for ANYTHING with an
                   // Engine and a 3-Axis Controller. This includes External (XCP-based) Controllers. Engine
                   // Calibration is also required for Parallel Hybrid and Direct Propulsion vessels.
                   ( this.VectoredControlIsUsed() || this.IsParallelHybrid() || this.DirectPropulsionControlIsFitted() );
        }

        public bool PlineEngineCalibrationIsRequired( PropulsionLineLocation propulsionLineLocation )
        {
            var propulsionLine = _systemLayout.PropulsionLines.FirstOrDefault( pl => pl.Location == propulsionLineLocation );

            if ( propulsionLine == null )
            {
                return false;
            }

            return propulsionLine.EngineIsFitted.Value &&
                   this.VectoredControlIsUsed() ||
                   this.IsParallelHybrid() ||
                   ( this.DirectPropulsionControlIsFitted() && propulsionLine.DynamicPositioningControlInterfaces.Any() );
        }

        public bool IsElectricOnly()
        {
            return _systemLayout.IsElectricOnly;
        }

        public bool IsParallelHybrid()
        {
            return _systemLayout.IsParallelHybrid;
        }

        public bool IsExternalHybrid()
        {
            return _systemLayout.IsExternalHybrid;
        }

        public bool IsSeriesHybrid()
        {
            return _systemLayout.IsSeriesHybrid;
        }

        public bool IsAutomaticHybrid()
        {
            return _systemLayout.HybridAutomaticModeIsFitted.Value;
        }

        public bool HybridGenerationModeIsFitted()
        {
            return _systemLayout.HybridGenerationModeIsFitted.Value;
        }

        public bool HybridBoostModeIsFitted()
        {
            return _systemLayout.HybridBoostModeIsFitted.Value;
        }

        public bool HybridAllowTransitionsAtSpeed()
        {
            return _systemLayout.HybridAllowTransitionsAtSpeed.Value;
        }

        public bool HybridAutomaticEngineStartStopIsFitted()
        {
            return _systemLayout.HybridAutomaticEngineStartStopIsFitted.Value;
        }

        public bool ZeroThrustElectricStopIsFitted()
        {
            return _systemLayout.ZeroThrustElectricStopIsFitted.Value;
        }

        public bool DirectPropulsionControlIsFitted()
        {
            return _systemLayout.DirectPropulsionControlIsFitted;
        }

        public bool GensetWarmUpIsFitted()
        {
            return _systemLayout.GensetWarmUpIsFitted.Value;
        }

        public bool HasThreeAxisControl()
        {
            // NOTE that this counts *ALL* 3-Axis Control Sets - INCLUDING External ones (XCP-based)
            return this.ThreeAxisControlSets.Any();
        }

        public bool SMJUIsFitted()
        {
            return this.ThreeAxisControlSets.Any( threeAxisControlSet => threeAxisControlSet.Type.Value == ThreeAxisControlSetType.TwoAxisManoeuvringJoystick );
        }

        public int XCPElectricalSystemInterfaceCount()
        {
            return _systemLayout.ElectricalSystemInterfaces.Where( esi => ( esi.InterfaceType.Value == ElectricalSystemInterfaceType.XCP ||
                                                                            esi.InterfaceType.Value == ElectricalSystemInterfaceType.XCPFlagBased ) )
                                                           .Count();
        }

        public int DanfossEditronElectricalSystemInterfaceCount()
        {
            return _systemLayout.ElectricalSystemInterfaces.Where( esi => esi.InterfaceType.Value == ElectricalSystemInterfaceType.DanfossEditronControlSystem )
                                                           .Count();
        }

        public int EnergyStorageSystemInterfaceCount()
        {
            return _systemLayout.EnergyStorageSystemInterfaces.Count();
        }

        public int ModbusEnergyStorageSystemInterfaceCount()
        {
            return _systemLayout.EnergyStorageSystemInterfaces.Where( ess => ess.InterfaceType.Value == EnergyStorageSystemInterfaceType.Corvus )
                                                           .Count();
        }

        public bool SystemHasEHDUInterface() => _systemLayout.EHDUInterfaces.Any();

        public bool EHDUInterfaceIsFitted( int electricalSystemInterfaceIndex,
                                           ElectricalSystemScope electricalSystemScope,
                                           PropulsionLineLocation propulsionLineLocation )
        {
            bool ehduInterfaceFitted = false;

            if ( electricalSystemInterfaceIndex != -1 )
            {
                // If an electrical system interface has been passed, then an EHDU interface needs to be provided by that interface.
                var matchingInterface = _systemLayout.ElectricalSystemInterfaces.FirstOrDefault( esi => esi.Index == electricalSystemInterfaceIndex );

                if ( matchingInterface != null )
                {
                    ehduInterfaceFitted = _systemLayout.EHDUInterfaces.Any(
                        ehduInterface => ehduInterface.ProviderReference.Key == matchingInterface.ProviderReference.Key );
                }
            }
            else if ( electricalSystemScope != ElectricalSystemScope.Unknown )
            {
                // If a scope has been passed, then we look for an EHDU interface on any electrical system interface within that scope.
                var scopeInterfaces = _systemLayout.ElectricalSystemInterfaces.Where( esi => esi.Scope.Value == electricalSystemScope );

                ehduInterfaceFitted = _systemLayout.EHDUInterfaces.Any(
                    ehduInterface => scopeInterfaces.Any(
                        scopeInterface => ehduInterface.ProviderReference.Key == scopeInterface.ProviderReference.Key ) );
            }
            else if ( propulsionLineLocation != PropulsionLineLocation.Unknown )
            {
                // If a propulsion line has been passed then we look for an EHDU on any of the electric machine interfaces.
                var pline = _systemLayout.PropulsionLines.FirstOrDefault( pline => pline.Location == propulsionLineLocation );
                if ( pline != null )
                {
                    ehduInterfaceFitted = _systemLayout.EHDUInterfaces.Any(
                        ehduInterface => pline.ElectricMachineInterfaces.Any(
                            emInterface => ehduInterface.ProviderReference.Key == emInterface.ProviderReference.Key ) );
                }
            }
            else
            {
                // If none have been passed then we look for an EHDU anywhere
               return this.SystemHasEHDUInterface();
            }

            return ehduInterfaceFitted;
        }


        public bool RedundantElectricalSystemInterfaceIsFitted( ElectricalSystemScope electricalSystemScope )
        {
            return ( _systemLayout.ElectricalSystemInterfaces.Count( esi => esi.Scope.Value == electricalSystemScope ) > 1 );
        }

        public int ShoreChargingInterfaceCount()
        {
            return _systemLayout.ShoreChargingInterfaces.Count();
        }

        public bool ImpellerRatingRequired()
        {
            // We require an Impeller Rating to be able to determine the Power (or Thrust) at a given Jet Shaft RPM.
            // Parallel Hybrid: Used for various Powertrain calculations.
            // Series Hybrid: Used to determine the Required Propulsion Power for a given RPM Output
            // JETanchor: Used to determine the correct RPM for the required thrust.
            // Note in some cases for JETanchor this value may have been deliberately set lower than the actual impeller rating,
            // to overcome limitations in the Gain type. This will not be possible if done in combination with one of the other use cases.
            // Otherwise: Unnecessary
            return _systemLayout.IsParallelHybrid ||
                   _systemLayout.IsSeriesHybrid ||
                   _systemLayout.AdvancedControllers.Any();
        }

        public bool UsesCombinedControl()
        {
            return _systemLayout.RemoteDemandControllers.Any( rdc => rdc.ProviderReference.Item is CCU );
        }

        public bool PropulsionLineSteeringNozzleIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.SteeringNozzleIsFitted.Value );
        }

        public bool PropulsionLineReverseDuctIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.ReverseDuctIsFitted.Value );
        }

        public bool PropulsionLineShaftSpeedIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.ShaftSpeedInputIsFitted.Value );
        }

        public bool PropulsionLineHydraulicOilLevelIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            // Pure Boost Jets don't have JHPU's  (so no Hydraulic Oil Level or Temperature sensors),
            // but there is still a JetInterface (for the ShaftSpeed sensor) so we need to check the JetRole here
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetRole.Value != JetRole.Boost );
        }

        public bool PropulsionLineHydraulicOilTemperatureIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            // Pure Boost Jets don't have JHPU's  (so no Hydraulic Oil Level or Temperature sensors),
            // but there is still a JetInterface (for the ShaftSpeed sensor) so we need to check the JetRole here
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetRole.Value != JetRole.Boost );
        }

        public bool PropulsionLineHydraulicOilPressureIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.HydraulicOilPumpInterface.HydraulicOilPressureInputIsFitted.Value );
        }

        public bool PropulsionLineBearingTemperatureIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.BearingTemperatureInputIsFitted.Value );
        }

        public bool PropulsionLineBearingOilLevelIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.BearingOilLevelInputIsFitted.Value );
        }

        public bool PropulsionLineBearingOilPressureIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.JetInterface.BearingOilPumpInterface.BearingOilPressureInputIsFitted.Value );
        }

        public bool PropulsionLineGearboxIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.GearboxIsFitted.Value );
        }

        public bool PropulsionLineShaftEngagementControlIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return this.PropulsionLineGearboxIsFitted( propulsionLineLocation ) ||
                   this.PropulsionLineElectricMachineIsFitted( propulsionLineLocation );
        }

        public bool PropulsionLineAuxiliaryClutchIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            // PENDING: This will likely need to take into account when non-Electric Machine Coupling Auxiliary Clutches are supported,
            // however the existing Parameters that depend on this metric may not actually be relevant in these cases, so this may
            // require a bit of a re-think.
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.ElectricMachineCoupling.Value == ElectricMachineCoupling.AuxiliaryClutch );
        }

        public bool PropulsionLineEngineIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.EngineIsFitted.Value );
        }

        public bool PropulsionLineElectricMachineIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.ElectricMachineCoupling.Value != ElectricMachineCoupling.NotFitted );
        }

        public bool PropulsionLineDirectPropulsionControlIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.DirectPropulsionControlIsFitted );
        }

        public bool PropulsionLineGearboxFeedbackIsWired( string layoutLocation )
        {
            if ( _systemLayout.SystemOptions.TargetPackageInfo.UsesReconfigurableIOForGearboxInputFunctions )
            {
                // Any Reconfigurable Input can be assigned to a Gearbox Function, "Feedback Is Wired" if any of them are.
                var reconfigurableInputs = new List<(PGNumber, Protocols.BaseProtocol.FieldMetadata)>
                {
                    // Normal PCU:
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.DriveFeedbackInputFunctionMetadata ),
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.NeutralFeedbackInputFunctionMetadata ),
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.BackflushFeedbackInputFunctionMetadata ),
                    // Normal CCU:
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.Feedback1InputFunctionMetadata ),
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.Feedback2InputFunctionMetadata ),
                    // Abnormal but supported:
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.ShiftInhibit1InputFunctionMetadata ),
                    ( PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.ShiftInhibit2InputFunctionMetadata ),
                    // Extended Digital IO:
                    (PGNumber.PGNExtendedInputOutput, Protocols.AVX3Protocol.ExtendedInputOutput.DigitalInputFunctionMetadata ),
                };
                var gearboxFunctions = new List<InputFunction>
                {
                    InputFunction.DriveGearboxFeedback,
                    InputFunction.NeutralGearboxFeedback,
                    InputFunction.BackflushGearboxFeedback
                };

                // Ignore parameters where the IntendedValue is not parse-able
                return reconfigurableInputs.Any( (Func<(PGNumber, Protocols.BaseProtocol.FieldMetadata), bool>)(( input ) =>
                {
                    var parameter = _systemLayout.SystemOptions.FindParameter( input.Item1, input.Item2.FieldNo, layoutLocation );
                    if ( parameter != null )
                    {
                        if ( parameter is ArrayParameter arrayParameter )
                        {
                            return gearboxFunctions.Any( function => arrayParameter.SerialisedIntendedValue.Contains( function.ToString(), StringComparison.OrdinalIgnoreCase ) );
                        }
                        else
                        {
                            return Enum.TryParse( (string)parameter.SerialisedIntendedValue, out InputFunction function ) && gearboxFunctions.Contains( function );
                        }
                    }
                    else
                    {
                        return false;
                    }
                }) );
            }
            else
            {
                // Legacy Package support
                var driveFeedbackFitted = _systemLayout.SystemOptions.FindParameter( Protocols.AVX3Protocol.PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.DriveFeedbackIsFittedMetadata.FieldNo, layoutLocation ) as BoolParameter;
                var backflushFeedbackFitted = _systemLayout.SystemOptions.FindParameter( Protocols.AVX3Protocol.PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.BackflushFeedbackIsFittedMetadata.FieldNo, layoutLocation ) as BoolParameter;
                var neutralFeedbackFitted = _systemLayout.SystemOptions.FindParameter( Protocols.AVX3Protocol.PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.NeutralFeedbackIsFittedMetadata.FieldNo, layoutLocation ) as BoolParameter;
                var feedback1 = _systemLayout.SystemOptions.FindParameter( Protocols.AVX3Protocol.PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.Feedback1Metadata.FieldNo, layoutLocation ) as EnumParameter;
                var feedback2 = _systemLayout.SystemOptions.FindParameter( Protocols.AVX3Protocol.PGNumber.PGNGearboxInterface, Protocols.AVX3Protocol.GearboxInterface.Feedback2Metadata.FieldNo, layoutLocation ) as EnumParameter;

                return ( ( driveFeedbackFitted?.Value ?? false ) ||
                         ( backflushFeedbackFitted?.Value ?? false ) ||
                         ( neutralFeedbackFitted?.Value ?? false ) ||
                         ( ( feedback1 != null ) && ( feedback1.SerialisedIntendedValue.RemoveWhitespace() != "NotFitted" ) ) ||
                         ( ( feedback2 != null ) && ( feedback2.SerialisedIntendedValue.RemoveWhitespace() != "NotFitted" ) ) );
            }
        }

        public bool PropulsionLineGearboxDriveRatioRequired( PropulsionLineLocation propulsionLineLocation )
        {
            // Propulsion control for Parallel hybrids and External hybrids assumes that gearbox ratios are set.
            // Electric and Series hybrid vessels with a gearbox require ratios in order to command a jet shaft
            // RPM value.
            return this.IsParallelHybrid() ||
                   this.IsExternalHybrid() ||
                   ( this.PropulsionLineGearboxIsFitted( propulsionLineLocation ) &&
                     ( this.IsElectricOnly() || this.IsSeriesHybrid() ) );
        }

        public bool DisplayHMIGearboxDriveRatioRequired( PropulsionLineLocation propulsionLineLocation )
        {
            var rpmDisplayIsFitted = _systemLayout.SystemOptions.GetParameter( "Display HMI", "RPM Display Is Enabled", null ) as BoolParameterValue;
            if ( rpmDisplayIsFitted == null )
            {
                return false;
            }
            else
            {
                return rpmDisplayIsFitted.Value && this.PropulsionLineGearboxIsFitted( propulsionLineLocation );
            }
        }

        public bool PropulsionLineGearboxBackflushRatioRequired( PropulsionLineLocation propulsionLineLocation, string layoutLocation )
        {
            var backflushIsFitted = _systemLayout.SystemOptions.GetProperty( "Backflush Is Fitted", layoutLocation ) as BoolProperty;
            if ( backflushIsFitted == null )
            {
                return false;
            }
            else
            {
                return backflushIsFitted.Value && this.PropulsionLineGearboxDriveRatioRequired( propulsionLineLocation );
            }
        }

        public bool DisplayHMIGearboxBackflushRatioRequired( PropulsionLineLocation propulsionLineLocation, string layoutLocation )
        {
            var backflushIsFitted = _systemLayout.SystemOptions.GetProperty( "Backflush Is Fitted", layoutLocation ) as BoolProperty;
            if ( backflushIsFitted == null )
            {
                return false;
            }
            else
            {
                return backflushIsFitted.Value && this.DisplayHMIGearboxDriveRatioRequired( propulsionLineLocation );
            }
        }

        public bool AnyAssociatedHMIIsFitted()
        {
            return this.OperatingPositions.Any( op => op.AssociatedOperatorHMIIsFitted.Value );
        }

        public bool UseBatteryChargeLevelLimits()
        {
            // Returns true if we should use the limits defined in the Battery Charge Level PG when calculating SoC.
            // Currently this is only the case for Parallel vessels and External Hybrids.
            // Otherwise AVX will fall back to the limits defined in the Electrical Control System PG.
            return ( this.IsParallelHybrid() ||
                     this.IsExternalHybrid() ) &&
                   this.EnergyStorageSystemInterfaceCount() > 0;
        }

        public string ShaftBrakeConfiguration( PropulsionLineLocation propulsionLineLocation )
        {

            return _systemLayout.PropulsionLines?.FirstOrDefault( p => p.Location == propulsionLineLocation )
                         ?.ShaftBrakeConfiguration.SerialisedValue ?? string.Empty;
        }

        public bool AnyPropulsionLineHasAutomaticShaftEngagement()
        {
            return _systemLayout.PropulsionLines.Any( p => p.JetRole.Value.IsBoostRole() );
        }

        public bool PropulsionLineIOExpanderIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.IOExpanderIsFitted.Value );
        }

        public bool SystemHasFireFightingSystemFitted()
        {
            return _systemLayout.PropulsionLines.Any( p => p.FireFightingSystemIsFitted.Value );
        }

        public bool FireFightingSystemIsFitted( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.PropulsionLines.Where( p => p.Location == propulsionLineLocation )
                                                .Any( p => p.FireFightingSystemIsFitted.Value );
        }

        public bool PropulsionLineHasFiFiControlSet( PropulsionLineLocation propulsionLineLocation )
        {
            return _systemLayout.Areas.SelectMany( a => a.ControlStations )
                                      .SelectMany( c => c.FireFightingControlSets )
                                      .Any( ffcs => ffcs.PropulsionLine == propulsionLineLocation );
        }

        public bool BowThrusterShaftSpeedIsFitted( string layoutLocation )
        {
            return _systemLayout.BowThrusterInterfaces.Where( bt => SystemLayout.GenerateLayoutLocationBowThrusterInterface( bt.Location, bt.Index ) == layoutLocation )
                                                      .Any( bt => bt.ShaftSpeedInputIsFitted.Value );
        }

        public bool BowThrusterDeployOutputIsFitted( string layoutLocation )
        {
            return _systemLayout.BowThrusterInterfaces.Where( bt => SystemLayout.GenerateLayoutLocationBowThrusterInterface( bt.Location, bt.Index ) == layoutLocation )
                                                      .Any( bt => bt.DeployOutputIsFitted.Value );
        }

        public bool BowThrusterHydraulicOilPressureIsFitted( string layoutLocation )
        {
            return _systemLayout.BowThrusterInterfaces.Where( bt => SystemLayout.GenerateLayoutLocationBowThrusterInterface( bt.Location, bt.Index ) == layoutLocation )
                                                      .Any( bt => bt.HydraulicOilPumpInterface.HydraulicOilPressureInputIsFitted.Value );
        }

        public bool BowThrusterHydraulicOilLevelIsFitted( string layoutLocation )
        {
            return _systemLayout.BowThrusterInterfaces.Where( bt => SystemLayout.GenerateLayoutLocationBowThrusterInterface( bt.Location, bt.Index ) == layoutLocation )
                                                      .Any( bt => bt.HydraulicOilPumpIsFitted.Value );

        }

        public bool BowThrusterHydraulicOilTemperatureIsFitted( string layoutLocation )
        {
            return _systemLayout.BowThrusterInterfaces.Where( bt => SystemLayout.GenerateLayoutLocationBowThrusterInterface( bt.Location, bt.Index ) == layoutLocation )
                                                      .Any( bt => bt.HydraulicOilPumpIsFitted.Value );
        }

        public bool BowThrusterIsFitted() => _systemLayout.BowThrusterInterfaces.Any();

        public int BowThrusterInterfacesCount() => _systemLayout.BowThrusterInterfaces.Count();

        public int NavigationControlSetCount() => this.NavigationControlSets.Count();

        public bool SystemHasNavigationControl() => this.NavigationControlSets.Any();

        public bool VectoredControlIsUsed()
        {
            bool threeAxisUsesVectoredControl = _systemLayout?.SystemOptions?.TargetPackageInfo?.ThreeAxisUsesVectoredControl ?? false;

            return ( threeAxisUsesVectoredControl && this.HasThreeAxisControl() ) ||
                   this.AdvancedControlsIsFitted();
        }

        // The StartInhibitOutputIsFitted parameter was removed from P20 onwards, but not for CCU based systems, so it
        // is available for packages less than 20, or systems with Combined Control.
        public bool StartInhibitOutputIsFittedIsAvailable()
        {
            decimal targetPackageVersion = _systemLayout?.SystemOptions?.TargetPackageVersion ?? 0m;

            return ( (int)targetPackageVersion < 20 ) ||
                     this.UsesCombinedControl();
        }

        public int TotalExternalOperatingPositionCount()
        {
            return this.OperatingPositions.Count( op => op.HasExternalControlSet );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Data
        ////////////////////////////////////////////////////////////////////////

        private IEnumerable<ControlStation> ControlStations =>_systemLayout.Areas.SelectMany( area => area.ControlStations );

        private IEnumerable<OperatingPosition> OperatingPositions => _systemLayout.Areas.SelectMany(area => area.ControlStations )
                                                                                        .SelectMany( controlStation => controlStation.OperatingPositions );

        private IEnumerable<StandardControlSet> StandardControlSets => this.OperatingPositions.SelectMany( operatingPosition => operatingPosition.StandardControlSets );

        // NOTE that this counts *ALL* 3-Axis Control Sets - INCLUDING External ones (XCP-based)
        private IEnumerable<ThreeAxisControlSet> ThreeAxisControlSets => this.OperatingPositions.SelectMany( operatingPosition => operatingPosition.ThreeAxisControlSets );

        private IEnumerable<NavigationControlSet> NavigationControlSets => this.OperatingPositions.SelectMany( operatingPosition => operatingPosition.NavigationControlSets );
    }
}
