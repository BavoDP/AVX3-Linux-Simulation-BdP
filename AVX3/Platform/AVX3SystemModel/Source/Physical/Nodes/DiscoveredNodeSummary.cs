using System;
using System.ComponentModel;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Protocols.ISO11783Protocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredNodeSummary
    {
        private SingleNetworkNode _singleNetworkNode;
        private DualNetworkNode _dualNetworkNode;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DiscoveredNodeSummary()
        {
            this.UnitType = AVX3Types.UnitType.Invalid;
            this.NodeNumber = (HJTypes.NodeNumber)0;
            this.UnitGUID = 0;
            this.SoftwareVersion = String.Empty;
            this.CurrentAddresses = new Collection<NodeAddress>();
            this.Location = 255;
        }

        public DiscoveredNodeSummary( SingleNetworkNode singleNetworkNode, bool isLive )
        {
            _singleNetworkNode = singleNetworkNode;

            // When a NetworkNodeSummary instance is created the networkNode may 
            // not have had all its properties retrieved so need to register for 
            // property changed events so that when a property is updated that 
            // change can be brought through to the node summary object.

            if ( isLive )
            {
                _singleNetworkNode.PropertyChanged += OnNodePropertyChanged;
            }

            this.SetPropertiesFromSingleNetworkNode();
        }

        public DiscoveredNodeSummary( SingleNetworkNode singleNetworkNode, byte location, bool isLive )
        {
            _singleNetworkNode = singleNetworkNode;

            // When a NetworkNodeSummary instance is created the networkNode may 
            // not have had all its properties retrieved so need to register for 
            // property changed events so that when a property is updated that 
            // change can be brought through to the node summary object.

            if ( isLive )
            {
                _singleNetworkNode.PropertyChanged += OnNodePropertyChanged;
            }

            this.SetPropertiesFromSingleNetworkNode();

            this.Location = location;
        }

        public DiscoveredNodeSummary( DualNetworkNode dualNetworkNode, byte location, bool isLive )
        {
            _dualNetworkNode = dualNetworkNode;

            // When a NetworkNodeSummary instance is created the networkNode may 
            // not have had all its properties retrieved so need to register for 
            // property changed events so that when a property is updated that 
            // change can be brought through to the node summary object.

            if ( isLive )
            {
                _dualNetworkNode.PropertyChanged += OnNodePropertyChanged;
            }

            this.SetPropertiesFromDualNetworkNode();

            this.Location = location;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "UnitType" )]
        public AVX3Types.UnitType UnitType { get; set; }

        [XmlElement( "NodeNumber" )]
        public HJTypes.NodeNumber NodeNumber { get; set; }

        [XmlElement( "UnitGUID" )]
        public UInt32 UnitGUID { get; set; }

        [XmlElement( "SoftwareVersion" )]
        public string SoftwareVersion { get; set; }

        [XmlElement( "CurrentAddresses" )]
        public Collection<NodeAddress> CurrentAddresses { get; set; }

        [XmlElement( "Location" )]
        public UInt32 Location { get; set; }

        [XmlIgnore()]
        public DiscoveredNode Node
        {
            get
            {
                DiscoveredNode discoveredNode = null;

                if ( _singleNetworkNode != null )
                {
                    discoveredNode = _singleNetworkNode;
                }
                else if ( _dualNetworkNode != null )
                {
                    discoveredNode = _dualNetworkNode;
                }

                return discoveredNode;
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void SetPropertiesFromSingleNetworkNode()
        {
            this.UnitType = _singleNetworkNode.Unit.UnitType;
            this.NodeNumber = _singleNetworkNode.NodeNumber;
            this.UnitGUID = _singleNetworkNode.Unit.UnitGUID;
            this.SoftwareVersion = _singleNetworkNode.SoftwareVersion.Text.Value;

            if ( (Address)_singleNetworkNode.NetworkInterface.CurrentAddress.Address != Address.AddressNull )
            {
                this.CurrentAddresses.Add( _singleNetworkNode.NetworkInterface.CurrentAddress );
            }
        }

        private void SetPropertiesFromDualNetworkNode()
        {
            this.UnitType = _dualNetworkNode.Unit.UnitType;
            this.NodeNumber = _dualNetworkNode.NodeNumber;
            this.UnitGUID = _dualNetworkNode.Unit.UnitGUID;
            this.SoftwareVersion = _dualNetworkNode.SoftwareVersion.Text.Value;

            if ( (Address)_dualNetworkNode.Network0Interface.CurrentAddress.Address != Address.AddressNull )
            {
                this.CurrentAddresses.Add( _dualNetworkNode.Network0Interface.CurrentAddress );
            }
            else if ( (Address)_dualNetworkNode.Network1Interface.CurrentAddress.Address != Address.AddressNull )
            {
                this.CurrentAddresses.Add( _dualNetworkNode.Network1Interface.CurrentAddress );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        public void OnNodePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( _singleNetworkNode != null )
            {
                this.SetPropertiesFromSingleNetworkNode();
            }
            else if ( _dualNetworkNode != null )
            {
                this.SetPropertiesFromDualNetworkNode();
            }
        }
    }
}
