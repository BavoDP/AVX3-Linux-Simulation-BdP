using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredSMJU : DiscoveredxJU<SMJUConsoleNode>, ICentreableThreeAxisUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredSMJU()
            : base()
        {
        }

        public DiscoveredSMJU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( unitGUID, nodeNumber, network )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public bool IsCentred( double threeAxisDeadbandPercent )
        {
            return ThreeAxisNodeInputs.AreCentred( this.ConsoleNodeA.ThreeAxisNodeInputs,
                                                   this.ConsoleNodeB.ThreeAxisNodeInputs,
                                                   threeAxisDeadbandPercent );
        }
    }
}
