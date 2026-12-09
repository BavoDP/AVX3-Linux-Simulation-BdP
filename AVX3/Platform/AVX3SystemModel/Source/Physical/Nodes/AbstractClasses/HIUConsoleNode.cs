using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class HIUConsoleNode : CIUConsoleNode
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HIUConsoleNode()
            : base()
        {
            // Sources
            this.TakeControlButton = new EnumDataValue<ButtonState>();
            this.Position = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

            // Faults
            // CIUConsoleFaults must be created after the sources as some of them are used in the fault reasons.
            base.Faults = new CIUConsoleFaults(this);
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public EnumDataValue<ButtonState> TakeControlButton { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Position { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is ControlInput controlInput )
            {
                if ( this.TakeControlButton.Value != controlInput.TakeControl )
                {
                    this.TakeControlButton.AssignRetrievedValue( controlInput.TakeControl );

                    this.SignalPropertyChanged( "TakeControlButton" );
                }

                this.Position.AssignRetrievedValue( controlInput.Position[0] );

                this.SignalPropertyChanged( "Position" );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }
    }
}
