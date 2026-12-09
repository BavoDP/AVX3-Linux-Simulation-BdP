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
    public class FFCUConsoleNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<UnitButtonPressedArgs> JETfighterActivateButtonHeldHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public FFCUConsoleNode()
            : base()
        {
            // Sources
            this.JETfighterActivateButton = new EnumDataValue<ButtonState>();
            this.JETfighterIdleButton = new EnumDataValue<ButtonState>();

            // Diagnostics
            this.Diagnostics = new FFCUConsoleDiagnostics();

            // Faults
            base.Faults = new FFCUConsoleFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public EnumDataValue<ButtonState> JETfighterActivateButton { get; set; }
        [XmlIgnore()]
        public EnumDataValue<ButtonState> JETfighterIdleButton { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            bool processed = false;
            if ( parameterGroup is SecondaryControlInput inputMessage )
            {
                if ( this.JETfighterActivateButton.Value != inputMessage.Button[0] )
                {
                    this.JETfighterActivateButton.AssignRetrievedValue( inputMessage.Button[0] );

                    if ( this.JETfighterActivateButton.Value == ButtonState.IsHeld )
                    {
                        Record.Detail( "Signalling JETfighterActivate button HELD", "Other" );
                        if ( this.JETfighterActivateButtonHeldHandler != null )
                        {
                            this.JETfighterActivateButtonHeldHandler( this, new UnitButtonPressedArgs( (GUID28)this.Unit.UnitGUID ) );
                        }
                    }

                    Record.Detail( "JETfighterActivateButton button changed", "Other" );
                    this.SignalPropertyChanged( nameof( this.JETfighterActivateButton ) );
                }

                if ( this.JETfighterIdleButton.Value != inputMessage.Button[1] )
                {
                    this.JETfighterIdleButton.AssignRetrievedValue( inputMessage.Button[1] );
                    this.SignalPropertyChanged( nameof( this.JETfighterIdleButton ) );
                }
            }
            else
            {
            }

            if ( !processed )
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
