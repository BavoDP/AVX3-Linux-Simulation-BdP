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
    public class VCUGateKeeperNode : SingleNetworkNode
    {
        public VCUGateKeeperNode()
            : base()
        {
            // Diagnostics
            this.Diagnostics = new VCUGateKeeperDiagnostics();

            // Faults
            base.Faults = new VCUGateKeeperFaults( this );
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
