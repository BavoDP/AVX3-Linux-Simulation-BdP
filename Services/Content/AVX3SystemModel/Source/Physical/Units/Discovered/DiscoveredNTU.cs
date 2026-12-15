using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredNTU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredNTU()
        {
        }

        public DiscoveredNTU( HJTypes.GUID28 unitGUID )
            : base( AVX3Types.UnitType.NTU, unitGUID )
        {
            this.MonitorNode = base.CreateSingleNetworkNode<NTUMonitorNode>( AVX3Types.AppType.NTUMonitorNode,
                                                                             ((byte)NTUNodeNumber.Monitor) );

            this.CrossBus = new DiscoveredCrossBus();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MonitorNode" )]
        public NTUMonitorNode MonitorNode { get; set; }

        [XmlElement( "CrossBus" )]
        public DiscoveredCrossBus CrossBus { get; set; }

        [XmlIgnore()]
        public DiscoveredVCU AssociatedVCU { get; set; }

        //[XmlElement( "LayoutItemReference" )]
        //public override byte LayoutItemReference
        //{
        //    get { return 0; }
        //    set { }
        //}

        //[XmlIgnore()]
        //public override bool LayoutItemReferenceIsStored
        //{
        //    get { return false; }
        //}

        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return this.MonitorNode.Faults.Count;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
