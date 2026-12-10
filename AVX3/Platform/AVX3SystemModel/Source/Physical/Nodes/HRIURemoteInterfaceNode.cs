using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;



namespace HamJet.Models.SystemModels.AVX3
{
    public class HRIURemoteInterfaceNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HRIURemoteInterfaceNode()
            : base()
        {
            // Three Axis Node Inputs must be constructed first or things'll break
            this.ThreeAxisNodeInputs = new ThreeAxisNodeInputs();

            // Diagnostics
            this.Diagnostics = new HRIURemoteInterfaceDiagnostics();

            // Faults
            // HRIURemoteInterfaceFaults must be created after the sources as some of them are used in the fault reasons.
            base.Faults = new HRIURemoteInterfaceFaults( this );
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
