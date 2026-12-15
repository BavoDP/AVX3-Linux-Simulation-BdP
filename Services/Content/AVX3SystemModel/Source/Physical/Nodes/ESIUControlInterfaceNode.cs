using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Protocols.BaseProtocol;
using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using System;
using System.Xml.Serialization;

using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ESIUControlInterfaceNode : DualNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<NodeSourcesUpdatedArgs> ElectricMachineFeedbackReceivedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ESIUControlInterfaceNode()
            : base()
        {
            // Diagnostics
            this.Diagnostics = new ESIUControlInterfaceDiagnostics();

            // Faults
            base.Faults = new ESIUControlInterfaceFaults( this );

            // Measurements

            // Active Parameters

            // Sources
            this.ElectricMachineModeFeedback = new PropulsionLineIndexed<EnumDataValue<ElectricMachineMode>>();
            this.ElectricMachinePowerFeedback = new PropulsionLineIndexed<NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values>>();
            this.ElectricMachineRPMFeedback = new PropulsionLineIndexed<NumericDataValue<RPMBipolar, RPMBipolar.Values>>();
            this.ElectricMachineTorqueFeedback = new PropulsionLineIndexed<NumericDataValue<TorqueBipolar, TorqueBipolar.Values>>();

            this.ChargePower = new NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values>();
            this.DCLinkStatus = new EnumDataValue<Discrete>();
            this.SwitchboardAvailability = new EnumDataValue<Discrete>();
            this.GensetAvailability = new EnumDataValue<Discrete>();
            this.StartStopStatus = new EnumDataValue<ElectricalSystemStartStopStatus>();
            this.PowerMode = new EnumDataValue<ElectricalSystemPowerMode>();
            this.GensetWarmUpStatus = new EnumDataValue<Discrete>();

            this.StateOfCharge = new NumericDataValue<PercentageShorter, PercentageShorter.Values>();
            this.DischargePower = new NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values>();
            this.EnergyStorageSystemStatus = new EnumDataValue<HJTypes.EnergyStorageSystemStatus>();
            this.ChargeLevel = new EnumDataValue<HJTypes.BatteryChargeLevel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Electric Machine Feedback Sources
        [XmlIgnore()]
        public PropulsionLineIndexed<EnumDataValue<ElectricMachineMode> > ElectricMachineModeFeedback { get; }

        [XmlIgnore()]
        public PropulsionLineIndexed<NumericDataValue<RPMBipolar, RPMBipolar.Values> > ElectricMachineRPMFeedback { get; }

        [XmlIgnore()]
        public PropulsionLineIndexed<NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values> > ElectricMachinePowerFeedback { get; }

        [XmlIgnore()]
        public PropulsionLineIndexed<NumericDataValue<TorqueBipolar, TorqueBipolar.Values> > ElectricMachineTorqueFeedback { get; }

        // Electrical System Status Sources
        [XmlIgnore()]
        public NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values> ChargePower { get; }
        [XmlIgnore()]
        public EnumDataValue<Discrete> DCLinkStatus { get; }
        [XmlIgnore()]
        public EnumDataValue<Discrete> SwitchboardAvailability { get; }
        [XmlIgnore()]
        public EnumDataValue<Discrete> GensetAvailability { get; }
        [XmlIgnore()]
        public EnumDataValue<ElectricalSystemStartStopStatus> StartStopStatus { get; }
        [XmlIgnore()]
        public EnumDataValue<ElectricalSystemPowerMode> PowerMode { get; }
        [XmlIgnore()]
        public EnumDataValue<Discrete> GensetWarmUpStatus { get; }

        // Energy Storage System Status Sources
        [XmlIgnore()]
        public NumericDataValue<PercentageShorter, PercentageShorter.Values> StateOfCharge { get; }
        [XmlIgnore()]
        public NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values> DischargePower { get; }
        [XmlIgnore()]
        public EnumDataValue<HJTypes.EnergyStorageSystemStatus> EnergyStorageSystemStatus { get; }
        [XmlIgnore()]
        public EnumDataValue<HJTypes.BatteryChargeLevel> ChargeLevel { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is ElectricMachineFeedback electricMachineFeedback )
            {
                var location = electricMachineFeedback.Location;
                this.ElectricMachineModeFeedback[location].AssignRetrievedValue( electricMachineFeedback.Mode );
                this.ElectricMachinePowerFeedback[location].AssignRetrievedValue( electricMachineFeedback.Power );
                this.ElectricMachineRPMFeedback[location].AssignRetrievedValue( electricMachineFeedback.RPM );
                this.ElectricMachineTorqueFeedback[location].AssignRetrievedValue( electricMachineFeedback.Torque );

                this.ElectricMachineFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int) parameterGroup.TimeStamp )  );
            }
            else if ( parameterGroup is ElectricalSystemStatus status )
            {
                this.ChargePower.AssignRetrievedValue( status.ChargePower );
                this.DCLinkStatus.AssignRetrievedValue( status.DCLinkStatus );
                this.SwitchboardAvailability.AssignRetrievedValue( status.SwitchboardAvailability );
                this.GensetAvailability.AssignRetrievedValue( status.GensetAvailability );
                this.StartStopStatus.AssignRetrievedValue( status.StartStopStatus );
                this.PowerMode.AssignRetrievedValue( status.PowerMode );
                this.StartStopStatus.AssignRetrievedValue( status.StartStopStatus );
            }
            // PENDING: MJF: Do we also need to handle the deprecated ESSS here?
            else if ( parameterGroup is AVX3Protocol.EnergyStorageSystemStatus energyStorageSystemStatus )
            {
                this.StateOfCharge.AssignRetrievedValue( energyStorageSystemStatus.StateOfCharge );
                this.DischargePower.AssignRetrievedValue( energyStorageSystemStatus.DischargePower );
                this.EnergyStorageSystemStatus.AssignRetrievedValue( energyStorageSystemStatus.Status );
                this.ChargeLevel.AssignRetrievedValue( energyStorageSystemStatus.ChargeLevel );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }
    }
}