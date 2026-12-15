using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using System.Xml.Serialization;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SMJUConsoleNode : xJUConsoleNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SMJUConsoleNode()
            : base( new xJUConsoleDiagnostics() )
        {
            // Three Axis Node Inputs must be constructed first or things'll break
            this.ThreeAxisNodeInputs = new ThreeAxisNodeInputs();

            // Faults
            // xJUConsoleFaults must be created after the sources as some of them are used in the fault reasons.
            base.Faults = new xJUConsoleFaults( this );

        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public ThreeAxisNodeInputs ThreeAxisNodeInputs { get; private set; }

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
                this.ThreeAxisNodeInputs.ProcessControlInput( controlInput );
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
