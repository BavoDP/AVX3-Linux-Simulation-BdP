using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Diagnostics.App;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BIUConsoleNode : DualNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<UnitButtonPressedArgs> OnOffButtonHeldHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public BIUConsoleNode()
            : base()
        {
            // Sources
            this.OnOffButton = new EnumDataValue<ButtonState>();
            this.GearboxButton = new EnumDataValue<ButtonState>();
            this.RPMIncrementButton = new EnumDataValue<ButtonState>();
            this.RPMDecrementButton = new EnumDataValue<ButtonState>();
            this.SteeringIncrementButton = new EnumDataValue<ButtonState>();
            this.SteeringDecrementButton = new EnumDataValue<ButtonState>();
            this.ReverseIncrementButton = new EnumDataValue<ButtonState>();
            this.ReverseDecrementButton = new EnumDataValue<ButtonState>();

            // Diagnostics
            this.Diagnostics = new BIUConsoleDiagnostics();

            // Faults
            base.Faults = new BIUConsoleFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public EnumDataValue<ButtonState> OnOffButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> GearboxButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> RPMIncrementButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> RPMDecrementButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SteeringIncrementButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SteeringDecrementButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> ReverseIncrementButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> ReverseDecrementButton { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is BackupButtonInput backupButtonInput )
            {
                if ( this.OnOffButton.Value != backupButtonInput.OnOff )
                {
                    this.OnOffButton.AssignRetrievedValue(backupButtonInput.OnOff);

                    if ( this.OnOffButton.Value == ButtonState.IsHeld )
                    {
                        Record.Detail( "Signalling OnOff button HELD", "Other" );
                        if ( this.OnOffButtonHeldHandler != null )
                        {
                            this.OnOffButtonHeldHandler( this, new UnitButtonPressedArgs( (GUID28)this.Unit.UnitGUID ) );
                        }
                    }

                    Record.Detail( "OnOff button changed", "Other" );
                    this.SignalPropertyChanged("OnOffButton");
                }

                if (this.GearboxButton.Value != backupButtonInput.Gearbox)
                {
                    this.GearboxButton.AssignRetrievedValue(backupButtonInput.Gearbox);
                    this.SignalPropertyChanged("GearboxButton");
                }
                if (this.RPMIncrementButton.Value != backupButtonInput.RPMIncrement)
                {
                    this.RPMIncrementButton.AssignRetrievedValue( backupButtonInput.RPMIncrement);
                    this.SignalPropertyChanged("RPMIncrementButton");
                }
                if (this.RPMDecrementButton.Value != backupButtonInput.RPMDecrement)
                {
                    this.RPMDecrementButton.AssignRetrievedValue( backupButtonInput.RPMDecrement);
                    this.SignalPropertyChanged("RPMDecrementButton");
                }
                if (this.SteeringIncrementButton.Value != backupButtonInput.SteeringIncrement)
                {
                    this.SteeringIncrementButton.AssignRetrievedValue( backupButtonInput.SteeringIncrement);
                    this.SignalPropertyChanged("SteeringIncrementButton");
                }
                if (this.SteeringDecrementButton.Value != backupButtonInput.SteeringDecrement)
                {
                    this.SteeringDecrementButton.AssignRetrievedValue( backupButtonInput.SteeringDecrement);
                    this.SignalPropertyChanged("SteeringDecrementButton");
                }
                if (this.ReverseIncrementButton.Value != backupButtonInput.ReverseIncrement)
                {
                    this.ReverseIncrementButton.AssignRetrievedValue( backupButtonInput.ReverseIncrement);
                    this.SignalPropertyChanged("ReverseIncrementButton");
                }
                if (this.ReverseDecrementButton.Value != backupButtonInput.ReverseDecrement)
                {
                    this.ReverseDecrementButton.AssignRetrievedValue( backupButtonInput.ReverseDecrement);
                    this.SignalPropertyChanged("ReverseDecrementButton");
                }
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
