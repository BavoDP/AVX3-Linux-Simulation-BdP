using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    public class NTUMonitorNode : SingleNetworkNode
    {
        public NTUMonitorNode()
            : base()
        {
            // Diagnostics
            this.Diagnostics = new NTUMonitorDiagnostics();

            // Faults
            base.Faults = new NTUMonitorFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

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

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
