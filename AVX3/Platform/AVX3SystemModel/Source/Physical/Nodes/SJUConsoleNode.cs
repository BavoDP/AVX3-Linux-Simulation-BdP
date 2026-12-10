using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;



namespace HamJet.Models.SystemModels.AVX3
{
    public class SJUConsoleNode : xJUConsoleNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SJUConsoleNode()
            : base( new xJUConsoleDiagnostics() )
        {
            // Sources
            this.TakeControlButton = new EnumDataValue<ButtonState>();
            this.Position = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

            // Faults
            //  SJUConsoleFaults must be created after the sources as some of them are used in the fault reasons.
            base.Faults = new xJUConsoleFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public EnumDataValue<ButtonState> TakeControlButton { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Position { get; set; }

        [XmlElement( "IsMountedInverted" )]
        public bool IsMountedInverted { get; set; }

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
            if ( parameterGroup is ControlInput controlInput )
            {
                if ( this.TakeControlButton.Value != controlInput.TakeControl )
                {
                    this.TakeControlButton.AssignRetrievedValue( controlInput.TakeControl );

                    this.SignalPropertyChanged( nameof( this.TakeControlButton ) );
                }

                this.Position.AssignRetrievedValue( controlInput.Position[(uint)HamJet.Types.HJTypes.ThreeAxisInput.Yaw] );

                this.SignalPropertyChanged( nameof( this.Position ) );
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
