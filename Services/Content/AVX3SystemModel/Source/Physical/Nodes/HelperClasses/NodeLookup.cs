using System;
using System.Xml.Serialization;
using System.Linq;

using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "NodeListSnapshot" )]
    public class NodeLookup : LookupCollection<uint, DiscoveredNodeSummary>
    {
        private bool _isLive;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public NodeLookup( bool isLive = false )
        {
            _isLive = isLive;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "BoundLayoutIdentifier" )]
        public uint BoundLayoutIdentifier { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public void Add( DiscoveredSystem discoveredSystem )
        {
            if ( discoveredSystem != null )
            {
                //PENDING: Need to decide what to do about layout identifier
                this.BoundLayoutIdentifier = 0;  //discoveredSystem.StoredLayoutIdentifier;

                //PENDING: Need to fix this up later for log processing. Sort out addresses and binding.

                if ( discoveredSystem.UsesCombinedControl )
                {
                    foreach ( DiscoveredCCU discoveredCCU in discoveredSystem.CCUs.Items )
                    {
                        this.AddNode( discoveredCCU.ControlNodeA, discoveredCCU.Location );
                        this.AddNode( discoveredCCU.ControlNodeB, discoveredCCU.Location );
                    }

                    var discoveredCCU0 = discoveredSystem.CCUs.Items.ElementAt( 0 ) as DiscoveredCCU;

                    if ( discoveredCCU0 != null )
                    {
                        this.AddCrossSegmentNodes( discoveredCCU0.CrossBus0.CrossSegment );
                    }
                }
                else
                {
                    foreach ( DiscoveredVCU discoveredVCU in discoveredSystem.RingBus.VCUs.Items )
                    {
                        this.AddNode( discoveredVCU.ControlNode );
                        this.AddNode( discoveredVCU.GateKeeperNode );

                        foreach ( DiscoveredNTU discoveredNTU in discoveredVCU.ExtensionBus.NTUs.Items )
                        {
                            this.AddNode( discoveredNTU.MonitorNode );

                            this.AddCrossSegmentNodes( discoveredNTU.CrossBus.CrossSegment );
                        }
                    }

                    foreach ( DiscoveredPCU discoveredPCU in discoveredSystem.RingBus.PropulsionSegment.PCUs.Items )
                    {
                        this.AddNode( discoveredPCU.PropulsionLineNodeA, discoveredSystem.RingBus.Identifier );
                        this.AddNode( discoveredPCU.PropulsionLineNodeB, discoveredSystem.RingBus.Identifier );
                        this.AddNode( discoveredPCU.BackupControlNode, discoveredSystem.RingBus.Identifier );

                        this.AddNode( discoveredPCU.LCU.LocalControlNode, discoveredSystem.RingBus.Identifier );

                        foreach ( DiscoveredJCU discoveredJCU in discoveredPCU.PropulsionLineBus.JCUs.Items )
                        {
                            this.AddNode( discoveredJCU.ControlNodeA, discoveredSystem.RingBus.Identifier );
                            this.AddNode( discoveredJCU.ControlNodeB, discoveredSystem.RingBus.Identifier );
                        }

                        foreach ( DiscoveredBIU discoveredBIU in discoveredPCU.BackupBus.BIUs.Items )
                        {
                            this.AddNode( discoveredBIU.ConsoleNode, discoveredSystem.RingBus.Identifier );
                        }
                    }

                    this.AddCrossSegmentNodes( discoveredSystem.RingBus.CrossSegment );
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void AddCrossSegmentNodes( DiscoveredCrossSegment crossSegment )
        {
            foreach ( DiscoveredACU discoveredACU in crossSegment.ACUs.Items )
            {
                this.AddNode( discoveredACU.ControlNode, (byte)discoveredACU.Bus.Identifier );
                this.AddNode( discoveredACU.BusGuardianNodeA, (byte)discoveredACU.Bus.Identifier );
                this.AddNode( discoveredACU.BusGuardianNodeB, (byte)discoveredACU.Bus.Identifier );
            }

            foreach ( DiscoveredBTCU discoveredBTCU in crossSegment.BTCUs.Items )
            {
                this.AddNode( discoveredBTCU.ControlNodeA, (byte)discoveredBTCU.Bus.Identifier );
                this.AddNode( discoveredBTCU.ControlNodeB, (byte)discoveredBTCU.Bus.Identifier );
            }

            foreach ( DiscoveredCIU<HWUConsoleNode> discoveredHWU in crossSegment.HWUs.Items )
            {
                this.AddNode( discoveredHWU.ConsoleNodeA, (byte)discoveredHWU.Bus.Identifier );
                this.AddNode( discoveredHWU.ConsoleNodeB, (byte)discoveredHWU.Bus.Identifier );
            }

            foreach ( DiscoveredCIU<HTUConsoleNode> discoveredHTU in crossSegment.HTUs.Items )
            {
                this.AddNode( discoveredHTU.ConsoleNodeA, (byte)discoveredHTU.Bus.Identifier );
                this.AddNode( discoveredHTU.ConsoleNodeB, (byte)discoveredHTU.Bus.Identifier );
            }

            foreach ( DiscoveredCIU<HJUConsoleNode> discoveredHJU in crossSegment.HJUs.Items )
            {
                this.AddNode( discoveredHJU.ConsoleNodeA, (byte)discoveredHJU.Bus.Identifier );
                this.AddNode( discoveredHJU.ConsoleNodeB, (byte)discoveredHJU.Bus.Identifier );
            }

            foreach ( DiscoveredCIU<DLUConsoleNode> discoveredDLU in crossSegment.DLUs.Items )
            {
                this.AddNode( discoveredDLU.ConsoleNodeA, (byte)discoveredDLU.Bus.Identifier );
                this.AddNode( discoveredDLU.ConsoleNodeB, (byte)discoveredDLU.Bus.Identifier );
            }

            foreach ( DiscoveredHRIU discoveredHRIU in crossSegment.HRIUs.Items )
            {
                this.AddNode( discoveredHRIU.RemoteInterfaceNodeA, (byte)discoveredHRIU.Bus.Identifier );
                this.AddNode( discoveredHRIU.RemoteInterfaceNodeB, (byte)discoveredHRIU.Bus.Identifier );
            }

            foreach ( DiscoveredMBU discoveredMBU in crossSegment.MBUs.Items )
            {
                this.AddNode( discoveredMBU.ConsoleNodeA, (byte)discoveredMBU.Bus.Identifier );
                this.AddNode( discoveredMBU.ConsoleNodeB, (byte)discoveredMBU.Bus.Identifier );
            }

            foreach ( DiscoveredMJU discoveredMJU in crossSegment.MJUs.Items )
            {
                this.AddNode( discoveredMJU.ConsoleNodeA, (byte)discoveredMJU.Bus.Identifier );
                this.AddNode( discoveredMJU.ConsoleNodeB, (byte)discoveredMJU.Bus.Identifier );
            }

            foreach ( DiscoveredSMJU discoveredSMJU in crossSegment.SMJUs.Items )
            {
                this.AddNode( discoveredSMJU.ConsoleNodeA, (byte)discoveredSMJU.Bus.Identifier );
                this.AddNode( discoveredSMJU.ConsoleNodeB, (byte)discoveredSMJU.Bus.Identifier );
            }

            foreach ( DiscoveredSDU discoveredSDU in crossSegment.SDUs.Items )
            {
                this.AddNode( discoveredSDU.ConsoleNodeA, (byte)discoveredSDU.Bus.Identifier );
                this.AddNode( discoveredSDU.ConsoleNodeB, (byte)discoveredSDU.Bus.Identifier );
                this.AddNode( discoveredSDU.DisplayNode, (byte)discoveredSDU.Bus.Identifier );
                this.AddNode( discoveredSDU.APINode, (byte)discoveredSDU.Bus.Identifier );
            }

            foreach ( DiscoveredSJU discoveredSJU in crossSegment.SJUs.Items )
            {
                this.AddNode( discoveredSJU.ConsoleNodeA, (byte)discoveredSJU.Bus.Identifier );
                this.AddNode( discoveredSJU.ConsoleNodeB, (byte)discoveredSJU.Bus.Identifier );
            }

            foreach ( DiscoveredVDRIU discoveredVDRIU in crossSegment.VDRIUs.Items )
            {
                this.AddNode( discoveredVDRIU.ExternalInterfaceNode, (byte)discoveredVDRIU.Bus.Identifier );
                this.AddNode( discoveredVDRIU.BusGuardianNodeA, (byte)discoveredVDRIU.Bus.Identifier );
                this.AddNode( discoveredVDRIU.BusGuardianNodeB, (byte)discoveredVDRIU.Bus.Identifier );
            }

            foreach ( DiscoveredXCIU discoveredXCIU in crossSegment.XCIUs.Items )
            {
                this.AddNode( discoveredXCIU.ControlInterfaceNode, (byte)discoveredXCIU.Bus.Identifier );
                this.AddNode( discoveredXCIU.BusGuardianNodeA, (byte)discoveredXCIU.Bus.Identifier );
                this.AddNode( discoveredXCIU.BusGuardianNodeB, (byte)discoveredXCIU.Bus.Identifier );
            }

            foreach ( DiscoveredXIU discoveredXIU in crossSegment.XIUs.Items )
            {
                this.AddNode( discoveredXIU.BusGuardianNodeA, (byte)discoveredXIU.Bus.Identifier );
                this.AddNode( discoveredXIU.BusGuardianNodeB, (byte)discoveredXIU.Bus.Identifier );
                this.AddNode( discoveredXIU.ExternalInterfaceNode, (byte)discoveredXIU.Bus.Identifier );
            }
        }

        private void AddNode( SingleNetworkNode node, byte location )
        {
            this.TryAdd( (uint)node.NetworkInterface.CurrentAddress.Address, new DiscoveredNodeSummary( node, location, _isLive ) );
        }

        private void AddNode( SingleNetworkNode node )
        {
            this.TryAdd( (uint)node.NetworkInterface.CurrentAddress.Address, new DiscoveredNodeSummary( node, _isLive ) );
        }

        private void AddNode( DualNetworkNode node, byte location )
        {
            this.TryAdd( (uint)node.Network0Interface.CurrentAddress.Address, new DiscoveredNodeSummary( node, location, _isLive ) );
            this.TryAdd( (uint)node.Network1Interface.CurrentAddress.Address, new DiscoveredNodeSummary( node, location, _isLive ) );
        }

        private void AddNode( DualNetworkNode node )
        {
            this.TryAdd( (uint)node.Network0Interface.CurrentAddress.Address, new DiscoveredNodeSummary( node, 255, _isLive ) );
            this.TryAdd( (uint)node.Network1Interface.CurrentAddress.Address, new DiscoveredNodeSummary( node, 255, _isLive ) );
        }

        protected override uint GetKey( DiscoveredNodeSummary item )
        {
            uint key = (uint)Address.AddressNull;

            if ( item.CurrentAddresses.Count > 0 )
            {
                key = (uint)item.CurrentAddresses.ElementAt( 0 ).Address;
            }

            return key;
        }
    }
}
