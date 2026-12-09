using System.Xml.Serialization;
using System;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredPCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredPCU()
            : base()
        {
        }

        public DiscoveredPCU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.PCU, unitGUID )
        {
            // Create PCU nodes.
            this.PropulsionLineNodeA = base.CreateDualNetworkNode<PCUPropulsionLineNode>( AVX3Types.AppType.PCUPropulsionLineNode,
                                                                                          (byte)PCUNodeNumber.PropulsionLineA );

            this.PropulsionLineNodeB = base.CreateDualNetworkNode<PCUPropulsionLineNode>( AVX3Types.AppType.PCUPropulsionLineNode,
                                                                                          (byte)PCUNodeNumber.PropulsionLineB );

            this.BackupControlNode = base.CreateDualNetworkNode<PCUBackupControlNode>( AVX3Types.AppType.PCUBackupControlNode,
                                                                                       (byte)PCUNodeNumber.BackupControl );

            this.PropulsionLineBus = new DiscoveredPropulsionLineBus();

            this.BackupBus = new DiscoveredBackupBus();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineNodeA" )]
        public PCUPropulsionLineNode PropulsionLineNodeA { get; set; }

        [XmlElement( "PropulsionLineNodeB" )]
        public PCUPropulsionLineNode PropulsionLineNodeB { get; set; }

        [XmlElement( "BackupControlNode" )]
        public PCUBackupControlNode BackupControlNode { get; set; }

        [XmlElement( "LCU" )]
        public DiscoveredLCU LCU { get; set; }

        [XmlElement( "PropulsionLineBus" )]
        public DiscoveredPropulsionLineBus PropulsionLineBus { get; set; }

        [XmlElement( "BackupBus" )]
        public DiscoveredBackupBus BackupBus { get; set; }

        [XmlIgnore()]
        public new HJTypes.PropulsionLineLocation Location
        {
            get
            {
                var location = HJTypes.PropulsionLineLocation.Unknown;

                if ( ( this.PropulsionLineNodeA.Location.Value != HJTypes.PropulsionLineLocation.Unknown ) &&
                     ( this.PropulsionLineNodeB.Location.Value != HJTypes.PropulsionLineLocation.Unknown ) )
                {
                    // Both are known, but they must be the same!
                    if ( this.PropulsionLineNodeA.Location.Value == this.PropulsionLineNodeB.Location.Value )
                    {
                        // Use either, they are equal
                        location = this.PropulsionLineNodeA.Location.Value;
                    }
                    else
                    {
                        // Do nothing, leave as Unknown
                    }
                }
                else if ( this.PropulsionLineNodeA.Location.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.PropulsionLineNodeA.Location.Value;
                }
                else if ( this.PropulsionLineNodeB.Location.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.PropulsionLineNodeB.Location.Value;
                }
                else
                {
                    // Do nothing, leave as Unknown
                }

                return location;
            }
        }

        [XmlIgnore()]
        public override int FaultCount => ( this.PropulsionLineNodeA.Faults.Count +
                                            this.PropulsionLineNodeB.Faults.Count +
                                            this.BackupControlNode.Faults.Count );


        public void AddLCU( DiscoveredLCU discoveredLCU )
        {
            if ( this.LCU == null )
            {
                this.LCU = discoveredLCU;
                this.LCU.UnitType = AVX3Types.UnitType.LCU;

                Record.Detail( "Added LCU to discovered PCU", "ModelConstruction" );
            }
            else
            {
                Record.Error( String.Format( "Unable to add LCU to discovered PCU - a LCU has already been added: {0}",
                                                this.LCU.UnitGUID ), "ModelConstruction" );
            }
        }

        public void RemoveLCU( DiscoveredLCU discoveredLCU )
        {
            if ( this.LCU == null )
            {
                Record.Error( "Unable to remove LCU from discovered PCU - the unit has no linked LCU", "ModelConstruction" );
            }
            else if ( !this.LCU.UnitGUID.Equals( discoveredLCU.UnitGUID ) )
            {
                Record.Error( String.Format( "Unable to remove LCU from discovered PCU - the LCU to remove [{0}] is not the LCU linked to this PCU [{1}]",
                                                discoveredLCU.UnitGUID, this.LCU.UnitGUID ), "ModelConstruction" );
            }
            else
            {
                this.LCU = null;
                Record.Detail( "Removed LCU from discovered PCU", "ModelConstruction" );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}

