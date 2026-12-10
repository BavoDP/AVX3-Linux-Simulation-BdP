/// Protocol level DanfossECSTypes formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/DanfossECSTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.DanfossECSTypes
{
    // Type Helpers
    public static class TypeHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool IsValid( object value )
        {
            bool isValid = true;

            if ( value is HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID myV1ConverterStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV1ConverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1ModuleState myV1ModuleState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV1ModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.InverterFault1FlagID myInverterFault1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myInverterFault1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.InverterFault2FlagID myInverterFault2FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myInverterFault2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID myV1InverterWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV1InverterWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myEnergyStorageSystemFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myEnergyStorageSystemWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID myDCLinkStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myDCLinkStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID myDCLinkWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myDCLinkWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModeStatusFlagID myModeStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myModeStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselStatus1FlagID myVesselStatus1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myVesselStatus1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID myV1ConverterFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV1ConverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionMode myPropulsionMode )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPropulsionMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myAllowedPropulsionModesFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID myVesselRequirementsFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myVesselRequirementsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionStateFlagID myPropulsionStateFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPropulsionStateFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryConnectionMode myBatteryConnectionMode )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myBatteryConnectionMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID myPowerplantNotificationFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPowerplantNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ManualEnableFlagID myManualEnableFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myManualEnableFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ManualDisableFlagID myManualDisableFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myManualDisableFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FuseStatusFlagID myFuseStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myFuseStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FuseWarningsFlagID myFuseWarningsFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myFuseWarningsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.AlarmStatusFlagID myAlarmStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myAlarmStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID myIOWarningWord1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myIOWarningWord1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID myIOWarningWord2FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myIOWarningWord2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myConnectionLostWarningWordFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSStatusFlagID myECSStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myECSStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID myECSWarningWord1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myECSWarningWord1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID myECSWarningWord2FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myECSWarningWord2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSFaultFlagID myECSFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myECSFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselWarningsFlagID myVesselWarningsFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myVesselWarningsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID myACIsolatorStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myACIsolatorStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RemoteControlStatus myRemoteControlStatus )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myRemoteControlStatus );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID myRCSControlStationStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myRCSControlStationStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myStartInterlockedNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myRCSControlStationNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.SeriesMode mySeriesMode )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( mySeriesMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID myModuleManualStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myModuleManualStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetModuleState myGensetModuleState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myGensetModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPropulsionInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID myGensetInverterStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myGensetInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID myHouseInverterStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myHouseInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID myV2InverterStatus1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2InverterStatus1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2ElectricMachineInverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2HouseLoadInverterFault1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2HouseLoadInverterFault2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID myV2InverterWarning1FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2InverterWarning1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID myV2InverterWarning2FlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2InverterWarning2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineStatusFlagID myEngineStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myEngineStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineFaultFlagID myEngineFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myEngineFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineWarningFlagID myEngineWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myEngineWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetFaultFlagID myGensetFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myGensetFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.MotorFaultFlagID myMotorFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myMotorFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.TransformerFaultFlagID myTransformerFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myTransformerFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.MotorWarningFlagID myMotorWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myMotorWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetWarningFlagID myGensetWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myGensetWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.TransformerWarningFlagID myTransformerWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myTransformerWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2ConverterState myV2ConverterState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2ConverterState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2StoreModuleState myV2StoreModuleState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2StoreModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2DCDCConverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2DCDCConverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myV2DCDCConverterWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myBatteryStringGroupStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myBatteryStringGroupWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myBatteryStringGroupFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HotelModuleState myHotelModuleState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myHotelModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionModuleState myPropulsionModuleState )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPropulsionModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID myModuleResetCommandFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myModuleResetCommandFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModeResetCommand myModeResetCommand )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myModeResetCommand );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID myModuleManualCommandFlagID )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myModuleManualCommandFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetInverterSubSections myGensetInverterSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myGensetInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections myPropulsionInverterSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myPropulsionInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HouseInverterSubSections myHouseInverterSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myHouseInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FilterSubSections myFilterSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myFilterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCDCConverterSubSections myDCDCConverterSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myDCDCConverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections myBatteryStringGroupSubSections )
            {
                isValid = HamJet.Types.DanfossECSTypes.TypeHelpers.IsValid( myBatteryStringGroupSubSections );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID myV1ConverterStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV1ConverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1ModuleState myV1ModuleState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV1ModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.InverterFault1FlagID myInverterFault1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myInverterFault1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.InverterFault2FlagID myInverterFault2FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myInverterFault2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID myV1InverterWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV1InverterWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myEnergyStorageSystemFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myEnergyStorageSystemWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID myDCLinkStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myDCLinkStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID myDCLinkWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myDCLinkWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModeStatusFlagID myModeStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myModeStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselStatus1FlagID myVesselStatus1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myVesselStatus1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID myV1ConverterFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV1ConverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionMode myPropulsionMode )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPropulsionMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myAllowedPropulsionModesFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID myVesselRequirementsFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myVesselRequirementsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionStateFlagID myPropulsionStateFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPropulsionStateFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryConnectionMode myBatteryConnectionMode )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myBatteryConnectionMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID myPowerplantNotificationFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPowerplantNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ManualEnableFlagID myManualEnableFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myManualEnableFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ManualDisableFlagID myManualDisableFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myManualDisableFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FuseStatusFlagID myFuseStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myFuseStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FuseWarningsFlagID myFuseWarningsFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myFuseWarningsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.AlarmStatusFlagID myAlarmStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myAlarmStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID myIOWarningWord1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myIOWarningWord1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID myIOWarningWord2FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myIOWarningWord2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myConnectionLostWarningWordFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSStatusFlagID myECSStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myECSStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID myECSWarningWord1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myECSWarningWord1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID myECSWarningWord2FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myECSWarningWord2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ECSFaultFlagID myECSFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myECSFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.VesselWarningsFlagID myVesselWarningsFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myVesselWarningsFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID myACIsolatorStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myACIsolatorStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RemoteControlStatus myRemoteControlStatus )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myRemoteControlStatus );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID myRCSControlStationStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myRCSControlStationStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myStartInterlockedNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myRCSControlStationNotificationFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.SeriesMode mySeriesMode )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( mySeriesMode );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID myModuleManualStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myModuleManualStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetModuleState myGensetModuleState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myGensetModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPropulsionInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID myGensetInverterStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myGensetInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID myHouseInverterStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myHouseInverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID myV2InverterStatus1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2InverterStatus1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2ElectricMachineInverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2HouseLoadInverterFault1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2HouseLoadInverterFault2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID myV2InverterWarning1FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2InverterWarning1FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID myV2InverterWarning2FlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2InverterWarning2FlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineStatusFlagID myEngineStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myEngineStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineFaultFlagID myEngineFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myEngineFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.EngineWarningFlagID myEngineWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myEngineWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetFaultFlagID myGensetFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myGensetFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.MotorFaultFlagID myMotorFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myMotorFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.TransformerFaultFlagID myTransformerFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myTransformerFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.MotorWarningFlagID myMotorWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myMotorWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetWarningFlagID myGensetWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myGensetWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.TransformerWarningFlagID myTransformerWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myTransformerWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2ConverterState myV2ConverterState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2ConverterState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2StoreModuleState myV2StoreModuleState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2StoreModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2DCDCConverterStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2DCDCConverterFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myV2DCDCConverterWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myBatteryStringGroupStatusFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myBatteryStringGroupWarningFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myBatteryStringGroupFaultFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HotelModuleState myHotelModuleState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myHotelModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionModuleState myPropulsionModuleState )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPropulsionModuleState );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID myModuleResetCommandFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myModuleResetCommandFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModeResetCommand myModeResetCommand )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myModeResetCommand );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID myModuleManualCommandFlagID )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myModuleManualCommandFlagID );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.GensetInverterSubSections myGensetInverterSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myGensetInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections myPropulsionInverterSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myPropulsionInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.HouseInverterSubSections myHouseInverterSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myHouseInverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.FilterSubSections myFilterSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myFilterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.DCDCConverterSubSections myDCDCConverterSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myDCDCConverterSubSections );
            }
            else if ( value is HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections myBatteryStringGroupSubSections )
            {
                isInRange = HamJet.Types.DanfossECSTypes.TypeHelpers.IsInRange( myBatteryStringGroupSubSections );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID myV1ConverterStatusFlagID )
        {
            switch ( myV1ConverterStatusFlagID )
            {
                case V1ConverterStatusFlagID.Running:
                case V1ConverterStatusFlagID.Tripped:
                case V1ConverterStatusFlagID.LocalControl:
                case V1ConverterStatusFlagID.CANFailure:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID myV1ConverterStatusFlagID )
        {
            switch ( myV1ConverterStatusFlagID )
            {
                case V1ConverterStatusFlagID.Running:
                case V1ConverterStatusFlagID.Tripped:
                case V1ConverterStatusFlagID.LocalControl:
                case V1ConverterStatusFlagID.CANFailure:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V1ModuleState myV1ModuleState )
        {
            switch ( myV1ModuleState )
            {
                case V1ModuleState.Initializing:
                case V1ModuleState.Offline:
                case V1ModuleState.PendingOnline:
                case V1ModuleState.Online:
                case V1ModuleState.PendingOffline:
                case V1ModuleState.Tripped:
                case V1ModuleState.AppError:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V1ModuleState myV1ModuleState )
        {
            switch ( myV1ModuleState )
            {
                case V1ModuleState.Initializing:
                case V1ModuleState.Offline:
                case V1ModuleState.PendingOnline:
                case V1ModuleState.Online:
                case V1ModuleState.PendingOffline:
                case V1ModuleState.Tripped:
                case V1ModuleState.AppError:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.InverterFault1FlagID myInverterFault1FlagID )
        {
            switch ( myInverterFault1FlagID )
            {
                case InverterFault1FlagID.InverterFault:
                case InverterFault1FlagID.SubSystemInitializationFault:
                case InverterFault1FlagID.SubSystemGoToOnlineTimeoutFault:
                case InverterFault1FlagID.InverterStartTimeoutFault:
                case InverterFault1FlagID.MotorDEndBearingOverTemperatureFault:
                case InverterFault1FlagID.MotorNEndBearingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.InverterFault1FlagID myInverterFault1FlagID )
        {
            switch ( myInverterFault1FlagID )
            {
                case InverterFault1FlagID.InverterFault:
                case InverterFault1FlagID.SubSystemInitializationFault:
                case InverterFault1FlagID.SubSystemGoToOnlineTimeoutFault:
                case InverterFault1FlagID.InverterStartTimeoutFault:
                case InverterFault1FlagID.MotorDEndBearingOverTemperatureFault:
                case InverterFault1FlagID.MotorNEndBearingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.InverterFault2FlagID myInverterFault2FlagID )
        {
            switch ( myInverterFault2FlagID )
            {
                case InverterFault2FlagID.InverterOverCurrentFaultHW:
                case InverterFault2FlagID.InverterOverVoltageFaultHW:
                case InverterFault2FlagID.InverterShortCircuitFault:
                case InverterFault2FlagID.InverterIGBTFault:
                case InverterFault2FlagID.InverterOverTemperatureFault:
                case InverterFault2FlagID.InverterOverCurrentFaultSW:
                case InverterFault2FlagID.InverterOverVoltageFaultSW:
                case InverterFault2FlagID.InverterOverSpeedFault:
                case InverterFault2FlagID.InverterOverFrequencyFault:
                case InverterFault2FlagID.InverterEmergencyStop:
                case InverterFault2FlagID.InverterSoftwareFault:
                case InverterFault2FlagID.MotorWindingOverTemperatureFault:
                case InverterFault2FlagID.InverterDCLinkUnderVoltageFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.InverterFault2FlagID myInverterFault2FlagID )
        {
            switch ( myInverterFault2FlagID )
            {
                case InverterFault2FlagID.InverterOverCurrentFaultHW:
                case InverterFault2FlagID.InverterOverVoltageFaultHW:
                case InverterFault2FlagID.InverterShortCircuitFault:
                case InverterFault2FlagID.InverterIGBTFault:
                case InverterFault2FlagID.InverterOverTemperatureFault:
                case InverterFault2FlagID.InverterOverCurrentFaultSW:
                case InverterFault2FlagID.InverterOverVoltageFaultSW:
                case InverterFault2FlagID.InverterOverSpeedFault:
                case InverterFault2FlagID.InverterOverFrequencyFault:
                case InverterFault2FlagID.InverterEmergencyStop:
                case InverterFault2FlagID.InverterSoftwareFault:
                case InverterFault2FlagID.MotorWindingOverTemperatureFault:
                case InverterFault2FlagID.InverterDCLinkUnderVoltageFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID myV1InverterWarningFlagID )
        {
            switch ( myV1InverterWarningFlagID )
            {
                case V1InverterWarningFlagID.MotorWindingOverTemperatureWarning:
                case V1InverterWarningFlagID.InverterOverTemperatureWarning:
                case V1InverterWarningFlagID.MotorDEndBearingOverTemperatureWarning:
                case V1InverterWarningFlagID.MotorNEndBearingOverTemperatureWarning:
                case V1InverterWarningFlagID.InverterCANCommunicationTimeoutWarning:
                case V1InverterWarningFlagID.InverterPowerLimitedWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID myV1InverterWarningFlagID )
        {
            switch ( myV1InverterWarningFlagID )
            {
                case V1InverterWarningFlagID.MotorWindingOverTemperatureWarning:
                case V1InverterWarningFlagID.InverterOverTemperatureWarning:
                case V1InverterWarningFlagID.MotorDEndBearingOverTemperatureWarning:
                case V1InverterWarningFlagID.MotorNEndBearingOverTemperatureWarning:
                case V1InverterWarningFlagID.InverterCANCommunicationTimeoutWarning:
                case V1InverterWarningFlagID.InverterPowerLimitedWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID )
        {
            switch ( myEnergyStorageSystemFaultFlagID )
            {
                case EnergyStorageSystemFaultFlagID.BatteryConverterFault:
                case EnergyStorageSystemFaultFlagID.BatteryFault:
                case EnergyStorageSystemFaultFlagID.BatterySubsystemInitializationFault:
                case EnergyStorageSystemFaultFlagID.BatteryGoToOnlineTimeoutFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID )
        {
            switch ( myEnergyStorageSystemFaultFlagID )
            {
                case EnergyStorageSystemFaultFlagID.BatteryConverterFault:
                case EnergyStorageSystemFaultFlagID.BatteryFault:
                case EnergyStorageSystemFaultFlagID.BatterySubsystemInitializationFault:
                case EnergyStorageSystemFaultFlagID.BatteryGoToOnlineTimeoutFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID )
        {
            switch ( myEnergyStorageSystemWarningFlagID )
            {
                case EnergyStorageSystemWarningFlagID.BatteryCommunicationTimeoutWarning:
                case EnergyStorageSystemWarningFlagID.BatteryConverterCANCommunicationTimeoutWarning:
                case EnergyStorageSystemWarningFlagID.BatteryFilterCoilPackOverTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryConverterOverTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryOverCurrentWarning:
                case EnergyStorageSystemWarningFlagID.BatteryOverVoltageWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID )
        {
            switch ( myEnergyStorageSystemWarningFlagID )
            {
                case EnergyStorageSystemWarningFlagID.BatteryCommunicationTimeoutWarning:
                case EnergyStorageSystemWarningFlagID.BatteryConverterCANCommunicationTimeoutWarning:
                case EnergyStorageSystemWarningFlagID.BatteryFilterCoilPackOverTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryConverterOverTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryTemperatureWarning:
                case EnergyStorageSystemWarningFlagID.BatteryOverCurrentWarning:
                case EnergyStorageSystemWarningFlagID.BatteryOverVoltageWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID myDCLinkStatusFlagID )
        {
            switch ( myDCLinkStatusFlagID )
            {
                case DCLinkStatusFlagID.DCLinkUp:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID myDCLinkStatusFlagID )
        {
            switch ( myDCLinkStatusFlagID )
            {
                case DCLinkStatusFlagID.DCLinkUp:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID myDCLinkWarningFlagID )
        {
            switch ( myDCLinkWarningFlagID )
            {
                case DCLinkWarningFlagID.Warning:
                case DCLinkWarningFlagID.InsulationFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID myDCLinkWarningFlagID )
        {
            switch ( myDCLinkWarningFlagID )
            {
                case DCLinkWarningFlagID.Warning:
                case DCLinkWarningFlagID.InsulationFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ModeStatusFlagID myModeStatusFlagID )
        {
            switch ( myModeStatusFlagID )
            {
                case ModeStatusFlagID.Off:
                case ModeStatusFlagID.DieselElectric:
                case ModeStatusFlagID.Hybrid:
                case ModeStatusFlagID.Electric:
                case ModeStatusFlagID.ShoreCharging:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ModeStatusFlagID myModeStatusFlagID )
        {
            switch ( myModeStatusFlagID )
            {
                case ModeStatusFlagID.Off:
                case ModeStatusFlagID.DieselElectric:
                case ModeStatusFlagID.Hybrid:
                case ModeStatusFlagID.Electric:
                case ModeStatusFlagID.ShoreCharging:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.VesselStatus1FlagID myVesselStatus1FlagID )
        {
            switch ( myVesselStatus1FlagID )
            {
                case VesselStatus1FlagID.ModeTimeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.VesselStatus1FlagID myVesselStatus1FlagID )
        {
            switch ( myVesselStatus1FlagID )
            {
                case VesselStatus1FlagID.ModeTimeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID myV1ConverterFaultFlagID )
        {
            switch ( myV1ConverterFaultFlagID )
            {
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultHW:
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultHW:
                case V1ConverterFaultFlagID.ConverterShortCircuitFault:
                case V1ConverterFaultFlagID.ConverterIGBTFault:
                case V1ConverterFaultFlagID.ConverterOverTemperatureFault:
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultSW:
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultSW:
                case V1ConverterFaultFlagID.ConverterEmergencyStop:
                case V1ConverterFaultFlagID.ConverterSoftwareFault:
                case V1ConverterFaultFlagID.FilterCoilPackOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID myV1ConverterFaultFlagID )
        {
            switch ( myV1ConverterFaultFlagID )
            {
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultHW:
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultHW:
                case V1ConverterFaultFlagID.ConverterShortCircuitFault:
                case V1ConverterFaultFlagID.ConverterIGBTFault:
                case V1ConverterFaultFlagID.ConverterOverTemperatureFault:
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultSW:
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultSW:
                case V1ConverterFaultFlagID.ConverterEmergencyStop:
                case V1ConverterFaultFlagID.ConverterSoftwareFault:
                case V1ConverterFaultFlagID.FilterCoilPackOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PropulsionMode myPropulsionMode )
        {
            switch ( myPropulsionMode )
            {
                case PropulsionMode.Unknown:
                case PropulsionMode.PropOff:
                case PropulsionMode.PropPTI:
                case PropulsionMode.PropPTO:
                case PropulsionMode.PropPTIBoost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PropulsionMode myPropulsionMode )
        {
            switch ( myPropulsionMode )
            {
                case PropulsionMode.Unknown:
                case PropulsionMode.PropOff:
                case PropulsionMode.PropPTI:
                case PropulsionMode.PropPTO:
                case PropulsionMode.PropPTIBoost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID )
        {
            switch ( myAllowedPropulsionModesFlagID )
            {
                case AllowedPropulsionModesFlagID.PropOff:
                case AllowedPropulsionModesFlagID.PropPTI:
                case AllowedPropulsionModesFlagID.PropPTO:
                case AllowedPropulsionModesFlagID.PropPTIBoost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID )
        {
            switch ( myAllowedPropulsionModesFlagID )
            {
                case AllowedPropulsionModesFlagID.PropOff:
                case AllowedPropulsionModesFlagID.PropPTI:
                case AllowedPropulsionModesFlagID.PropPTO:
                case AllowedPropulsionModesFlagID.PropPTIBoost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID myVesselRequirementsFlagID )
        {
            switch ( myVesselRequirementsFlagID )
            {
                case VesselRequirementsFlagID.CoolingFlowNotOK:
                case VesselRequirementsFlagID.ReferenceNotAtZero:
                case VesselRequirementsFlagID.ACIsolatorsOpen:
                case VesselRequirementsFlagID.FusesNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID myVesselRequirementsFlagID )
        {
            switch ( myVesselRequirementsFlagID )
            {
                case VesselRequirementsFlagID.CoolingFlowNotOK:
                case VesselRequirementsFlagID.ReferenceNotAtZero:
                case VesselRequirementsFlagID.ACIsolatorsOpen:
                case VesselRequirementsFlagID.FusesNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PropulsionStateFlagID myPropulsionStateFlagID )
        {
            switch ( myPropulsionStateFlagID )
            {
                case PropulsionStateFlagID.PropulsionOff:
                case PropulsionStateFlagID.PropulsionRunning:
                case PropulsionStateFlagID.PropulsionTransitioning:
                case PropulsionStateFlagID.PropulsionFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PropulsionStateFlagID myPropulsionStateFlagID )
        {
            switch ( myPropulsionStateFlagID )
            {
                case PropulsionStateFlagID.PropulsionOff:
                case PropulsionStateFlagID.PropulsionRunning:
                case PropulsionStateFlagID.PropulsionTransitioning:
                case PropulsionStateFlagID.PropulsionFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.BatteryConnectionMode myBatteryConnectionMode )
        {
            switch ( myBatteryConnectionMode )
            {
                case BatteryConnectionMode.Unknown:
                case BatteryConnectionMode.Discharge:
                case BatteryConnectionMode.Charge:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.BatteryConnectionMode myBatteryConnectionMode )
        {
            switch ( myBatteryConnectionMode )
            {
                case BatteryConnectionMode.Unknown:
                case BatteryConnectionMode.Discharge:
                case BatteryConnectionMode.Charge:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID myPowerplantNotificationFlagID )
        {
            switch ( myPowerplantNotificationFlagID )
            {
                case PowerplantNotificationFlagID.AutomaticGeneratorStartDeactivated:
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseBatteryIsNotAvailable:
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseLowBatterySOC:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID myPowerplantNotificationFlagID )
        {
            switch ( myPowerplantNotificationFlagID )
            {
                case PowerplantNotificationFlagID.AutomaticGeneratorStartDeactivated:
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseBatteryIsNotAvailable:
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseLowBatterySOC:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ManualEnableFlagID myManualEnableFlagID )
        {
            switch ( myManualEnableFlagID )
            {
                case ManualEnableFlagID.EnablePowerplant:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ManualEnableFlagID myManualEnableFlagID )
        {
            switch ( myManualEnableFlagID )
            {
                case ManualEnableFlagID.EnablePowerplant:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ManualDisableFlagID myManualDisableFlagID )
        {
            switch ( myManualDisableFlagID )
            {
                case ManualDisableFlagID.DisablePowerplant:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ManualDisableFlagID myManualDisableFlagID )
        {
            switch ( myManualDisableFlagID )
            {
                case ManualDisableFlagID.DisablePowerplant:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.FuseStatusFlagID myFuseStatusFlagID )
        {
            switch ( myFuseStatusFlagID )
            {
                case FuseStatusFlagID.SBPropInverterFuseStatus:
                case FuseStatusFlagID.PSPropInverterFuseStatus:
                case FuseStatusFlagID.CoolerFuseStatus:
                case FuseStatusFlagID.BatteryFuseStatus:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.FuseStatusFlagID myFuseStatusFlagID )
        {
            switch ( myFuseStatusFlagID )
            {
                case FuseStatusFlagID.SBPropInverterFuseStatus:
                case FuseStatusFlagID.PSPropInverterFuseStatus:
                case FuseStatusFlagID.CoolerFuseStatus:
                case FuseStatusFlagID.BatteryFuseStatus:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.FuseWarningsFlagID myFuseWarningsFlagID )
        {
            switch ( myFuseWarningsFlagID )
            {
                case FuseWarningsFlagID.SBOuterPropInverterFuseNotOK:
                case FuseWarningsFlagID.PSOuterPropInverterFuseNotOK:
                case FuseWarningsFlagID.CoolerFuseNotOK:
                case FuseWarningsFlagID.BatteryFuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.FuseWarningsFlagID myFuseWarningsFlagID )
        {
            switch ( myFuseWarningsFlagID )
            {
                case FuseWarningsFlagID.SBOuterPropInverterFuseNotOK:
                case FuseWarningsFlagID.PSOuterPropInverterFuseNotOK:
                case FuseWarningsFlagID.CoolerFuseNotOK:
                case FuseWarningsFlagID.BatteryFuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.AlarmStatusFlagID myAlarmStatusFlagID )
        {
            switch ( myAlarmStatusFlagID )
            {
                case AlarmStatusFlagID.FaultActive:
                case AlarmStatusFlagID.NewFaultPulse:
                case AlarmStatusFlagID.WarningActive:
                case AlarmStatusFlagID.NewWarningPulse:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.AlarmStatusFlagID myAlarmStatusFlagID )
        {
            switch ( myAlarmStatusFlagID )
            {
                case AlarmStatusFlagID.FaultActive:
                case AlarmStatusFlagID.NewFaultPulse:
                case AlarmStatusFlagID.WarningActive:
                case AlarmStatusFlagID.NewWarningPulse:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID myIOWarningWord1FlagID )
        {
            switch ( myIOWarningWord1FlagID )
            {
                case IOWarningWord1FlagID.IOTerminalError:
                case IOWarningWord1FlagID.BusBarVoltageSignalInvalid:
                case IOWarningWord1FlagID.GeneratorEngineRPMFeedbackSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage0VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage1VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage2VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage3VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage4VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage5VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage6VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage7VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage8VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage9VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage10VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage11VoltageSignalInvalid:
                case IOWarningWord1FlagID.Diode0CoolingModuleSignalInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID myIOWarningWord1FlagID )
        {
            switch ( myIOWarningWord1FlagID )
            {
                case IOWarningWord1FlagID.IOTerminalError:
                case IOWarningWord1FlagID.BusBarVoltageSignalInvalid:
                case IOWarningWord1FlagID.GeneratorEngineRPMFeedbackSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage0VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage1VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage2VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage3VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage4VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage5VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage6VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage7VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage8VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage9VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage10VoltageSignalInvalid:
                case IOWarningWord1FlagID.EnergyStorage11VoltageSignalInvalid:
                case IOWarningWord1FlagID.Diode0CoolingModuleSignalInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID myIOWarningWord2FlagID )
        {
            switch ( myIOWarningWord2FlagID )
            {
                case IOWarningWord2FlagID.Diode1CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.Diode2CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.Diode3CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.GeneratorDCCurrentSignalInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID myIOWarningWord2FlagID )
        {
            switch ( myIOWarningWord2FlagID )
            {
                case IOWarningWord2FlagID.Diode1CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.Diode2CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.Diode3CoolingModuleSignalInvalid:
                case IOWarningWord2FlagID.GeneratorDCCurrentSignalInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID )
        {
            switch ( myConnectionLostWarningWordFlagID )
            {
                case ConnectionLostWarningWordFlagID.ConnectionToOtherECSLostWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID )
        {
            switch ( myConnectionLostWarningWordFlagID )
            {
                case ConnectionLostWarningWordFlagID.ConnectionToOtherECSLostWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ECSStatusFlagID myECSStatusFlagID )
        {
            switch ( myECSStatusFlagID )
            {
                case ECSStatusFlagID.ECSRedundantPowerSupplyOK:
                case ECSStatusFlagID.EthernetRingOK:
                case ECSStatusFlagID.HouseInverterBreakerClosed:
                case ECSStatusFlagID.CorvusControlACPresent:
                case ECSStatusFlagID.DCLinkBenderDeactivated:
                case ECSStatusFlagID.PropulsionPowerLimitActive:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ECSStatusFlagID myECSStatusFlagID )
        {
            switch ( myECSStatusFlagID )
            {
                case ECSStatusFlagID.ECSRedundantPowerSupplyOK:
                case ECSStatusFlagID.EthernetRingOK:
                case ECSStatusFlagID.HouseInverterBreakerClosed:
                case ECSStatusFlagID.CorvusControlACPresent:
                case ECSStatusFlagID.DCLinkBenderDeactivated:
                case ECSStatusFlagID.PropulsionPowerLimitActive:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID myECSWarningWord1FlagID )
        {
            switch ( myECSWarningWord1FlagID )
            {
                case ECSWarningWord1FlagID.ECSRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.ECSEthernetRingFailure:
                case ECSWarningWord1FlagID.ECSShoreChargingRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.DCLinkRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.GeneratorInverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.BatteryConverterGroup0RedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.BatteryConverterGroup1RedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.HotelInverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.Propulsion0InverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.Propulsion1InverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.DCLinkInsulationMonitorAlarm:
                case ECSWarningWord1FlagID.DCLinkCapacitorPressureAlarm:
                case ECSWarningWord1FlagID.DCLinkTemperatureHigh:
                case ECSWarningWord1FlagID.DCLinkTemperatureHighHigh:
                case ECSWarningWord1FlagID.ECS24VBreakerTripped:
                case ECSWarningWord1FlagID.DiodeOverTemperature:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID myECSWarningWord1FlagID )
        {
            switch ( myECSWarningWord1FlagID )
            {
                case ECSWarningWord1FlagID.ECSRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.ECSEthernetRingFailure:
                case ECSWarningWord1FlagID.ECSShoreChargingRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.DCLinkRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.GeneratorInverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.BatteryConverterGroup0RedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.BatteryConverterGroup1RedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.HotelInverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.Propulsion0InverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.Propulsion1InverterRedundantPowerSupplyFailure:
                case ECSWarningWord1FlagID.DCLinkInsulationMonitorAlarm:
                case ECSWarningWord1FlagID.DCLinkCapacitorPressureAlarm:
                case ECSWarningWord1FlagID.DCLinkTemperatureHigh:
                case ECSWarningWord1FlagID.DCLinkTemperatureHighHigh:
                case ECSWarningWord1FlagID.ECS24VBreakerTripped:
                case ECSWarningWord1FlagID.DiodeOverTemperature:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID myECSWarningWord2FlagID )
        {
            switch ( myECSWarningWord2FlagID )
            {
                case ECSWarningWord2FlagID.Propulsion0InverterLocalControlEmergencyStopLineFault:
                case ECSWarningWord2FlagID.Propulsion1InverterLocalControlEmergencyStopLineFault:
                case ECSWarningWord2FlagID.AVXLiveCounter0Timeout:
                case ECSWarningWord2FlagID.AVXLiveCounter1Timeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID myECSWarningWord2FlagID )
        {
            switch ( myECSWarningWord2FlagID )
            {
                case ECSWarningWord2FlagID.Propulsion0InverterLocalControlEmergencyStopLineFault:
                case ECSWarningWord2FlagID.Propulsion1InverterLocalControlEmergencyStopLineFault:
                case ECSWarningWord2FlagID.AVXLiveCounter0Timeout:
                case ECSWarningWord2FlagID.AVXLiveCounter1Timeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ECSFaultFlagID myECSFaultFlagID )
        {
            switch ( myECSFaultFlagID )
            {
                case ECSFaultFlagID.BatterySpaceGasDetected:
                case ECSFaultFlagID.DiodeOverTemperature:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ECSFaultFlagID myECSFaultFlagID )
        {
            switch ( myECSFaultFlagID )
            {
                case ECSFaultFlagID.BatterySpaceGasDetected:
                case ECSFaultFlagID.DiodeOverTemperature:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.VesselWarningsFlagID myVesselWarningsFlagID )
        {
            switch ( myVesselWarningsFlagID )
            {
                case VesselWarningsFlagID.ECSSBOuterMotorDBearingTempInvalid:
                case VesselWarningsFlagID.ECSSBOuterMotorNBearingTempInvalid:
                case VesselWarningsFlagID.ECSPSOuterMotorDBearingTempInvalid:
                case VesselWarningsFlagID.ECSPSOuterMotorNBearingTempInvalid:
                case VesselWarningsFlagID.ECS24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.DCLink24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.SBOuterPropInverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.PSOuterPropInverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.BatteryConverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.DCLinkInsulationAlarm:
                case VesselWarningsFlagID.DCLinkCapacitorOverPressureAlarm:
                case VesselWarningsFlagID.ECSDCVoltageMeasurementInvalid:
                case VesselWarningsFlagID.ECSBatteryVoltageMeasurementInvalid:
                case VesselWarningsFlagID.ECSSBOuterPropulsionCoolingNotOK:
                case VesselWarningsFlagID.ECSPSOuterPropulsionCoolingNotOK:
                case VesselWarningsFlagID.ECSBatteryCoolingNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.VesselWarningsFlagID myVesselWarningsFlagID )
        {
            switch ( myVesselWarningsFlagID )
            {
                case VesselWarningsFlagID.ECSSBOuterMotorDBearingTempInvalid:
                case VesselWarningsFlagID.ECSSBOuterMotorNBearingTempInvalid:
                case VesselWarningsFlagID.ECSPSOuterMotorDBearingTempInvalid:
                case VesselWarningsFlagID.ECSPSOuterMotorNBearingTempInvalid:
                case VesselWarningsFlagID.ECS24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.DCLink24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.SBOuterPropInverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.PSOuterPropInverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.BatteryConverter24VSupplyRedundancyFailure:
                case VesselWarningsFlagID.DCLinkInsulationAlarm:
                case VesselWarningsFlagID.DCLinkCapacitorOverPressureAlarm:
                case VesselWarningsFlagID.ECSDCVoltageMeasurementInvalid:
                case VesselWarningsFlagID.ECSBatteryVoltageMeasurementInvalid:
                case VesselWarningsFlagID.ECSSBOuterPropulsionCoolingNotOK:
                case VesselWarningsFlagID.ECSPSOuterPropulsionCoolingNotOK:
                case VesselWarningsFlagID.ECSBatteryCoolingNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID myACIsolatorStatusFlagID )
        {
            switch ( myACIsolatorStatusFlagID )
            {
                case ACIsolatorStatusFlagID.ECSSBOuterPropACIsolatorClosed:
                case ACIsolatorStatusFlagID.ECSPSOuterPropACIsolatorClosed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID myACIsolatorStatusFlagID )
        {
            switch ( myACIsolatorStatusFlagID )
            {
                case ACIsolatorStatusFlagID.ECSSBOuterPropACIsolatorClosed:
                case ACIsolatorStatusFlagID.ECSPSOuterPropACIsolatorClosed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.RemoteControlStatus myRemoteControlStatus )
        {
            switch ( myRemoteControlStatus )
            {
                case RemoteControlStatus.RemoteControlActive:
                case RemoteControlStatus.LocalControlActive:
                case RemoteControlStatus.WaitingForRemoteControl:
                case RemoteControlStatus.Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.RemoteControlStatus myRemoteControlStatus )
        {
            switch ( myRemoteControlStatus )
            {
                case RemoteControlStatus.RemoteControlActive:
                case RemoteControlStatus.LocalControlActive:
                case RemoteControlStatus.WaitingForRemoteControl:
                case RemoteControlStatus.Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID myRCSControlStationStatusFlagID )
        {
            switch ( myRCSControlStationStatusFlagID )
            {
                case RCSControlStationStatusFlagID.ControlStationIsInControl:
                case RCSControlStationStatusFlagID.ControlStationIsRequestingControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID myRCSControlStationStatusFlagID )
        {
            switch ( myRCSControlStationStatusFlagID )
            {
                case RCSControlStationStatusFlagID.ControlStationIsInControl:
                case RCSControlStationStatusFlagID.ControlStationIsRequestingControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID )
        {
            switch ( myStartInterlockedNotificationFlagID )
            {
                case StartInterlockedNotificationFlagID.RCSNotAtZero:
                case StartInterlockedNotificationFlagID.ManagerDoesNotAllowStart:
                case StartInterlockedNotificationFlagID.SubsystemIsNotReady:
                case StartInterlockedNotificationFlagID.SubsystemIsTripped:
                case StartInterlockedNotificationFlagID.SubsystemIsInLocalControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID )
        {
            switch ( myStartInterlockedNotificationFlagID )
            {
                case StartInterlockedNotificationFlagID.RCSNotAtZero:
                case StartInterlockedNotificationFlagID.ManagerDoesNotAllowStart:
                case StartInterlockedNotificationFlagID.SubsystemIsNotReady:
                case StartInterlockedNotificationFlagID.SubsystemIsTripped:
                case StartInterlockedNotificationFlagID.SubsystemIsInLocalControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID )
        {
            switch ( myRCSControlStationNotificationFlagID )
            {
                case RCSControlStationNotificationFlagID.ControlStationRecoveringFromInvalidReference:
                case RCSControlStationNotificationFlagID.ControlStationControlChangeFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID )
        {
            switch ( myRCSControlStationNotificationFlagID )
            {
                case RCSControlStationNotificationFlagID.ControlStationRecoveringFromInvalidReference:
                case RCSControlStationNotificationFlagID.ControlStationControlChangeFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.SeriesMode mySeriesMode )
        {
            switch ( mySeriesMode )
            {
                case SeriesMode.Off:
                case SeriesMode.DieselElectric:
                case SeriesMode.Hybrid:
                case SeriesMode.Electric:
                case SeriesMode.ShoreCharging:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.SeriesMode mySeriesMode )
        {
            switch ( mySeriesMode )
            {
                case SeriesMode.Off:
                case SeriesMode.DieselElectric:
                case SeriesMode.Hybrid:
                case SeriesMode.Electric:
                case SeriesMode.ShoreCharging:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID myModuleManualStatusFlagID )
        {
            switch ( myModuleManualStatusFlagID )
            {
                case ModuleManualStatusFlagID.ManualControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID myModuleManualStatusFlagID )
        {
            switch ( myModuleManualStatusFlagID )
            {
                case ModuleManualStatusFlagID.ManualControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.GensetModuleState myGensetModuleState )
        {
            switch ( myGensetModuleState )
            {
                case GensetModuleState.Offline:
                case GensetModuleState.ReadyToStart:
                case GensetModuleState.StartingDiesel:
                case GensetModuleState.StartingInverter:
                case GensetModuleState.Online:
                case GensetModuleState.RampingDownDiesel:
                case GensetModuleState.StoppingInverter:
                case GensetModuleState.StoppingDiesel:
                case GensetModuleState.Tripped:
                case GensetModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.GensetModuleState myGensetModuleState )
        {
            switch ( myGensetModuleState )
            {
                case GensetModuleState.Offline:
                case GensetModuleState.ReadyToStart:
                case GensetModuleState.StartingDiesel:
                case GensetModuleState.StartingInverter:
                case GensetModuleState.Online:
                case GensetModuleState.RampingDownDiesel:
                case GensetModuleState.StoppingInverter:
                case GensetModuleState.StoppingDiesel:
                case GensetModuleState.Tripped:
                case GensetModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID )
        {
            switch ( myPropulsionInverterStatusFlagID )
            {
                case PropulsionInverterStatusFlagID.Running:
                case PropulsionInverterStatusFlagID.Tripped:
                case PropulsionInverterStatusFlagID.DCUnderVoltageLimitActive:
                case PropulsionInverterStatusFlagID.CommunicationOK:
                case PropulsionInverterStatusFlagID.LocalControl:
                case PropulsionInverterStatusFlagID.FuseOK:
                case PropulsionInverterStatusFlagID.MotorStandbyHeaterOn:
                case PropulsionInverterStatusFlagID.ThermalCurrentLimitActive:
                case PropulsionInverterStatusFlagID.RemoteControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID )
        {
            switch ( myPropulsionInverterStatusFlagID )
            {
                case PropulsionInverterStatusFlagID.Running:
                case PropulsionInverterStatusFlagID.Tripped:
                case PropulsionInverterStatusFlagID.DCUnderVoltageLimitActive:
                case PropulsionInverterStatusFlagID.CommunicationOK:
                case PropulsionInverterStatusFlagID.LocalControl:
                case PropulsionInverterStatusFlagID.FuseOK:
                case PropulsionInverterStatusFlagID.MotorStandbyHeaterOn:
                case PropulsionInverterStatusFlagID.ThermalCurrentLimitActive:
                case PropulsionInverterStatusFlagID.RemoteControl:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID myGensetInverterStatusFlagID )
        {
            switch ( myGensetInverterStatusFlagID )
            {
                case GensetInverterStatusFlagID.Running:
                case GensetInverterStatusFlagID.Tripped:
                case GensetInverterStatusFlagID.CommunicationOK:
                case GensetInverterStatusFlagID.LocalControl:
                case GensetInverterStatusFlagID.FuseOK:
                case GensetInverterStatusFlagID.GeneratorStandbyHeaterOn:
                case GensetInverterStatusFlagID.ThermalCurrentLimitActive:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID myGensetInverterStatusFlagID )
        {
            switch ( myGensetInverterStatusFlagID )
            {
                case GensetInverterStatusFlagID.Running:
                case GensetInverterStatusFlagID.Tripped:
                case GensetInverterStatusFlagID.CommunicationOK:
                case GensetInverterStatusFlagID.LocalControl:
                case GensetInverterStatusFlagID.FuseOK:
                case GensetInverterStatusFlagID.GeneratorStandbyHeaterOn:
                case GensetInverterStatusFlagID.ThermalCurrentLimitActive:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID myHouseInverterStatusFlagID )
        {
            switch ( myHouseInverterStatusFlagID )
            {
                case HouseInverterStatusFlagID.Running:
                case HouseInverterStatusFlagID.Tripped:
                case HouseInverterStatusFlagID.CommunicationOK:
                case HouseInverterStatusFlagID.LocalControl:
                case HouseInverterStatusFlagID.FuseOK:
                case HouseInverterStatusFlagID.TransformerStandbyHeaterOn:
                case HouseInverterStatusFlagID.DCVoltageAtRef:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID myHouseInverterStatusFlagID )
        {
            switch ( myHouseInverterStatusFlagID )
            {
                case HouseInverterStatusFlagID.Running:
                case HouseInverterStatusFlagID.Tripped:
                case HouseInverterStatusFlagID.CommunicationOK:
                case HouseInverterStatusFlagID.LocalControl:
                case HouseInverterStatusFlagID.FuseOK:
                case HouseInverterStatusFlagID.TransformerStandbyHeaterOn:
                case HouseInverterStatusFlagID.DCVoltageAtRef:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID myV2InverterStatus1FlagID )
        {
            switch ( myV2InverterStatus1FlagID )
            {
                case V2InverterStatus1FlagID.LocalPanelCommunicationOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID myV2InverterStatus1FlagID )
        {
            switch ( myV2InverterStatus1FlagID )
            {
                case V2InverterStatus1FlagID.LocalPanelCommunicationOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID )
        {
            switch ( myV2ElectricMachineInverterFaultFlagID )
            {
                case V2ElectricMachineInverterFaultFlagID.ACOverCurrent:
                case V2ElectricMachineInverterFaultFlagID.DCOverVoltage:
                case V2ElectricMachineInverterFaultFlagID.DCUnderVoltage:
                case V2ElectricMachineInverterFaultFlagID.OverTemperature:
                case V2ElectricMachineInverterFaultFlagID.EmergencyStop:
                case V2ElectricMachineInverterFaultFlagID.OverSpeed:
                case V2ElectricMachineInverterFaultFlagID.OverFrequency:
                case V2ElectricMachineInverterFaultFlagID.ShortCircuit:
                case V2ElectricMachineInverterFaultFlagID.HardwareFault:
                case V2ElectricMachineInverterFaultFlagID.FirmwareFault:
                case V2ElectricMachineInverterFaultFlagID.ResolverError:
                case V2ElectricMachineInverterFaultFlagID.EarthFault:
                case V2ElectricMachineInverterFaultFlagID.PhaseLoss:
                case V2ElectricMachineInverterFaultFlagID.StartTimeout:
                case V2ElectricMachineInverterFaultFlagID.FuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID )
        {
            switch ( myV2ElectricMachineInverterFaultFlagID )
            {
                case V2ElectricMachineInverterFaultFlagID.ACOverCurrent:
                case V2ElectricMachineInverterFaultFlagID.DCOverVoltage:
                case V2ElectricMachineInverterFaultFlagID.DCUnderVoltage:
                case V2ElectricMachineInverterFaultFlagID.OverTemperature:
                case V2ElectricMachineInverterFaultFlagID.EmergencyStop:
                case V2ElectricMachineInverterFaultFlagID.OverSpeed:
                case V2ElectricMachineInverterFaultFlagID.OverFrequency:
                case V2ElectricMachineInverterFaultFlagID.ShortCircuit:
                case V2ElectricMachineInverterFaultFlagID.HardwareFault:
                case V2ElectricMachineInverterFaultFlagID.FirmwareFault:
                case V2ElectricMachineInverterFaultFlagID.ResolverError:
                case V2ElectricMachineInverterFaultFlagID.EarthFault:
                case V2ElectricMachineInverterFaultFlagID.PhaseLoss:
                case V2ElectricMachineInverterFaultFlagID.StartTimeout:
                case V2ElectricMachineInverterFaultFlagID.FuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID )
        {
            switch ( myV2HouseLoadInverterFault1FlagID )
            {
                case V2HouseLoadInverterFault1FlagID.ACOverCurrent:
                case V2HouseLoadInverterFault1FlagID.DCOverVoltage:
                case V2HouseLoadInverterFault1FlagID.DCUnderVoltage:
                case V2HouseLoadInverterFault1FlagID.OverTemperature:
                case V2HouseLoadInverterFault1FlagID.EmergencyStop:
                case V2HouseLoadInverterFault1FlagID.UnderFrequency:
                case V2HouseLoadInverterFault1FlagID.OverFrequency:
                case V2HouseLoadInverterFault1FlagID.ShortCircuit:
                case V2HouseLoadInverterFault1FlagID.HardwareFault:
                case V2HouseLoadInverterFault1FlagID.FirmwareFault:
                case V2HouseLoadInverterFault1FlagID.IGBTFault:
                case V2HouseLoadInverterFault1FlagID.StartTimeout:
                case V2HouseLoadInverterFault1FlagID.FuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID )
        {
            switch ( myV2HouseLoadInverterFault1FlagID )
            {
                case V2HouseLoadInverterFault1FlagID.ACOverCurrent:
                case V2HouseLoadInverterFault1FlagID.DCOverVoltage:
                case V2HouseLoadInverterFault1FlagID.DCUnderVoltage:
                case V2HouseLoadInverterFault1FlagID.OverTemperature:
                case V2HouseLoadInverterFault1FlagID.EmergencyStop:
                case V2HouseLoadInverterFault1FlagID.UnderFrequency:
                case V2HouseLoadInverterFault1FlagID.OverFrequency:
                case V2HouseLoadInverterFault1FlagID.ShortCircuit:
                case V2HouseLoadInverterFault1FlagID.HardwareFault:
                case V2HouseLoadInverterFault1FlagID.FirmwareFault:
                case V2HouseLoadInverterFault1FlagID.IGBTFault:
                case V2HouseLoadInverterFault1FlagID.StartTimeout:
                case V2HouseLoadInverterFault1FlagID.FuseNotOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID )
        {
            switch ( myV2HouseLoadInverterFault2FlagID )
            {
                case V2HouseLoadInverterFault2FlagID.SwitchTouGridControlFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID )
        {
            switch ( myV2HouseLoadInverterFault2FlagID )
            {
                case V2HouseLoadInverterFault2FlagID.SwitchTouGridControlFailed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID myV2InverterWarning1FlagID )
        {
            switch ( myV2InverterWarning1FlagID )
            {
                case V2InverterWarning1FlagID.CommunicationTimeout:
                case V2InverterWarning1FlagID.JunctionOverTemperature:
                case V2InverterWarning1FlagID.BasePlateOverTemperature:
                case V2InverterWarning1FlagID.Derating:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID myV2InverterWarning1FlagID )
        {
            switch ( myV2InverterWarning1FlagID )
            {
                case V2InverterWarning1FlagID.CommunicationTimeout:
                case V2InverterWarning1FlagID.JunctionOverTemperature:
                case V2InverterWarning1FlagID.BasePlateOverTemperature:
                case V2InverterWarning1FlagID.Derating:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID myV2InverterWarning2FlagID )
        {
            switch ( myV2InverterWarning2FlagID )
            {
                case V2InverterWarning2FlagID.LocalPanelCommunicationTimeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID myV2InverterWarning2FlagID )
        {
            switch ( myV2InverterWarning2FlagID )
            {
                case V2InverterWarning2FlagID.LocalPanelCommunicationTimeout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.EngineStatusFlagID myEngineStatusFlagID )
        {
            switch ( myEngineStatusFlagID )
            {
                case EngineStatusFlagID.ReadyToLoad:
                case EngineStatusFlagID.RemoteControl:
                case EngineStatusFlagID.EmergencyStop:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.EngineStatusFlagID myEngineStatusFlagID )
        {
            switch ( myEngineStatusFlagID )
            {
                case EngineStatusFlagID.ReadyToLoad:
                case EngineStatusFlagID.RemoteControl:
                case EngineStatusFlagID.EmergencyStop:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.EngineFaultFlagID myEngineFaultFlagID )
        {
            switch ( myEngineFaultFlagID )
            {
                case EngineFaultFlagID.ECUTripped:
                case EngineFaultFlagID.ReadyToLoadLost:
                case EngineFaultFlagID.StartTimeout:
                case EngineFaultFlagID.EmergencyStop:
                case EngineFaultFlagID.NotFollowingReference:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.EngineFaultFlagID myEngineFaultFlagID )
        {
            switch ( myEngineFaultFlagID )
            {
                case EngineFaultFlagID.ECUTripped:
                case EngineFaultFlagID.ReadyToLoadLost:
                case EngineFaultFlagID.StartTimeout:
                case EngineFaultFlagID.EmergencyStop:
                case EngineFaultFlagID.NotFollowingReference:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.EngineWarningFlagID myEngineWarningFlagID )
        {
            switch ( myEngineWarningFlagID )
            {
                case EngineWarningFlagID.NotFollowingReference:
                case EngineWarningFlagID.ReadyToLoadDropped:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.EngineWarningFlagID myEngineWarningFlagID )
        {
            switch ( myEngineWarningFlagID )
            {
                case EngineWarningFlagID.NotFollowingReference:
                case EngineWarningFlagID.ReadyToLoadDropped:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.GensetFaultFlagID myGensetFaultFlagID )
        {
            switch ( myGensetFaultFlagID )
            {
                case GensetFaultFlagID.UWindingOverTemperatureFault:
                case GensetFaultFlagID.VWindingOverTemperatureFault:
                case GensetFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.GensetFaultFlagID myGensetFaultFlagID )
        {
            switch ( myGensetFaultFlagID )
            {
                case GensetFaultFlagID.UWindingOverTemperatureFault:
                case GensetFaultFlagID.VWindingOverTemperatureFault:
                case GensetFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.MotorFaultFlagID myMotorFaultFlagID )
        {
            switch ( myMotorFaultFlagID )
            {
                case MotorFaultFlagID.DEndBearingOverTemperatureFault:
                case MotorFaultFlagID.NEndBearingOverTemperatureFault:
                case MotorFaultFlagID.UWindingOverTemperatureFault:
                case MotorFaultFlagID.VWindingOverTemperatureFault:
                case MotorFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.MotorFaultFlagID myMotorFaultFlagID )
        {
            switch ( myMotorFaultFlagID )
            {
                case MotorFaultFlagID.DEndBearingOverTemperatureFault:
                case MotorFaultFlagID.NEndBearingOverTemperatureFault:
                case MotorFaultFlagID.UWindingOverTemperatureFault:
                case MotorFaultFlagID.VWindingOverTemperatureFault:
                case MotorFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.TransformerFaultFlagID myTransformerFaultFlagID )
        {
            switch ( myTransformerFaultFlagID )
            {
                case TransformerFaultFlagID.FilterOverTemperatureFault:
                case TransformerFaultFlagID.UWindingOverTemperatureFault:
                case TransformerFaultFlagID.VWindingOverTemperatureFault:
                case TransformerFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.TransformerFaultFlagID myTransformerFaultFlagID )
        {
            switch ( myTransformerFaultFlagID )
            {
                case TransformerFaultFlagID.FilterOverTemperatureFault:
                case TransformerFaultFlagID.UWindingOverTemperatureFault:
                case TransformerFaultFlagID.VWindingOverTemperatureFault:
                case TransformerFaultFlagID.WWindingOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.MotorWarningFlagID myMotorWarningFlagID )
        {
            switch ( myMotorWarningFlagID )
            {
                case MotorWarningFlagID.DEndBearingOverTemperatureWarning:
                case MotorWarningFlagID.NEndBearingOverTemperatureWarning:
                case MotorWarningFlagID.UWindingOverTemperatureWarning:
                case MotorWarningFlagID.VWindingOverTemperatureWarning:
                case MotorWarningFlagID.WWindingOverTemperatureWarning:
                case MotorWarningFlagID.DEndBearingPt100Invalid:
                case MotorWarningFlagID.NEndBearingPt100Invalid:
                case MotorWarningFlagID.UWindingPt100Invalid:
                case MotorWarningFlagID.VWindingPt100Invalid:
                case MotorWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.MotorWarningFlagID myMotorWarningFlagID )
        {
            switch ( myMotorWarningFlagID )
            {
                case MotorWarningFlagID.DEndBearingOverTemperatureWarning:
                case MotorWarningFlagID.NEndBearingOverTemperatureWarning:
                case MotorWarningFlagID.UWindingOverTemperatureWarning:
                case MotorWarningFlagID.VWindingOverTemperatureWarning:
                case MotorWarningFlagID.WWindingOverTemperatureWarning:
                case MotorWarningFlagID.DEndBearingPt100Invalid:
                case MotorWarningFlagID.NEndBearingPt100Invalid:
                case MotorWarningFlagID.UWindingPt100Invalid:
                case MotorWarningFlagID.VWindingPt100Invalid:
                case MotorWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.GensetWarningFlagID myGensetWarningFlagID )
        {
            switch ( myGensetWarningFlagID )
            {
                case GensetWarningFlagID.UWindingOverTemperatureWarning:
                case GensetWarningFlagID.VWindingOverTemperatureWarning:
                case GensetWarningFlagID.WWindingOverTemperatureWarning:
                case GensetWarningFlagID.UWindingPt100Invalid:
                case GensetWarningFlagID.VWindingPt100Invalid:
                case GensetWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.GensetWarningFlagID myGensetWarningFlagID )
        {
            switch ( myGensetWarningFlagID )
            {
                case GensetWarningFlagID.UWindingOverTemperatureWarning:
                case GensetWarningFlagID.VWindingOverTemperatureWarning:
                case GensetWarningFlagID.WWindingOverTemperatureWarning:
                case GensetWarningFlagID.UWindingPt100Invalid:
                case GensetWarningFlagID.VWindingPt100Invalid:
                case GensetWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.TransformerWarningFlagID myTransformerWarningFlagID )
        {
            switch ( myTransformerWarningFlagID )
            {
                case TransformerWarningFlagID.FilterOverTemperatureWarning:
                case TransformerWarningFlagID.UWindingOverTemperatureWarning:
                case TransformerWarningFlagID.VWindingOverTemperatureWarning:
                case TransformerWarningFlagID.WWindingOverTemperatureWarning:
                case TransformerWarningFlagID.FilterPt100Invalid:
                case TransformerWarningFlagID.UWindingPt100Invalid:
                case TransformerWarningFlagID.VWindingPt100Invalid:
                case TransformerWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.TransformerWarningFlagID myTransformerWarningFlagID )
        {
            switch ( myTransformerWarningFlagID )
            {
                case TransformerWarningFlagID.FilterOverTemperatureWarning:
                case TransformerWarningFlagID.UWindingOverTemperatureWarning:
                case TransformerWarningFlagID.VWindingOverTemperatureWarning:
                case TransformerWarningFlagID.WWindingOverTemperatureWarning:
                case TransformerWarningFlagID.FilterPt100Invalid:
                case TransformerWarningFlagID.UWindingPt100Invalid:
                case TransformerWarningFlagID.VWindingPt100Invalid:
                case TransformerWarningFlagID.WWindingPt100Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2ConverterState myV2ConverterState )
        {
            switch ( myV2ConverterState )
            {
                case V2ConverterState.NotRunning:
                case V2ConverterState.Running:
                case V2ConverterState.Tripped:
                case V2ConverterState.CommunicationLoss:
                case V2ConverterState.CommunicationInitializing:
                case V2ConverterState.CommunicationError:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2ConverterState myV2ConverterState )
        {
            switch ( myV2ConverterState )
            {
                case V2ConverterState.NotRunning:
                case V2ConverterState.Running:
                case V2ConverterState.Tripped:
                case V2ConverterState.CommunicationLoss:
                case V2ConverterState.CommunicationInitializing:
                case V2ConverterState.CommunicationError:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2StoreModuleState myV2StoreModuleState )
        {
            switch ( myV2StoreModuleState )
            {
                case V2StoreModuleState.ConverterStarting:
                case V2StoreModuleState.ConverterStopping:
                case V2StoreModuleState.ESSStarting:
                case V2StoreModuleState.ESSStopping:
                case V2StoreModuleState.Offline:
                case V2StoreModuleState.ReadyToStart:
                case V2StoreModuleState.Online:
                case V2StoreModuleState.LimitRampDownWait:
                case V2StoreModuleState.Tripped:
                case V2StoreModuleState.Standby:
                case V2StoreModuleState.LimitRampDownWaitForStandby:
                case V2StoreModuleState.ConverterStoppingForStandby:
                case V2StoreModuleState.ConverterStartingFromStandby:
                case V2StoreModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2StoreModuleState myV2StoreModuleState )
        {
            switch ( myV2StoreModuleState )
            {
                case V2StoreModuleState.ConverterStarting:
                case V2StoreModuleState.ConverterStopping:
                case V2StoreModuleState.ESSStarting:
                case V2StoreModuleState.ESSStopping:
                case V2StoreModuleState.Offline:
                case V2StoreModuleState.ReadyToStart:
                case V2StoreModuleState.Online:
                case V2StoreModuleState.LimitRampDownWait:
                case V2StoreModuleState.Tripped:
                case V2StoreModuleState.Standby:
                case V2StoreModuleState.LimitRampDownWaitForStandby:
                case V2StoreModuleState.ConverterStoppingForStandby:
                case V2StoreModuleState.ConverterStartingFromStandby:
                case V2StoreModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID )
        {
            switch ( myV2DCDCConverterStatusFlagID )
            {
                case V2DCDCConverterStatusFlagID.Running:
                case V2DCDCConverterStatusFlagID.ReadyToRun:
                case V2DCDCConverterStatusFlagID.Tripped:
                case V2DCDCConverterStatusFlagID.CommunicationOK:
                case V2DCDCConverterStatusFlagID.FuseOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID )
        {
            switch ( myV2DCDCConverterStatusFlagID )
            {
                case V2DCDCConverterStatusFlagID.Running:
                case V2DCDCConverterStatusFlagID.ReadyToRun:
                case V2DCDCConverterStatusFlagID.Tripped:
                case V2DCDCConverterStatusFlagID.CommunicationOK:
                case V2DCDCConverterStatusFlagID.FuseOK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID )
        {
            switch ( myV2DCDCConverterFaultFlagID )
            {
                case V2DCDCConverterFaultFlagID.ACOvercurrent:
                case V2DCDCConverterFaultFlagID.DCOvervoltage:
                case V2DCDCConverterFaultFlagID.DCUndervoltage:
                case V2DCDCConverterFaultFlagID.OverTemperature:
                case V2DCDCConverterFaultFlagID.EmergencyStop:
                case V2DCDCConverterFaultFlagID.ShortCircuit:
                case V2DCDCConverterFaultFlagID.HardwareFault:
                case V2DCDCConverterFaultFlagID.FirmwareFault:
                case V2DCDCConverterFaultFlagID.InductorUTemperatureFault:
                case V2DCDCConverterFaultFlagID.InductorVTemperatureFault:
                case V2DCDCConverterFaultFlagID.InductorWTemperatureFault:
                case V2DCDCConverterFaultFlagID.ConverterUnexpectedStop:
                case V2DCDCConverterFaultFlagID.FuseNotOK:
                case V2DCDCConverterFaultFlagID.Tripped:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID )
        {
            switch ( myV2DCDCConverterFaultFlagID )
            {
                case V2DCDCConverterFaultFlagID.ACOvercurrent:
                case V2DCDCConverterFaultFlagID.DCOvervoltage:
                case V2DCDCConverterFaultFlagID.DCUndervoltage:
                case V2DCDCConverterFaultFlagID.OverTemperature:
                case V2DCDCConverterFaultFlagID.EmergencyStop:
                case V2DCDCConverterFaultFlagID.ShortCircuit:
                case V2DCDCConverterFaultFlagID.HardwareFault:
                case V2DCDCConverterFaultFlagID.FirmwareFault:
                case V2DCDCConverterFaultFlagID.InductorUTemperatureFault:
                case V2DCDCConverterFaultFlagID.InductorVTemperatureFault:
                case V2DCDCConverterFaultFlagID.InductorWTemperatureFault:
                case V2DCDCConverterFaultFlagID.ConverterUnexpectedStop:
                case V2DCDCConverterFaultFlagID.FuseNotOK:
                case V2DCDCConverterFaultFlagID.Tripped:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID )
        {
            switch ( myV2DCDCConverterWarningFlagID )
            {
                case V2DCDCConverterWarningFlagID.BaseplateTemperatureWarning:
                case V2DCDCConverterWarningFlagID.CommunicationTimeout:
                case V2DCDCConverterWarningFlagID.InductorUOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorVOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorWOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorUPt100Invalid:
                case V2DCDCConverterWarningFlagID.InductorVPt100Invalid:
                case V2DCDCConverterWarningFlagID.InductorWPt100Invalid:
                case V2DCDCConverterWarningFlagID.JunctionTemperatureWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID )
        {
            switch ( myV2DCDCConverterWarningFlagID )
            {
                case V2DCDCConverterWarningFlagID.BaseplateTemperatureWarning:
                case V2DCDCConverterWarningFlagID.CommunicationTimeout:
                case V2DCDCConverterWarningFlagID.InductorUOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorVOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorWOverTemperature:
                case V2DCDCConverterWarningFlagID.InductorUPt100Invalid:
                case V2DCDCConverterWarningFlagID.InductorVPt100Invalid:
                case V2DCDCConverterWarningFlagID.InductorWPt100Invalid:
                case V2DCDCConverterWarningFlagID.JunctionTemperatureWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID )
        {
            switch ( myBatteryStringGroupStatusFlagID )
            {
                case BatteryStringGroupStatusFlagID.BatteryFuseOK:
                case BatteryStringGroupStatusFlagID.CircuitBreakerClosed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID )
        {
            switch ( myBatteryStringGroupStatusFlagID )
            {
                case BatteryStringGroupStatusFlagID.BatteryFuseOK:
                case BatteryStringGroupStatusFlagID.CircuitBreakerClosed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID )
        {
            switch ( myBatteryStringGroupWarningFlagID )
            {
                case BatteryStringGroupWarningFlagID.CommunicationTimeout:
                case BatteryStringGroupWarningFlagID.SOCLow:
                case BatteryStringGroupWarningFlagID.SOCLowLow:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID )
        {
            switch ( myBatteryStringGroupWarningFlagID )
            {
                case BatteryStringGroupWarningFlagID.CommunicationTimeout:
                case BatteryStringGroupWarningFlagID.SOCLow:
                case BatteryStringGroupWarningFlagID.SOCLowLow:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID )
        {
            switch ( myBatteryStringGroupFaultFlagID )
            {
                case BatteryStringGroupFaultFlagID.BatteryFuseNotOK:
                case BatteryStringGroupFaultFlagID.Tripped:
                case BatteryStringGroupFaultFlagID.UnexpectedStop:
                case BatteryStringGroupFaultFlagID.EmergencyStop:
                case BatteryStringGroupFaultFlagID.ConnectionBoxCircuitBreakerTripped:
                case BatteryStringGroupFaultFlagID.CircuitBreakerUnexpectedlyOpenedWhileRunning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID )
        {
            switch ( myBatteryStringGroupFaultFlagID )
            {
                case BatteryStringGroupFaultFlagID.BatteryFuseNotOK:
                case BatteryStringGroupFaultFlagID.Tripped:
                case BatteryStringGroupFaultFlagID.UnexpectedStop:
                case BatteryStringGroupFaultFlagID.EmergencyStop:
                case BatteryStringGroupFaultFlagID.ConnectionBoxCircuitBreakerTripped:
                case BatteryStringGroupFaultFlagID.CircuitBreakerUnexpectedlyOpenedWhileRunning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.HotelModuleState myHotelModuleState )
        {
            switch ( myHotelModuleState )
            {
                case HotelModuleState.Offline:
                case HotelModuleState.ReadyToStart:
                case HotelModuleState.StartingInGridMode:
                case HotelModuleState.StartingInShoreMode:
                case HotelModuleState.OnlineInGridMode:
                case HotelModuleState.OnlineInShoreMode:
                case HotelModuleState.StoppingInShoreMode:
                case HotelModuleState.StoppingInGridMode:
                case HotelModuleState.Tripped:
                case HotelModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.HotelModuleState myHotelModuleState )
        {
            switch ( myHotelModuleState )
            {
                case HotelModuleState.Offline:
                case HotelModuleState.ReadyToStart:
                case HotelModuleState.StartingInGridMode:
                case HotelModuleState.StartingInShoreMode:
                case HotelModuleState.OnlineInGridMode:
                case HotelModuleState.OnlineInShoreMode:
                case HotelModuleState.StoppingInShoreMode:
                case HotelModuleState.StoppingInGridMode:
                case HotelModuleState.Tripped:
                case HotelModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PropulsionModuleState myPropulsionModuleState )
        {
            switch ( myPropulsionModuleState )
            {
                case PropulsionModuleState.Offline:
                case PropulsionModuleState.ReadyToStart:
                case PropulsionModuleState.Running:
                case PropulsionModuleState.Tripped:
                case PropulsionModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PropulsionModuleState myPropulsionModuleState )
        {
            switch ( myPropulsionModuleState )
            {
                case PropulsionModuleState.Offline:
                case PropulsionModuleState.ReadyToStart:
                case PropulsionModuleState.Running:
                case PropulsionModuleState.Tripped:
                case PropulsionModuleState.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID myModuleResetCommandFlagID )
        {
            switch ( myModuleResetCommandFlagID )
            {
                case ModuleResetCommandFlagID.Reset:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID myModuleResetCommandFlagID )
        {
            switch ( myModuleResetCommandFlagID )
            {
                case ModuleResetCommandFlagID.Reset:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ModeResetCommand myModeResetCommand )
        {
            switch ( myModeResetCommand )
            {
                case ModeResetCommand.NoAction:
                case ModeResetCommand.ModeReset:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ModeResetCommand myModeResetCommand )
        {
            switch ( myModeResetCommand )
            {
                case ModeResetCommand.NoAction:
                case ModeResetCommand.ModeReset:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID myModuleManualCommandFlagID )
        {
            switch ( myModuleManualCommandFlagID )
            {
                case ModuleManualCommandFlagID.ManualControl:
                case ModuleManualCommandFlagID.Start:
                case ModuleManualCommandFlagID.Stop:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID myModuleManualCommandFlagID )
        {
            switch ( myModuleManualCommandFlagID )
            {
                case ModuleManualCommandFlagID.ManualControl:
                case ModuleManualCommandFlagID.Start:
                case ModuleManualCommandFlagID.Stop:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.GensetInverterSubSections myGensetInverterSubSections )
        {
            switch ( myGensetInverterSubSections )
            {
                case GensetInverterSubSections.Binding:
                case GensetInverterSubSections.InverterLayout1:
                case GensetInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.GensetInverterSubSections myGensetInverterSubSections )
        {
            switch ( myGensetInverterSubSections )
            {
                case GensetInverterSubSections.Binding:
                case GensetInverterSubSections.InverterLayout1:
                case GensetInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections myPropulsionInverterSubSections )
        {
            switch ( myPropulsionInverterSubSections )
            {
                case PropulsionInverterSubSections.Binding:
                case PropulsionInverterSubSections.InverterLayout1:
                case PropulsionInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections myPropulsionInverterSubSections )
        {
            switch ( myPropulsionInverterSubSections )
            {
                case PropulsionInverterSubSections.Binding:
                case PropulsionInverterSubSections.InverterLayout1:
                case PropulsionInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.HouseInverterSubSections myHouseInverterSubSections )
        {
            switch ( myHouseInverterSubSections )
            {
                case HouseInverterSubSections.Binding:
                case HouseInverterSubSections.InverterLayout1:
                case HouseInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.HouseInverterSubSections myHouseInverterSubSections )
        {
            switch ( myHouseInverterSubSections )
            {
                case HouseInverterSubSections.Binding:
                case HouseInverterSubSections.InverterLayout1:
                case HouseInverterSubSections.InverterLayout2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.FilterSubSections myFilterSubSections )
        {
            switch ( myFilterSubSections )
            {
                case FilterSubSections.Binding:
                case FilterSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.FilterSubSections myFilterSubSections )
        {
            switch ( myFilterSubSections )
            {
                case FilterSubSections.Binding:
                case FilterSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.DCDCConverterSubSections myDCDCConverterSubSections )
        {
            switch ( myDCDCConverterSubSections )
            {
                case DCDCConverterSubSections.Binding:
                case DCDCConverterSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.DCDCConverterSubSections myDCDCConverterSubSections )
        {
            switch ( myDCDCConverterSubSections )
            {
                case DCDCConverterSubSections.Binding:
                case DCDCConverterSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections myBatteryStringGroupSubSections )
        {
            switch ( myBatteryStringGroupSubSections )
            {
                case BatteryStringGroupSubSections.Binding:
                case BatteryStringGroupSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections myBatteryStringGroupSubSections )
        {
            switch ( myBatteryStringGroupSubSections )
            {
                case BatteryStringGroupSubSections.Binding:
                case BatteryStringGroupSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    public enum V1ConverterStatusFlagID : uint
    {
        [Description("Running")]
        // 0x0
        Running = 0,
        [Description("Tripped")]
        Tripped = 1,
        [Description("Local Control")]
        LocalControl = 2,
        [Description("CAN Failure")]
        CANFailure = 3,
    };

    public static class V1ConverterStatusFlagIDExtensions
    {
        public static string ToString(this V1ConverterStatusFlagID entry)
        {
            switch (entry)
            {
                case V1ConverterStatusFlagID.Running:
                    return "Running";
                case V1ConverterStatusFlagID.Tripped:
                    return "Tripped";
                case V1ConverterStatusFlagID.LocalControl:
                    return "Local Control";
                case V1ConverterStatusFlagID.CANFailure:
                    return "CAN Failure";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V1ModuleState : uint
    {
        [Description("Initializing")]
        // 0x0
        Initializing = 0,
        [Description("Offline")]
        Offline = 1,
        [Description("Pending Online")]
        PendingOnline = 2,
        [Description("Online")]
        Online = 3,
        [Description("Pending Offline")]
        PendingOffline = 4,
        [Description("Tripped")]
        Tripped = 5,
        [Description("App Error")]
        AppError = 6,
    };

    public static class V1ModuleStateExtensions
    {
        public static string ToString(this V1ModuleState entry)
        {
            switch (entry)
            {
                case V1ModuleState.Initializing:
                    return "Initializing";
                case V1ModuleState.Offline:
                    return "Offline";
                case V1ModuleState.PendingOnline:
                    return "Pending Online";
                case V1ModuleState.Online:
                    return "Online";
                case V1ModuleState.PendingOffline:
                    return "Pending Offline";
                case V1ModuleState.Tripped:
                    return "Tripped";
                case V1ModuleState.AppError:
                    return "App Error";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum InverterFault1FlagID : uint
    {
        [Description("Inverter Fault")]
        // 0x0
        InverterFault = 0,
        [Description("Sub-System Initialization Fault")]
        // 0x2
        SubSystemInitializationFault = 2,
        [Description("Sub-System Go To Online Timeout Fault")]
        // 0x3
        SubSystemGoToOnlineTimeoutFault = 3,
        [Description("Inverter Start Timeout Fault")]
        // 0x4
        InverterStartTimeoutFault = 4,
        [Description("Motor D-End Bearing Over-Temperature Fault")]
        // 0x6
        MotorDEndBearingOverTemperatureFault = 6,
        [Description("Motor N-End Bearing Over-Temperature Fault")]
        // 0x7
        MotorNEndBearingOverTemperatureFault = 7,
    };

    public static class InverterFault1FlagIDExtensions
    {
        public static string ToString(this InverterFault1FlagID entry)
        {
            switch (entry)
            {
                case InverterFault1FlagID.InverterFault:
                    return "Inverter Fault";
                case InverterFault1FlagID.SubSystemInitializationFault:
                    return "Sub-System Initialization Fault";
                case InverterFault1FlagID.SubSystemGoToOnlineTimeoutFault:
                    return "Sub-System Go To Online Timeout Fault";
                case InverterFault1FlagID.InverterStartTimeoutFault:
                    return "Inverter Start Timeout Fault";
                case InverterFault1FlagID.MotorDEndBearingOverTemperatureFault:
                    return "Motor D-End Bearing Over-Temperature Fault";
                case InverterFault1FlagID.MotorNEndBearingOverTemperatureFault:
                    return "Motor N-End Bearing Over-Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum InverterFault2FlagID : uint
    {
        [Description("Inverter Over-Current Fault HW")]
        // 0x0
        InverterOverCurrentFaultHW = 0,
        [Description("Inverter Over-Voltage Fault HW")]
        // 0x1
        InverterOverVoltageFaultHW = 1,
        [Description("Inverter Short Circuit Fault")]
        // 0x2
        InverterShortCircuitFault = 2,
        [Description("Inverter IGBT Fault")]
        // 0x3
        InverterIGBTFault = 3,
        [Description("Inverter Over-Temperature Fault")]
        // 0x4
        InverterOverTemperatureFault = 4,
        [Description("Inverter Over-Current Fault SW")]
        // 0x5
        InverterOverCurrentFaultSW = 5,
        [Description("Inverter Over-Voltage Fault SW")]
        // 0x6
        InverterOverVoltageFaultSW = 6,
        [Description("Inverter Over-Speed Fault")]
        // 0x7
        InverterOverSpeedFault = 7,
        [Description("Inverter Over-Frequency Fault")]
        // 0x8
        InverterOverFrequencyFault = 8,
        [Description("Inverter Emergency Stop")]
        // 0x9
        InverterEmergencyStop = 9,
        [Description("Inverter Software Fault")]
        // 0xa
        InverterSoftwareFault = 10,
        [Description("Motor Winding Over-Temperature Fault")]
        // 0xb
        MotorWindingOverTemperatureFault = 11,
        [Description("Inverter DC-Link Under-Voltage Fault")]
        // 0xc
        InverterDCLinkUnderVoltageFault = 12,
    };

    public static class InverterFault2FlagIDExtensions
    {
        public static string ToString(this InverterFault2FlagID entry)
        {
            switch (entry)
            {
                case InverterFault2FlagID.InverterOverCurrentFaultHW:
                    return "Inverter Over-Current Fault HW";
                case InverterFault2FlagID.InverterOverVoltageFaultHW:
                    return "Inverter Over-Voltage Fault HW";
                case InverterFault2FlagID.InverterShortCircuitFault:
                    return "Inverter Short Circuit Fault";
                case InverterFault2FlagID.InverterIGBTFault:
                    return "Inverter IGBT Fault";
                case InverterFault2FlagID.InverterOverTemperatureFault:
                    return "Inverter Over-Temperature Fault";
                case InverterFault2FlagID.InverterOverCurrentFaultSW:
                    return "Inverter Over-Current Fault SW";
                case InverterFault2FlagID.InverterOverVoltageFaultSW:
                    return "Inverter Over-Voltage Fault SW";
                case InverterFault2FlagID.InverterOverSpeedFault:
                    return "Inverter Over-Speed Fault";
                case InverterFault2FlagID.InverterOverFrequencyFault:
                    return "Inverter Over-Frequency Fault";
                case InverterFault2FlagID.InverterEmergencyStop:
                    return "Inverter Emergency Stop";
                case InverterFault2FlagID.InverterSoftwareFault:
                    return "Inverter Software Fault";
                case InverterFault2FlagID.MotorWindingOverTemperatureFault:
                    return "Motor Winding Over-Temperature Fault";
                case InverterFault2FlagID.InverterDCLinkUnderVoltageFault:
                    return "Inverter DC-Link Under-Voltage Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V1InverterWarningFlagID : uint
    {
        [Description("Motor Winding Over-Temperature Warning")]
        // 0x0
        MotorWindingOverTemperatureWarning = 0,
        [Description("Inverter Over-Temperature Warning")]
        // 0x1
        InverterOverTemperatureWarning = 1,
        [Description("Motor D-End Bearing Over-Temperature Warning")]
        // 0x3
        MotorDEndBearingOverTemperatureWarning = 3,
        [Description("Motor N-End Bearing Over-Temperature Warning")]
        // 0x4
        MotorNEndBearingOverTemperatureWarning = 4,
        [Description("Inverter CAN Communication Timeout Warning")]
        // 0x7
        InverterCANCommunicationTimeoutWarning = 7,
        [Description("Inverter Power Limited Warning")]
        // 0x8
        InverterPowerLimitedWarning = 8,
    };

    public static class V1InverterWarningFlagIDExtensions
    {
        public static string ToString(this V1InverterWarningFlagID entry)
        {
            switch (entry)
            {
                case V1InverterWarningFlagID.MotorWindingOverTemperatureWarning:
                    return "Motor Winding Over-Temperature Warning";
                case V1InverterWarningFlagID.InverterOverTemperatureWarning:
                    return "Inverter Over-Temperature Warning";
                case V1InverterWarningFlagID.MotorDEndBearingOverTemperatureWarning:
                    return "Motor D-End Bearing Over-Temperature Warning";
                case V1InverterWarningFlagID.MotorNEndBearingOverTemperatureWarning:
                    return "Motor N-End Bearing Over-Temperature Warning";
                case V1InverterWarningFlagID.InverterCANCommunicationTimeoutWarning:
                    return "Inverter CAN Communication Timeout Warning";
                case V1InverterWarningFlagID.InverterPowerLimitedWarning:
                    return "Inverter Power Limited Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EnergyStorageSystemFaultFlagID : uint
    {
        [Description("Battery Converter Fault")]
        // 0x0
        BatteryConverterFault = 0,
        [Description("Battery Fault")]
        // 0x1
        BatteryFault = 1,
        [Description("Battery Subsystem Initialization Fault")]
        // 0x3
        BatterySubsystemInitializationFault = 3,
        [Description("Battery Go To Online Timeout Fault")]
        // 0x6
        BatteryGoToOnlineTimeoutFault = 6,
    };

    public static class EnergyStorageSystemFaultFlagIDExtensions
    {
        public static string ToString(this EnergyStorageSystemFaultFlagID entry)
        {
            switch (entry)
            {
                case EnergyStorageSystemFaultFlagID.BatteryConverterFault:
                    return "Battery Converter Fault";
                case EnergyStorageSystemFaultFlagID.BatteryFault:
                    return "Battery Fault";
                case EnergyStorageSystemFaultFlagID.BatterySubsystemInitializationFault:
                    return "Battery Subsystem Initialization Fault";
                case EnergyStorageSystemFaultFlagID.BatteryGoToOnlineTimeoutFault:
                    return "Battery Go To Online Timeout Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EnergyStorageSystemWarningFlagID : uint
    {
        [Description("Battery Communication Timeout Warning")]
        // 0x0
        BatteryCommunicationTimeoutWarning = 0,
        [Description("Battery Converter CAN Communication Timeout Warning")]
        // 0x1
        BatteryConverterCANCommunicationTimeoutWarning = 1,
        [Description("Battery Filter Coil Pack Over-Temperature Warning")]
        // 0x3
        BatteryFilterCoilPackOverTemperatureWarning = 3,
        [Description("Battery Converter Over-Temperature Warning")]
        // 0x4
        BatteryConverterOverTemperatureWarning = 4,
        [Description("Battery Temperature Warning")]
        // 0x7
        BatteryTemperatureWarning = 7,
        [Description("Battery Over-Current Warning")]
        // 0x8
        BatteryOverCurrentWarning = 8,
        [Description("Battery Over-Voltage Warning")]
        // 0xa
        BatteryOverVoltageWarning = 10,
    };

    public static class EnergyStorageSystemWarningFlagIDExtensions
    {
        public static string ToString(this EnergyStorageSystemWarningFlagID entry)
        {
            switch (entry)
            {
                case EnergyStorageSystemWarningFlagID.BatteryCommunicationTimeoutWarning:
                    return "Battery Communication Timeout Warning";
                case EnergyStorageSystemWarningFlagID.BatteryConverterCANCommunicationTimeoutWarning:
                    return "Battery Converter CAN Communication Timeout Warning";
                case EnergyStorageSystemWarningFlagID.BatteryFilterCoilPackOverTemperatureWarning:
                    return "Battery Filter Coil Pack Over-Temperature Warning";
                case EnergyStorageSystemWarningFlagID.BatteryConverterOverTemperatureWarning:
                    return "Battery Converter Over-Temperature Warning";
                case EnergyStorageSystemWarningFlagID.BatteryTemperatureWarning:
                    return "Battery Temperature Warning";
                case EnergyStorageSystemWarningFlagID.BatteryOverCurrentWarning:
                    return "Battery Over-Current Warning";
                case EnergyStorageSystemWarningFlagID.BatteryOverVoltageWarning:
                    return "Battery Over-Voltage Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum DCLinkStatusFlagID : uint
    {
        [Description("DC-Link Up")]
        // 0x4
        DCLinkUp = 4,
    };

    public static class DCLinkStatusFlagIDExtensions
    {
        public static string ToString(this DCLinkStatusFlagID entry)
        {
            switch (entry)
            {
                case DCLinkStatusFlagID.DCLinkUp:
                    return "DC-Link Up";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum DCLinkWarningFlagID : uint
    {
        [Description("Warning")]
        // 0x0
        Warning = 0,
        [Description("Insulation Fault")]
        InsulationFault = 1,
    };

    public static class DCLinkWarningFlagIDExtensions
    {
        public static string ToString(this DCLinkWarningFlagID entry)
        {
            switch (entry)
            {
                case DCLinkWarningFlagID.Warning:
                    return "Warning";
                case DCLinkWarningFlagID.InsulationFault:
                    return "Insulation Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModeStatusFlagID : uint
    {
        [Description("Off")]
        // 0x0
        Off = 0,
        [Description("Diesel-Electric")]
        DieselElectric = 1,
        [Description("Hybrid")]
        Hybrid = 2,
        [Description("Electric")]
        Electric = 3,
        [Description("Shore-Charging")]
        ShoreCharging = 4,
    };

    public static class ModeStatusFlagIDExtensions
    {
        public static string ToString(this ModeStatusFlagID entry)
        {
            switch (entry)
            {
                case ModeStatusFlagID.Off:
                    return "Off";
                case ModeStatusFlagID.DieselElectric:
                    return "Diesel-Electric";
                case ModeStatusFlagID.Hybrid:
                    return "Hybrid";
                case ModeStatusFlagID.Electric:
                    return "Electric";
                case ModeStatusFlagID.ShoreCharging:
                    return "Shore-Charging";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VesselStatus1FlagID : uint
    {
        [Description("Mode Timeout")]
        // 0x4
        ModeTimeout = 4,
    };

    public static class VesselStatus1FlagIDExtensions
    {
        public static string ToString(this VesselStatus1FlagID entry)
        {
            switch (entry)
            {
                case VesselStatus1FlagID.ModeTimeout:
                    return "Mode Timeout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V1ConverterFaultFlagID : uint
    {
        [Description("Converter Over-Current Fault HW")]
        // 0x0
        ConverterOverCurrentFaultHW = 0,
        [Description("Converter Over-Voltage Fault HW")]
        // 0x1
        ConverterOverVoltageFaultHW = 1,
        [Description("Converter Short Circuit Fault")]
        // 0x2
        ConverterShortCircuitFault = 2,
        [Description("Converter IGBT Fault")]
        // 0x3
        ConverterIGBTFault = 3,
        [Description("Converter Over-Temperature Fault")]
        // 0x4
        ConverterOverTemperatureFault = 4,
        [Description("Converter Over-Current Fault SW")]
        // 0x5
        ConverterOverCurrentFaultSW = 5,
        [Description("Converter Over-Voltage Fault SW")]
        // 0x6
        ConverterOverVoltageFaultSW = 6,
        [Description("Converter Emergency Stop")]
        // 0x9
        ConverterEmergencyStop = 9,
        [Description("Converter Software Fault")]
        // 0xa
        ConverterSoftwareFault = 10,
        [Description("Filter Coil Pack Over-Temperature Fault")]
        // 0xb
        FilterCoilPackOverTemperatureFault = 11,
    };

    public static class V1ConverterFaultFlagIDExtensions
    {
        public static string ToString(this V1ConverterFaultFlagID entry)
        {
            switch (entry)
            {
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultHW:
                    return "Converter Over-Current Fault HW";
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultHW:
                    return "Converter Over-Voltage Fault HW";
                case V1ConverterFaultFlagID.ConverterShortCircuitFault:
                    return "Converter Short Circuit Fault";
                case V1ConverterFaultFlagID.ConverterIGBTFault:
                    return "Converter IGBT Fault";
                case V1ConverterFaultFlagID.ConverterOverTemperatureFault:
                    return "Converter Over-Temperature Fault";
                case V1ConverterFaultFlagID.ConverterOverCurrentFaultSW:
                    return "Converter Over-Current Fault SW";
                case V1ConverterFaultFlagID.ConverterOverVoltageFaultSW:
                    return "Converter Over-Voltage Fault SW";
                case V1ConverterFaultFlagID.ConverterEmergencyStop:
                    return "Converter Emergency Stop";
                case V1ConverterFaultFlagID.ConverterSoftwareFault:
                    return "Converter Software Fault";
                case V1ConverterFaultFlagID.FilterCoilPackOverTemperatureFault:
                    return "Filter Coil Pack Over-Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PropulsionMode : uint
    {
        [Description("Unknown")]
        // 0x0
        Unknown = 0,
        [Description("Prop Off")]
        PropOff = 1,
        [Description("Prop PTI")]
        PropPTI = 2,
        [Description("Prop PTO")]
        PropPTO = 3,
        [Description("Prop PTI Boost")]
        PropPTIBoost = 4,
    };

    public static class PropulsionModeExtensions
    {
        public static string ToString(this PropulsionMode entry)
        {
            switch (entry)
            {
                case PropulsionMode.Unknown:
                    return "Unknown";
                case PropulsionMode.PropOff:
                    return "Prop Off";
                case PropulsionMode.PropPTI:
                    return "Prop PTI";
                case PropulsionMode.PropPTO:
                    return "Prop PTO";
                case PropulsionMode.PropPTIBoost:
                    return "Prop PTI Boost";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AllowedPropulsionModesFlagID : uint
    {
        [Description("Prop Off")]
        // 0x0
        PropOff = 0,
        [Description("Prop PTI")]
        PropPTI = 1,
        [Description("Prop PTO")]
        PropPTO = 2,
        [Description("Prop PTI Boost")]
        PropPTIBoost = 3,
    };

    public static class AllowedPropulsionModesFlagIDExtensions
    {
        public static string ToString(this AllowedPropulsionModesFlagID entry)
        {
            switch (entry)
            {
                case AllowedPropulsionModesFlagID.PropOff:
                    return "Prop Off";
                case AllowedPropulsionModesFlagID.PropPTI:
                    return "Prop PTI";
                case AllowedPropulsionModesFlagID.PropPTO:
                    return "Prop PTO";
                case AllowedPropulsionModesFlagID.PropPTIBoost:
                    return "Prop PTI Boost";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VesselRequirementsFlagID : uint
    {
        [Description("Cooling Flow Not OK")]
        // 0x0
        CoolingFlowNotOK = 0,
        [Description("Reference Not At Zero")]
        ReferenceNotAtZero = 1,
        [Description("AC Isolators Open")]
        ACIsolatorsOpen = 2,
        [Description("Fuses Not OK")]
        FusesNotOK = 3,
    };

    public static class VesselRequirementsFlagIDExtensions
    {
        public static string ToString(this VesselRequirementsFlagID entry)
        {
            switch (entry)
            {
                case VesselRequirementsFlagID.CoolingFlowNotOK:
                    return "Cooling Flow Not OK";
                case VesselRequirementsFlagID.ReferenceNotAtZero:
                    return "Reference Not At Zero";
                case VesselRequirementsFlagID.ACIsolatorsOpen:
                    return "AC Isolators Open";
                case VesselRequirementsFlagID.FusesNotOK:
                    return "Fuses Not OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PropulsionStateFlagID : uint
    {
        [Description("Propulsion Off")]
        // 0x0
        PropulsionOff = 0,
        [Description("Propulsion Running")]
        PropulsionRunning = 1,
        [Description("Propulsion Transitioning")]
        PropulsionTransitioning = 2,
        [Description("Propulsion Failed")]
        PropulsionFailed = 3,
    };

    public static class PropulsionStateFlagIDExtensions
    {
        public static string ToString(this PropulsionStateFlagID entry)
        {
            switch (entry)
            {
                case PropulsionStateFlagID.PropulsionOff:
                    return "Propulsion Off";
                case PropulsionStateFlagID.PropulsionRunning:
                    return "Propulsion Running";
                case PropulsionStateFlagID.PropulsionTransitioning:
                    return "Propulsion Transitioning";
                case PropulsionStateFlagID.PropulsionFailed:
                    return "Propulsion Failed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryConnectionMode : uint
    {
        [Description("Unknown")]
        // 0x0
        Unknown = 0,
        [Description("Discharge")]
        Discharge = 1,
        [Description("Charge")]
        Charge = 2,
    };

    public static class BatteryConnectionModeExtensions
    {
        public static string ToString(this BatteryConnectionMode entry)
        {
            switch (entry)
            {
                case BatteryConnectionMode.Unknown:
                    return "Unknown";
                case BatteryConnectionMode.Discharge:
                    return "Discharge";
                case BatteryConnectionMode.Charge:
                    return "Charge";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PowerplantNotificationFlagID : uint
    {
        [Description("Automatic Generator Start Deactivated")]
        // 0x0
        AutomaticGeneratorStartDeactivated = 0,
        [Description("Automatic Generator Start Because Battery Is Not Available")]
        AutomaticGeneratorStartBecauseBatteryIsNotAvailable = 1,
        [Description("Automatic Generator Start Because Low Battery SOC")]
        AutomaticGeneratorStartBecauseLowBatterySOC = 2,
    };

    public static class PowerplantNotificationFlagIDExtensions
    {
        public static string ToString(this PowerplantNotificationFlagID entry)
        {
            switch (entry)
            {
                case PowerplantNotificationFlagID.AutomaticGeneratorStartDeactivated:
                    return "Automatic Generator Start Deactivated";
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseBatteryIsNotAvailable:
                    return "Automatic Generator Start Because Battery Is Not Available";
                case PowerplantNotificationFlagID.AutomaticGeneratorStartBecauseLowBatterySOC:
                    return "Automatic Generator Start Because Low Battery SOC";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ManualEnableFlagID : uint
    {
        [Description("Enable Powerplant")]
        // 0x0
        EnablePowerplant = 0,
    };

    public static class ManualEnableFlagIDExtensions
    {
        public static string ToString(this ManualEnableFlagID entry)
        {
            switch (entry)
            {
                case ManualEnableFlagID.EnablePowerplant:
                    return "Enable Powerplant";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ManualDisableFlagID : uint
    {
        [Description("Disable Powerplant")]
        // 0x0
        DisablePowerplant = 0,
    };

    public static class ManualDisableFlagIDExtensions
    {
        public static string ToString(this ManualDisableFlagID entry)
        {
            switch (entry)
            {
                case ManualDisableFlagID.DisablePowerplant:
                    return "Disable Powerplant";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FuseStatusFlagID : uint
    {
        [Description("SB Prop Inverter Fuse Status")]
        // 0x0
        SBPropInverterFuseStatus = 0,
        [Description("PS Prop Inverter Fuse Status")]
        PSPropInverterFuseStatus = 1,
        [Description("Cooler Fuse Status")]
        CoolerFuseStatus = 2,
        [Description("Battery Fuse Status")]
        BatteryFuseStatus = 3,
    };

    public static class FuseStatusFlagIDExtensions
    {
        public static string ToString(this FuseStatusFlagID entry)
        {
            switch (entry)
            {
                case FuseStatusFlagID.SBPropInverterFuseStatus:
                    return "SB Prop Inverter Fuse Status";
                case FuseStatusFlagID.PSPropInverterFuseStatus:
                    return "PS Prop Inverter Fuse Status";
                case FuseStatusFlagID.CoolerFuseStatus:
                    return "Cooler Fuse Status";
                case FuseStatusFlagID.BatteryFuseStatus:
                    return "Battery Fuse Status";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FuseWarningsFlagID : uint
    {
        [Description("SB Outer Prop Inverter Fuse Not OK")]
        // 0x0
        SBOuterPropInverterFuseNotOK = 0,
        [Description("PS Outer Prop Inverter Fuse Not OK")]
        // 0x1
        PSOuterPropInverterFuseNotOK = 1,
        [Description("Cooler Fuse Not OK")]
        // 0x2
        CoolerFuseNotOK = 2,
        [Description("Battery Fuse Not OK")]
        // 0x4
        BatteryFuseNotOK = 4,
    };

    public static class FuseWarningsFlagIDExtensions
    {
        public static string ToString(this FuseWarningsFlagID entry)
        {
            switch (entry)
            {
                case FuseWarningsFlagID.SBOuterPropInverterFuseNotOK:
                    return "SB Outer Prop Inverter Fuse Not OK";
                case FuseWarningsFlagID.PSOuterPropInverterFuseNotOK:
                    return "PS Outer Prop Inverter Fuse Not OK";
                case FuseWarningsFlagID.CoolerFuseNotOK:
                    return "Cooler Fuse Not OK";
                case FuseWarningsFlagID.BatteryFuseNotOK:
                    return "Battery Fuse Not OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AlarmStatusFlagID : uint
    {
        [Description("Fault Active")]
        // 0x0
        FaultActive = 0,
        [Description("New Fault Pulse")]
        NewFaultPulse = 1,
        [Description("Warning Active")]
        WarningActive = 2,
        [Description("New Warning Pulse")]
        NewWarningPulse = 3,
    };

    public static class AlarmStatusFlagIDExtensions
    {
        public static string ToString(this AlarmStatusFlagID entry)
        {
            switch (entry)
            {
                case AlarmStatusFlagID.FaultActive:
                    return "Fault Active";
                case AlarmStatusFlagID.NewFaultPulse:
                    return "New Fault Pulse";
                case AlarmStatusFlagID.WarningActive:
                    return "Warning Active";
                case AlarmStatusFlagID.NewWarningPulse:
                    return "New Warning Pulse";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum IOWarningWord1FlagID : uint
    {
        [Description("IO Terminal Error")]
        // 0x0
        IOTerminalError = 0,
        [Description("Bus Bar Voltage Signal Invalid")]
        // 0x1
        BusBarVoltageSignalInvalid = 1,
        [Description("Generator Engine RPM Feedback Signal Invalid")]
        // 0x2
        GeneratorEngineRPMFeedbackSignalInvalid = 2,
        [Description("Energy Storage 0 Voltage Signal Invalid")]
        // 0x3
        EnergyStorage0VoltageSignalInvalid = 3,
        [Description("Energy Storage 1 Voltage Signal Invalid")]
        // 0x4
        EnergyStorage1VoltageSignalInvalid = 4,
        [Description("Energy Storage 2 Voltage Signal Invalid")]
        // 0x5
        EnergyStorage2VoltageSignalInvalid = 5,
        [Description("Energy Storage 3 Voltage Signal Invalid")]
        // 0x6
        EnergyStorage3VoltageSignalInvalid = 6,
        [Description("Energy Storage 4 Voltage Signal Invalid")]
        // 0x7
        EnergyStorage4VoltageSignalInvalid = 7,
        [Description("Energy Storage 5 Voltage Signal Invalid")]
        // 0x8
        EnergyStorage5VoltageSignalInvalid = 8,
        [Description("Energy Storage 6 Voltage Signal Invalid")]
        // 0x9
        EnergyStorage6VoltageSignalInvalid = 9,
        [Description("Energy Storage 7 Voltage Signal Invalid")]
        // 0xa
        EnergyStorage7VoltageSignalInvalid = 10,
        [Description("Energy Storage 8 Voltage Signal Invalid")]
        // 0xb
        EnergyStorage8VoltageSignalInvalid = 11,
        [Description("Energy Storage 9 Voltage Signal Invalid")]
        // 0xc
        EnergyStorage9VoltageSignalInvalid = 12,
        [Description("Energy Storage 10 Voltage Signal Invalid")]
        // 0xd
        EnergyStorage10VoltageSignalInvalid = 13,
        [Description("Energy Storage 11 Voltage Signal Invalid")]
        // 0xe
        EnergyStorage11VoltageSignalInvalid = 14,
        [Description("Diode 0 Cooling Module Signal Invalid")]
        // 0xf: Further Diode Cooling Module flags are in Word 2
        Diode0CoolingModuleSignalInvalid = 15,
    };

    public static class IOWarningWord1FlagIDExtensions
    {
        public static string ToString(this IOWarningWord1FlagID entry)
        {
            switch (entry)
            {
                case IOWarningWord1FlagID.IOTerminalError:
                    return "IO Terminal Error";
                case IOWarningWord1FlagID.BusBarVoltageSignalInvalid:
                    return "Bus Bar Voltage Signal Invalid";
                case IOWarningWord1FlagID.GeneratorEngineRPMFeedbackSignalInvalid:
                    return "Generator Engine RPM Feedback Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage0VoltageSignalInvalid:
                    return "Energy Storage 0 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage1VoltageSignalInvalid:
                    return "Energy Storage 1 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage2VoltageSignalInvalid:
                    return "Energy Storage 2 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage3VoltageSignalInvalid:
                    return "Energy Storage 3 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage4VoltageSignalInvalid:
                    return "Energy Storage 4 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage5VoltageSignalInvalid:
                    return "Energy Storage 5 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage6VoltageSignalInvalid:
                    return "Energy Storage 6 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage7VoltageSignalInvalid:
                    return "Energy Storage 7 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage8VoltageSignalInvalid:
                    return "Energy Storage 8 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage9VoltageSignalInvalid:
                    return "Energy Storage 9 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage10VoltageSignalInvalid:
                    return "Energy Storage 10 Voltage Signal Invalid";
                case IOWarningWord1FlagID.EnergyStorage11VoltageSignalInvalid:
                    return "Energy Storage 11 Voltage Signal Invalid";
                case IOWarningWord1FlagID.Diode0CoolingModuleSignalInvalid:
                    return "Diode 0 Cooling Module Signal Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum IOWarningWord2FlagID : uint
    {
        [Description("Diode 1 Cooling Module Signal Invalid")]
        // 0x0
        Diode1CoolingModuleSignalInvalid = 0,
        [Description("Diode 2 Cooling Module Signal Invalid")]
        // 0x1
        Diode2CoolingModuleSignalInvalid = 1,
        [Description("Diode 3 Cooling Module Signal Invalid")]
        // 0x2
        Diode3CoolingModuleSignalInvalid = 2,
        [Description("Generator DC Current Signal Invalid")]
        // 0x3
        GeneratorDCCurrentSignalInvalid = 3,
    };

    public static class IOWarningWord2FlagIDExtensions
    {
        public static string ToString(this IOWarningWord2FlagID entry)
        {
            switch (entry)
            {
                case IOWarningWord2FlagID.Diode1CoolingModuleSignalInvalid:
                    return "Diode 1 Cooling Module Signal Invalid";
                case IOWarningWord2FlagID.Diode2CoolingModuleSignalInvalid:
                    return "Diode 2 Cooling Module Signal Invalid";
                case IOWarningWord2FlagID.Diode3CoolingModuleSignalInvalid:
                    return "Diode 3 Cooling Module Signal Invalid";
                case IOWarningWord2FlagID.GeneratorDCCurrentSignalInvalid:
                    return "Generator DC Current Signal Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ConnectionLostWarningWordFlagID : uint
    {
        [Description("Connection To Other ECS Lost Warning")]
        // 0x0
        ConnectionToOtherECSLostWarning = 0,
    };

    public static class ConnectionLostWarningWordFlagIDExtensions
    {
        public static string ToString(this ConnectionLostWarningWordFlagID entry)
        {
            switch (entry)
            {
                case ConnectionLostWarningWordFlagID.ConnectionToOtherECSLostWarning:
                    return "Connection To Other ECS Lost Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ECSStatusFlagID : uint
    {
        [Description("ECS Redundant Power Supply OK")]
        // 0x0
        ECSRedundantPowerSupplyOK = 0,
        [Description("Ethernet Ring OK")]
        // 0x1
        EthernetRingOK = 1,
        [Description("House Inverter Breaker Closed")]
        // 0x2
        HouseInverterBreakerClosed = 2,
        [Description("Corvus Control AC Present")]
        // 0x3
        CorvusControlACPresent = 3,
        [Description("DC-Link Bender Deactivated")]
        // 0x4
        DCLinkBenderDeactivated = 4,
        [Description("Propulsion Power Limit Active")]
        // 0x5
        PropulsionPowerLimitActive = 5,
    };

    public static class ECSStatusFlagIDExtensions
    {
        public static string ToString(this ECSStatusFlagID entry)
        {
            switch (entry)
            {
                case ECSStatusFlagID.ECSRedundantPowerSupplyOK:
                    return "ECS Redundant Power Supply OK";
                case ECSStatusFlagID.EthernetRingOK:
                    return "Ethernet Ring OK";
                case ECSStatusFlagID.HouseInverterBreakerClosed:
                    return "House Inverter Breaker Closed";
                case ECSStatusFlagID.CorvusControlACPresent:
                    return "Corvus Control AC Present";
                case ECSStatusFlagID.DCLinkBenderDeactivated:
                    return "DC-Link Bender Deactivated";
                case ECSStatusFlagID.PropulsionPowerLimitActive:
                    return "Propulsion Power Limit Active";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ECSWarningWord1FlagID : uint
    {
        [Description("ECS Redundant Power Supply Failure")]
        // 0x0
        ECSRedundantPowerSupplyFailure = 0,
        [Description("ECS Ethernet Ring Failure")]
        // 0x1
        ECSEthernetRingFailure = 1,
        [Description("ECS Shore Charging Redundant Power Supply Failure")]
        // 0x2
        ECSShoreChargingRedundantPowerSupplyFailure = 2,
        [Description("DC-Link Redundant Power Supply Failure")]
        // 0x3
        DCLinkRedundantPowerSupplyFailure = 3,
        [Description("Generator Inverter Redundant Power Supply Failure")]
        // 0x4
        GeneratorInverterRedundantPowerSupplyFailure = 4,
        [Description("Battery Converter Group 0 Redundant Power Supply Failure")]
        // 0x5
        BatteryConverterGroup0RedundantPowerSupplyFailure = 5,
        [Description("Battery Converter Group 1 Redundant Power Supply Failure")]
        // 0x6
        BatteryConverterGroup1RedundantPowerSupplyFailure = 6,
        [Description("Hotel Inverter Redundant Power Supply Failure")]
        // 0x7
        HotelInverterRedundantPowerSupplyFailure = 7,
        [Description("Propulsion 0 Inverter Redundant Power Supply Failure")]
        // 0x8: May be Port Outer or Port Inner based on which ECS
        Propulsion0InverterRedundantPowerSupplyFailure = 8,
        [Description("Propulsion 1 Inverter Redundant Power Supply Failure")]
        // 0x9: May be Starboard Inner or Starboard Outer based on which ECS
        Propulsion1InverterRedundantPowerSupplyFailure = 9,
        [Description("DC-Link Insulation Monitor Alarm")]
        // 0xa
        DCLinkInsulationMonitorAlarm = 10,
        [Description("DC-Link Capacitor Pressure Alarm")]
        // 0xb
        DCLinkCapacitorPressureAlarm = 11,
        [Description("DC-Link Temperature High")]
        // 0xc
        DCLinkTemperatureHigh = 12,
        [Description("DC-Link Temperature High High")]
        // 0xd
        DCLinkTemperatureHighHigh = 13,
        [Description("ECS 24V Breaker Tripped")]
        // 0xe
        ECS24VBreakerTripped = 14,
        [Description("Diode Over-Temperature")]
        // 0xf
        DiodeOverTemperature = 15,
    };

    public static class ECSWarningWord1FlagIDExtensions
    {
        public static string ToString(this ECSWarningWord1FlagID entry)
        {
            switch (entry)
            {
                case ECSWarningWord1FlagID.ECSRedundantPowerSupplyFailure:
                    return "ECS Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.ECSEthernetRingFailure:
                    return "ECS Ethernet Ring Failure";
                case ECSWarningWord1FlagID.ECSShoreChargingRedundantPowerSupplyFailure:
                    return "ECS Shore Charging Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.DCLinkRedundantPowerSupplyFailure:
                    return "DC-Link Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.GeneratorInverterRedundantPowerSupplyFailure:
                    return "Generator Inverter Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.BatteryConverterGroup0RedundantPowerSupplyFailure:
                    return "Battery Converter Group 0 Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.BatteryConverterGroup1RedundantPowerSupplyFailure:
                    return "Battery Converter Group 1 Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.HotelInverterRedundantPowerSupplyFailure:
                    return "Hotel Inverter Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.Propulsion0InverterRedundantPowerSupplyFailure:
                    return "Propulsion 0 Inverter Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.Propulsion1InverterRedundantPowerSupplyFailure:
                    return "Propulsion 1 Inverter Redundant Power Supply Failure";
                case ECSWarningWord1FlagID.DCLinkInsulationMonitorAlarm:
                    return "DC-Link Insulation Monitor Alarm";
                case ECSWarningWord1FlagID.DCLinkCapacitorPressureAlarm:
                    return "DC-Link Capacitor Pressure Alarm";
                case ECSWarningWord1FlagID.DCLinkTemperatureHigh:
                    return "DC-Link Temperature High";
                case ECSWarningWord1FlagID.DCLinkTemperatureHighHigh:
                    return "DC-Link Temperature High High";
                case ECSWarningWord1FlagID.ECS24VBreakerTripped:
                    return "ECS 24V Breaker Tripped";
                case ECSWarningWord1FlagID.DiodeOverTemperature:
                    return "Diode Over-Temperature";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ECSWarningWord2FlagID : uint
    {
        [Description("Propulsion 0 Inverter Local Control Emergency Stop Line Fault")]
        // 0x0
        Propulsion0InverterLocalControlEmergencyStopLineFault = 0,
        [Description("Propulsion 1 Inverter Local Control Emergency Stop Line Fault")]
        // 0x1
        Propulsion1InverterLocalControlEmergencyStopLineFault = 1,
        [Description("AVX Live Counter 0 Timeout")]
        // 0x2
        AVXLiveCounter0Timeout = 2,
        [Description("AVX Live Counter 1 Timeout")]
        // 0x3
        AVXLiveCounter1Timeout = 3,
    };

    public static class ECSWarningWord2FlagIDExtensions
    {
        public static string ToString(this ECSWarningWord2FlagID entry)
        {
            switch (entry)
            {
                case ECSWarningWord2FlagID.Propulsion0InverterLocalControlEmergencyStopLineFault:
                    return "Propulsion 0 Inverter Local Control Emergency Stop Line Fault";
                case ECSWarningWord2FlagID.Propulsion1InverterLocalControlEmergencyStopLineFault:
                    return "Propulsion 1 Inverter Local Control Emergency Stop Line Fault";
                case ECSWarningWord2FlagID.AVXLiveCounter0Timeout:
                    return "AVX Live Counter 0 Timeout";
                case ECSWarningWord2FlagID.AVXLiveCounter1Timeout:
                    return "AVX Live Counter 1 Timeout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ECSFaultFlagID : uint
    {
        [Description("Battery Space Gas Detected")]
        // 0x0
        BatterySpaceGasDetected = 0,
        [Description("Diode Over-Temperature")]
        // 0x1: diode cooling module temperature trip or forced stop - awaiting clarification on meaning of forced stop
        DiodeOverTemperature = 1,
    };

    public static class ECSFaultFlagIDExtensions
    {
        public static string ToString(this ECSFaultFlagID entry)
        {
            switch (entry)
            {
                case ECSFaultFlagID.BatterySpaceGasDetected:
                    return "Battery Space Gas Detected";
                case ECSFaultFlagID.DiodeOverTemperature:
                    return "Diode Over-Temperature";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VesselWarningsFlagID : uint
    {
        [Description("ECS SB Outer Motor D-Bearing Temp Invalid")]
        // 0x0
        ECSSBOuterMotorDBearingTempInvalid = 0,
        [Description("ECS SB Outer Motor N-Bearing Temp Invalid")]
        ECSSBOuterMotorNBearingTempInvalid = 1,
        [Description("ECS PS Outer Motor D-Bearing Temp Invalid")]
        ECSPSOuterMotorDBearingTempInvalid = 2,
        [Description("ECS PS Outer Motor N-Bearing Temp Invalid")]
        ECSPSOuterMotorNBearingTempInvalid = 3,
        [Description("ECS 24V Supply Redundancy Failure")]
        ECS24VSupplyRedundancyFailure = 4,
        [Description("DC-Link 24V Supply Redundancy Failure")]
        DCLink24VSupplyRedundancyFailure = 5,
        [Description("SB Outer Prop Inverter 24V Supply Redundancy Failure")]
        SBOuterPropInverter24VSupplyRedundancyFailure = 6,
        [Description("PS Outer Prop Inverter 24V Supply Redundancy Failure")]
        PSOuterPropInverter24VSupplyRedundancyFailure = 7,
        [Description("Battery Converter 24V Supply Redundancy Failure")]
        BatteryConverter24VSupplyRedundancyFailure = 8,
        [Description("DC-Link Insulation Alarm")]
        DCLinkInsulationAlarm = 9,
        [Description("DC-Link Capacitor Over-Pressure Alarm")]
        DCLinkCapacitorOverPressureAlarm = 10,
        [Description("ECS DC Voltage Measurement Invalid")]
        ECSDCVoltageMeasurementInvalid = 11,
        [Description("ECS Battery Voltage Measurement Invalid")]
        ECSBatteryVoltageMeasurementInvalid = 12,
        [Description("ECS SB Outer Propulsion Cooling Not OK")]
        ECSSBOuterPropulsionCoolingNotOK = 13,
        [Description("ECS PS Outer Propulsion Cooling Not OK")]
        ECSPSOuterPropulsionCoolingNotOK = 14,
        [Description("ECS Battery Cooling Not OK")]
        ECSBatteryCoolingNotOK = 15,
    };

    public static class VesselWarningsFlagIDExtensions
    {
        public static string ToString(this VesselWarningsFlagID entry)
        {
            switch (entry)
            {
                case VesselWarningsFlagID.ECSSBOuterMotorDBearingTempInvalid:
                    return "ECS SB Outer Motor D-Bearing Temp Invalid";
                case VesselWarningsFlagID.ECSSBOuterMotorNBearingTempInvalid:
                    return "ECS SB Outer Motor N-Bearing Temp Invalid";
                case VesselWarningsFlagID.ECSPSOuterMotorDBearingTempInvalid:
                    return "ECS PS Outer Motor D-Bearing Temp Invalid";
                case VesselWarningsFlagID.ECSPSOuterMotorNBearingTempInvalid:
                    return "ECS PS Outer Motor N-Bearing Temp Invalid";
                case VesselWarningsFlagID.ECS24VSupplyRedundancyFailure:
                    return "ECS 24V Supply Redundancy Failure";
                case VesselWarningsFlagID.DCLink24VSupplyRedundancyFailure:
                    return "DC-Link 24V Supply Redundancy Failure";
                case VesselWarningsFlagID.SBOuterPropInverter24VSupplyRedundancyFailure:
                    return "SB Outer Prop Inverter 24V Supply Redundancy Failure";
                case VesselWarningsFlagID.PSOuterPropInverter24VSupplyRedundancyFailure:
                    return "PS Outer Prop Inverter 24V Supply Redundancy Failure";
                case VesselWarningsFlagID.BatteryConverter24VSupplyRedundancyFailure:
                    return "Battery Converter 24V Supply Redundancy Failure";
                case VesselWarningsFlagID.DCLinkInsulationAlarm:
                    return "DC-Link Insulation Alarm";
                case VesselWarningsFlagID.DCLinkCapacitorOverPressureAlarm:
                    return "DC-Link Capacitor Over-Pressure Alarm";
                case VesselWarningsFlagID.ECSDCVoltageMeasurementInvalid:
                    return "ECS DC Voltage Measurement Invalid";
                case VesselWarningsFlagID.ECSBatteryVoltageMeasurementInvalid:
                    return "ECS Battery Voltage Measurement Invalid";
                case VesselWarningsFlagID.ECSSBOuterPropulsionCoolingNotOK:
                    return "ECS SB Outer Propulsion Cooling Not OK";
                case VesselWarningsFlagID.ECSPSOuterPropulsionCoolingNotOK:
                    return "ECS PS Outer Propulsion Cooling Not OK";
                case VesselWarningsFlagID.ECSBatteryCoolingNotOK:
                    return "ECS Battery Cooling Not OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ACIsolatorStatusFlagID : uint
    {
        [Description("ECS SB Outer Prop AC Isolator Closed")]
        // 0x0
        ECSSBOuterPropACIsolatorClosed = 0,
        [Description("ECS PS Outer Prop AC Isolator Closed")]
        ECSPSOuterPropACIsolatorClosed = 1,
    };

    public static class ACIsolatorStatusFlagIDExtensions
    {
        public static string ToString(this ACIsolatorStatusFlagID entry)
        {
            switch (entry)
            {
                case ACIsolatorStatusFlagID.ECSSBOuterPropACIsolatorClosed:
                    return "ECS SB Outer Prop AC Isolator Closed";
                case ACIsolatorStatusFlagID.ECSPSOuterPropACIsolatorClosed:
                    return "ECS PS Outer Prop AC Isolator Closed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum RemoteControlStatus : uint
    {
        [Description("Remote Control Active")]
        // 0x0
        RemoteControlActive = 0,
        [Description("Local Control Active")]
        LocalControlActive = 1,
        [Description("Waiting For Remote Control")]
        WaitingForRemoteControl = 2,
        [Description("Invalid")]
        // 0xffff: Not specified by Danfoss
        Invalid = 65535,
    };

    public static class RemoteControlStatusExtensions
    {
        public static string ToString(this RemoteControlStatus entry)
        {
            switch (entry)
            {
                case RemoteControlStatus.RemoteControlActive:
                    return "Remote Control Active";
                case RemoteControlStatus.LocalControlActive:
                    return "Local Control Active";
                case RemoteControlStatus.WaitingForRemoteControl:
                    return "Waiting For Remote Control";
                case RemoteControlStatus.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum RCSControlStationStatusFlagID : uint
    {
        [Description("Control Station Is In Control")]
        // 0x0
        ControlStationIsInControl = 0,
        [Description("Control Station Is Requesting Control")]
        ControlStationIsRequestingControl = 1,
    };

    public static class RCSControlStationStatusFlagIDExtensions
    {
        public static string ToString(this RCSControlStationStatusFlagID entry)
        {
            switch (entry)
            {
                case RCSControlStationStatusFlagID.ControlStationIsInControl:
                    return "Control Station Is In Control";
                case RCSControlStationStatusFlagID.ControlStationIsRequestingControl:
                    return "Control Station Is Requesting Control";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum StartInterlockedNotificationFlagID : uint
    {
        [Description("RCS Not At Zero")]
        // 0x0
        RCSNotAtZero = 0,
        [Description("Manager Does Not Allow Start")]
        ManagerDoesNotAllowStart = 1,
        [Description("Subsystem Is Not Ready")]
        SubsystemIsNotReady = 2,
        [Description("Subsystem Is Tripped")]
        SubsystemIsTripped = 3,
        [Description("Subsystem Is In Local Control")]
        SubsystemIsInLocalControl = 4,
    };

    public static class StartInterlockedNotificationFlagIDExtensions
    {
        public static string ToString(this StartInterlockedNotificationFlagID entry)
        {
            switch (entry)
            {
                case StartInterlockedNotificationFlagID.RCSNotAtZero:
                    return "RCS Not At Zero";
                case StartInterlockedNotificationFlagID.ManagerDoesNotAllowStart:
                    return "Manager Does Not Allow Start";
                case StartInterlockedNotificationFlagID.SubsystemIsNotReady:
                    return "Subsystem Is Not Ready";
                case StartInterlockedNotificationFlagID.SubsystemIsTripped:
                    return "Subsystem Is Tripped";
                case StartInterlockedNotificationFlagID.SubsystemIsInLocalControl:
                    return "Subsystem Is In Local Control";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum RCSControlStationNotificationFlagID : uint
    {
        [Description("Control Station Recovering From Invalid Reference")]
        // 0x0
        ControlStationRecoveringFromInvalidReference = 0,
        [Description("Control Station Control Change Failed")]
        ControlStationControlChangeFailed = 1,
    };

    public static class RCSControlStationNotificationFlagIDExtensions
    {
        public static string ToString(this RCSControlStationNotificationFlagID entry)
        {
            switch (entry)
            {
                case RCSControlStationNotificationFlagID.ControlStationRecoveringFromInvalidReference:
                    return "Control Station Recovering From Invalid Reference";
                case RCSControlStationNotificationFlagID.ControlStationControlChangeFailed:
                    return "Control Station Control Change Failed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SeriesMode : uint
    {
        [Description("Off")]
        // 0x0
        Off = 0,
        [Description("Diesel-Electric")]
        DieselElectric = 1,
        [Description("Hybrid")]
        Hybrid = 2,
        [Description("Electric")]
        Electric = 3,
        [Description("Shore-Charging")]
        ShoreCharging = 4,
    };

    public static class SeriesModeExtensions
    {
        public static string ToString(this SeriesMode entry)
        {
            switch (entry)
            {
                case SeriesMode.Off:
                    return "Off";
                case SeriesMode.DieselElectric:
                    return "Diesel-Electric";
                case SeriesMode.Hybrid:
                    return "Hybrid";
                case SeriesMode.Electric:
                    return "Electric";
                case SeriesMode.ShoreCharging:
                    return "Shore-Charging";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModuleManualStatusFlagID : uint
    {
        [Description("Manual Control")]
        // 0x0
        ManualControl = 0,
    };

    public static class ModuleManualStatusFlagIDExtensions
    {
        public static string ToString(this ModuleManualStatusFlagID entry)
        {
            switch (entry)
            {
                case ModuleManualStatusFlagID.ManualControl:
                    return "Manual Control";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetModuleState : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("ReadyToStart")]
        // 0x1
        ReadyToStart = 1,
        [Description("StartingDiesel")]
        // 0x2
        StartingDiesel = 2,
        [Description("StartingInverter")]
        // 0x3
        StartingInverter = 3,
        [Description("Online")]
        // 0x4
        Online = 4,
        [Description("RampingDownDiesel")]
        // 0x5
        RampingDownDiesel = 5,
        [Description("StoppingInverter")]
        // 0x6
        StoppingInverter = 6,
        [Description("StoppingDiesel")]
        // 0x7
        StoppingDiesel = 7,
        [Description("Tripped")]
        // 0x8
        Tripped = 8,
        [Description("Unknown")]
        // 0xffff
        Unknown = 65535,
    };

    public static class GensetModuleStateExtensions
    {
        public static string ToString(this GensetModuleState entry)
        {
            switch (entry)
            {
                case GensetModuleState.Offline:
                    return "Offline";
                case GensetModuleState.ReadyToStart:
                    return "ReadyToStart";
                case GensetModuleState.StartingDiesel:
                    return "StartingDiesel";
                case GensetModuleState.StartingInverter:
                    return "StartingInverter";
                case GensetModuleState.Online:
                    return "Online";
                case GensetModuleState.RampingDownDiesel:
                    return "RampingDownDiesel";
                case GensetModuleState.StoppingInverter:
                    return "StoppingInverter";
                case GensetModuleState.StoppingDiesel:
                    return "StoppingDiesel";
                case GensetModuleState.Tripped:
                    return "Tripped";
                case GensetModuleState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PropulsionInverterStatusFlagID : uint
    {
        [Description("Running")]
        // 0x0
        Running = 0,
        [Description("Tripped")]
        // 0x2
        Tripped = 2,
        [Description("DC Under Voltage Limit Active")]
        // 0x5
        DCUnderVoltageLimitActive = 5,
        [Description("Communication OK")]
        // 0x6
        CommunicationOK = 6,
        [Description("Local Control")]
        // 0x7
        LocalControl = 7,
        [Description("Fuse OK")]
        // 0x8
        FuseOK = 8,
        [Description("Motor Standby Heater On")]
        // 0xb
        MotorStandbyHeaterOn = 11,
        [Description("Thermal Current Limit Active")]
        // 0xc
        ThermalCurrentLimitActive = 12,
        [Description("Remote Control")]
        // 0xd
        RemoteControl = 13,
    };

    public static class PropulsionInverterStatusFlagIDExtensions
    {
        public static string ToString(this PropulsionInverterStatusFlagID entry)
        {
            switch (entry)
            {
                case PropulsionInverterStatusFlagID.Running:
                    return "Running";
                case PropulsionInverterStatusFlagID.Tripped:
                    return "Tripped";
                case PropulsionInverterStatusFlagID.DCUnderVoltageLimitActive:
                    return "DC Under Voltage Limit Active";
                case PropulsionInverterStatusFlagID.CommunicationOK:
                    return "Communication OK";
                case PropulsionInverterStatusFlagID.LocalControl:
                    return "Local Control";
                case PropulsionInverterStatusFlagID.FuseOK:
                    return "Fuse OK";
                case PropulsionInverterStatusFlagID.MotorStandbyHeaterOn:
                    return "Motor Standby Heater On";
                case PropulsionInverterStatusFlagID.ThermalCurrentLimitActive:
                    return "Thermal Current Limit Active";
                case PropulsionInverterStatusFlagID.RemoteControl:
                    return "Remote Control";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetInverterStatusFlagID : uint
    {
        [Description("Running")]
        // 0x0
        Running = 0,
        [Description("Tripped")]
        // 0x2
        Tripped = 2,
        [Description("Communication OK")]
        // 0x5
        CommunicationOK = 5,
        [Description("Local Control")]
        // 0x6
        LocalControl = 6,
        [Description("Fuse OK")]
        // 0x7
        FuseOK = 7,
        [Description("Generator Standby Heater On")]
        // 0xa
        GeneratorStandbyHeaterOn = 10,
        [Description("Thermal Current Limit Active")]
        // 0xb
        ThermalCurrentLimitActive = 11,
    };

    public static class GensetInverterStatusFlagIDExtensions
    {
        public static string ToString(this GensetInverterStatusFlagID entry)
        {
            switch (entry)
            {
                case GensetInverterStatusFlagID.Running:
                    return "Running";
                case GensetInverterStatusFlagID.Tripped:
                    return "Tripped";
                case GensetInverterStatusFlagID.CommunicationOK:
                    return "Communication OK";
                case GensetInverterStatusFlagID.LocalControl:
                    return "Local Control";
                case GensetInverterStatusFlagID.FuseOK:
                    return "Fuse OK";
                case GensetInverterStatusFlagID.GeneratorStandbyHeaterOn:
                    return "Generator Standby Heater On";
                case GensetInverterStatusFlagID.ThermalCurrentLimitActive:
                    return "Thermal Current Limit Active";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HouseInverterStatusFlagID : uint
    {
        [Description("Running")]
        // 0x0
        Running = 0,
        [Description("Tripped")]
        // 0x2
        Tripped = 2,
        [Description("Communication OK")]
        // 0x3
        CommunicationOK = 3,
        [Description("Local Control")]
        // 0x4
        LocalControl = 4,
        [Description("Fuse OK")]
        // 0x5
        FuseOK = 5,
        [Description("Transformer Standby Heater On")]
        // 0x7
        TransformerStandbyHeaterOn = 7,
        [Description("DC Voltage At Ref")]
        // 0x8
        DCVoltageAtRef = 8,
    };

    public static class HouseInverterStatusFlagIDExtensions
    {
        public static string ToString(this HouseInverterStatusFlagID entry)
        {
            switch (entry)
            {
                case HouseInverterStatusFlagID.Running:
                    return "Running";
                case HouseInverterStatusFlagID.Tripped:
                    return "Tripped";
                case HouseInverterStatusFlagID.CommunicationOK:
                    return "Communication OK";
                case HouseInverterStatusFlagID.LocalControl:
                    return "Local Control";
                case HouseInverterStatusFlagID.FuseOK:
                    return "Fuse OK";
                case HouseInverterStatusFlagID.TransformerStandbyHeaterOn:
                    return "Transformer Standby Heater On";
                case HouseInverterStatusFlagID.DCVoltageAtRef:
                    return "DC Voltage At Ref";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2InverterStatus1FlagID : uint
    {
        [Description("Local Panel Communication OK")]
        // 0x0
        LocalPanelCommunicationOK = 0,
    };

    public static class V2InverterStatus1FlagIDExtensions
    {
        public static string ToString(this V2InverterStatus1FlagID entry)
        {
            switch (entry)
            {
                case V2InverterStatus1FlagID.LocalPanelCommunicationOK:
                    return "Local Panel Communication OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2ElectricMachineInverterFaultFlagID : uint
    {
        [Description("AC Over Current")]
        // 0x0
        ACOverCurrent = 0,
        [Description("DC Over Voltage")]
        // 0x1
        DCOverVoltage = 1,
        [Description("DC Under Voltage")]
        // 0x2
        DCUnderVoltage = 2,
        [Description("Over Temperature")]
        // 0x3
        OverTemperature = 3,
        [Description("Emergency Stop")]
        // 0x4
        EmergencyStop = 4,
        [Description("Over Speed")]
        // 0x5
        OverSpeed = 5,
        [Description("Over Frequency")]
        // 0x6
        OverFrequency = 6,
        [Description("Short Circuit")]
        // 0x7
        ShortCircuit = 7,
        [Description("Hardware Fault")]
        // 0x8
        HardwareFault = 8,
        [Description("Firmware Fault")]
        // 0x9
        FirmwareFault = 9,
        [Description("Resolver Error")]
        // 0xa
        ResolverError = 10,
        [Description("Earth Fault")]
        // 0xb
        EarthFault = 11,
        [Description("Phase Loss")]
        // 0xc
        PhaseLoss = 12,
        [Description("Start Timeout")]
        // 0xd
        StartTimeout = 13,
        [Description("Fuse Not OK")]
        // 0xe
        FuseNotOK = 14,
    };

    public static class V2ElectricMachineInverterFaultFlagIDExtensions
    {
        public static string ToString(this V2ElectricMachineInverterFaultFlagID entry)
        {
            switch (entry)
            {
                case V2ElectricMachineInverterFaultFlagID.ACOverCurrent:
                    return "AC Over Current";
                case V2ElectricMachineInverterFaultFlagID.DCOverVoltage:
                    return "DC Over Voltage";
                case V2ElectricMachineInverterFaultFlagID.DCUnderVoltage:
                    return "DC Under Voltage";
                case V2ElectricMachineInverterFaultFlagID.OverTemperature:
                    return "Over Temperature";
                case V2ElectricMachineInverterFaultFlagID.EmergencyStop:
                    return "Emergency Stop";
                case V2ElectricMachineInverterFaultFlagID.OverSpeed:
                    return "Over Speed";
                case V2ElectricMachineInverterFaultFlagID.OverFrequency:
                    return "Over Frequency";
                case V2ElectricMachineInverterFaultFlagID.ShortCircuit:
                    return "Short Circuit";
                case V2ElectricMachineInverterFaultFlagID.HardwareFault:
                    return "Hardware Fault";
                case V2ElectricMachineInverterFaultFlagID.FirmwareFault:
                    return "Firmware Fault";
                case V2ElectricMachineInverterFaultFlagID.ResolverError:
                    return "Resolver Error";
                case V2ElectricMachineInverterFaultFlagID.EarthFault:
                    return "Earth Fault";
                case V2ElectricMachineInverterFaultFlagID.PhaseLoss:
                    return "Phase Loss";
                case V2ElectricMachineInverterFaultFlagID.StartTimeout:
                    return "Start Timeout";
                case V2ElectricMachineInverterFaultFlagID.FuseNotOK:
                    return "Fuse Not OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2HouseLoadInverterFault1FlagID : uint
    {
        [Description("AC Over Current")]
        // 0x0
        ACOverCurrent = 0,
        [Description("DC Over Voltage")]
        // 0x1
        DCOverVoltage = 1,
        [Description("DC Under Voltage")]
        // 0x2
        DCUnderVoltage = 2,
        [Description("Over Temperature")]
        // 0x3
        OverTemperature = 3,
        [Description("Emergency Stop")]
        // 0x4
        EmergencyStop = 4,
        [Description("Under Frequency")]
        // 0x5
        UnderFrequency = 5,
        [Description("Over Frequency")]
        // 0x6
        OverFrequency = 6,
        [Description("Short Circuit")]
        // 0x7
        ShortCircuit = 7,
        [Description("Hardware Fault")]
        // 0x8
        HardwareFault = 8,
        [Description("Firmware Fault")]
        // 0x9
        FirmwareFault = 9,
        [Description("IGBT Fault")]
        // 0xa
        IGBTFault = 10,
        [Description("Start Timeout")]
        // 0xc
        StartTimeout = 12,
        [Description("Fuse Not OK")]
        // 0xd
        FuseNotOK = 13,
    };

    public static class V2HouseLoadInverterFault1FlagIDExtensions
    {
        public static string ToString(this V2HouseLoadInverterFault1FlagID entry)
        {
            switch (entry)
            {
                case V2HouseLoadInverterFault1FlagID.ACOverCurrent:
                    return "AC Over Current";
                case V2HouseLoadInverterFault1FlagID.DCOverVoltage:
                    return "DC Over Voltage";
                case V2HouseLoadInverterFault1FlagID.DCUnderVoltage:
                    return "DC Under Voltage";
                case V2HouseLoadInverterFault1FlagID.OverTemperature:
                    return "Over Temperature";
                case V2HouseLoadInverterFault1FlagID.EmergencyStop:
                    return "Emergency Stop";
                case V2HouseLoadInverterFault1FlagID.UnderFrequency:
                    return "Under Frequency";
                case V2HouseLoadInverterFault1FlagID.OverFrequency:
                    return "Over Frequency";
                case V2HouseLoadInverterFault1FlagID.ShortCircuit:
                    return "Short Circuit";
                case V2HouseLoadInverterFault1FlagID.HardwareFault:
                    return "Hardware Fault";
                case V2HouseLoadInverterFault1FlagID.FirmwareFault:
                    return "Firmware Fault";
                case V2HouseLoadInverterFault1FlagID.IGBTFault:
                    return "IGBT Fault";
                case V2HouseLoadInverterFault1FlagID.StartTimeout:
                    return "Start Timeout";
                case V2HouseLoadInverterFault1FlagID.FuseNotOK:
                    return "Fuse Not OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2HouseLoadInverterFault2FlagID : uint
    {
        [Description("Switch To uGrid Control Failed")]
        // 0x0
        SwitchTouGridControlFailed = 0,
    };

    public static class V2HouseLoadInverterFault2FlagIDExtensions
    {
        public static string ToString(this V2HouseLoadInverterFault2FlagID entry)
        {
            switch (entry)
            {
                case V2HouseLoadInverterFault2FlagID.SwitchTouGridControlFailed:
                    return "Switch To uGrid Control Failed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2InverterWarning1FlagID : uint
    {
        [Description("Communication Timeout")]
        // 0x0
        CommunicationTimeout = 0,
        [Description("Junction Over Temperature")]
        // 0x1
        JunctionOverTemperature = 1,
        [Description("Base Plate Over Temperature")]
        // 0x2
        BasePlateOverTemperature = 2,
        [Description("Derating")]
        // 0x3
        Derating = 3,
    };

    public static class V2InverterWarning1FlagIDExtensions
    {
        public static string ToString(this V2InverterWarning1FlagID entry)
        {
            switch (entry)
            {
                case V2InverterWarning1FlagID.CommunicationTimeout:
                    return "Communication Timeout";
                case V2InverterWarning1FlagID.JunctionOverTemperature:
                    return "Junction Over Temperature";
                case V2InverterWarning1FlagID.BasePlateOverTemperature:
                    return "Base Plate Over Temperature";
                case V2InverterWarning1FlagID.Derating:
                    return "Derating";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2InverterWarning2FlagID : uint
    {
        [Description("Local Panel Communication Timeout")]
        // 0x0
        LocalPanelCommunicationTimeout = 0,
    };

    public static class V2InverterWarning2FlagIDExtensions
    {
        public static string ToString(this V2InverterWarning2FlagID entry)
        {
            switch (entry)
            {
                case V2InverterWarning2FlagID.LocalPanelCommunicationTimeout:
                    return "Local Panel Communication Timeout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EngineStatusFlagID : uint
    {
        [Description("Ready To Load")]
        // 0x0
        ReadyToLoad = 0,
        [Description("Remote Control")]
        // 0x1
        RemoteControl = 1,
        [Description("Emergency Stop")]
        // 0x2
        EmergencyStop = 2,
    };

    public static class EngineStatusFlagIDExtensions
    {
        public static string ToString(this EngineStatusFlagID entry)
        {
            switch (entry)
            {
                case EngineStatusFlagID.ReadyToLoad:
                    return "Ready To Load";
                case EngineStatusFlagID.RemoteControl:
                    return "Remote Control";
                case EngineStatusFlagID.EmergencyStop:
                    return "Emergency Stop";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EngineFaultFlagID : uint
    {
        [Description("ECU Tripped")]
        // 0x0
        ECUTripped = 0,
        [Description("Ready To Load Lost")]
        // 0x1
        ReadyToLoadLost = 1,
        [Description("Start Timeout")]
        // 0x2
        StartTimeout = 2,
        [Description("Emergency Stop")]
        // 0x3
        EmergencyStop = 3,
        [Description("Not Following Reference")]
        // 0x4
        NotFollowingReference = 4,
    };

    public static class EngineFaultFlagIDExtensions
    {
        public static string ToString(this EngineFaultFlagID entry)
        {
            switch (entry)
            {
                case EngineFaultFlagID.ECUTripped:
                    return "ECU Tripped";
                case EngineFaultFlagID.ReadyToLoadLost:
                    return "Ready To Load Lost";
                case EngineFaultFlagID.StartTimeout:
                    return "Start Timeout";
                case EngineFaultFlagID.EmergencyStop:
                    return "Emergency Stop";
                case EngineFaultFlagID.NotFollowingReference:
                    return "Not Following Reference";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EngineWarningFlagID : uint
    {
        [Description("Not Following Reference")]
        // 0x0
        NotFollowingReference = 0,
        [Description("Ready To Load Dropped")]
        // 0x2
        ReadyToLoadDropped = 2,
    };

    public static class EngineWarningFlagIDExtensions
    {
        public static string ToString(this EngineWarningFlagID entry)
        {
            switch (entry)
            {
                case EngineWarningFlagID.NotFollowingReference:
                    return "Not Following Reference";
                case EngineWarningFlagID.ReadyToLoadDropped:
                    return "Ready To Load Dropped";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetFaultFlagID : uint
    {
        [Description("U Winding Over Temperature Fault")]
        // 0x2
        UWindingOverTemperatureFault = 2,
        [Description("V Winding Over Temperature Fault")]
        // 0x3
        VWindingOverTemperatureFault = 3,
        [Description("W Winding Over Temperature Fault")]
        // 0x4
        WWindingOverTemperatureFault = 4,
    };

    public static class GensetFaultFlagIDExtensions
    {
        public static string ToString(this GensetFaultFlagID entry)
        {
            switch (entry)
            {
                case GensetFaultFlagID.UWindingOverTemperatureFault:
                    return "U Winding Over Temperature Fault";
                case GensetFaultFlagID.VWindingOverTemperatureFault:
                    return "V Winding Over Temperature Fault";
                case GensetFaultFlagID.WWindingOverTemperatureFault:
                    return "W Winding Over Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum MotorFaultFlagID : uint
    {
        [Description("D-End Bearing Over Temperature Fault")]
        // 0x0
        DEndBearingOverTemperatureFault = 0,
        [Description("N-End Bearing Over Temperature Fault")]
        // 0x1
        NEndBearingOverTemperatureFault = 1,
        [Description("U Winding Over Temperature Fault")]
        // 0x2
        UWindingOverTemperatureFault = 2,
        [Description("V Winding Over Temperature Fault")]
        // 0x3
        VWindingOverTemperatureFault = 3,
        [Description("W Winding Over Temperature Fault")]
        // 0x4
        WWindingOverTemperatureFault = 4,
    };

    public static class MotorFaultFlagIDExtensions
    {
        public static string ToString(this MotorFaultFlagID entry)
        {
            switch (entry)
            {
                case MotorFaultFlagID.DEndBearingOverTemperatureFault:
                    return "D-End Bearing Over Temperature Fault";
                case MotorFaultFlagID.NEndBearingOverTemperatureFault:
                    return "N-End Bearing Over Temperature Fault";
                case MotorFaultFlagID.UWindingOverTemperatureFault:
                    return "U Winding Over Temperature Fault";
                case MotorFaultFlagID.VWindingOverTemperatureFault:
                    return "V Winding Over Temperature Fault";
                case MotorFaultFlagID.WWindingOverTemperatureFault:
                    return "W Winding Over Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum TransformerFaultFlagID : uint
    {
        [Description("Filter Over Temperature Fault")]
        // 0x0
        FilterOverTemperatureFault = 0,
        [Description("U Winding Over Temperature Fault")]
        // 0x2
        UWindingOverTemperatureFault = 2,
        [Description("V Winding Over Temperature Fault")]
        // 0x3
        VWindingOverTemperatureFault = 3,
        [Description("W Winding Over Temperature Fault")]
        // 0x4
        WWindingOverTemperatureFault = 4,
    };

    public static class TransformerFaultFlagIDExtensions
    {
        public static string ToString(this TransformerFaultFlagID entry)
        {
            switch (entry)
            {
                case TransformerFaultFlagID.FilterOverTemperatureFault:
                    return "Filter Over Temperature Fault";
                case TransformerFaultFlagID.UWindingOverTemperatureFault:
                    return "U Winding Over Temperature Fault";
                case TransformerFaultFlagID.VWindingOverTemperatureFault:
                    return "V Winding Over Temperature Fault";
                case TransformerFaultFlagID.WWindingOverTemperatureFault:
                    return "W Winding Over Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum MotorWarningFlagID : uint
    {
        [Description("D-End Bearing Over Temperature Warning")]
        // 0x0
        DEndBearingOverTemperatureWarning = 0,
        [Description("N-End Bearing Over Temperature Warning")]
        // 0x1
        NEndBearingOverTemperatureWarning = 1,
        [Description("U Winding Over Temperature Warning")]
        // 0x2
        UWindingOverTemperatureWarning = 2,
        [Description("V Winding Over Temperature Warning")]
        // 0x3
        VWindingOverTemperatureWarning = 3,
        [Description("W Winding Over Temperature Warning")]
        // 0x4
        WWindingOverTemperatureWarning = 4,
        [Description("D-End Bearing Pt100 Invalid")]
        // 0x5
        DEndBearingPt100Invalid = 5,
        [Description("N-End Bearing Pt100 Invalid")]
        // 0x6
        NEndBearingPt100Invalid = 6,
        [Description("U Winding Pt100 Invalid")]
        // 0x7
        UWindingPt100Invalid = 7,
        [Description("V Winding Pt100 Invalid")]
        // 0x8
        VWindingPt100Invalid = 8,
        [Description("W Winding Pt100 Invalid")]
        // 0x9
        WWindingPt100Invalid = 9,
    };

    public static class MotorWarningFlagIDExtensions
    {
        public static string ToString(this MotorWarningFlagID entry)
        {
            switch (entry)
            {
                case MotorWarningFlagID.DEndBearingOverTemperatureWarning:
                    return "D-End Bearing Over Temperature Warning";
                case MotorWarningFlagID.NEndBearingOverTemperatureWarning:
                    return "N-End Bearing Over Temperature Warning";
                case MotorWarningFlagID.UWindingOverTemperatureWarning:
                    return "U Winding Over Temperature Warning";
                case MotorWarningFlagID.VWindingOverTemperatureWarning:
                    return "V Winding Over Temperature Warning";
                case MotorWarningFlagID.WWindingOverTemperatureWarning:
                    return "W Winding Over Temperature Warning";
                case MotorWarningFlagID.DEndBearingPt100Invalid:
                    return "D-End Bearing Pt100 Invalid";
                case MotorWarningFlagID.NEndBearingPt100Invalid:
                    return "N-End Bearing Pt100 Invalid";
                case MotorWarningFlagID.UWindingPt100Invalid:
                    return "U Winding Pt100 Invalid";
                case MotorWarningFlagID.VWindingPt100Invalid:
                    return "V Winding Pt100 Invalid";
                case MotorWarningFlagID.WWindingPt100Invalid:
                    return "W Winding Pt100 Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetWarningFlagID : uint
    {
        [Description("U Winding Over Temperature Warning")]
        // 0x2
        UWindingOverTemperatureWarning = 2,
        [Description("V Winding Over Temperature Warning")]
        // 0x3
        VWindingOverTemperatureWarning = 3,
        [Description("W Winding Over Temperature Warning")]
        // 0x4
        WWindingOverTemperatureWarning = 4,
        [Description("U Winding Pt100 Invalid")]
        // 0x7
        UWindingPt100Invalid = 7,
        [Description("V Winding Pt100 Invalid")]
        // 0x8
        VWindingPt100Invalid = 8,
        [Description("W Winding Pt100 Invalid")]
        // 0x9
        WWindingPt100Invalid = 9,
    };

    public static class GensetWarningFlagIDExtensions
    {
        public static string ToString(this GensetWarningFlagID entry)
        {
            switch (entry)
            {
                case GensetWarningFlagID.UWindingOverTemperatureWarning:
                    return "U Winding Over Temperature Warning";
                case GensetWarningFlagID.VWindingOverTemperatureWarning:
                    return "V Winding Over Temperature Warning";
                case GensetWarningFlagID.WWindingOverTemperatureWarning:
                    return "W Winding Over Temperature Warning";
                case GensetWarningFlagID.UWindingPt100Invalid:
                    return "U Winding Pt100 Invalid";
                case GensetWarningFlagID.VWindingPt100Invalid:
                    return "V Winding Pt100 Invalid";
                case GensetWarningFlagID.WWindingPt100Invalid:
                    return "W Winding Pt100 Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum TransformerWarningFlagID : uint
    {
        [Description("Filter Over Temperature Warning")]
        // 0x0
        FilterOverTemperatureWarning = 0,
        [Description("U Winding Over Temperature Warning")]
        // 0x2
        UWindingOverTemperatureWarning = 2,
        [Description("V Winding Over Temperature Warning")]
        // 0x3
        VWindingOverTemperatureWarning = 3,
        [Description("W Winding Over Temperature Warning")]
        // 0x4
        WWindingOverTemperatureWarning = 4,
        [Description("Filter Pt100 Invalid")]
        // 0x5
        FilterPt100Invalid = 5,
        [Description("U Winding Pt100 Invalid")]
        // 0x7
        UWindingPt100Invalid = 7,
        [Description("V Winding Pt100 Invalid")]
        // 0x8
        VWindingPt100Invalid = 8,
        [Description("W Winding Pt100 Invalid")]
        // 0x9
        WWindingPt100Invalid = 9,
    };

    public static class TransformerWarningFlagIDExtensions
    {
        public static string ToString(this TransformerWarningFlagID entry)
        {
            switch (entry)
            {
                case TransformerWarningFlagID.FilterOverTemperatureWarning:
                    return "Filter Over Temperature Warning";
                case TransformerWarningFlagID.UWindingOverTemperatureWarning:
                    return "U Winding Over Temperature Warning";
                case TransformerWarningFlagID.VWindingOverTemperatureWarning:
                    return "V Winding Over Temperature Warning";
                case TransformerWarningFlagID.WWindingOverTemperatureWarning:
                    return "W Winding Over Temperature Warning";
                case TransformerWarningFlagID.FilterPt100Invalid:
                    return "Filter Pt100 Invalid";
                case TransformerWarningFlagID.UWindingPt100Invalid:
                    return "U Winding Pt100 Invalid";
                case TransformerWarningFlagID.VWindingPt100Invalid:
                    return "V Winding Pt100 Invalid";
                case TransformerWarningFlagID.WWindingPt100Invalid:
                    return "W Winding Pt100 Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2ConverterState : uint
    {
        [Description("Not Running")]
        // 0x0
        NotRunning = 0,
        [Description("Running")]
        // 0x1
        Running = 1,
        [Description("Tripped")]
        // 0x2
        Tripped = 2,
        [Description("Communication Loss")]
        // 0x3
        CommunicationLoss = 3,
        [Description("Communication Initializing")]
        // 0x4
        CommunicationInitializing = 4,
        [Description("Communication Error")]
        // 0x5
        CommunicationError = 5,
    };

    public static class V2ConverterStateExtensions
    {
        public static string ToString(this V2ConverterState entry)
        {
            switch (entry)
            {
                case V2ConverterState.NotRunning:
                    return "Not Running";
                case V2ConverterState.Running:
                    return "Running";
                case V2ConverterState.Tripped:
                    return "Tripped";
                case V2ConverterState.CommunicationLoss:
                    return "Communication Loss";
                case V2ConverterState.CommunicationInitializing:
                    return "Communication Initializing";
                case V2ConverterState.CommunicationError:
                    return "Communication Error";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2StoreModuleState : uint
    {
        [Description("Converter Starting")]
        // 0x0
        ConverterStarting = 0,
        [Description("Converter Stopping")]
        // 0x1
        ConverterStopping = 1,
        [Description("ESS Starting")]
        // 0x2
        ESSStarting = 2,
        [Description("ESS Stopping")]
        // 0x3
        ESSStopping = 3,
        [Description("Offline")]
        // 0x4
        Offline = 4,
        [Description("Ready To Start")]
        // 0x5
        ReadyToStart = 5,
        [Description("Online")]
        // 0x6
        Online = 6,
        [Description("Limit Ramp Down Wait")]
        // 0x7
        LimitRampDownWait = 7,
        [Description("Tripped")]
        // 0x8
        Tripped = 8,
        [Description("Standby")]
        // 0x9
        Standby = 9,
        [Description("Limit Ramp Down Wait For Standby")]
        // 0xa
        LimitRampDownWaitForStandby = 10,
        [Description("Converter Stopping For Standby")]
        // 0xb
        ConverterStoppingForStandby = 11,
        [Description("Converter Starting From Standby")]
        // 0xc
        ConverterStartingFromStandby = 12,
        [Description("Unknown")]
        // 0xffff
        Unknown = 65535,
    };

    public static class V2StoreModuleStateExtensions
    {
        public static string ToString(this V2StoreModuleState entry)
        {
            switch (entry)
            {
                case V2StoreModuleState.ConverterStarting:
                    return "Converter Starting";
                case V2StoreModuleState.ConverterStopping:
                    return "Converter Stopping";
                case V2StoreModuleState.ESSStarting:
                    return "ESS Starting";
                case V2StoreModuleState.ESSStopping:
                    return "ESS Stopping";
                case V2StoreModuleState.Offline:
                    return "Offline";
                case V2StoreModuleState.ReadyToStart:
                    return "Ready To Start";
                case V2StoreModuleState.Online:
                    return "Online";
                case V2StoreModuleState.LimitRampDownWait:
                    return "Limit Ramp Down Wait";
                case V2StoreModuleState.Tripped:
                    return "Tripped";
                case V2StoreModuleState.Standby:
                    return "Standby";
                case V2StoreModuleState.LimitRampDownWaitForStandby:
                    return "Limit Ramp Down Wait For Standby";
                case V2StoreModuleState.ConverterStoppingForStandby:
                    return "Converter Stopping For Standby";
                case V2StoreModuleState.ConverterStartingFromStandby:
                    return "Converter Starting From Standby";
                case V2StoreModuleState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2DCDCConverterStatusFlagID : uint
    {
        [Description("Running")]
        // 0x0
        Running = 0,
        [Description("Ready To Run")]
        // 0x1
        ReadyToRun = 1,
        [Description("Tripped")]
        // 0x2
        Tripped = 2,
        [Description("Communication OK")]
        // 0x5
        CommunicationOK = 5,
        [Description("Fuse OK")]
        // 0x7
        FuseOK = 7,
    };

    public static class V2DCDCConverterStatusFlagIDExtensions
    {
        public static string ToString(this V2DCDCConverterStatusFlagID entry)
        {
            switch (entry)
            {
                case V2DCDCConverterStatusFlagID.Running:
                    return "Running";
                case V2DCDCConverterStatusFlagID.ReadyToRun:
                    return "Ready To Run";
                case V2DCDCConverterStatusFlagID.Tripped:
                    return "Tripped";
                case V2DCDCConverterStatusFlagID.CommunicationOK:
                    return "Communication OK";
                case V2DCDCConverterStatusFlagID.FuseOK:
                    return "Fuse OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2DCDCConverterFaultFlagID : uint
    {
        [Description("AC Overcurrent")]
        // 0x0
        ACOvercurrent = 0,
        [Description("DC Overvoltage")]
        // 0x1
        DCOvervoltage = 1,
        [Description("DC Undervoltage")]
        // 0x2
        DCUndervoltage = 2,
        [Description("Over Temperature")]
        // 0x3
        OverTemperature = 3,
        [Description("Emergency Stop")]
        // 0x4
        EmergencyStop = 4,
        [Description("Short Circuit")]
        // 0x7
        ShortCircuit = 7,
        [Description("Hardware Fault")]
        // 0x8
        HardwareFault = 8,
        [Description("Firmware Fault")]
        // 0x9
        FirmwareFault = 9,
        [Description("Inductor U Temperature Fault")]
        // 0xa
        InductorUTemperatureFault = 10,
        [Description("Inductor V Temperature Fault")]
        // 0xb
        InductorVTemperatureFault = 11,
        [Description("Inductor W Temperature Fault")]
        // 0xc
        InductorWTemperatureFault = 12,
        [Description("Converter Unexpected Stop")]
        // 0xd
        ConverterUnexpectedStop = 13,
        [Description("Fuse Not OK")]
        // 0xe
        FuseNotOK = 14,
        [Description("Tripped")]
        // 0xf
        Tripped = 15,
    };

    public static class V2DCDCConverterFaultFlagIDExtensions
    {
        public static string ToString(this V2DCDCConverterFaultFlagID entry)
        {
            switch (entry)
            {
                case V2DCDCConverterFaultFlagID.ACOvercurrent:
                    return "AC Overcurrent";
                case V2DCDCConverterFaultFlagID.DCOvervoltage:
                    return "DC Overvoltage";
                case V2DCDCConverterFaultFlagID.DCUndervoltage:
                    return "DC Undervoltage";
                case V2DCDCConverterFaultFlagID.OverTemperature:
                    return "Over Temperature";
                case V2DCDCConverterFaultFlagID.EmergencyStop:
                    return "Emergency Stop";
                case V2DCDCConverterFaultFlagID.ShortCircuit:
                    return "Short Circuit";
                case V2DCDCConverterFaultFlagID.HardwareFault:
                    return "Hardware Fault";
                case V2DCDCConverterFaultFlagID.FirmwareFault:
                    return "Firmware Fault";
                case V2DCDCConverterFaultFlagID.InductorUTemperatureFault:
                    return "Inductor U Temperature Fault";
                case V2DCDCConverterFaultFlagID.InductorVTemperatureFault:
                    return "Inductor V Temperature Fault";
                case V2DCDCConverterFaultFlagID.InductorWTemperatureFault:
                    return "Inductor W Temperature Fault";
                case V2DCDCConverterFaultFlagID.ConverterUnexpectedStop:
                    return "Converter Unexpected Stop";
                case V2DCDCConverterFaultFlagID.FuseNotOK:
                    return "Fuse Not OK";
                case V2DCDCConverterFaultFlagID.Tripped:
                    return "Tripped";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum V2DCDCConverterWarningFlagID : uint
    {
        [Description("Baseplate Temperature Warning")]
        // 0x0
        BaseplateTemperatureWarning = 0,
        [Description("Communication Timeout")]
        // 0x1
        CommunicationTimeout = 1,
        [Description("Inductor U Over Temperature")]
        // 0x2
        InductorUOverTemperature = 2,
        [Description("Inductor V Over Temperature")]
        // 0x3
        InductorVOverTemperature = 3,
        [Description("Inductor W Over Temperature")]
        // 0x4
        InductorWOverTemperature = 4,
        [Description("Inductor U Pt100 Invalid")]
        // 0x5
        InductorUPt100Invalid = 5,
        [Description("Inductor V Pt100 Invalid")]
        // 0x6
        InductorVPt100Invalid = 6,
        [Description("Inductor W Pt100 Invalid")]
        // 0x7
        InductorWPt100Invalid = 7,
        [Description("Junction Temperature Warning")]
        // 0x8
        JunctionTemperatureWarning = 8,
    };

    public static class V2DCDCConverterWarningFlagIDExtensions
    {
        public static string ToString(this V2DCDCConverterWarningFlagID entry)
        {
            switch (entry)
            {
                case V2DCDCConverterWarningFlagID.BaseplateTemperatureWarning:
                    return "Baseplate Temperature Warning";
                case V2DCDCConverterWarningFlagID.CommunicationTimeout:
                    return "Communication Timeout";
                case V2DCDCConverterWarningFlagID.InductorUOverTemperature:
                    return "Inductor U Over Temperature";
                case V2DCDCConverterWarningFlagID.InductorVOverTemperature:
                    return "Inductor V Over Temperature";
                case V2DCDCConverterWarningFlagID.InductorWOverTemperature:
                    return "Inductor W Over Temperature";
                case V2DCDCConverterWarningFlagID.InductorUPt100Invalid:
                    return "Inductor U Pt100 Invalid";
                case V2DCDCConverterWarningFlagID.InductorVPt100Invalid:
                    return "Inductor V Pt100 Invalid";
                case V2DCDCConverterWarningFlagID.InductorWPt100Invalid:
                    return "Inductor W Pt100 Invalid";
                case V2DCDCConverterWarningFlagID.JunctionTemperatureWarning:
                    return "Junction Temperature Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringGroupStatusFlagID : uint
    {
        [Description("Battery Fuse OK")]
        // 0x0
        BatteryFuseOK = 0,
        [Description("Circuit Breaker Closed")]
        // 0x1
        CircuitBreakerClosed = 1,
    };

    public static class BatteryStringGroupStatusFlagIDExtensions
    {
        public static string ToString(this BatteryStringGroupStatusFlagID entry)
        {
            switch (entry)
            {
                case BatteryStringGroupStatusFlagID.BatteryFuseOK:
                    return "Battery Fuse OK";
                case BatteryStringGroupStatusFlagID.CircuitBreakerClosed:
                    return "Circuit Breaker Closed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringGroupWarningFlagID : uint
    {
        [Description("Communication Timeout")]
        // 0x2
        CommunicationTimeout = 2,
        [Description("SOC Low")]
        // 0x3
        SOCLow = 3,
        [Description("SOC Low Low")]
        // 0x4
        SOCLowLow = 4,
    };

    public static class BatteryStringGroupWarningFlagIDExtensions
    {
        public static string ToString(this BatteryStringGroupWarningFlagID entry)
        {
            switch (entry)
            {
                case BatteryStringGroupWarningFlagID.CommunicationTimeout:
                    return "Communication Timeout";
                case BatteryStringGroupWarningFlagID.SOCLow:
                    return "SOC Low";
                case BatteryStringGroupWarningFlagID.SOCLowLow:
                    return "SOC Low Low";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringGroupFaultFlagID : uint
    {
        [Description("Battery Fuse Not OK")]
        // 0x0
        BatteryFuseNotOK = 0,
        [Description("Tripped")]
        // 0x1
        Tripped = 1,
        [Description("Unexpected Stop")]
        // 0x2
        UnexpectedStop = 2,
        [Description("Emergency Stop")]
        // 0x3
        EmergencyStop = 3,
        [Description("Connection Box Circuit Breaker Tripped")]
        // 0x4
        ConnectionBoxCircuitBreakerTripped = 4,
        [Description("Circuit Breaker Unexpectedly Opened While Running")]
        // 0x5
        CircuitBreakerUnexpectedlyOpenedWhileRunning = 5,
    };

    public static class BatteryStringGroupFaultFlagIDExtensions
    {
        public static string ToString(this BatteryStringGroupFaultFlagID entry)
        {
            switch (entry)
            {
                case BatteryStringGroupFaultFlagID.BatteryFuseNotOK:
                    return "Battery Fuse Not OK";
                case BatteryStringGroupFaultFlagID.Tripped:
                    return "Tripped";
                case BatteryStringGroupFaultFlagID.UnexpectedStop:
                    return "Unexpected Stop";
                case BatteryStringGroupFaultFlagID.EmergencyStop:
                    return "Emergency Stop";
                case BatteryStringGroupFaultFlagID.ConnectionBoxCircuitBreakerTripped:
                    return "Connection Box Circuit Breaker Tripped";
                case BatteryStringGroupFaultFlagID.CircuitBreakerUnexpectedlyOpenedWhileRunning:
                    return "Circuit Breaker Unexpectedly Opened While Running";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HotelModuleState : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Ready To Start")]
        // 0x1
        ReadyToStart = 1,
        [Description("Starting In Grid Mode")]
        // 0x2
        StartingInGridMode = 2,
        [Description("Starting In Shore Mode")]
        // 0x3
        StartingInShoreMode = 3,
        [Description("Online In Grid Mode")]
        // 0x4
        OnlineInGridMode = 4,
        [Description("Online In Shore Mode")]
        // 0x5
        OnlineInShoreMode = 5,
        [Description("Stopping In Shore Mode")]
        // 0x6
        StoppingInShoreMode = 6,
        [Description("Stopping In Grid Mode")]
        // 0x7
        StoppingInGridMode = 7,
        [Description("Tripped")]
        // 0x8
        Tripped = 8,
        [Description("Unknown")]
        // 0xffff
        Unknown = 65535,
    };

    public static class HotelModuleStateExtensions
    {
        public static string ToString(this HotelModuleState entry)
        {
            switch (entry)
            {
                case HotelModuleState.Offline:
                    return "Offline";
                case HotelModuleState.ReadyToStart:
                    return "Ready To Start";
                case HotelModuleState.StartingInGridMode:
                    return "Starting In Grid Mode";
                case HotelModuleState.StartingInShoreMode:
                    return "Starting In Shore Mode";
                case HotelModuleState.OnlineInGridMode:
                    return "Online In Grid Mode";
                case HotelModuleState.OnlineInShoreMode:
                    return "Online In Shore Mode";
                case HotelModuleState.StoppingInShoreMode:
                    return "Stopping In Shore Mode";
                case HotelModuleState.StoppingInGridMode:
                    return "Stopping In Grid Mode";
                case HotelModuleState.Tripped:
                    return "Tripped";
                case HotelModuleState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PropulsionModuleState : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Ready To Start")]
        // 0x1
        ReadyToStart = 1,
        [Description("Running")]
        // 0x2
        Running = 2,
        [Description("Tripped")]
        // 0x3
        Tripped = 3,
        [Description("Unknown")]
        // 0xffff
        Unknown = 65535,
    };

    public static class PropulsionModuleStateExtensions
    {
        public static string ToString(this PropulsionModuleState entry)
        {
            switch (entry)
            {
                case PropulsionModuleState.Offline:
                    return "Offline";
                case PropulsionModuleState.ReadyToStart:
                    return "Ready To Start";
                case PropulsionModuleState.Running:
                    return "Running";
                case PropulsionModuleState.Tripped:
                    return "Tripped";
                case PropulsionModuleState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModuleResetCommandFlagID : uint
    {
        [Description("Reset")]
        // 0x0
        Reset = 0,
    };

    public static class ModuleResetCommandFlagIDExtensions
    {
        public static string ToString(this ModuleResetCommandFlagID entry)
        {
            switch (entry)
            {
                case ModuleResetCommandFlagID.Reset:
                    return "Reset";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModeResetCommand : uint
    {
        [Description("No Action")]
        // 0x0
        NoAction = 0,
        [Description("Mode Reset")]
        // 0x1
        ModeReset = 1,
    };

    public static class ModeResetCommandExtensions
    {
        public static string ToString(this ModeResetCommand entry)
        {
            switch (entry)
            {
                case ModeResetCommand.NoAction:
                    return "No Action";
                case ModeResetCommand.ModeReset:
                    return "Mode Reset";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModuleManualCommandFlagID : uint
    {
        [Description("Manual Control")]
        // 0x0
        ManualControl = 0,
        [Description("Start")]
        // 0x1
        Start = 1,
        [Description("Stop")]
        // 0x2
        Stop = 2,
    };

    public static class ModuleManualCommandFlagIDExtensions
    {
        public static string ToString(this ModuleManualCommandFlagID entry)
        {
            switch (entry)
            {
                case ModuleManualCommandFlagID.ManualControl:
                    return "Manual Control";
                case ModuleManualCommandFlagID.Start:
                    return "Start";
                case ModuleManualCommandFlagID.Stop:
                    return "Stop";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetInverterSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Inverter Layout 1")]
        InverterLayout1 = 1,
        [Description("Inverter Layout 2")]
        InverterLayout2 = 2,
    };

    public static class GensetInverterSubSectionsExtensions
    {
        public static string ToString(this GensetInverterSubSections entry)
        {
            switch (entry)
            {
                case GensetInverterSubSections.Binding:
                    return "Binding";
                case GensetInverterSubSections.InverterLayout1:
                    return "Inverter Layout 1";
                case GensetInverterSubSections.InverterLayout2:
                    return "Inverter Layout 2";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PropulsionInverterSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Inverter Layout 1")]
        InverterLayout1 = 1,
        [Description("Inverter Layout 2")]
        InverterLayout2 = 2,
    };

    public static class PropulsionInverterSubSectionsExtensions
    {
        public static string ToString(this PropulsionInverterSubSections entry)
        {
            switch (entry)
            {
                case PropulsionInverterSubSections.Binding:
                    return "Binding";
                case PropulsionInverterSubSections.InverterLayout1:
                    return "Inverter Layout 1";
                case PropulsionInverterSubSections.InverterLayout2:
                    return "Inverter Layout 2";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HouseInverterSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Inverter Layout 1")]
        InverterLayout1 = 1,
        [Description("Inverter Layout 2")]
        InverterLayout2 = 2,
    };

    public static class HouseInverterSubSectionsExtensions
    {
        public static string ToString(this HouseInverterSubSections entry)
        {
            switch (entry)
            {
                case HouseInverterSubSections.Binding:
                    return "Binding";
                case HouseInverterSubSections.InverterLayout1:
                    return "Inverter Layout 1";
                case HouseInverterSubSections.InverterLayout2:
                    return "Inverter Layout 2";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FilterSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Layout")]
        Layout = 1,
    };

    public static class FilterSubSectionsExtensions
    {
        public static string ToString(this FilterSubSections entry)
        {
            switch (entry)
            {
                case FilterSubSections.Binding:
                    return "Binding";
                case FilterSubSections.Layout:
                    return "Layout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum DCDCConverterSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Layout")]
        Layout = 1,
    };

    public static class DCDCConverterSubSectionsExtensions
    {
        public static string ToString(this DCDCConverterSubSections entry)
        {
            switch (entry)
            {
                case DCDCConverterSubSections.Binding:
                    return "Binding";
                case DCDCConverterSubSections.Layout:
                    return "Layout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringGroupSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Layout")]
        Layout = 1,
    };

    public static class BatteryStringGroupSubSectionsExtensions
    {
        public static string ToString(this BatteryStringGroupSubSections entry)
        {
            switch (entry)
            {
                case BatteryStringGroupSubSections.Binding:
                    return "Binding";
                case BatteryStringGroupSubSections.Layout:
                    return "Layout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // POWER
    //////////////////////////////////////////////////////////////////////////
    public class Power : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1000 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1000 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1000;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Power()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Power( double initialValue )
        {
            this.Value = initialValue;
        }

        public Power( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1000 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1000 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)1000 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Power t = obj as Power;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Power t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Power myPower )
        {
            return ( ( _BaseMinimum <= (short)myPower.BaseValue ) &&
                     ( (short)myPower.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Power myPower )
        {
            return Power.IsInRange( myPower );
        }

        public static implicit operator Power( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Power instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Power instantiated with baseValue ({baseValue}) < Power.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Power();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Power( short baseValue )
        {
            var instance = new Power();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Power

    //////////////////////////////////////////////////////////////////////////
    // TORQUE
    //////////////////////////////////////////////////////////////////////////
    public class Torque : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Torque()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Torque( double initialValue )
        {
            this.Value = initialValue;
        }

        public Torque( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " Nm";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Torque t = obj as Torque;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Torque t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Torque myTorque )
        {
            return ( ( _BaseMinimum <= (short)myTorque.BaseValue ) &&
                     ( (short)myTorque.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Torque myTorque )
        {
            return Torque.IsInRange( myTorque );
        }

        public static implicit operator Torque( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Torque instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Torque instantiated with baseValue ({baseValue}) < Torque.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Torque();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Torque( short baseValue )
        {
            var instance = new Torque();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Torque

    //////////////////////////////////////////////////////////////////////////
    // RPM
    //////////////////////////////////////////////////////////////////////////
    public class RPM : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPM()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPM( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPM( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPM t = obj as RPM;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPM t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( RPM myRPM )
        {
            return ( ( _BaseMinimum <= (short)myRPM.BaseValue ) &&
                     ( (short)myRPM.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPM myRPM )
        {
            return RPM.IsInRange( myRPM );
        }

        public static implicit operator RPM( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"RPM instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"RPM instantiated with baseValue ({baseValue}) < RPM.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new RPM();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator RPM( short baseValue )
        {
            var instance = new RPM();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPM

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE
    //////////////////////////////////////////////////////////////////////////
    public class Temperature : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Temperature()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Temperature( double initialValue )
        {
            this.Value = initialValue;
        }

        public Temperature( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " degC";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Temperature t = obj as Temperature;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Temperature t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Temperature myTemperature )
        {
            return ( ( _BaseMinimum <= (short)myTemperature.BaseValue ) &&
                     ( (short)myTemperature.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Temperature myTemperature )
        {
            return Temperature.IsInRange( myTemperature );
        }

        public static implicit operator Temperature( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) < Temperature.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Temperature();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Temperature( short baseValue )
        {
            var instance = new Temperature();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Temperature

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Percentage : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Percentage()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Percentage( double initialValue )
        {
            this.Value = initialValue;
        }

        public Percentage( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Percentage t = obj as Percentage;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Percentage t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Percentage myPercentage )
        {
            return ( ( _BaseMinimum <= (short)myPercentage.BaseValue ) &&
                     ( (short)myPercentage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Percentage myPercentage )
        {
            return Percentage.IsInRange( myPercentage );
        }

        public static implicit operator Percentage( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Percentage instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Percentage instantiated with baseValue ({baseValue}) < Percentage.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Percentage();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Percentage( short baseValue )
        {
            var instance = new Percentage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Percentage

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Voltage : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Voltage()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Voltage( double initialValue )
        {
            this.Value = initialValue;
        }

        public Voltage( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Voltage t = obj as Voltage;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Voltage t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Voltage myVoltage )
        {
            return ( ( _BaseMinimum <= (short)myVoltage.BaseValue ) &&
                     ( (short)myVoltage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Voltage myVoltage )
        {
            return Voltage.IsInRange( myVoltage );
        }

        public static implicit operator Voltage( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) < Voltage.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Voltage();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Voltage( short baseValue )
        {
            var instance = new Voltage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Voltage

    //////////////////////////////////////////////////////////////////////////
    // CURRENT
    //////////////////////////////////////////////////////////////////////////
    public class Current : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Current()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Current( double initialValue )
        {
            this.Value = initialValue;
        }

        public Current( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Current t = obj as Current;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Current t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Current myCurrent )
        {
            return ( ( _BaseMinimum <= (short)myCurrent.BaseValue ) &&
                     ( (short)myCurrent.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Current myCurrent )
        {
            return Current.IsInRange( myCurrent );
        }

        public static implicit operator Current( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Current instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Current instantiated with baseValue ({baseValue}) < Current.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Current();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Current( short baseValue )
        {
            var instance = new Current();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Current

    //////////////////////////////////////////////////////////////////////////
    // TIME
    //////////////////////////////////////////////////////////////////////////
    public class Time : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xffff
            Invalid = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)60 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65534 * (double)60 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 60;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Time()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Time( double initialValue )
        {
            this.Value = initialValue;
        }

        public Time( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)60 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65534 * (double)60 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)60 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Time t = obj as Time;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Time t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Time myTime )
        {
            return ( ( _BaseMinimum <= (ushort)myTime.BaseValue ) &&
                     ( (ushort)myTime.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Time myTime )
        {
            return Time.IsInRange( myTime );
        }

        public static implicit operator Time( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Time instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Time();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Time( ushort baseValue )
        {
            var instance = new Time();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Time

    //////////////////////////////////////////////////////////////////////////
    // FREQUENCY
    //////////////////////////////////////////////////////////////////////////
    public class Frequency : BaseNumericType
    {
        public enum Values : short
        {
            // 0x7fff
            Invalid = 32767,
        };

        public const double MinimumValue = ( ( (double)-32750 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)32750 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32750;
        private const short _BaseMaximum = 32750;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Frequency()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Frequency( double initialValue )
        {
            this.Value = initialValue;
        }

        public Frequency( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32750 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32750 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " Hz";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Frequency t = obj as Frequency;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Frequency t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Frequency myFrequency )
        {
            return ( ( _BaseMinimum <= (short)myFrequency.BaseValue ) &&
                     ( (short)myFrequency.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Frequency myFrequency )
        {
            return Frequency.IsInRange( myFrequency );
        }

        public static implicit operator Frequency( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Frequency instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Frequency instantiated with baseValue ({baseValue}) < Frequency.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Frequency();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Frequency( short baseValue )
        {
            var instance = new Frequency();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Frequency


// Structs

    // V1 INVERTER LAYOUT BINDING

    public class V1InverterLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WarningOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            HighestTemperatureOffset,
            Faults1Offset,
            Faults2Offset,
            WarningOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            HighestTemperatureOffset.PackInto( packer );
            Faults1Offset.PackInto( packer );
            Faults2Offset.PackInto( packer );
            WarningOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            HighestTemperatureOffset.UnpackFrom( unpacker );
            Faults1Offset.UnpackFrom( unpacker );
            Faults2Offset.UnpackFrom( unpacker );
            WarningOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, HighestTemperatureOffset: {HighestTemperatureOffset}, Faults1Offset: {Faults1Offset}, Faults2Offset: {Faults2Offset}, WarningOffset: {WarningOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress WarningOffset )
        {
            StatusOffset = this.StatusOffset;
            HighestTemperatureOffset = this.HighestTemperatureOffset;
            Faults1Offset = this.Faults1Offset;
            Faults2Offset = this.Faults2Offset;
            WarningOffset = this.WarningOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset, HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset, HamJet.Types.HJTypes.HoldingRegisterAddress WarningOffset)( V1InverterLayoutBinding value ) =>
        (
            value.StatusOffset,
            value.HighestTemperatureOffset,
            value.Faults1Offset,
            value.Faults2Offset,
            value.WarningOffset
        );

    };

    // V2 INVERTER LAYOUT 1 BINDING

    public class V2InverterLayout1Binding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Warning1Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            FaultsOffset,
            Warning1Offset,
            JunctionTemperatureOffset,
            BasePlateTemperatureOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            FaultsOffset.PackInto( packer );
            Warning1Offset.PackInto( packer );
            JunctionTemperatureOffset.PackInto( packer );
            BasePlateTemperatureOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            FaultsOffset.UnpackFrom( unpacker );
            Warning1Offset.UnpackFrom( unpacker );
            JunctionTemperatureOffset.UnpackFrom( unpacker );
            BasePlateTemperatureOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, FaultsOffset: {FaultsOffset}, Warning1Offset: {Warning1Offset}, JunctionTemperatureOffset: {JunctionTemperatureOffset}, BasePlateTemperatureOffset: {BasePlateTemperatureOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress Warning1Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset )
        {
            StatusOffset = this.StatusOffset;
            FaultsOffset = this.FaultsOffset;
            Warning1Offset = this.Warning1Offset;
            JunctionTemperatureOffset = this.JunctionTemperatureOffset;
            BasePlateTemperatureOffset = this.BasePlateTemperatureOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress Warning1Offset, HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset)( V2InverterLayout1Binding value ) =>
        (
            value.StatusOffset,
            value.FaultsOffset,
            value.Warning1Offset,
            value.JunctionTemperatureOffset,
            value.BasePlateTemperatureOffset
        );

    };

    // V2 INVERTER LAYOUT 2 BINDING

    public class V2InverterLayout2Binding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Warning2Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StateOffset = 0,
            Warning2Offset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StateOffset.PackInto( packer );
            Warning2Offset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StateOffset.UnpackFrom( unpacker );
            Warning2Offset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StateOffset: {StateOffset}, Warning2Offset: {Warning2Offset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress Warning2Offset )
        {
            StateOffset = this.StateOffset;
            Warning2Offset = this.Warning2Offset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset, HamJet.Types.HJTypes.HoldingRegisterAddress Warning2Offset)( V2InverterLayout2Binding value ) =>
        (
            value.StateOffset,
            value.Warning2Offset
        );

    };

    // INVERTER BINDING

    public class InverterBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress2 = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            BaseAddress1.PackInto( packer );
            BaseAddress2.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            BaseAddress1.UnpackFrom( unpacker );
            BaseAddress2.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{BaseAddress1: {BaseAddress1}, BaseAddress2: {BaseAddress2}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress1, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress2 )
        {
            BaseAddress1 = this.BaseAddress1;
            BaseAddress2 = this.BaseAddress2;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress1, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress2)( InverterBinding value ) =>
        (
            value.BaseAddress1,
            value.BaseAddress2
        );

    };

    // PROPULSION INVERTER BINDING

    public class PropulsionInverterBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Status = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            Status,
            Faults,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            Status.PackInto( packer );
            Faults.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
            Faults.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, Status: {Status}, Faults: {Faults}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress Status, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults )
        {
            GlobalIndex = this.GlobalIndex;
            Status = this.Status;
            Faults = this.Faults;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress Status, HamJet.Types.HJTypes.HoldingRegisterAddress Faults)( PropulsionInverterBinding value ) =>
        (
            value.GlobalIndex,
            value.Status,
            value.Faults
        );

    };

    // GENSET INVERTER BINDING

    public class GensetInverterBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Status = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            Status,
            Faults,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            Status.PackInto( packer );
            Faults.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
            Faults.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, Status: {Status}, Faults: {Faults}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress Status, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults )
        {
            GlobalIndex = this.GlobalIndex;
            Status = this.Status;
            Faults = this.Faults;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress Status, HamJet.Types.HJTypes.HoldingRegisterAddress Faults)( GensetInverterBinding value ) =>
        (
            value.GlobalIndex,
            value.Status,
            value.Faults
        );

    };

    // HOUSE INVERTER BINDING

    public class HouseInverterBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Status = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults2 = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            Status,
            Faults1,
            Faults2,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            Status.PackInto( packer );
            Faults1.PackInto( packer );
            Faults2.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
            Faults1.UnpackFrom( unpacker );
            Faults2.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, Status: {Status}, Faults1: {Faults1}, Faults2: {Faults2}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress Status, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults1, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults2 )
        {
            GlobalIndex = this.GlobalIndex;
            Status = this.Status;
            Faults1 = this.Faults1;
            Faults2 = this.Faults2;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress Status, HamJet.Types.HJTypes.HoldingRegisterAddress Faults1, HamJet.Types.HJTypes.HoldingRegisterAddress Faults2)( HouseInverterBinding value ) =>
        (
            value.GlobalIndex,
            value.Status,
            value.Faults1,
            value.Faults2
        );

    };

    // EDITRON CONTROL SYSTEM BINDING

    public class EditronControlSystemBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VersionMajor = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VersionMinor = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VersionInternal = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionToOtherECSOK = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord2 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            LiveCounter,
            VersionMajor,
            VersionMinor,
            VersionInternal,
            IOWarningWord1,
            ConnectionToOtherECSOK,
            ConnectionLostWarningWord1,
            ConnectionLostWarningWord2,
            ECSStatusWord,
            ECSWarningWord,
            ECSFaultWord,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            LiveCounter.PackInto( packer );
            VersionMajor.PackInto( packer );
            VersionMinor.PackInto( packer );
            VersionInternal.PackInto( packer );
            IOWarningWord1.PackInto( packer );
            ConnectionToOtherECSOK.PackInto( packer );
            ConnectionLostWarningWord1.PackInto( packer );
            ConnectionLostWarningWord2.PackInto( packer );
            ECSStatusWord.PackInto( packer );
            ECSWarningWord.PackInto( packer );
            ECSFaultWord.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            LiveCounter.UnpackFrom( unpacker );
            VersionMajor.UnpackFrom( unpacker );
            VersionMinor.UnpackFrom( unpacker );
            VersionInternal.UnpackFrom( unpacker );
            IOWarningWord1.UnpackFrom( unpacker );
            ConnectionToOtherECSOK.UnpackFrom( unpacker );
            ConnectionLostWarningWord1.UnpackFrom( unpacker );
            ConnectionLostWarningWord2.UnpackFrom( unpacker );
            ECSStatusWord.UnpackFrom( unpacker );
            ECSWarningWord.UnpackFrom( unpacker );
            ECSFaultWord.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, LiveCounter: {LiveCounter}, VersionMajor: {VersionMajor}, VersionMinor: {VersionMinor}, VersionInternal: {VersionInternal}, IOWarningWord1: {IOWarningWord1}, ConnectionToOtherECSOK: {ConnectionToOtherECSOK}, ConnectionLostWarningWord1: {ConnectionLostWarningWord1}, ConnectionLostWarningWord2: {ConnectionLostWarningWord2}, ECSStatusWord: {ECSStatusWord}, ECSWarningWord: {ECSWarningWord}, ECSFaultWord: {ECSFaultWord}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress VersionMajor, out HamJet.Types.HJTypes.HoldingRegisterAddress VersionMinor, out HamJet.Types.HJTypes.HoldingRegisterAddress VersionInternal, out HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionToOtherECSOK, out HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord2, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord )
        {
            GlobalIndex = this.GlobalIndex;
            LiveCounter = this.LiveCounter;
            VersionMajor = this.VersionMajor;
            VersionMinor = this.VersionMinor;
            VersionInternal = this.VersionInternal;
            IOWarningWord1 = this.IOWarningWord1;
            ConnectionToOtherECSOK = this.ConnectionToOtherECSOK;
            ConnectionLostWarningWord1 = this.ConnectionLostWarningWord1;
            ConnectionLostWarningWord2 = this.ConnectionLostWarningWord2;
            ECSStatusWord = this.ECSStatusWord;
            ECSWarningWord = this.ECSWarningWord;
            ECSFaultWord = this.ECSFaultWord;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress VersionMajor, HamJet.Types.HJTypes.HoldingRegisterAddress VersionMinor, HamJet.Types.HJTypes.HoldingRegisterAddress VersionInternal, HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1, HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionToOtherECSOK, HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord1, HamJet.Types.HJTypes.HoldingRegisterAddress ConnectionLostWarningWord2, HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord, HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord)( EditronControlSystemBinding value ) =>
        (
            value.GlobalIndex,
            value.LiveCounter,
            value.VersionMajor,
            value.VersionMinor,
            value.VersionInternal,
            value.IOWarningWord1,
            value.ConnectionToOtherECSOK,
            value.ConnectionLostWarningWord1,
            value.ConnectionLostWarningWord2,
            value.ECSStatusWord,
            value.ECSWarningWord,
            value.ECSFaultWord
        );

    };

    // EDITRON CONTROL SYSTEM BINDING 2

    public class EditronControlSystemBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord2 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord2 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            LiveCounter,
            IOWarningWord1,
            IOWarningWord2,
            ECSStatusWord,
            ECSWarningWord1,
            ECSWarningWord2,
            ECSFaultWord,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            LiveCounter.PackInto( packer );
            IOWarningWord1.PackInto( packer );
            IOWarningWord2.PackInto( packer );
            ECSStatusWord.PackInto( packer );
            ECSWarningWord1.PackInto( packer );
            ECSWarningWord2.PackInto( packer );
            ECSFaultWord.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            LiveCounter.UnpackFrom( unpacker );
            IOWarningWord1.UnpackFrom( unpacker );
            IOWarningWord2.UnpackFrom( unpacker );
            ECSStatusWord.UnpackFrom( unpacker );
            ECSWarningWord1.UnpackFrom( unpacker );
            ECSWarningWord2.UnpackFrom( unpacker );
            ECSFaultWord.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, LiveCounter: {LiveCounter}, IOWarningWord1: {IOWarningWord1}, IOWarningWord2: {IOWarningWord2}, ECSStatusWord: {ECSStatusWord}, ECSWarningWord1: {ECSWarningWord1}, ECSWarningWord2: {ECSWarningWord2}, ECSFaultWord: {ECSFaultWord}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord2, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord2, out HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord )
        {
            GlobalIndex = this.GlobalIndex;
            LiveCounter = this.LiveCounter;
            IOWarningWord1 = this.IOWarningWord1;
            IOWarningWord2 = this.IOWarningWord2;
            ECSStatusWord = this.ECSStatusWord;
            ECSWarningWord1 = this.ECSWarningWord1;
            ECSWarningWord2 = this.ECSWarningWord2;
            ECSFaultWord = this.ECSFaultWord;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord1, HamJet.Types.HJTypes.HoldingRegisterAddress IOWarningWord2, HamJet.Types.HJTypes.HoldingRegisterAddress ECSStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord1, HamJet.Types.HJTypes.HoldingRegisterAddress ECSWarningWord2, HamJet.Types.HJTypes.HoldingRegisterAddress ECSFaultWord)( EditronControlSystemBinding2 value ) =>
        (
            value.GlobalIndex,
            value.LiveCounter,
            value.IOWarningWord1,
            value.IOWarningWord2,
            value.ECSStatusWord,
            value.ECSWarningWord1,
            value.ECSWarningWord2,
            value.ECSFaultWord
        );

    };

    // ELECTRIC PROPULSION LINE BINDING

    public class ElectricPropulsionLineBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Notification = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            ModuleState,
            PropulsionMode,
            AllowedPropulsionModes,
            VesselRequirements,
            PropulsionState,
            RemoteControlStatus,
            RCSPropulsionReady,
            RCSPropulsionRunning,
            RCSIsInControl,
            RCSReferenceOut,
            RCSReferenceIn,
            RCSControlStationStatus,
            RCSControlStationNotification,
            PowerFeedback,
            TorqueFeedback,
            RPMFeedback,
            DriveReference,
            TorquePercent,
            MotorFault,
            MotorWarning,
            Notification,
            ModuleManualStatus,
            PropulsionModuleState,
            RemoteControlRequest,
            RCSRequestControl,
            PropulsionModeCommand,
            RCSStart,
            RCSStop,
            PowerReference,
            TorqueReference,
            RPMReference,
            LiveCounter,
            ResetCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            ModuleState.PackInto( packer );
            PropulsionMode.PackInto( packer );
            AllowedPropulsionModes.PackInto( packer );
            VesselRequirements.PackInto( packer );
            PropulsionState.PackInto( packer );
            RemoteControlStatus.PackInto( packer );
            RCSPropulsionReady.PackInto( packer );
            RCSPropulsionRunning.PackInto( packer );
            RCSIsInControl.PackInto( packer );
            RCSReferenceOut.PackInto( packer );
            RCSReferenceIn.PackInto( packer );
            RCSControlStationStatus.PackInto( packer );
            RCSControlStationNotification.PackInto( packer );
            PowerFeedback.PackInto( packer );
            TorqueFeedback.PackInto( packer );
            RPMFeedback.PackInto( packer );
            DriveReference.PackInto( packer );
            TorquePercent.PackInto( packer );
            MotorFault.PackInto( packer );
            MotorWarning.PackInto( packer );
            Notification.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            PropulsionModuleState.PackInto( packer );
            RemoteControlRequest.PackInto( packer );
            RCSRequestControl.PackInto( packer );
            PropulsionModeCommand.PackInto( packer );
            RCSStart.PackInto( packer );
            RCSStop.PackInto( packer );
            PowerReference.PackInto( packer );
            TorqueReference.PackInto( packer );
            RPMReference.PackInto( packer );
            LiveCounter.PackInto( packer );
            ResetCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            PropulsionMode.UnpackFrom( unpacker );
            AllowedPropulsionModes.UnpackFrom( unpacker );
            VesselRequirements.UnpackFrom( unpacker );
            PropulsionState.UnpackFrom( unpacker );
            RemoteControlStatus.UnpackFrom( unpacker );
            RCSPropulsionReady.UnpackFrom( unpacker );
            RCSPropulsionRunning.UnpackFrom( unpacker );
            RCSIsInControl.UnpackFrom( unpacker );
            RCSReferenceOut.UnpackFrom( unpacker );
            RCSReferenceIn.UnpackFrom( unpacker );
            RCSControlStationStatus.UnpackFrom( unpacker );
            RCSControlStationNotification.UnpackFrom( unpacker );
            PowerFeedback.UnpackFrom( unpacker );
            TorqueFeedback.UnpackFrom( unpacker );
            RPMFeedback.UnpackFrom( unpacker );
            DriveReference.UnpackFrom( unpacker );
            TorquePercent.UnpackFrom( unpacker );
            MotorFault.UnpackFrom( unpacker );
            MotorWarning.UnpackFrom( unpacker );
            Notification.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            PropulsionModuleState.UnpackFrom( unpacker );
            RemoteControlRequest.UnpackFrom( unpacker );
            RCSRequestControl.UnpackFrom( unpacker );
            PropulsionModeCommand.UnpackFrom( unpacker );
            RCSStart.UnpackFrom( unpacker );
            RCSStop.UnpackFrom( unpacker );
            PowerReference.UnpackFrom( unpacker );
            TorqueReference.UnpackFrom( unpacker );
            RPMReference.UnpackFrom( unpacker );
            LiveCounter.UnpackFrom( unpacker );
            ResetCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, ModuleState: {ModuleState}, PropulsionMode: {PropulsionMode}, AllowedPropulsionModes: {AllowedPropulsionModes}, VesselRequirements: {VesselRequirements}, PropulsionState: {PropulsionState}, RemoteControlStatus: {RemoteControlStatus}, RCSPropulsionReady: {RCSPropulsionReady}, RCSPropulsionRunning: {RCSPropulsionRunning}, RCSIsInControl: {RCSIsInControl}, RCSReferenceOut: {RCSReferenceOut}, RCSReferenceIn: {RCSReferenceIn}, RCSControlStationStatus: {RCSControlStationStatus}, RCSControlStationNotification: {RCSControlStationNotification}, PowerFeedback: {PowerFeedback}, TorqueFeedback: {TorqueFeedback}, RPMFeedback: {RPMFeedback}, DriveReference: {DriveReference}, TorquePercent: {TorquePercent}, MotorFault: {MotorFault}, MotorWarning: {MotorWarning}, Notification: {Notification}, ModuleManualStatus: {ModuleManualStatus}, PropulsionModuleState: {PropulsionModuleState}, RemoteControlRequest: {RemoteControlRequest}, RCSRequestControl: {RCSRequestControl}, PropulsionModeCommand: {PropulsionModeCommand}, RCSStart: {RCSStart}, RCSStop: {RCSStop}, PowerReference: {PowerReference}, TorqueReference: {TorqueReference}, RPMReference: {RPMReference}, LiveCounter: {LiveCounter}, ResetCommand: {ResetCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode, out HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState, out HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference, out HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, out HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault, out HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning, out HamJet.Types.HJTypes.HoldingRegisterAddress Notification, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference, out HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference, out HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference, out HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand )
        {
            GlobalIndex = this.GlobalIndex;
            ModuleState = this.ModuleState;
            PropulsionMode = this.PropulsionMode;
            AllowedPropulsionModes = this.AllowedPropulsionModes;
            VesselRequirements = this.VesselRequirements;
            PropulsionState = this.PropulsionState;
            RemoteControlStatus = this.RemoteControlStatus;
            RCSPropulsionReady = this.RCSPropulsionReady;
            RCSPropulsionRunning = this.RCSPropulsionRunning;
            RCSIsInControl = this.RCSIsInControl;
            RCSReferenceOut = this.RCSReferenceOut;
            RCSReferenceIn = this.RCSReferenceIn;
            RCSControlStationStatus = this.RCSControlStationStatus;
            RCSControlStationNotification = this.RCSControlStationNotification;
            PowerFeedback = this.PowerFeedback;
            TorqueFeedback = this.TorqueFeedback;
            RPMFeedback = this.RPMFeedback;
            DriveReference = this.DriveReference;
            TorquePercent = this.TorquePercent;
            MotorFault = this.MotorFault;
            MotorWarning = this.MotorWarning;
            Notification = this.Notification;
            ModuleManualStatus = this.ModuleManualStatus;
            PropulsionModuleState = this.PropulsionModuleState;
            RemoteControlRequest = this.RemoteControlRequest;
            RCSRequestControl = this.RCSRequestControl;
            PropulsionModeCommand = this.PropulsionModeCommand;
            RCSStart = this.RCSStart;
            RCSStop = this.RCSStop;
            PowerReference = this.PowerReference;
            TorqueReference = this.TorqueReference;
            RPMReference = this.RPMReference;
            LiveCounter = this.LiveCounter;
            ResetCommand = this.ResetCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode, HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes, HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState, HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus, HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady, HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning, HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl, HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut, HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn, HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus, HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification, HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference, HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault, HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning, HamJet.Types.HJTypes.HoldingRegisterAddress Notification, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest, HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart, HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop, HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference, HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference, HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference, HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand)( ElectricPropulsionLineBinding value ) =>
        (
            value.GlobalIndex,
            value.ModuleState,
            value.PropulsionMode,
            value.AllowedPropulsionModes,
            value.VesselRequirements,
            value.PropulsionState,
            value.RemoteControlStatus,
            value.RCSPropulsionReady,
            value.RCSPropulsionRunning,
            value.RCSIsInControl,
            value.RCSReferenceOut,
            value.RCSReferenceIn,
            value.RCSControlStationStatus,
            value.RCSControlStationNotification,
            value.PowerFeedback,
            value.TorqueFeedback,
            value.RPMFeedback,
            value.DriveReference,
            value.TorquePercent,
            value.MotorFault,
            value.MotorWarning,
            value.Notification,
            value.ModuleManualStatus,
            value.PropulsionModuleState,
            value.RemoteControlRequest,
            value.RCSRequestControl,
            value.PropulsionModeCommand,
            value.RCSStart,
            value.RCSStop,
            value.PowerReference,
            value.TorqueReference,
            value.RPMReference,
            value.LiveCounter,
            value.ResetCommand
        );

    };

    // ELECTRIC PROPULSION LINE BINDING 2

    public class ElectricPropulsionLineBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Notification = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            ModuleState,
            PropulsionMode,
            AllowedPropulsionModes,
            VesselRequirements,
            PropulsionState,
            RemoteControlStatus,
            RCSPropulsionReady,
            RCSPropulsionRunning,
            RCSIsInControl,
            RCSReferenceOut,
            RCSReferenceIn,
            RCSControlStationStatus,
            RCSControlStationNotification,
            PowerFeedback,
            TorqueFeedback,
            RPMFeedback,
            DriveReference,
            TorquePercent,
            MotorFault,
            MotorWarning,
            Notification,
            ModuleManualStatus,
            PropulsionModuleState,
            RemoteControlRequest,
            RCSRequestControl,
            PropulsionModeCommand,
            RCSStart,
            RCSStop,
            PowerReference,
            TorqueReference,
            RPMReference,
            LiveCounter,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            ModuleState.PackInto( packer );
            PropulsionMode.PackInto( packer );
            AllowedPropulsionModes.PackInto( packer );
            VesselRequirements.PackInto( packer );
            PropulsionState.PackInto( packer );
            RemoteControlStatus.PackInto( packer );
            RCSPropulsionReady.PackInto( packer );
            RCSPropulsionRunning.PackInto( packer );
            RCSIsInControl.PackInto( packer );
            RCSReferenceOut.PackInto( packer );
            RCSReferenceIn.PackInto( packer );
            RCSControlStationStatus.PackInto( packer );
            RCSControlStationNotification.PackInto( packer );
            PowerFeedback.PackInto( packer );
            TorqueFeedback.PackInto( packer );
            RPMFeedback.PackInto( packer );
            DriveReference.PackInto( packer );
            TorquePercent.PackInto( packer );
            MotorFault.PackInto( packer );
            MotorWarning.PackInto( packer );
            Notification.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            PropulsionModuleState.PackInto( packer );
            RemoteControlRequest.PackInto( packer );
            RCSRequestControl.PackInto( packer );
            PropulsionModeCommand.PackInto( packer );
            RCSStart.PackInto( packer );
            RCSStop.PackInto( packer );
            PowerReference.PackInto( packer );
            TorqueReference.PackInto( packer );
            RPMReference.PackInto( packer );
            LiveCounter.PackInto( packer );
            ModuleResetCommand.PackInto( packer );
            ModuleManualCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            PropulsionMode.UnpackFrom( unpacker );
            AllowedPropulsionModes.UnpackFrom( unpacker );
            VesselRequirements.UnpackFrom( unpacker );
            PropulsionState.UnpackFrom( unpacker );
            RemoteControlStatus.UnpackFrom( unpacker );
            RCSPropulsionReady.UnpackFrom( unpacker );
            RCSPropulsionRunning.UnpackFrom( unpacker );
            RCSIsInControl.UnpackFrom( unpacker );
            RCSReferenceOut.UnpackFrom( unpacker );
            RCSReferenceIn.UnpackFrom( unpacker );
            RCSControlStationStatus.UnpackFrom( unpacker );
            RCSControlStationNotification.UnpackFrom( unpacker );
            PowerFeedback.UnpackFrom( unpacker );
            TorqueFeedback.UnpackFrom( unpacker );
            RPMFeedback.UnpackFrom( unpacker );
            DriveReference.UnpackFrom( unpacker );
            TorquePercent.UnpackFrom( unpacker );
            MotorFault.UnpackFrom( unpacker );
            MotorWarning.UnpackFrom( unpacker );
            Notification.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            PropulsionModuleState.UnpackFrom( unpacker );
            RemoteControlRequest.UnpackFrom( unpacker );
            RCSRequestControl.UnpackFrom( unpacker );
            PropulsionModeCommand.UnpackFrom( unpacker );
            RCSStart.UnpackFrom( unpacker );
            RCSStop.UnpackFrom( unpacker );
            PowerReference.UnpackFrom( unpacker );
            TorqueReference.UnpackFrom( unpacker );
            RPMReference.UnpackFrom( unpacker );
            LiveCounter.UnpackFrom( unpacker );
            ModuleResetCommand.UnpackFrom( unpacker );
            ModuleManualCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, ModuleState: {ModuleState}, PropulsionMode: {PropulsionMode}, AllowedPropulsionModes: {AllowedPropulsionModes}, VesselRequirements: {VesselRequirements}, PropulsionState: {PropulsionState}, RemoteControlStatus: {RemoteControlStatus}, RCSPropulsionReady: {RCSPropulsionReady}, RCSPropulsionRunning: {RCSPropulsionRunning}, RCSIsInControl: {RCSIsInControl}, RCSReferenceOut: {RCSReferenceOut}, RCSReferenceIn: {RCSReferenceIn}, RCSControlStationStatus: {RCSControlStationStatus}, RCSControlStationNotification: {RCSControlStationNotification}, PowerFeedback: {PowerFeedback}, TorqueFeedback: {TorqueFeedback}, RPMFeedback: {RPMFeedback}, DriveReference: {DriveReference}, TorquePercent: {TorquePercent}, MotorFault: {MotorFault}, MotorWarning: {MotorWarning}, Notification: {Notification}, ModuleManualStatus: {ModuleManualStatus}, PropulsionModuleState: {PropulsionModuleState}, RemoteControlRequest: {RemoteControlRequest}, RCSRequestControl: {RCSRequestControl}, PropulsionModeCommand: {PropulsionModeCommand}, RCSStart: {RCSStart}, RCSStop: {RCSStop}, PowerReference: {PowerReference}, TorqueReference: {TorqueReference}, RPMReference: {RPMReference}, LiveCounter: {LiveCounter}, ModuleResetCommand: {ModuleResetCommand}, ModuleManualCommand: {ModuleManualCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode, out HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState, out HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference, out HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, out HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault, out HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning, out HamJet.Types.HJTypes.HoldingRegisterAddress Notification, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl, out HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart, out HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference, out HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference, out HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference, out HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand )
        {
            GlobalIndex = this.GlobalIndex;
            ModuleState = this.ModuleState;
            PropulsionMode = this.PropulsionMode;
            AllowedPropulsionModes = this.AllowedPropulsionModes;
            VesselRequirements = this.VesselRequirements;
            PropulsionState = this.PropulsionState;
            RemoteControlStatus = this.RemoteControlStatus;
            RCSPropulsionReady = this.RCSPropulsionReady;
            RCSPropulsionRunning = this.RCSPropulsionRunning;
            RCSIsInControl = this.RCSIsInControl;
            RCSReferenceOut = this.RCSReferenceOut;
            RCSReferenceIn = this.RCSReferenceIn;
            RCSControlStationStatus = this.RCSControlStationStatus;
            RCSControlStationNotification = this.RCSControlStationNotification;
            PowerFeedback = this.PowerFeedback;
            TorqueFeedback = this.TorqueFeedback;
            RPMFeedback = this.RPMFeedback;
            DriveReference = this.DriveReference;
            TorquePercent = this.TorquePercent;
            MotorFault = this.MotorFault;
            MotorWarning = this.MotorWarning;
            Notification = this.Notification;
            ModuleManualStatus = this.ModuleManualStatus;
            PropulsionModuleState = this.PropulsionModuleState;
            RemoteControlRequest = this.RemoteControlRequest;
            RCSRequestControl = this.RCSRequestControl;
            PropulsionModeCommand = this.PropulsionModeCommand;
            RCSStart = this.RCSStart;
            RCSStop = this.RCSStop;
            PowerReference = this.PowerReference;
            TorqueReference = this.TorqueReference;
            RPMReference = this.RPMReference;
            LiveCounter = this.LiveCounter;
            ModuleResetCommand = this.ModuleResetCommand;
            ModuleManualCommand = this.ModuleManualCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionMode, HamJet.Types.HJTypes.HoldingRegisterAddress AllowedPropulsionModes, HamJet.Types.HJTypes.HoldingRegisterAddress VesselRequirements, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionState, HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlStatus, HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionReady, HamJet.Types.HJTypes.HoldingRegisterAddress RCSPropulsionRunning, HamJet.Types.HJTypes.HoldingRegisterAddress RCSIsInControl, HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceOut, HamJet.Types.HJTypes.HoldingRegisterAddress RCSReferenceIn, HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationStatus, HamJet.Types.HJTypes.HoldingRegisterAddress RCSControlStationNotification, HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress TorqueFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress RPMFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress DriveReference, HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, HamJet.Types.HJTypes.HoldingRegisterAddress MotorFault, HamJet.Types.HJTypes.HoldingRegisterAddress MotorWarning, HamJet.Types.HJTypes.HoldingRegisterAddress Notification, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress RemoteControlRequest, HamJet.Types.HJTypes.HoldingRegisterAddress RCSRequestControl, HamJet.Types.HJTypes.HoldingRegisterAddress PropulsionModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress RCSStart, HamJet.Types.HJTypes.HoldingRegisterAddress RCSStop, HamJet.Types.HJTypes.HoldingRegisterAddress PowerReference, HamJet.Types.HJTypes.HoldingRegisterAddress TorqueReference, HamJet.Types.HJTypes.HoldingRegisterAddress RPMReference, HamJet.Types.HJTypes.HoldingRegisterAddress LiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand)( ElectricPropulsionLineBinding2 value ) =>
        (
            value.GlobalIndex,
            value.ModuleState,
            value.PropulsionMode,
            value.AllowedPropulsionModes,
            value.VesselRequirements,
            value.PropulsionState,
            value.RemoteControlStatus,
            value.RCSPropulsionReady,
            value.RCSPropulsionRunning,
            value.RCSIsInControl,
            value.RCSReferenceOut,
            value.RCSReferenceIn,
            value.RCSControlStationStatus,
            value.RCSControlStationNotification,
            value.PowerFeedback,
            value.TorqueFeedback,
            value.RPMFeedback,
            value.DriveReference,
            value.TorquePercent,
            value.MotorFault,
            value.MotorWarning,
            value.Notification,
            value.ModuleManualStatus,
            value.PropulsionModuleState,
            value.RemoteControlRequest,
            value.RCSRequestControl,
            value.PropulsionModeCommand,
            value.RCSStart,
            value.RCSStop,
            value.PowerReference,
            value.TorqueReference,
            value.RPMReference,
            value.LiveCounter,
            value.ModuleResetCommand,
            value.ModuleManualCommand
        );

    };

    // ELECTRIC MACHINE BINDING

    public class ElectricMachineBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DEndBearingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress NEndBearingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress UWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            DEndBearingTemperature,
            NEndBearingTemperature,
            WindingTemperature,
            UWindingTemperature,
            VWindingTemperature,
            WWindingTemperature,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            DEndBearingTemperature.PackInto( packer );
            NEndBearingTemperature.PackInto( packer );
            WindingTemperature.PackInto( packer );
            UWindingTemperature.PackInto( packer );
            VWindingTemperature.PackInto( packer );
            WWindingTemperature.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            DEndBearingTemperature.UnpackFrom( unpacker );
            NEndBearingTemperature.UnpackFrom( unpacker );
            WindingTemperature.UnpackFrom( unpacker );
            UWindingTemperature.UnpackFrom( unpacker );
            VWindingTemperature.UnpackFrom( unpacker );
            WWindingTemperature.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, DEndBearingTemperature: {DEndBearingTemperature}, NEndBearingTemperature: {NEndBearingTemperature}, WindingTemperature: {WindingTemperature}, UWindingTemperature: {UWindingTemperature}, VWindingTemperature: {VWindingTemperature}, WWindingTemperature: {WWindingTemperature}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress DEndBearingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress NEndBearingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress WindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress UWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress VWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress WWindingTemperature )
        {
            GlobalIndex = this.GlobalIndex;
            DEndBearingTemperature = this.DEndBearingTemperature;
            NEndBearingTemperature = this.NEndBearingTemperature;
            WindingTemperature = this.WindingTemperature;
            UWindingTemperature = this.UWindingTemperature;
            VWindingTemperature = this.VWindingTemperature;
            WWindingTemperature = this.WWindingTemperature;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress DEndBearingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress NEndBearingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress WindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress UWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress VWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress WWindingTemperature)( ElectricMachineBinding value ) =>
        (
            value.GlobalIndex,
            value.DEndBearingTemperature,
            value.NEndBearingTemperature,
            value.WindingTemperature,
            value.UWindingTemperature,
            value.VWindingTemperature,
            value.WWindingTemperature
        );

    };

    // ENERGY STORAGE SYSTEM BINDING

    public class EnergyStorageSystemBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}}}";
        }

    };

    // V1 BATTERY STRING GROUP LAYOUT BINDING

    public class V1BatteryStringGroupLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CoilPackTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            ModuleStateOffset = 0,
            WarningsOffset,
            FaultsOffset,
            PowerOffset,
            VoltageOffset,
            CoilPackTemperatureOffset,
            ConnectedStringCountOffset,
            StateOfChargeOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            ModuleStateOffset.PackInto( packer );
            WarningsOffset.PackInto( packer );
            FaultsOffset.PackInto( packer );
            PowerOffset.PackInto( packer );
            VoltageOffset.PackInto( packer );
            CoilPackTemperatureOffset.PackInto( packer );
            ConnectedStringCountOffset.PackInto( packer );
            StateOfChargeOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            ModuleStateOffset.UnpackFrom( unpacker );
            WarningsOffset.UnpackFrom( unpacker );
            FaultsOffset.UnpackFrom( unpacker );
            PowerOffset.UnpackFrom( unpacker );
            VoltageOffset.UnpackFrom( unpacker );
            CoilPackTemperatureOffset.UnpackFrom( unpacker );
            ConnectedStringCountOffset.UnpackFrom( unpacker );
            StateOfChargeOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{ModuleStateOffset: {ModuleStateOffset}, WarningsOffset: {WarningsOffset}, FaultsOffset: {FaultsOffset}, PowerOffset: {PowerOffset}, VoltageOffset: {VoltageOffset}, CoilPackTemperatureOffset: {CoilPackTemperatureOffset}, ConnectedStringCountOffset: {ConnectedStringCountOffset}, StateOfChargeOffset: {StateOfChargeOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CoilPackTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset )
        {
            ModuleStateOffset = this.ModuleStateOffset;
            WarningsOffset = this.WarningsOffset;
            FaultsOffset = this.FaultsOffset;
            PowerOffset = this.PowerOffset;
            VoltageOffset = this.VoltageOffset;
            CoilPackTemperatureOffset = this.CoilPackTemperatureOffset;
            ConnectedStringCountOffset = this.ConnectedStringCountOffset;
            StateOfChargeOffset = this.StateOfChargeOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset, HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset, HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CoilPackTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset)( V1BatteryStringGroupLayoutBinding value ) =>
        (
            value.ModuleStateOffset,
            value.WarningsOffset,
            value.FaultsOffset,
            value.PowerOffset,
            value.VoltageOffset,
            value.CoilPackTemperatureOffset,
            value.ConnectedStringCountOffset,
            value.StateOfChargeOffset
        );

    };

    // V2 BATTERY STRING GROUP LAYOUT BINDING

    public class V2BatteryStringGroupLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BatteryBusVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress InductorUTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress InductorVTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress InductorWTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EstimatedRemainingBatteryTimeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            ModuleStateOffset,
            ModuleManualStatusOffset,
            WarningsOffset,
            FaultsOffset,
            PowerOffset,
            VoltageOffset,
            BatteryBusVoltageOffset,
            InductorUTemperatureOffset,
            InductorVTemperatureOffset,
            InductorWTemperatureOffset,
            ConnectedStringCountOffset,
            StateOfChargeOffset,
            EstimatedRemainingBatteryTimeOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            ModuleStateOffset.PackInto( packer );
            ModuleManualStatusOffset.PackInto( packer );
            WarningsOffset.PackInto( packer );
            FaultsOffset.PackInto( packer );
            PowerOffset.PackInto( packer );
            VoltageOffset.PackInto( packer );
            BatteryBusVoltageOffset.PackInto( packer );
            InductorUTemperatureOffset.PackInto( packer );
            InductorVTemperatureOffset.PackInto( packer );
            InductorWTemperatureOffset.PackInto( packer );
            ConnectedStringCountOffset.PackInto( packer );
            StateOfChargeOffset.PackInto( packer );
            EstimatedRemainingBatteryTimeOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            ModuleStateOffset.UnpackFrom( unpacker );
            ModuleManualStatusOffset.UnpackFrom( unpacker );
            WarningsOffset.UnpackFrom( unpacker );
            FaultsOffset.UnpackFrom( unpacker );
            PowerOffset.UnpackFrom( unpacker );
            VoltageOffset.UnpackFrom( unpacker );
            BatteryBusVoltageOffset.UnpackFrom( unpacker );
            InductorUTemperatureOffset.UnpackFrom( unpacker );
            InductorVTemperatureOffset.UnpackFrom( unpacker );
            InductorWTemperatureOffset.UnpackFrom( unpacker );
            ConnectedStringCountOffset.UnpackFrom( unpacker );
            StateOfChargeOffset.UnpackFrom( unpacker );
            EstimatedRemainingBatteryTimeOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, ModuleStateOffset: {ModuleStateOffset}, ModuleManualStatusOffset: {ModuleManualStatusOffset}, WarningsOffset: {WarningsOffset}, FaultsOffset: {FaultsOffset}, PowerOffset: {PowerOffset}, VoltageOffset: {VoltageOffset}, BatteryBusVoltageOffset: {BatteryBusVoltageOffset}, InductorUTemperatureOffset: {InductorUTemperatureOffset}, InductorVTemperatureOffset: {InductorVTemperatureOffset}, InductorWTemperatureOffset: {InductorWTemperatureOffset}, ConnectedStringCountOffset: {ConnectedStringCountOffset}, StateOfChargeOffset: {StateOfChargeOffset}, EstimatedRemainingBatteryTimeOffset: {EstimatedRemainingBatteryTimeOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BatteryBusVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress InductorUTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress InductorVTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress InductorWTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress EstimatedRemainingBatteryTimeOffset )
        {
            StatusOffset = this.StatusOffset;
            ModuleStateOffset = this.ModuleStateOffset;
            ModuleManualStatusOffset = this.ModuleManualStatusOffset;
            WarningsOffset = this.WarningsOffset;
            FaultsOffset = this.FaultsOffset;
            PowerOffset = this.PowerOffset;
            VoltageOffset = this.VoltageOffset;
            BatteryBusVoltageOffset = this.BatteryBusVoltageOffset;
            InductorUTemperatureOffset = this.InductorUTemperatureOffset;
            InductorVTemperatureOffset = this.InductorVTemperatureOffset;
            InductorWTemperatureOffset = this.InductorWTemperatureOffset;
            ConnectedStringCountOffset = this.ConnectedStringCountOffset;
            StateOfChargeOffset = this.StateOfChargeOffset;
            EstimatedRemainingBatteryTimeOffset = this.EstimatedRemainingBatteryTimeOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleStateOffset, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress PowerOffset, HamJet.Types.HJTypes.HoldingRegisterAddress VoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BatteryBusVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress InductorUTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress InductorVTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress InductorWTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress ConnectedStringCountOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, HamJet.Types.HJTypes.HoldingRegisterAddress EstimatedRemainingBatteryTimeOffset)( V2BatteryStringGroupLayoutBinding value ) =>
        (
            value.StatusOffset,
            value.ModuleStateOffset,
            value.ModuleManualStatusOffset,
            value.WarningsOffset,
            value.FaultsOffset,
            value.PowerOffset,
            value.VoltageOffset,
            value.BatteryBusVoltageOffset,
            value.InductorUTemperatureOffset,
            value.InductorVTemperatureOffset,
            value.InductorWTemperatureOffset,
            value.ConnectedStringCountOffset,
            value.StateOfChargeOffset,
            value.EstimatedRemainingBatteryTimeOffset
        );

    };

    // BATTERY STRING GROUP BINDING

    public class BatteryStringGroupBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            BaseAddress,
            ResetCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            BaseAddress.PackInto( packer );
            ResetCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
            ResetCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, BaseAddress: {BaseAddress}, ResetCommand: {ResetCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, out HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand )
        {
            GlobalIndex = this.GlobalIndex;
            BaseAddress = this.BaseAddress;
            ResetCommand = this.ResetCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand)( BatteryStringGroupBinding value ) =>
        (
            value.GlobalIndex,
            value.BaseAddress,
            value.ResetCommand
        );

    };

    // BATTERY STRING GROUP BINDING 2

    public class BatteryStringGroupBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            BaseAddress,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            BaseAddress.PackInto( packer );
            ModuleResetCommand.PackInto( packer );
            ModuleManualCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
            ModuleResetCommand.UnpackFrom( unpacker );
            ModuleManualCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, BaseAddress: {BaseAddress}, ModuleResetCommand: {ModuleResetCommand}, ModuleManualCommand: {ModuleManualCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand )
        {
            GlobalIndex = this.GlobalIndex;
            BaseAddress = this.BaseAddress;
            ModuleResetCommand = this.ModuleResetCommand;
            ModuleManualCommand = this.ModuleManualCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand)( BatteryStringGroupBinding2 value ) =>
        (
            value.GlobalIndex,
            value.BaseAddress,
            value.ModuleResetCommand,
            value.ModuleManualCommand
        );

    };

    // V1 DC-DC CONVERTER LAYOUT BINDING

    public class V1DCDCConverterLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            FaultsOffset,
            HighestTemperatureOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            FaultsOffset.PackInto( packer );
            HighestTemperatureOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            FaultsOffset.UnpackFrom( unpacker );
            HighestTemperatureOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, FaultsOffset: {FaultsOffset}, HighestTemperatureOffset: {HighestTemperatureOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset )
        {
            StatusOffset = this.StatusOffset;
            FaultsOffset = this.FaultsOffset;
            HighestTemperatureOffset = this.HighestTemperatureOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress HighestTemperatureOffset)( V1DCDCConverterLayoutBinding value ) =>
        (
            value.StatusOffset,
            value.FaultsOffset,
            value.HighestTemperatureOffset
        );

    };

    // V2 DC-DC CONVERTER LAYOUT BINDING

    public class V2DCDCConverterLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            StateOffset,
            WarningsOffset,
            FaultsOffset,
            JunctionTemperatureOffset,
            BasePlateTemperatureOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            StateOffset.PackInto( packer );
            WarningsOffset.PackInto( packer );
            FaultsOffset.PackInto( packer );
            JunctionTemperatureOffset.PackInto( packer );
            BasePlateTemperatureOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            StateOffset.UnpackFrom( unpacker );
            WarningsOffset.UnpackFrom( unpacker );
            FaultsOffset.UnpackFrom( unpacker );
            JunctionTemperatureOffset.UnpackFrom( unpacker );
            BasePlateTemperatureOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, StateOffset: {StateOffset}, WarningsOffset: {WarningsOffset}, FaultsOffset: {FaultsOffset}, JunctionTemperatureOffset: {JunctionTemperatureOffset}, BasePlateTemperatureOffset: {BasePlateTemperatureOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset )
        {
            StatusOffset = this.StatusOffset;
            StateOffset = this.StateOffset;
            WarningsOffset = this.WarningsOffset;
            FaultsOffset = this.FaultsOffset;
            JunctionTemperatureOffset = this.JunctionTemperatureOffset;
            BasePlateTemperatureOffset = this.BasePlateTemperatureOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOffset, HamJet.Types.HJTypes.HoldingRegisterAddress WarningsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress JunctionTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BasePlateTemperatureOffset)( V2DCDCConverterLayoutBinding value ) =>
        (
            value.StatusOffset,
            value.StateOffset,
            value.WarningsOffset,
            value.FaultsOffset,
            value.JunctionTemperatureOffset,
            value.BasePlateTemperatureOffset
        );

    };

    // DC-DC CONVERTER BINDING

    public class DCDCConverterBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            BaseAddress,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            BaseAddress.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, BaseAddress: {BaseAddress}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress )
        {
            GlobalIndex = this.GlobalIndex;
            BaseAddress = this.BaseAddress;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress)( DCDCConverterBinding value ) =>
        (
            value.GlobalIndex,
            value.BaseAddress
        );

    };

    // GENSET BINDING

    public class GensetBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Torque = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            PowerFeedback,
            ModuleManualStatus,
            ModuleState,
            Torque,
            TorquePercent,
            EngineStatus,
            EngineFaults,
            EngineWarnings,
            EngineSpeed,
            GeneratorFaults,
            GeneratorWarnings,
            ResetCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            PowerFeedback.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            ModuleState.PackInto( packer );
            Torque.PackInto( packer );
            TorquePercent.PackInto( packer );
            EngineStatus.PackInto( packer );
            EngineFaults.PackInto( packer );
            EngineWarnings.PackInto( packer );
            EngineSpeed.PackInto( packer );
            GeneratorFaults.PackInto( packer );
            GeneratorWarnings.PackInto( packer );
            ResetCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            PowerFeedback.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            Torque.UnpackFrom( unpacker );
            TorquePercent.UnpackFrom( unpacker );
            EngineStatus.UnpackFrom( unpacker );
            EngineFaults.UnpackFrom( unpacker );
            EngineWarnings.UnpackFrom( unpacker );
            EngineSpeed.UnpackFrom( unpacker );
            GeneratorFaults.UnpackFrom( unpacker );
            GeneratorWarnings.UnpackFrom( unpacker );
            ResetCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, PowerFeedback: {PowerFeedback}, ModuleManualStatus: {ModuleManualStatus}, ModuleState: {ModuleState}, Torque: {Torque}, TorquePercent: {TorquePercent}, EngineStatus: {EngineStatus}, EngineFaults: {EngineFaults}, EngineWarnings: {EngineWarnings}, EngineSpeed: {EngineSpeed}, GeneratorFaults: {GeneratorFaults}, GeneratorWarnings: {GeneratorWarnings}, ResetCommand: {ResetCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress Torque, out HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed, out HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand )
        {
            GlobalIndex = this.GlobalIndex;
            PowerFeedback = this.PowerFeedback;
            ModuleManualStatus = this.ModuleManualStatus;
            ModuleState = this.ModuleState;
            Torque = this.Torque;
            TorquePercent = this.TorquePercent;
            EngineStatus = this.EngineStatus;
            EngineFaults = this.EngineFaults;
            EngineWarnings = this.EngineWarnings;
            EngineSpeed = this.EngineSpeed;
            GeneratorFaults = this.GeneratorFaults;
            GeneratorWarnings = this.GeneratorWarnings;
            ResetCommand = this.ResetCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress Torque, HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus, HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults, HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed, HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults, HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand)( GensetBinding value ) =>
        (
            value.GlobalIndex,
            value.PowerFeedback,
            value.ModuleManualStatus,
            value.ModuleState,
            value.Torque,
            value.TorquePercent,
            value.EngineStatus,
            value.EngineFaults,
            value.EngineWarnings,
            value.EngineSpeed,
            value.GeneratorFaults,
            value.GeneratorWarnings,
            value.ResetCommand
        );

    };

    // GENSET BINDING 2

    public class GensetBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Torque = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            PowerFeedback,
            ModuleManualStatus,
            ModuleState,
            Torque,
            TorquePercent,
            EngineStatus,
            EngineFaults,
            EngineWarnings,
            EngineSpeed,
            GeneratorFaults,
            GeneratorWarnings,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            PowerFeedback.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            ModuleState.PackInto( packer );
            Torque.PackInto( packer );
            TorquePercent.PackInto( packer );
            EngineStatus.PackInto( packer );
            EngineFaults.PackInto( packer );
            EngineWarnings.PackInto( packer );
            EngineSpeed.PackInto( packer );
            GeneratorFaults.PackInto( packer );
            GeneratorWarnings.PackInto( packer );
            ModuleResetCommand.PackInto( packer );
            ModuleManualCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            PowerFeedback.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            Torque.UnpackFrom( unpacker );
            TorquePercent.UnpackFrom( unpacker );
            EngineStatus.UnpackFrom( unpacker );
            EngineFaults.UnpackFrom( unpacker );
            EngineWarnings.UnpackFrom( unpacker );
            EngineSpeed.UnpackFrom( unpacker );
            GeneratorFaults.UnpackFrom( unpacker );
            GeneratorWarnings.UnpackFrom( unpacker );
            ModuleResetCommand.UnpackFrom( unpacker );
            ModuleManualCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, PowerFeedback: {PowerFeedback}, ModuleManualStatus: {ModuleManualStatus}, ModuleState: {ModuleState}, Torque: {Torque}, TorquePercent: {TorquePercent}, EngineStatus: {EngineStatus}, EngineFaults: {EngineFaults}, EngineWarnings: {EngineWarnings}, EngineSpeed: {EngineSpeed}, GeneratorFaults: {GeneratorFaults}, GeneratorWarnings: {GeneratorWarnings}, ModuleResetCommand: {ModuleResetCommand}, ModuleManualCommand: {ModuleManualCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress Torque, out HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed, out HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand )
        {
            GlobalIndex = this.GlobalIndex;
            PowerFeedback = this.PowerFeedback;
            ModuleManualStatus = this.ModuleManualStatus;
            ModuleState = this.ModuleState;
            Torque = this.Torque;
            TorquePercent = this.TorquePercent;
            EngineStatus = this.EngineStatus;
            EngineFaults = this.EngineFaults;
            EngineWarnings = this.EngineWarnings;
            EngineSpeed = this.EngineSpeed;
            GeneratorFaults = this.GeneratorFaults;
            GeneratorWarnings = this.GeneratorWarnings;
            ModuleResetCommand = this.ModuleResetCommand;
            ModuleManualCommand = this.ModuleManualCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress PowerFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress Torque, HamJet.Types.HJTypes.HoldingRegisterAddress TorquePercent, HamJet.Types.HJTypes.HoldingRegisterAddress EngineStatus, HamJet.Types.HJTypes.HoldingRegisterAddress EngineFaults, HamJet.Types.HJTypes.HoldingRegisterAddress EngineWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress EngineSpeed, HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorFaults, HamJet.Types.HJTypes.HoldingRegisterAddress GeneratorWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand)( GensetBinding2 value ) =>
        (
            value.GlobalIndex,
            value.PowerFeedback,
            value.ModuleManualStatus,
            value.ModuleState,
            value.Torque,
            value.TorquePercent,
            value.EngineStatus,
            value.EngineFaults,
            value.EngineWarnings,
            value.EngineSpeed,
            value.GeneratorFaults,
            value.GeneratorWarnings,
            value.ModuleResetCommand,
            value.ModuleManualCommand
        );

    };

    // DC-LINK MONITOR BINDING

    public class DCLinkMonitorBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Voltage = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Status = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Warnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            Voltage,
            Status,
            Warnings,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            Voltage.PackInto( packer );
            Status.PackInto( packer );
            Warnings.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            Voltage.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
            Warnings.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, Voltage: {Voltage}, Status: {Status}, Warnings: {Warnings}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress Voltage, out HamJet.Types.HJTypes.HoldingRegisterAddress Status, out HamJet.Types.HJTypes.HoldingRegisterAddress Warnings )
        {
            GlobalIndex = this.GlobalIndex;
            Voltage = this.Voltage;
            Status = this.Status;
            Warnings = this.Warnings;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress Voltage, HamJet.Types.HJTypes.HoldingRegisterAddress Status, HamJet.Types.HJTypes.HoldingRegisterAddress Warnings)( DCLinkMonitorBinding value ) =>
        (
            value.GlobalIndex,
            value.Voltage,
            value.Status,
            value.Warnings
        );

    };

    // SYSTEM CONTROLLER BINDING

    public class SystemControllerBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            SOCHighLimit,
            SOCLowLimit,
            SOCLowLowLimit,
            BatteryConnectionMode,
            CurrentVesselMode,
            VesselModeChangeNotCompleted,
            ManualEnableStatus,
            ManualDisableStatus,
            ModuleManualEnableRequest,
            ModuleManualDisableRequest,
            AllowedVesselModes,
            FallbackMode,
            VesselStatusWord1,
            SOCHighLimitCommand,
            SOCLowLimitCommand,
            SOCLowLowLimitCommand,
            BatteryConnectionModeCommand,
            IASLiveCounter,
            SeriesModeCommand,
            GensetPowerLimitForConstantLoadMode,
            AlarmStatusWord,
            FuseStatus,
            ACIsolatorStatus,
            VesselWarnings,
            FuseWarnings,
            IASStatusWord,
            VesselResetFaultsRequest,
            ShoreModeRequest,
            ShoreModeStatus,
            StoreBMSCurrentLimitCharge,
            StoreDCCurrentLimitBuck,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            SOCHighLimit.PackInto( packer );
            SOCLowLimit.PackInto( packer );
            SOCLowLowLimit.PackInto( packer );
            BatteryConnectionMode.PackInto( packer );
            CurrentVesselMode.PackInto( packer );
            VesselModeChangeNotCompleted.PackInto( packer );
            ManualEnableStatus.PackInto( packer );
            ManualDisableStatus.PackInto( packer );
            ModuleManualEnableRequest.PackInto( packer );
            ModuleManualDisableRequest.PackInto( packer );
            AllowedVesselModes.PackInto( packer );
            FallbackMode.PackInto( packer );
            VesselStatusWord1.PackInto( packer );
            SOCHighLimitCommand.PackInto( packer );
            SOCLowLimitCommand.PackInto( packer );
            SOCLowLowLimitCommand.PackInto( packer );
            BatteryConnectionModeCommand.PackInto( packer );
            IASLiveCounter.PackInto( packer );
            SeriesModeCommand.PackInto( packer );
            GensetPowerLimitForConstantLoadMode.PackInto( packer );
            AlarmStatusWord.PackInto( packer );
            FuseStatus.PackInto( packer );
            ACIsolatorStatus.PackInto( packer );
            VesselWarnings.PackInto( packer );
            FuseWarnings.PackInto( packer );
            IASStatusWord.PackInto( packer );
            VesselResetFaultsRequest.PackInto( packer );
            ShoreModeRequest.PackInto( packer );
            ShoreModeStatus.PackInto( packer );
            StoreBMSCurrentLimitCharge.PackInto( packer );
            StoreDCCurrentLimitBuck.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            SOCHighLimit.UnpackFrom( unpacker );
            SOCLowLimit.UnpackFrom( unpacker );
            SOCLowLowLimit.UnpackFrom( unpacker );
            BatteryConnectionMode.UnpackFrom( unpacker );
            CurrentVesselMode.UnpackFrom( unpacker );
            VesselModeChangeNotCompleted.UnpackFrom( unpacker );
            ManualEnableStatus.UnpackFrom( unpacker );
            ManualDisableStatus.UnpackFrom( unpacker );
            ModuleManualEnableRequest.UnpackFrom( unpacker );
            ModuleManualDisableRequest.UnpackFrom( unpacker );
            AllowedVesselModes.UnpackFrom( unpacker );
            FallbackMode.UnpackFrom( unpacker );
            VesselStatusWord1.UnpackFrom( unpacker );
            SOCHighLimitCommand.UnpackFrom( unpacker );
            SOCLowLimitCommand.UnpackFrom( unpacker );
            SOCLowLowLimitCommand.UnpackFrom( unpacker );
            BatteryConnectionModeCommand.UnpackFrom( unpacker );
            IASLiveCounter.UnpackFrom( unpacker );
            SeriesModeCommand.UnpackFrom( unpacker );
            GensetPowerLimitForConstantLoadMode.UnpackFrom( unpacker );
            AlarmStatusWord.UnpackFrom( unpacker );
            FuseStatus.UnpackFrom( unpacker );
            ACIsolatorStatus.UnpackFrom( unpacker );
            VesselWarnings.UnpackFrom( unpacker );
            FuseWarnings.UnpackFrom( unpacker );
            IASStatusWord.UnpackFrom( unpacker );
            VesselResetFaultsRequest.UnpackFrom( unpacker );
            ShoreModeRequest.UnpackFrom( unpacker );
            ShoreModeStatus.UnpackFrom( unpacker );
            StoreBMSCurrentLimitCharge.UnpackFrom( unpacker );
            StoreDCCurrentLimitBuck.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, SOCHighLimit: {SOCHighLimit}, SOCLowLimit: {SOCLowLimit}, SOCLowLowLimit: {SOCLowLowLimit}, BatteryConnectionMode: {BatteryConnectionMode}, CurrentVesselMode: {CurrentVesselMode}, VesselModeChangeNotCompleted: {VesselModeChangeNotCompleted}, ManualEnableStatus: {ManualEnableStatus}, ManualDisableStatus: {ManualDisableStatus}, ModuleManualEnableRequest: {ModuleManualEnableRequest}, ModuleManualDisableRequest: {ModuleManualDisableRequest}, AllowedVesselModes: {AllowedVesselModes}, FallbackMode: {FallbackMode}, VesselStatusWord1: {VesselStatusWord1}, SOCHighLimitCommand: {SOCHighLimitCommand}, SOCLowLimitCommand: {SOCLowLimitCommand}, SOCLowLowLimitCommand: {SOCLowLowLimitCommand}, BatteryConnectionModeCommand: {BatteryConnectionModeCommand}, IASLiveCounter: {IASLiveCounter}, SeriesModeCommand: {SeriesModeCommand}, GensetPowerLimitForConstantLoadMode: {GensetPowerLimitForConstantLoadMode}, AlarmStatusWord: {AlarmStatusWord}, FuseStatus: {FuseStatus}, ACIsolatorStatus: {ACIsolatorStatus}, VesselWarnings: {VesselWarnings}, FuseWarnings: {FuseWarnings}, IASStatusWord: {IASStatusWord}, VesselResetFaultsRequest: {VesselResetFaultsRequest}, ShoreModeRequest: {ShoreModeRequest}, ShoreModeStatus: {ShoreModeStatus}, StoreBMSCurrentLimitCharge: {StoreBMSCurrentLimitCharge}, StoreDCCurrentLimitBuck: {StoreDCCurrentLimitBuck}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode, out HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted, out HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes, out HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode, out HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge, out HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck )
        {
            GlobalIndex = this.GlobalIndex;
            SOCHighLimit = this.SOCHighLimit;
            SOCLowLimit = this.SOCLowLimit;
            SOCLowLowLimit = this.SOCLowLowLimit;
            BatteryConnectionMode = this.BatteryConnectionMode;
            CurrentVesselMode = this.CurrentVesselMode;
            VesselModeChangeNotCompleted = this.VesselModeChangeNotCompleted;
            ManualEnableStatus = this.ManualEnableStatus;
            ManualDisableStatus = this.ManualDisableStatus;
            ModuleManualEnableRequest = this.ModuleManualEnableRequest;
            ModuleManualDisableRequest = this.ModuleManualDisableRequest;
            AllowedVesselModes = this.AllowedVesselModes;
            FallbackMode = this.FallbackMode;
            VesselStatusWord1 = this.VesselStatusWord1;
            SOCHighLimitCommand = this.SOCHighLimitCommand;
            SOCLowLimitCommand = this.SOCLowLimitCommand;
            SOCLowLowLimitCommand = this.SOCLowLowLimitCommand;
            BatteryConnectionModeCommand = this.BatteryConnectionModeCommand;
            IASLiveCounter = this.IASLiveCounter;
            SeriesModeCommand = this.SeriesModeCommand;
            GensetPowerLimitForConstantLoadMode = this.GensetPowerLimitForConstantLoadMode;
            AlarmStatusWord = this.AlarmStatusWord;
            FuseStatus = this.FuseStatus;
            ACIsolatorStatus = this.ACIsolatorStatus;
            VesselWarnings = this.VesselWarnings;
            FuseWarnings = this.FuseWarnings;
            IASStatusWord = this.IASStatusWord;
            VesselResetFaultsRequest = this.VesselResetFaultsRequest;
            ShoreModeRequest = this.ShoreModeRequest;
            ShoreModeStatus = this.ShoreModeStatus;
            StoreBMSCurrentLimitCharge = this.StoreBMSCurrentLimitCharge;
            StoreDCCurrentLimitBuck = this.StoreDCCurrentLimitBuck;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit, HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode, HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode, HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted, HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest, HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes, HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode, HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1, HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode, HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus, HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus, HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge, HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck)( SystemControllerBinding value ) =>
        (
            value.GlobalIndex,
            value.SOCHighLimit,
            value.SOCLowLimit,
            value.SOCLowLowLimit,
            value.BatteryConnectionMode,
            value.CurrentVesselMode,
            value.VesselModeChangeNotCompleted,
            value.ManualEnableStatus,
            value.ManualDisableStatus,
            value.ModuleManualEnableRequest,
            value.ModuleManualDisableRequest,
            value.AllowedVesselModes,
            value.FallbackMode,
            value.VesselStatusWord1,
            value.SOCHighLimitCommand,
            value.SOCLowLimitCommand,
            value.SOCLowLowLimitCommand,
            value.BatteryConnectionModeCommand,
            value.IASLiveCounter,
            value.SeriesModeCommand,
            value.GensetPowerLimitForConstantLoadMode,
            value.AlarmStatusWord,
            value.FuseStatus,
            value.ACIsolatorStatus,
            value.VesselWarnings,
            value.FuseWarnings,
            value.IASStatusWord,
            value.VesselResetFaultsRequest,
            value.ShoreModeRequest,
            value.ShoreModeStatus,
            value.StoreBMSCurrentLimitCharge,
            value.StoreDCCurrentLimitBuck
        );

    };

    // SYSTEM CONTROLLER BINDING 2

    public class SystemControllerBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1 = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModeReset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModeResetFeedback = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MinimumNumberOfGensetsCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TotalESSChargePowerLimit = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            SOCHighLimit,
            SOCLowLimit,
            SOCLowLowLimit,
            BatteryConnectionMode,
            CurrentVesselMode,
            VesselModeChangeNotCompleted,
            ManualEnableStatus,
            ManualDisableStatus,
            ModuleManualEnableRequest,
            ModuleManualDisableRequest,
            AllowedVesselModes,
            FallbackMode,
            VesselStatusWord1,
            SOCHighLimitCommand,
            SOCLowLimitCommand,
            SOCLowLowLimitCommand,
            BatteryConnectionModeCommand,
            IASLiveCounter,
            SeriesModeCommand,
            GensetPowerLimitForConstantLoadMode,
            AlarmStatusWord,
            FuseStatus,
            ACIsolatorStatus,
            VesselWarnings,
            FuseWarnings,
            IASStatusWord,
            VesselResetFaultsRequest,
            ShoreModeRequest,
            ShoreModeStatus,
            StoreBMSCurrentLimitCharge,
            StoreDCCurrentLimitBuck,
            VesselModeFeedback,
            ModeReset,
            ModeResetFeedback,
            MinimumNumberOfGensetsCommand,
            TotalESSChargePowerLimit,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            SOCHighLimit.PackInto( packer );
            SOCLowLimit.PackInto( packer );
            SOCLowLowLimit.PackInto( packer );
            BatteryConnectionMode.PackInto( packer );
            CurrentVesselMode.PackInto( packer );
            VesselModeChangeNotCompleted.PackInto( packer );
            ManualEnableStatus.PackInto( packer );
            ManualDisableStatus.PackInto( packer );
            ModuleManualEnableRequest.PackInto( packer );
            ModuleManualDisableRequest.PackInto( packer );
            AllowedVesselModes.PackInto( packer );
            FallbackMode.PackInto( packer );
            VesselStatusWord1.PackInto( packer );
            SOCHighLimitCommand.PackInto( packer );
            SOCLowLimitCommand.PackInto( packer );
            SOCLowLowLimitCommand.PackInto( packer );
            BatteryConnectionModeCommand.PackInto( packer );
            IASLiveCounter.PackInto( packer );
            SeriesModeCommand.PackInto( packer );
            GensetPowerLimitForConstantLoadMode.PackInto( packer );
            AlarmStatusWord.PackInto( packer );
            FuseStatus.PackInto( packer );
            ACIsolatorStatus.PackInto( packer );
            VesselWarnings.PackInto( packer );
            FuseWarnings.PackInto( packer );
            IASStatusWord.PackInto( packer );
            VesselResetFaultsRequest.PackInto( packer );
            ShoreModeRequest.PackInto( packer );
            ShoreModeStatus.PackInto( packer );
            StoreBMSCurrentLimitCharge.PackInto( packer );
            StoreDCCurrentLimitBuck.PackInto( packer );
            VesselModeFeedback.PackInto( packer );
            ModeReset.PackInto( packer );
            ModeResetFeedback.PackInto( packer );
            MinimumNumberOfGensetsCommand.PackInto( packer );
            TotalESSChargePowerLimit.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            SOCHighLimit.UnpackFrom( unpacker );
            SOCLowLimit.UnpackFrom( unpacker );
            SOCLowLowLimit.UnpackFrom( unpacker );
            BatteryConnectionMode.UnpackFrom( unpacker );
            CurrentVesselMode.UnpackFrom( unpacker );
            VesselModeChangeNotCompleted.UnpackFrom( unpacker );
            ManualEnableStatus.UnpackFrom( unpacker );
            ManualDisableStatus.UnpackFrom( unpacker );
            ModuleManualEnableRequest.UnpackFrom( unpacker );
            ModuleManualDisableRequest.UnpackFrom( unpacker );
            AllowedVesselModes.UnpackFrom( unpacker );
            FallbackMode.UnpackFrom( unpacker );
            VesselStatusWord1.UnpackFrom( unpacker );
            SOCHighLimitCommand.UnpackFrom( unpacker );
            SOCLowLimitCommand.UnpackFrom( unpacker );
            SOCLowLowLimitCommand.UnpackFrom( unpacker );
            BatteryConnectionModeCommand.UnpackFrom( unpacker );
            IASLiveCounter.UnpackFrom( unpacker );
            SeriesModeCommand.UnpackFrom( unpacker );
            GensetPowerLimitForConstantLoadMode.UnpackFrom( unpacker );
            AlarmStatusWord.UnpackFrom( unpacker );
            FuseStatus.UnpackFrom( unpacker );
            ACIsolatorStatus.UnpackFrom( unpacker );
            VesselWarnings.UnpackFrom( unpacker );
            FuseWarnings.UnpackFrom( unpacker );
            IASStatusWord.UnpackFrom( unpacker );
            VesselResetFaultsRequest.UnpackFrom( unpacker );
            ShoreModeRequest.UnpackFrom( unpacker );
            ShoreModeStatus.UnpackFrom( unpacker );
            StoreBMSCurrentLimitCharge.UnpackFrom( unpacker );
            StoreDCCurrentLimitBuck.UnpackFrom( unpacker );
            VesselModeFeedback.UnpackFrom( unpacker );
            ModeReset.UnpackFrom( unpacker );
            ModeResetFeedback.UnpackFrom( unpacker );
            MinimumNumberOfGensetsCommand.UnpackFrom( unpacker );
            TotalESSChargePowerLimit.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, SOCHighLimit: {SOCHighLimit}, SOCLowLimit: {SOCLowLimit}, SOCLowLowLimit: {SOCLowLowLimit}, BatteryConnectionMode: {BatteryConnectionMode}, CurrentVesselMode: {CurrentVesselMode}, VesselModeChangeNotCompleted: {VesselModeChangeNotCompleted}, ManualEnableStatus: {ManualEnableStatus}, ManualDisableStatus: {ManualDisableStatus}, ModuleManualEnableRequest: {ModuleManualEnableRequest}, ModuleManualDisableRequest: {ModuleManualDisableRequest}, AllowedVesselModes: {AllowedVesselModes}, FallbackMode: {FallbackMode}, VesselStatusWord1: {VesselStatusWord1}, SOCHighLimitCommand: {SOCHighLimitCommand}, SOCLowLimitCommand: {SOCLowLimitCommand}, SOCLowLowLimitCommand: {SOCLowLowLimitCommand}, BatteryConnectionModeCommand: {BatteryConnectionModeCommand}, IASLiveCounter: {IASLiveCounter}, SeriesModeCommand: {SeriesModeCommand}, GensetPowerLimitForConstantLoadMode: {GensetPowerLimitForConstantLoadMode}, AlarmStatusWord: {AlarmStatusWord}, FuseStatus: {FuseStatus}, ACIsolatorStatus: {ACIsolatorStatus}, VesselWarnings: {VesselWarnings}, FuseWarnings: {FuseWarnings}, IASStatusWord: {IASStatusWord}, VesselResetFaultsRequest: {VesselResetFaultsRequest}, ShoreModeRequest: {ShoreModeRequest}, ShoreModeStatus: {ShoreModeStatus}, StoreBMSCurrentLimitCharge: {StoreBMSCurrentLimitCharge}, StoreDCCurrentLimitBuck: {StoreDCCurrentLimitBuck}, VesselModeFeedback: {VesselModeFeedback}, ModeReset: {ModeReset}, ModeResetFeedback: {ModeResetFeedback}, MinimumNumberOfGensetsCommand: {MinimumNumberOfGensetsCommand}, TotalESSChargePowerLimit: {TotalESSChargePowerLimit}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit, out HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode, out HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted, out HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes, out HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter, out HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode, out HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest, out HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge, out HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck, out HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress ModeReset, out HamJet.Types.HJTypes.HoldingRegisterAddress ModeResetFeedback, out HamJet.Types.HJTypes.HoldingRegisterAddress MinimumNumberOfGensetsCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress TotalESSChargePowerLimit )
        {
            GlobalIndex = this.GlobalIndex;
            SOCHighLimit = this.SOCHighLimit;
            SOCLowLimit = this.SOCLowLimit;
            SOCLowLowLimit = this.SOCLowLowLimit;
            BatteryConnectionMode = this.BatteryConnectionMode;
            CurrentVesselMode = this.CurrentVesselMode;
            VesselModeChangeNotCompleted = this.VesselModeChangeNotCompleted;
            ManualEnableStatus = this.ManualEnableStatus;
            ManualDisableStatus = this.ManualDisableStatus;
            ModuleManualEnableRequest = this.ModuleManualEnableRequest;
            ModuleManualDisableRequest = this.ModuleManualDisableRequest;
            AllowedVesselModes = this.AllowedVesselModes;
            FallbackMode = this.FallbackMode;
            VesselStatusWord1 = this.VesselStatusWord1;
            SOCHighLimitCommand = this.SOCHighLimitCommand;
            SOCLowLimitCommand = this.SOCLowLimitCommand;
            SOCLowLowLimitCommand = this.SOCLowLowLimitCommand;
            BatteryConnectionModeCommand = this.BatteryConnectionModeCommand;
            IASLiveCounter = this.IASLiveCounter;
            SeriesModeCommand = this.SeriesModeCommand;
            GensetPowerLimitForConstantLoadMode = this.GensetPowerLimitForConstantLoadMode;
            AlarmStatusWord = this.AlarmStatusWord;
            FuseStatus = this.FuseStatus;
            ACIsolatorStatus = this.ACIsolatorStatus;
            VesselWarnings = this.VesselWarnings;
            FuseWarnings = this.FuseWarnings;
            IASStatusWord = this.IASStatusWord;
            VesselResetFaultsRequest = this.VesselResetFaultsRequest;
            ShoreModeRequest = this.ShoreModeRequest;
            ShoreModeStatus = this.ShoreModeStatus;
            StoreBMSCurrentLimitCharge = this.StoreBMSCurrentLimitCharge;
            StoreDCCurrentLimitBuck = this.StoreDCCurrentLimitBuck;
            VesselModeFeedback = this.VesselModeFeedback;
            ModeReset = this.ModeReset;
            ModeResetFeedback = this.ModeResetFeedback;
            MinimumNumberOfGensetsCommand = this.MinimumNumberOfGensetsCommand;
            TotalESSChargePowerLimit = this.TotalESSChargePowerLimit;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimit, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimit, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimit, HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionMode, HamJet.Types.HJTypes.HoldingRegisterAddress CurrentVesselMode, HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeChangeNotCompleted, HamJet.Types.HJTypes.HoldingRegisterAddress ManualEnableStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ManualDisableStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualEnableRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualDisableRequest, HamJet.Types.HJTypes.HoldingRegisterAddress AllowedVesselModes, HamJet.Types.HJTypes.HoldingRegisterAddress FallbackMode, HamJet.Types.HJTypes.HoldingRegisterAddress VesselStatusWord1, HamJet.Types.HJTypes.HoldingRegisterAddress SOCHighLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress SOCLowLowLimitCommand, HamJet.Types.HJTypes.HoldingRegisterAddress BatteryConnectionModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress IASLiveCounter, HamJet.Types.HJTypes.HoldingRegisterAddress SeriesModeCommand, HamJet.Types.HJTypes.HoldingRegisterAddress GensetPowerLimitForConstantLoadMode, HamJet.Types.HJTypes.HoldingRegisterAddress AlarmStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress FuseStatus, HamJet.Types.HJTypes.HoldingRegisterAddress ACIsolatorStatus, HamJet.Types.HJTypes.HoldingRegisterAddress VesselWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress FuseWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress IASStatusWord, HamJet.Types.HJTypes.HoldingRegisterAddress VesselResetFaultsRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeRequest, HamJet.Types.HJTypes.HoldingRegisterAddress ShoreModeStatus, HamJet.Types.HJTypes.HoldingRegisterAddress StoreBMSCurrentLimitCharge, HamJet.Types.HJTypes.HoldingRegisterAddress StoreDCCurrentLimitBuck, HamJet.Types.HJTypes.HoldingRegisterAddress VesselModeFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress ModeReset, HamJet.Types.HJTypes.HoldingRegisterAddress ModeResetFeedback, HamJet.Types.HJTypes.HoldingRegisterAddress MinimumNumberOfGensetsCommand, HamJet.Types.HJTypes.HoldingRegisterAddress TotalESSChargePowerLimit)( SystemControllerBinding2 value ) =>
        (
            value.GlobalIndex,
            value.SOCHighLimit,
            value.SOCLowLimit,
            value.SOCLowLowLimit,
            value.BatteryConnectionMode,
            value.CurrentVesselMode,
            value.VesselModeChangeNotCompleted,
            value.ManualEnableStatus,
            value.ManualDisableStatus,
            value.ModuleManualEnableRequest,
            value.ModuleManualDisableRequest,
            value.AllowedVesselModes,
            value.FallbackMode,
            value.VesselStatusWord1,
            value.SOCHighLimitCommand,
            value.SOCLowLimitCommand,
            value.SOCLowLowLimitCommand,
            value.BatteryConnectionModeCommand,
            value.IASLiveCounter,
            value.SeriesModeCommand,
            value.GensetPowerLimitForConstantLoadMode,
            value.AlarmStatusWord,
            value.FuseStatus,
            value.ACIsolatorStatus,
            value.VesselWarnings,
            value.FuseWarnings,
            value.IASStatusWord,
            value.VesselResetFaultsRequest,
            value.ShoreModeRequest,
            value.ShoreModeStatus,
            value.StoreBMSCurrentLimitCharge,
            value.StoreDCCurrentLimitBuck,
            value.VesselModeFeedback,
            value.ModeReset,
            value.ModeResetFeedback,
            value.MinimumNumberOfGensetsCommand,
            value.TotalESSChargePowerLimit
        );

    };

    // AC HOUSE LOAD BINDING

    public class ACHouseLoadBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Frequency = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Current = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Power = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            ModuleState,
            ModuleManualStatus,
            TransformerWarnings,
            TransformerFaults,
            Frequency,
            ACVoltage,
            DCVoltage,
            Current,
            Power,
            TransformerUWindingTemperature,
            TransformerVWindingTemperature,
            TransformerWWindingTemperature,
            FilterTemperature,
            ResetCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            ModuleState.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            TransformerWarnings.PackInto( packer );
            TransformerFaults.PackInto( packer );
            Frequency.PackInto( packer );
            ACVoltage.PackInto( packer );
            DCVoltage.PackInto( packer );
            Current.PackInto( packer );
            Power.PackInto( packer );
            TransformerUWindingTemperature.PackInto( packer );
            TransformerVWindingTemperature.PackInto( packer );
            TransformerWWindingTemperature.PackInto( packer );
            FilterTemperature.PackInto( packer );
            ResetCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            TransformerWarnings.UnpackFrom( unpacker );
            TransformerFaults.UnpackFrom( unpacker );
            Frequency.UnpackFrom( unpacker );
            ACVoltage.UnpackFrom( unpacker );
            DCVoltage.UnpackFrom( unpacker );
            Current.UnpackFrom( unpacker );
            Power.UnpackFrom( unpacker );
            TransformerUWindingTemperature.UnpackFrom( unpacker );
            TransformerVWindingTemperature.UnpackFrom( unpacker );
            TransformerWWindingTemperature.UnpackFrom( unpacker );
            FilterTemperature.UnpackFrom( unpacker );
            ResetCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, ModuleState: {ModuleState}, ModuleManualStatus: {ModuleManualStatus}, TransformerWarnings: {TransformerWarnings}, TransformerFaults: {TransformerFaults}, Frequency: {Frequency}, ACVoltage: {ACVoltage}, DCVoltage: {DCVoltage}, Current: {Current}, Power: {Power}, TransformerUWindingTemperature: {TransformerUWindingTemperature}, TransformerVWindingTemperature: {TransformerVWindingTemperature}, TransformerWWindingTemperature: {TransformerWWindingTemperature}, FilterTemperature: {FilterTemperature}, ResetCommand: {ResetCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress Frequency, out HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage, out HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage, out HamJet.Types.HJTypes.HoldingRegisterAddress Current, out HamJet.Types.HJTypes.HoldingRegisterAddress Power, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand )
        {
            GlobalIndex = this.GlobalIndex;
            ModuleState = this.ModuleState;
            ModuleManualStatus = this.ModuleManualStatus;
            TransformerWarnings = this.TransformerWarnings;
            TransformerFaults = this.TransformerFaults;
            Frequency = this.Frequency;
            ACVoltage = this.ACVoltage;
            DCVoltage = this.DCVoltage;
            Current = this.Current;
            Power = this.Power;
            TransformerUWindingTemperature = this.TransformerUWindingTemperature;
            TransformerVWindingTemperature = this.TransformerVWindingTemperature;
            TransformerWWindingTemperature = this.TransformerWWindingTemperature;
            FilterTemperature = this.FilterTemperature;
            ResetCommand = this.ResetCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults, HamJet.Types.HJTypes.HoldingRegisterAddress Frequency, HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage, HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage, HamJet.Types.HJTypes.HoldingRegisterAddress Current, HamJet.Types.HJTypes.HoldingRegisterAddress Power, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress ResetCommand)( ACHouseLoadBinding value ) =>
        (
            value.GlobalIndex,
            value.ModuleState,
            value.ModuleManualStatus,
            value.TransformerWarnings,
            value.TransformerFaults,
            value.Frequency,
            value.ACVoltage,
            value.DCVoltage,
            value.Current,
            value.Power,
            value.TransformerUWindingTemperature,
            value.TransformerVWindingTemperature,
            value.TransformerWWindingTemperature,
            value.FilterTemperature,
            value.ResetCommand
        );

    };

    // AC HOUSE LOAD BINDING 2

    public class ACHouseLoadBinding2
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Frequency = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Current = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Power = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            GlobalIndex = 0,
            ModuleState,
            ModuleManualStatus,
            TransformerWarnings,
            TransformerFaults,
            Frequency,
            ACVoltage,
            DCVoltage,
            Current,
            Power,
            TransformerUWindingTemperature,
            TransformerVWindingTemperature,
            TransformerWWindingTemperature,
            FilterTemperature,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            ModuleState.PackInto( packer );
            ModuleManualStatus.PackInto( packer );
            TransformerWarnings.PackInto( packer );
            TransformerFaults.PackInto( packer );
            Frequency.PackInto( packer );
            ACVoltage.PackInto( packer );
            DCVoltage.PackInto( packer );
            Current.PackInto( packer );
            Power.PackInto( packer );
            TransformerUWindingTemperature.PackInto( packer );
            TransformerVWindingTemperature.PackInto( packer );
            TransformerWWindingTemperature.PackInto( packer );
            FilterTemperature.PackInto( packer );
            ModuleResetCommand.PackInto( packer );
            ModuleManualCommand.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            ModuleState.UnpackFrom( unpacker );
            ModuleManualStatus.UnpackFrom( unpacker );
            TransformerWarnings.UnpackFrom( unpacker );
            TransformerFaults.UnpackFrom( unpacker );
            Frequency.UnpackFrom( unpacker );
            ACVoltage.UnpackFrom( unpacker );
            DCVoltage.UnpackFrom( unpacker );
            Current.UnpackFrom( unpacker );
            Power.UnpackFrom( unpacker );
            TransformerUWindingTemperature.UnpackFrom( unpacker );
            TransformerVWindingTemperature.UnpackFrom( unpacker );
            TransformerWWindingTemperature.UnpackFrom( unpacker );
            FilterTemperature.UnpackFrom( unpacker );
            ModuleResetCommand.UnpackFrom( unpacker );
            ModuleManualCommand.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, ModuleState: {ModuleState}, ModuleManualStatus: {ModuleManualStatus}, TransformerWarnings: {TransformerWarnings}, TransformerFaults: {TransformerFaults}, Frequency: {Frequency}, ACVoltage: {ACVoltage}, DCVoltage: {DCVoltage}, Current: {Current}, Power: {Power}, TransformerUWindingTemperature: {TransformerUWindingTemperature}, TransformerVWindingTemperature: {TransformerVWindingTemperature}, TransformerWWindingTemperature: {TransformerWWindingTemperature}, FilterTemperature: {FilterTemperature}, ModuleResetCommand: {ModuleResetCommand}, ModuleManualCommand: {ModuleManualCommand}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults, out HamJet.Types.HJTypes.HoldingRegisterAddress Frequency, out HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage, out HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage, out HamJet.Types.HJTypes.HoldingRegisterAddress Current, out HamJet.Types.HJTypes.HoldingRegisterAddress Power, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, out HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand )
        {
            GlobalIndex = this.GlobalIndex;
            ModuleState = this.ModuleState;
            ModuleManualStatus = this.ModuleManualStatus;
            TransformerWarnings = this.TransformerWarnings;
            TransformerFaults = this.TransformerFaults;
            Frequency = this.Frequency;
            ACVoltage = this.ACVoltage;
            DCVoltage = this.DCVoltage;
            Current = this.Current;
            Power = this.Power;
            TransformerUWindingTemperature = this.TransformerUWindingTemperature;
            TransformerVWindingTemperature = this.TransformerVWindingTemperature;
            TransformerWWindingTemperature = this.TransformerWWindingTemperature;
            FilterTemperature = this.FilterTemperature;
            ModuleResetCommand = this.ModuleResetCommand;
            ModuleManualCommand = this.ModuleManualCommand;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleState, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualStatus, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWarnings, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerFaults, HamJet.Types.HJTypes.HoldingRegisterAddress Frequency, HamJet.Types.HJTypes.HoldingRegisterAddress ACVoltage, HamJet.Types.HJTypes.HoldingRegisterAddress DCVoltage, HamJet.Types.HJTypes.HoldingRegisterAddress Current, HamJet.Types.HJTypes.HoldingRegisterAddress Power, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerUWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerVWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress TransformerWWindingTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress FilterTemperature, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleResetCommand, HamJet.Types.HJTypes.HoldingRegisterAddress ModuleManualCommand)( ACHouseLoadBinding2 value ) =>
        (
            value.GlobalIndex,
            value.ModuleState,
            value.ModuleManualStatus,
            value.TransformerWarnings,
            value.TransformerFaults,
            value.Frequency,
            value.ACVoltage,
            value.DCVoltage,
            value.Current,
            value.Power,
            value.TransformerUWindingTemperature,
            value.TransformerVWindingTemperature,
            value.TransformerWWindingTemperature,
            value.FilterTemperature,
            value.ModuleResetCommand,
            value.ModuleManualCommand
        );

    };


    // Type Metadata:
    public static class V1ConverterStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V1ModuleStateMetadata
    {
        public const uint Width = 16;
    }

    public static class InverterFault1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class InverterFault2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V1InverterWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EnergyStorageSystemFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EnergyStorageSystemWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class DCLinkStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class DCLinkWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ModeStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class VesselStatus1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V1ConverterFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class PropulsionModeMetadata
    {
        public const uint Width = 16;
    }

    public static class AllowedPropulsionModesFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class VesselRequirementsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class PropulsionStateFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryConnectionModeMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerplantNotificationFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ManualEnableFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ManualDisableFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class FuseStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class FuseWarningsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class AlarmStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class IOWarningWord1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class IOWarningWord2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ConnectionLostWarningWordFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ECSStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ECSWarningWord1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ECSWarningWord2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ECSFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class VesselWarningsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ACIsolatorStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class RemoteControlStatusMetadata
    {
        public const uint Width = 16;
    }

    public static class RCSControlStationStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class StartInterlockedNotificationFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class RCSControlStationNotificationFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class SeriesModeMetadata
    {
        public const uint Width = 16;
    }

    public static class ModuleManualStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class GensetModuleStateMetadata
    {
        public const uint Width = 16;
    }

    public static class PropulsionInverterStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class GensetInverterStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class HouseInverterStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2InverterStatus1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2ElectricMachineInverterFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2HouseLoadInverterFault1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2HouseLoadInverterFault2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2InverterWarning1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2InverterWarning2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EngineStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EngineFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EngineWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class GensetFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class MotorFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class TransformerFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class MotorWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class GensetWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class TransformerWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2ConverterStateMetadata
    {
        public const uint Width = 16;
    }

    public static class V2StoreModuleStateMetadata
    {
        public const uint Width = 16;
    }

    public static class V2DCDCConverterStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2DCDCConverterFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class V2DCDCConverterWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStringGroupStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStringGroupWarningFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStringGroupFaultFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class HotelModuleStateMetadata
    {
        public const uint Width = 16;
    }

    public static class PropulsionModuleStateMetadata
    {
        public const uint Width = 16;
    }

    public static class ModuleResetCommandFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ModeResetCommandMetadata
    {
        public const uint Width = 16;
    }

    public static class ModuleManualCommandFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class GensetInverterSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class PropulsionInverterSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class HouseInverterSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class FilterSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class DCDCConverterSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStringGroupSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerMetadata
    {
        public const uint Width = 16;
    }

    public static class TorqueMetadata
    {
        public const uint Width = 16;
    }

    public static class RPMMetadata
    {
        public const uint Width = 16;
    }

    public static class TemperatureMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentMetadata
    {
        public const uint Width = 16;
    }

    public static class TimeMetadata
    {
        public const uint Width = 16;
    }

    public static class FrequencyMetadata
    {
        public const uint Width = 16;
    }

    public static class V1InverterLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class V2InverterLayout1BindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class V2InverterLayout2BindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class InverterBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class PropulsionInverterBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class GensetInverterBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class HouseInverterBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class EditronControlSystemBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class EditronControlSystemBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class ElectricPropulsionLineBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class ElectricPropulsionLineBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class ElectricMachineBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class EnergyStorageSystemBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width;
    }

    public static class V1BatteryStringGroupLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class V2BatteryStringGroupLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class BatteryStringGroupBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class BatteryStringGroupBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class V1DCDCConverterLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class V2DCDCConverterLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class DCDCConverterBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class GensetBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class GensetBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class DCLinkMonitorBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class SystemControllerBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class SystemControllerBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class ACHouseLoadBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class ACHouseLoadBinding2Metadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class DanfossECSTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V1ConverterStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V1ModuleState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V1ModuleState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V1ModuleState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.InverterFault1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.InverterFault1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.InverterFault1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.InverterFault2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.InverterFault2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.InverterFault2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V1InverterWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.EnergyStorageSystemFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.EnergyStorageSystemWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.DCLinkStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.DCLinkWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ModeStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ModeStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ModeStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.VesselStatus1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.VesselStatus1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.VesselStatus1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V1ConverterFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PropulsionMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PropulsionMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PropulsionMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.AllowedPropulsionModesFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.VesselRequirementsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PropulsionStateFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PropulsionStateFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PropulsionStateFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.BatteryConnectionMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.BatteryConnectionMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.BatteryConnectionMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PowerplantNotificationFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ManualEnableFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ManualEnableFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ManualEnableFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ManualDisableFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ManualDisableFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ManualDisableFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.FuseStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.FuseStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.FuseStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.FuseWarningsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.FuseWarningsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.FuseWarningsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.AlarmStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.AlarmStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.AlarmStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.IOWarningWord1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.IOWarningWord2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ConnectionLostWarningWordFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ECSStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ECSStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ECSStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ECSWarningWord1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ECSWarningWord2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ECSFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ECSFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ECSFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.VesselWarningsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.VesselWarningsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.VesselWarningsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ACIsolatorStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.RemoteControlStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.RemoteControlStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.RemoteControlStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.RCSControlStationStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.StartInterlockedNotificationFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.RCSControlStationNotificationFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.SeriesMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.SeriesMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.SeriesMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ModuleManualStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.GensetModuleState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.GensetModuleState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.GensetModuleState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PropulsionInverterStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.GensetInverterStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.HouseInverterStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2InverterStatus1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2ElectricMachineInverterFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2HouseLoadInverterFault2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2InverterWarning1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2InverterWarning2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.EngineStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.EngineStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.EngineStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.EngineFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.EngineFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.EngineFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.EngineWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.EngineWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.EngineWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.GensetFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.GensetFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.GensetFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.MotorFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.MotorFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.MotorFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.TransformerFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.TransformerFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.TransformerFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.MotorWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.MotorWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.MotorWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.GensetWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.GensetWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.GensetWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.TransformerWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.TransformerWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.TransformerWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2ConverterState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2ConverterState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2ConverterState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2StoreModuleState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2StoreModuleState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2StoreModuleState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2DCDCConverterStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2DCDCConverterFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.V2DCDCConverterWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.BatteryStringGroupStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.BatteryStringGroupWarningFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.BatteryStringGroupFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.HotelModuleState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.HotelModuleState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.HotelModuleState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PropulsionModuleState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PropulsionModuleState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PropulsionModuleState)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ModuleResetCommandFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ModeResetCommand value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ModeResetCommand value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ModeResetCommand)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.ModuleManualCommandFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.GensetInverterSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.GensetInverterSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.GensetInverterSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.PropulsionInverterSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.HouseInverterSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.HouseInverterSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.HouseInverterSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.FilterSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.FilterSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.FilterSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.DCDCConverterSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.DCDCConverterSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.DCDCConverterSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.DanfossECSTypes.BatteryStringGroupSubSections)( newValue );
        }

     }
}

