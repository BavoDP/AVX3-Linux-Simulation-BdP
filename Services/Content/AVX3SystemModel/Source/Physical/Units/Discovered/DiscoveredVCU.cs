using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredVCU : DiscoveredUnit
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredVCU()
            : base()
        {
        }

        public DiscoveredVCU( HJTypes.GUID28 unitGUID, NetworkIdentifier network )
            : base( AVX3Types.UnitType.VCU, unitGUID )
        {
            this.ControlNode = base.CreateDualNetworkNode<VCUControlNode>( AVX3Types.AppType.VCUControlNode,
                                                                           ((byte)VCUNodeNumber.Control) );

            this.GateKeeperNode = base.CreateSingleNetworkNode<VCUGateKeeperNode>( AVX3Types.AppType.VCUGateKeeperNode,
                                                                                   ((byte)VCUNodeNumber.GateKeeper) );

            this.ExtensionBus = new DiscoveredExtensionBus();

            // Apply network addresses
            //this.ApplyNetworkAddresses( nodeRecord, network );

            // Apply database lookup key
            //this.ApplyLookupKey( nodeRecord );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ControlNode" )]
        public VCUControlNode ControlNode { get; set; }

        [XmlElement( "GateKeeperNode" )]
        public VCUGateKeeperNode GateKeeperNode { get; set; }

        [XmlElement( "ExtensionBus" )]
        public DiscoveredExtensionBus ExtensionBus { get; set; }

        //[XmlElement( "LayoutItemReference" )]
        //public override byte LayoutItemReference
        //{
        //    get 
        //    {
        //        if ( _layoutItemReference == 0 )
        //        {
        //            if ( this.VesselControlNode != null )
        //            {
        //                _layoutItemReference = this.VesselControlNode.NodeRecord.LayoutItemReference;
        //            }
        //        }

        //        return _layoutItemReference; 
        //    }

        //    set
        //    {
        //        _layoutItemReference = value;

        //        if ( this.VesselControlNode != null )
        //        {
        //            this.VesselControlNode.NodeRecord.LayoutItemReference = value;
        //        }
        //    }
        //}

        //[XmlIgnore()]
        //public override bool LayoutItemReferenceIsStored
        //{
        //    get
        //    {
        //        if ( this.VesselControlNode == null )
        //        {
        //            return false;
        //        }
        //        else
        //        {
        //            return this.VesselControlNode.LayoutItemReferenceIsStored;
        //        }
        //    }
        //}

        //[XmlIgnore()]
        //public bool NetworkManagerHasErrors
        //{
        //    get
        //    {
        //        return this.VesselControlNode.NetworkManager.Status.HasErrors.Value.Current;
        //    }
        //}

        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return (this.ControlNode.Faults.Count +
                        this.GateKeeperNode.Faults.Count);
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        //private void ApplyLookupKey( NodeRecord nodeRecord )
        //{
        //    if ( nodeRecord.LookupKey != 0 )
        //    {
        //        Record.Detail( String.Format( "Set database lookup key: {0} -> {1}",
        //                                    this.VesselControlNode.NodeRecord.LookupKey, nodeRecord.LookupKey ), NotificationCategory.ModelConstruction );

        //        this.VesselControlNode.NodeRecord.LookupKey = nodeRecord.LookupKey;
        //    }
        //}

        //private void ApplyGroup( NodeRecord nodeRecord )
        //{
        //    if ( ( nodeRecord.Group != bA2.Protocol.HJ.GroupID.Unknown ) &&
        //         ( this.VesselControlNode.NodeRecord.Group != nodeRecord.Group ) )
        //    {
        //        Record.Detail( String.Format( "Set group: {0} -> {1}",
        //                                    this.VesselControlNode.NodeRecord.Group, nodeRecord.Group ), NotificationCategory.ModelConstruction );

        //        this.VesselControlNode.NodeRecord.Group = nodeRecord.Group;
        //    }
        //}

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
