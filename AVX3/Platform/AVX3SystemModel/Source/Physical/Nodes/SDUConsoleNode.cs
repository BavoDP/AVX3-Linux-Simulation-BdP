using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SDUConsoleNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<UnitButtonPressedArgs> AcknowledgeButtonHeldHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SDUConsoleNode()
            : base()
        {
            // Sources
            this.SoftButton0 = new EnumDataValue<ButtonState>();
            this.SoftButton1 = new EnumDataValue<ButtonState>();
            this.SoftButton2 = new EnumDataValue<ButtonState>();
            this.SoftButton3 = new EnumDataValue<ButtonState>();
            this.SoftButton0 = new EnumDataValue<ButtonState>();
            this.SoftButton4 = new EnumDataValue<ButtonState>();
            this.UpButton = new EnumDataValue<ButtonState>();
            this.SelectButton = new EnumDataValue<ButtonState>();
            this.DownButton = new EnumDataValue<ButtonState>();
            this.AlarmAckOrSilenceButton = new EnumDataValue<ButtonState>();

            // Diagnostics
            this.Diagnostics = new SDUConsoleDiagnostics();

            // Faults
            base.Faults = new SDUConsoleFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Sources
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SoftButton0 { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SoftButton1 { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SoftButton2 { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SoftButton3 { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SoftButton4 { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> UpButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> SelectButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> DownButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> AlarmAckOrSilenceButton { get; set; }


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
        private void AssignButtonInputs( HamJet.Types.HJTypes.ButtonState[] fixedButton, HamJet.Types.HJTypes.ButtonState[] boundButton )
        {
            if ( this.SoftButton0.Value != boundButton[0] )
            {
                this.SoftButton0.AssignRetrievedValue( boundButton[0] );
                this.SignalPropertyChanged( nameof( this.SoftButton0 ) );
            }
            if ( this.SoftButton1.Value != boundButton[1] )
            {
                this.SoftButton1.AssignRetrievedValue( boundButton[1] );
                this.SignalPropertyChanged( nameof( this.SoftButton1 ) );
            }
            if ( this.SoftButton2.Value != boundButton[2] )
            {
                this.SoftButton2.AssignRetrievedValue( boundButton[2] );
                this.SignalPropertyChanged( nameof( this.SoftButton2 ) );
            }
            if ( this.SoftButton3.Value != boundButton[3] )
            {
                this.SoftButton3.AssignRetrievedValue( boundButton[3] );
                this.SignalPropertyChanged( nameof( this.SoftButton3 ) );
            }
            if ( this.SoftButton4.Value != boundButton[4] )
            {
                this.SoftButton4.AssignRetrievedValue( boundButton[4] );
                this.SignalPropertyChanged( nameof( this.SoftButton4 ) );
            }
            if ( this.UpButton.Value != fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateUp] )
            {
                this.UpButton.AssignRetrievedValue( fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateUp] );
                this.SignalPropertyChanged( nameof( this.UpButton ) );
            }
            if ( this.SelectButton.Value != fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateSelect] )
            {
                this.SelectButton.AssignRetrievedValue( fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateSelect] );
                this.SignalPropertyChanged( nameof( this.SelectButton ) );
            }
            if ( this.DownButton.Value != fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateDown] )
            {
                this.DownButton.AssignRetrievedValue( fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.NavigateDown] );
                this.SignalPropertyChanged( nameof( this.DownButton ) );
            }
            if ( this.AlarmAckOrSilenceButton.Value != fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.AlarmAckOrSilence] )
            {
                this.AlarmAckOrSilenceButton.AssignRetrievedValue( fixedButton[(int) HamJet.Types.AVX3Types.SDUConsoleButtonIndex.AlarmAckOrSilence] );

                if ( this.AlarmAckOrSilenceButton.Value == ButtonState.IsHeld )
                {
                    this.SignalAcknowledgeButtonHeld();
                }

                this.SignalPropertyChanged( nameof( this.AlarmAckOrSilenceButton ) );
            }
        }

        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is DEPRECATEDRemoteButtonInput deprecatedRemoteButtonInput )
            {
                this.AssignButtonInputs( deprecatedRemoteButtonInput.FixedButton, deprecatedRemoteButtonInput.BoundButton );
            }
            else if ( parameterGroup is RemoteButtonInput remoteButtonInput )
            {
                this.AssignButtonInputs( remoteButtonInput.FixedButton, remoteButtonInput.BoundButton );
            }
            else if ( parameterGroup is OperatorHMIButtonInput operatorHMIButtonInput )
            {
                // The initialization order is important and must match the enum SDUConsoleButtonIndex
                ButtonState[] fixedButtons = { operatorHMIButtonInput.NavigateUp,
                                               operatorHMIButtonInput.NavigateSelect,
                                               operatorHMIButtonInput.NavigateDown,
                                               operatorHMIButtonInput.AlarmAckOrSilence };

                this.AssignButtonInputs( fixedButtons, operatorHMIButtonInput.SoftButton );
            }
            else if ( parameterGroup is HybridButtonInput hybridButtonInput )
            {
                // The initialization order is important and must match the enum SDUConsoleButtonIndex
                ButtonState[] fixedButtons = { hybridButtonInput.NavigateUp,
                                               hybridButtonInput.NavigateSelect,
                                               hybridButtonInput.NavigateDown,
                                               hybridButtonInput.AlarmAckOrSilence };

                this.AssignButtonInputs( fixedButtons, hybridButtonInput.SoftButton );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        private void SignalAcknowledgeButtonHeld()
        {
            Record.Detail( "Signalling AlarmAckOrSilenceButton HELD", "Other" );
            this.AcknowledgeButtonHeldHandler?.Invoke( this, new UnitButtonPressedArgs( (GUID28)this.Unit.UnitGUID ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}

