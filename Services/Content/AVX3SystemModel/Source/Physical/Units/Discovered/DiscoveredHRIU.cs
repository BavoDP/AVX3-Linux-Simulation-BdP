using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using System;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredHRIU : DiscoveredUnit, ICentreableThreeAxisUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler DiscoveredHRJUConnectedHandler;
        public event EventHandler DiscoveredHRJUDisconnectedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredHRIU()
            : base()
        {
        }

        public DiscoveredHRIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.HRJU, unitGUID )
        {
            // Create HRIU nodes
            this.RemoteInterfaceNodeA = base.CreateSingleNetworkNode<HRIURemoteInterfaceNode>( AVX3Types.AppType.HRIURemoteInterfaceNode,
                                                                                               (byte)HRIUNodeNumber.RemoteInterfaceA );

            this.RemoteInterfaceNodeB = base.CreateSingleNetworkNode<HRIURemoteInterfaceNode>( AVX3Types.AppType.HRIURemoteInterfaceNode,
                                                                                               (byte)HRIUNodeNumber.RemoteInterfaceB );

            // Link nodes to this unit
            this.RemoteInterfaceNodeA.Unit = this;
            this.RemoteInterfaceNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "RemoteInterfaceNodeA" )]
        public HRIURemoteInterfaceNode RemoteInterfaceNodeA { get; set; }

        [XmlElement( "RemoteInterfaceNodeB" )]
        public HRIURemoteInterfaceNode RemoteInterfaceNodeB { get; set; }

        [XmlElement( "HRJU" )]
        public DiscoveredHRJU HRJU { get; set; } = null;

        [XmlIgnore()]
        public override int FaultCount => ( this.RemoteInterfaceNodeA.Faults.Count +
                                            this.RemoteInterfaceNodeB.Faults.Count );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void SetConnectedHRJU( DiscoveredHRJU discoveredHRJU )
        {
            if ( discoveredHRJU?.UnitGUID != this.HRJU?.UnitGUID )
            {
                this.HRJU = discoveredHRJU;
                this.HRJU.UnitType = AVX3Types.UnitType.HRJU;

                Record.Detail( "Set HRJU on Discovered HRIU", "ModelConstruction" );
            }
            else
            {
                Record.Detail( "Instructed to Set HRJU on Discovered HRIU, but leaving unchanged as it's the same unit", "ModelConstruction" );
            }

            this.DiscoveredHRJUConnectedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void DisconnectHRJU( DiscoveredHRJU discoveredHRJU )
        {
            if ( this.HRJU == null )
            {
                Record.Error( "Unable to remove HRJU from discovered HRIU - the unit has no linked HRJU", "ModelConstruction" );
            }
            else if ( !this.HRJU.UnitGUID.Equals( discoveredHRJU.UnitGUID ) )
            {
                Record.Error( String.Format( "Unable to remove HRJU from discovered HRIU - the HRJU to remove [{0}] is not the HRJU linked to this HRIU [{1}]",
                                              discoveredHRJU.UnitGUID, this.HRJU.UnitGUID ), "ModelConstruction" );
            }
            else
            {
                this.HRJU = null;
                Record.Detail( "Removed HRJU from discovered HRIU", "ModelConstruction" );

                this.DiscoveredHRJUDisconnectedHandler?.Invoke( this, EventArgs.Empty );
            }
        }
        public bool IsCentred( double threeAxisDeadbandPercent )
        {
            return ThreeAxisNodeInputs.AreCentred( this.RemoteInterfaceNodeA.ThreeAxisNodeInputs,
                                                   this.RemoteInterfaceNodeB.ThreeAxisNodeInputs,
                                                   threeAxisDeadbandPercent );
        }
    }
}
