using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Linq;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using PropulsionLineLocation = HamJet.Types.HJTypes.PropulsionLineLocation;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;

namespace HamJet.Models.SystemModels.DanfossECS
{
    public class ElectricPropulsionLine : BindingModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<PropulsionInverter> _inverters = new ModbusSystemFunctionCollection<PropulsionInverter>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public ElectricPropulsionLineBinding Binding
        {
            get
            {
                return new ElectricPropulsionLineBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    PropulsionMode = this.PropulsionModeAddress.NumericValue,
                    AllowedPropulsionModes = this.AllowedPropulsionModesAddress.NumericValue,
                    VesselRequirements = this.VesselRequirementsAddress.NumericValue,
                    PropulsionState = this.PropulsionStateAddress.NumericValue,
                    RemoteControlStatus = this.RemoteControlStatusAddress.NumericValue,
                    RCSPropulsionReady = this.RCSPropulsionReadyAddress.NumericValue,
                    RCSPropulsionRunning = this.RCSPropulsionRunningAddress.NumericValue,
                    RCSIsInControl = this.RCSIsInControlAddress.NumericValue,
                    RCSReferenceIn = this.RCSReferenceInAddress.NumericValue,
                    RCSReferenceOut = this.RCSReferenceOutAddress.NumericValue,
                    RCSControlStationStatus = this.RCSControlStationStatusAddress.NumericValue,
                    RCSControlStationNotification = this.RCSControlStationNotificationAddress.NumericValue,
                    PowerFeedback = this.PowerFeedbackAddress.NumericValue,
                    TorqueFeedback = this.TorqueFeedbackAddress.NumericValue,
                    RPMFeedback = this.RPMFeedbackAddress.NumericValue,
                    DriveReference = this.DriveReferenceAddress.NumericValue,
                    TorquePercent = this.TorquePercentAddress.NumericValue,
                    MotorFault = this.MotorFaultsAddress.NumericValue,
                    MotorWarning = this.MotorWarningsAddress.NumericValue,
                    Notification = this.NotificationsAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    PropulsionModuleState = this.PropulsionModuleStateAddress.NumericValue,
                    RemoteControlRequest = this.RemoteControlRequestAddress.NumericValue,
                    RCSRequestControl = this.RCSRequestControlAddress.NumericValue,
                    PropulsionModeCommand = this.PropulsionModeCommandAddress.NumericValue,
                    RCSStart = this.RCSStartAddress.NumericValue,
                    RCSStop = this.RCSStopAddress.NumericValue,
                    PowerReference = this.PowerReferenceAddress.NumericValue,
                    TorqueReference = this.TorqueReferenceAddress.NumericValue,
                    RPMReference = this.RPMReferenceAddress.NumericValue,
                    LiveCounter = this.LiveCounterAddress.NumericValue,
                    ResetCommand = this.ModuleResetCommandAddress.NumericValue,
                };
            }
        }

        [XmlIgnore()]
        public ElectricPropulsionLineBinding2 Binding2
        {
            get
            {
                return new ElectricPropulsionLineBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    PropulsionMode = this.PropulsionModeAddress.NumericValue,
                    AllowedPropulsionModes = this.AllowedPropulsionModesAddress.NumericValue,
                    VesselRequirements = this.VesselRequirementsAddress.NumericValue,
                    PropulsionState = this.PropulsionStateAddress.NumericValue,
                    RemoteControlStatus = this.RemoteControlStatusAddress.NumericValue,
                    RCSPropulsionReady = this.RCSPropulsionReadyAddress.NumericValue,
                    RCSPropulsionRunning = this.RCSPropulsionRunningAddress.NumericValue,
                    RCSIsInControl = this.RCSIsInControlAddress.NumericValue,
                    RCSReferenceIn = this.RCSReferenceInAddress.NumericValue,
                    RCSReferenceOut = this.RCSReferenceOutAddress.NumericValue,
                    RCSControlStationStatus = this.RCSControlStationStatusAddress.NumericValue,
                    RCSControlStationNotification = this.RCSControlStationNotificationAddress.NumericValue,
                    PowerFeedback = this.PowerFeedbackAddress.NumericValue,
                    TorqueFeedback = this.TorqueFeedbackAddress.NumericValue,
                    RPMFeedback = this.RPMFeedbackAddress.NumericValue,
                    DriveReference = this.DriveReferenceAddress.NumericValue,
                    TorquePercent = this.TorquePercentAddress.NumericValue,
                    MotorFault = this.MotorFaultsAddress.NumericValue,
                    MotorWarning = this.MotorWarningsAddress.NumericValue,
                    Notification = this.NotificationsAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    PropulsionModuleState = this.PropulsionModuleStateAddress.NumericValue,
                    RemoteControlRequest = this.RemoteControlRequestAddress.NumericValue,
                    RCSRequestControl = this.RCSRequestControlAddress.NumericValue,
                    PropulsionModeCommand = this.PropulsionModeCommandAddress.NumericValue,
                    RCSStart = this.RCSStartAddress.NumericValue,
                    RCSStop = this.RCSStopAddress.NumericValue,
                    PowerReference = this.PowerReferenceAddress.NumericValue,
                    TorqueReference = this.TorqueReferenceAddress.NumericValue,
                    RPMReference = this.RPMReferenceAddress.NumericValue,
                    LiveCounter = this.LiveCounterAddress.NumericValue,
                    ModuleResetCommand = this.ModuleResetCommandAddress.NumericValue,
                    ModuleManualCommand = this.ModuleManualCommandAddress.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Electric Propulsion-Line {Location.Value}";

        [XmlIgnore]
        public override string AbbreviatedName => $"{Location.Value}";

        [XmlIgnore]
        public InverterLayout InverterLayout { get; set; }

        [XmlIgnore]
        public InverterLayout2 InverterLayout2 { get; set; }

        [XmlElement( "Location" )]
        public EnumDataValue<PropulsionLineLocation> Location { get; set; } =
            new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );

        [XmlElement( "ModuleStateAddress" )]
        [ModbusRegister( typeof( V1ModuleState ) )]
        public HoldingRegisterAddressDataValue ModuleStateAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PropulsionModeAddress" )]
        [ModbusRegister( typeof( PropulsionMode ) )]
        public HoldingRegisterAddressDataValue PropulsionModeAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AllowedPropulsionModesAddress" )]
        [ModbusRegister( typeof( AllowedPropulsionModesFlagID ) )]
        public HoldingRegisterAddressDataValue AllowedPropulsionModesAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "VesselRequirementsAddress" )]
        [ModbusRegister( typeof( VesselRequirementsFlagID ) )]
        public HoldingRegisterAddressDataValue VesselRequirementsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PropulsionStateAddress" )]
        [ModbusRegister( typeof( PropulsionStateFlagID ) )]
        public HoldingRegisterAddressDataValue PropulsionStateAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RemoteControlStatusAddress" )]
        [ModbusRegister( typeof( RemoteControlStatus ) )]
        public HoldingRegisterAddressDataValue RemoteControlStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSPropulsionReadyAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue RCSPropulsionReadyAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSPropulsionRunningAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue RCSPropulsionRunningAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSIsInControlAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue RCSIsInControlAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSReferenceInAddress" )]
        [ModbusRegister( typeof( short ) )]
        public HoldingRegisterAddressDataValue RCSReferenceInAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSReferenceOutAddress" )]
        [ModbusRegister( typeof( short ) )]
        public HoldingRegisterAddressDataValue RCSReferenceOutAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSControlStationStatusAddress" )]
        [ModbusRegister( typeof( RCSControlStationStatusFlagID ) )]
        public HoldingRegisterAddressDataValue RCSControlStationStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSControlStationNotificationAddress" )]
        [ModbusRegister( typeof( RCSControlStationNotificationFlagID ) )]
        public HoldingRegisterAddressDataValue RCSControlStationNotificationAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PowerFeedbackAddress" )]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue PowerFeedbackAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TorqueFeedbackAddress" )]
        [ModbusRegister( typeof( Torque ) )]
        public HoldingRegisterAddressDataValue TorqueFeedbackAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RPMFeedbackAddress" )]
        [ModbusRegister( typeof( RPM ) )]
        public HoldingRegisterAddressDataValue RPMFeedbackAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "DriveReferenceAddress" )]
        [ModbusRegister( typeof( short ) )]
        public HoldingRegisterAddressDataValue DriveReferenceAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TorquePercentAddress" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue TorquePercentAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MotorFaultsAddress" )]
        [ModbusRegister( typeof( MotorFaultFlagID ) )]
        public HoldingRegisterAddressDataValue MotorFaultsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MotorWarningsAddress" )]
        [ModbusRegister( typeof( MotorWarningFlagID ) )]
        public HoldingRegisterAddressDataValue MotorWarningsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NotificationsAddress" )]
        [ModbusRegister( typeof( StartInterlockedNotificationFlagID ) )]
        public HoldingRegisterAddressDataValue NotificationsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ModuleManualStatusAddress" )]
        [ModbusRegister( typeof( ModuleManualStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ModuleManualStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PropulsionModuleStateAddress" )]
        [ModbusRegister( typeof( PropulsionModuleState ) )]
        public HoldingRegisterAddressDataValue PropulsionModuleStateAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RemoteControlRequestAddress" )]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue RemoteControlRequestAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSRequestControlAddress" )]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue RCSRequestControlAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PropulsionModeCommandAddress" )]
        [ModbusRegister( typeof( PropulsionMode ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue PropulsionModeCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSStartAddress" )]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue RCSStartAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RCSStopAddress" )]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue RCSStopAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "PowerReferenceAddress" )]
        [ModbusRegister( typeof( Power ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue PowerReferenceAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TorqueReferenceAddress" )]
        [ModbusRegister( typeof( Torque ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue TorqueReferenceAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RPMReferenceAddress" )]
        [ModbusRegister( typeof( RPM ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue RPMReferenceAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "LiveCounterAddress" )]
        [ModbusRegister( typeof( ushort ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue LiveCounterAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ModuleResetCommandAddress" )]
        [ModbusRegister( typeof( ModuleResetCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleResetCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ModuleManualCommandAddress" )]
        [ModbusRegister( typeof( ModuleManualCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualCommandAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ElectricMachine" )]
        public ElectricMachine ElectricMachine { get; set; } = new ElectricMachine();

        [XmlArray( "Inverters" )]
        [XmlArrayItem( "Inverter" )]
        public Collection<PropulsionInverter> Inverters
        {
            get
            {
                _inverters.SetIndices();
                _inverters.ToList().ForEach(
                    inverter =>
                    {
                        inverter.Layout = InverterLayout?.AsPropulsionInverterLayout;
                        inverter.Layout2 = InverterLayout2;
                    } );
                return _inverters;
            }
        }

        // PENDING: Binding 1 Support based on Package Version?
        [XmlIgnore]
        public override BindingSubSection[] SubSections => base.SingleSubSection( this.Binding2 );
    }
}
