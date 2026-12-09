using System;
using System.Collections.Generic;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class SystemController : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public SystemControllerBinding Binding
        {
            get
            {
                return new SystemControllerBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    SOCHighLimit = this.SOCHighLimitAddress.NumericValue,
                    SOCLowLimit = this.SOCLowLimitAddress.NumericValue,
                    SOCLowLowLimit = this.SOCLowLowLimitAddress.NumericValue,
                    BatteryConnectionMode = this.BatteryConnectionModeAddress.NumericValue,
                    CurrentVesselMode = this.CurrentVesselModeAddress.NumericValue,
                    VesselModeChangeNotCompleted = this.VesselModeChangeNotCompletedAddress.NumericValue,
                    AllowedVesselModes = this.AllowedVesselModesAddress.NumericValue,
                    FallbackMode = this.FallbackModeAddress.NumericValue,
                    VesselStatusWord1 = this.VesselStatusWord1Address.NumericValue,
                    ManualEnableStatus = this.ManualEnableStatusAddress.NumericValue,
                    ManualDisableStatus = this.ManualDisableStatusAddress.NumericValue,
                    ModuleManualEnableRequest = this.ModuleManualEnableRequestAddress.NumericValue,
                    ModuleManualDisableRequest = this.ModuleManualDisableRequestAddress.NumericValue,
                    SOCHighLimitCommand = this.SOCHighLimitCommandAddress.NumericValue,
                    SOCLowLimitCommand = this.SOCLowLimitCommandAddress.NumericValue,
                    SOCLowLowLimitCommand = this.SOCLowLowLimitCommandAddress.NumericValue,
                    BatteryConnectionModeCommand = this.BatteryConnectionModeCommandAddress.NumericValue,
                    FuseStatus = this.FuseStatusAddress.NumericValue,
                    ACIsolatorStatus = this.ACIsolatorStatusAddress.NumericValue,
                    VesselWarnings = this.VesselWarningsAddress.NumericValue,
                    FuseWarnings = this.FuseWarningsAddress.NumericValue,
                    IASStatusWord = this.IASStatusWordAddress.NumericValue,
                    VesselResetFaultsRequest = this.VesselResetFaultsRequestAddress.NumericValue,
                    IASLiveCounter = this.IASLiveCounterAddress.NumericValue,
                    SeriesModeCommand = this.SeriesModeCommandAddress.NumericValue,
                    GensetPowerLimitForConstantLoadMode = this.GensetPowerLimitForConstantLoadModeAddress.NumericValue,
                    AlarmStatusWord = this.AlarmStatusWordAddress.NumericValue,
                    ShoreModeRequest = this.ShoreModeRequestAddress.NumericValue,
                    ShoreModeStatus = this.ShoreModeStatusAddress.NumericValue,
                    StoreBMSCurrentLimitCharge = this.StoreBMSCurrentLimitChargeAddress.NumericValue,
                    StoreDCCurrentLimitBuck = this.StoreDCCurrentLimitBuckAddress.NumericValue,
                };
            }
        }
        public SystemControllerBinding2 Binding2
        {
            get
            {
                return new SystemControllerBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    SOCHighLimit = this.SOCHighLimitAddress.NumericValue,
                    SOCLowLimit = this.SOCLowLimitAddress.NumericValue,
                    SOCLowLowLimit = this.SOCLowLowLimitAddress.NumericValue,
                    BatteryConnectionMode = this.BatteryConnectionModeAddress.NumericValue,
                    CurrentVesselMode = this.CurrentVesselModeAddress.NumericValue,
                    VesselModeChangeNotCompleted = this.VesselModeChangeNotCompletedAddress.NumericValue,
                    AllowedVesselModes = this.AllowedVesselModesAddress.NumericValue,
                    FallbackMode = this.FallbackModeAddress.NumericValue,
                    VesselStatusWord1 = this.VesselStatusWord1Address.NumericValue,
                    ManualEnableStatus = this.ManualEnableStatusAddress.NumericValue,
                    ManualDisableStatus = this.ManualDisableStatusAddress.NumericValue,
                    ModuleManualEnableRequest = this.ModuleManualEnableRequestAddress.NumericValue,
                    ModuleManualDisableRequest = this.ModuleManualDisableRequestAddress.NumericValue,
                    SOCHighLimitCommand = this.SOCHighLimitCommandAddress.NumericValue,
                    SOCLowLimitCommand = this.SOCLowLimitCommandAddress.NumericValue,
                    SOCLowLowLimitCommand = this.SOCLowLowLimitCommandAddress.NumericValue,
                    BatteryConnectionModeCommand = this.BatteryConnectionModeCommandAddress.NumericValue,
                    FuseStatus = this.FuseStatusAddress.NumericValue,
                    ACIsolatorStatus = this.ACIsolatorStatusAddress.NumericValue,
                    VesselWarnings = this.VesselWarningsAddress.NumericValue,
                    FuseWarnings = this.FuseWarningsAddress.NumericValue,
                    IASStatusWord = this.IASStatusWordAddress.NumericValue,
                    VesselResetFaultsRequest = this.VesselResetFaultsRequestAddress.NumericValue,
                    IASLiveCounter = this.IASLiveCounterAddress.NumericValue,
                    SeriesModeCommand = this.SeriesModeCommandAddress.NumericValue,
                    GensetPowerLimitForConstantLoadMode = this.GensetPowerLimitForConstantLoadModeAddress.NumericValue,
                    AlarmStatusWord = this.AlarmStatusWordAddress.NumericValue,
                    ShoreModeRequest = this.ShoreModeRequestAddress.NumericValue,
                    ShoreModeStatus = this.ShoreModeStatusAddress.NumericValue,
                    StoreBMSCurrentLimitCharge = this.StoreBMSCurrentLimitChargeAddress.NumericValue,
                    StoreDCCurrentLimitBuck = this.StoreDCCurrentLimitBuckAddress.NumericValue,
                    VesselModeFeedback = this.VesselModeFeedbackAddress.NumericValue,
                    ModeReset = this.ModeResetAddress.NumericValue,
                    ModeResetFeedback = this.ModeResetFeedbackAddress.NumericValue,
                    MinimumNumberOfGensetsCommand = this.MinimumNumberOfGensetsCommandAddress.NumericValue,
                    TotalESSChargePowerLimit = this.TotalESSChargePowerLimit.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"SystemControl [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"SystemControl{Index}";

        [XmlIgnore]
        public IEnumerable<HoldingRegisterAddressDataValue> PotentiallySharedRegisters => new List<HoldingRegisterAddressDataValue>
        {
            this.IASStatusWordAddress,
            this.VesselResetFaultsRequestAddress,
            this.ModuleManualEnableRequestAddress,
            this.ModuleManualDisableRequestAddress,
            this.IASLiveCounterAddress,
            this.SeriesModeCommandAddress,
            this.GensetPowerLimitForConstantLoadModeAddress,
            this.ShoreModeRequestAddress
        };

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue SOCHighLimitAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue SOCLowLimitAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue SOCLowLowLimitAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryConnectionMode ) )]
        public HoldingRegisterAddressDataValue BatteryConnectionModeAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( PowerplantNotificationFlagID ) )]
        public HoldingRegisterAddressDataValue PowerplantNotificationsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( SeriesMode ) )]
        public HoldingRegisterAddressDataValue CurrentVesselModeAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue VesselModeChangeNotCompletedAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModeStatusFlagID ) )]
        public HoldingRegisterAddressDataValue AllowedVesselModesAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue FallbackModeAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( VesselStatus1FlagID ) )]
        public HoldingRegisterAddressDataValue VesselStatusWord1Address { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ManualEnableFlagID ) )]
        public HoldingRegisterAddressDataValue ManualEnableStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ManualDisableFlagID ) )]
        public HoldingRegisterAddressDataValue ManualDisableStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ManualEnableFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualEnableRequestAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ManualDisableFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualDisableRequestAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue SOCHighLimitCommandAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue SOCLowLimitCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue SOCLowLowLimitCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryConnectionMode ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue BatteryConnectionModeCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( FuseStatusFlagID ) )]
        public HoldingRegisterAddressDataValue FuseStatusAddress { get; set; } =
             new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ACIsolatorStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ACIsolatorStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( VesselWarningsFlagID ) )]
        public HoldingRegisterAddressDataValue VesselWarningsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( FuseWarningsFlagID ) )]
        public HoldingRegisterAddressDataValue FuseWarningsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        // PENDNG - Not actually used in the system code (apart from manual commanding ),  consider removing
        [XmlElement]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue IASStatusWordAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleResetCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue VesselResetFaultsRequestAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue IASLiveCounterAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( SeriesMode ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue SeriesModeCommandAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( SeriesMode ) )]
        public HoldingRegisterAddressDataValue VesselModeFeedbackAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModeResetCommand ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModeResetAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModeResetCommand ) )]
        public HoldingRegisterAddressDataValue ModeResetFeedbackAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Power ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue GensetPowerLimitForConstantLoadModeAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( FuseWarningsFlagID ) )]
        public HoldingRegisterAddressDataValue AlarmStatusWordAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( bool ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ShoreModeRequestAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( bool ) )]
        public HoldingRegisterAddressDataValue ShoreModeStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue StoreBMSCurrentLimitChargeAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue StoreDCCurrentLimitBuckAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue MinimumNumberOfGensetsCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Power ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue TotalESSChargePowerLimit { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        // PENDING: Binding 1 Support based on Package Version?
        [XmlIgnore]
        public override BindingSubSection[] SubSections => base.SingleSubSection( this.Binding2 );

    }
}

