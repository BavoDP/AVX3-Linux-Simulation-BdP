using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DLUConsoleNode : CIUConsoleNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DLUConsoleNode()
            : base()
        {
            // Sources
            this.PositionLeft = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.PositionRight = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

            // Faults
            // CIUConsoleFaults must be created after the sources as some of them are used in the fault reasons.
            base.Faults = new CIUConsoleFaults(this);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        // Sources
        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> PositionLeft { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> PositionRight { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is ControlInput controlInput )
            {
                this.PositionLeft.AssignRetrievedValue( controlInput.Position[0] );
                this.PositionRight.AssignRetrievedValue( controlInput.Position[1] );

                base.SignalPropertyChanged( "PositionLeft" );
                base.SignalPropertyChanged( "PositionRight" );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }
    }
}



