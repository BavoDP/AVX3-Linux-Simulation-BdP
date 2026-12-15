using System;
using System.ComponentModel;
using System.Xml.Serialization;
using System.Threading;

using HamJet.Models.Support;
using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class NetworkInterface : PGProcessor, INetworkInterface
    {
        // 7 seconds
        private const uint _MaximumHeartbeatInterval = 7000;

        private Timer _expiryTimer;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler NetworkOfflineHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public NetworkInterface()
        {
            this.CurrentAddress = new NodeAddress( NetworkIdentifier.Network0, (byte)HamJet.Protocols.ISO11783Protocol.Address.AddressNull );

            this.IsVisibleOnNetwork = new BooleanDataValue( false );
            this.IsVisibleOnNetwork.PropertyChanged += this.OnIsVisiblePropertyChanged;

            this.Initialise();
        }

        public NetworkInterface( DiscoveredNode parentNode, NetworkIdentifier network )
        {
            this.ParentNode = parentNode;

            this.CurrentAddress = new NodeAddress( network, (byte)HamJet.Protocols.ISO11783Protocol.Address.AddressNull );

            this.IsVisibleOnNetwork = new BooleanDataValue( false );
            this.IsVisibleOnNetwork.PropertyChanged += this.OnIsVisiblePropertyChanged;

            this.Initialise();
        }

        private void Initialise()
        {
            this.IsVisibleOnNetwork.Value = false;

            _expiryTimer = new Timer( this.OnTimerExpiry, null, _MaximumHeartbeatInterval, System.Threading.Timeout.Infinite );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "IsVisibleOnNetwork" )]
        public BooleanDataValue IsVisibleOnNetwork { get; set; }

        [XmlIgnore()]
        public DiscoveredNode ParentNode { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void HeartbeatReceived( NodeAddress nodeAddress )
        {
            this.IsVisibleOnNetwork.AssignRetrievedValue( true );
            _expiryTimer.Change( _MaximumHeartbeatInterval, System.Threading.Timeout.Infinite );

            this.CurrentAddress.AssignFromPG( nodeAddress );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void HandlePG( NodeAddress source, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.Heartbeat heartbeat )
            {
                if ( ( heartbeat.UnitGUID.Equals( this.ParentNode.Unit.UnitGUID ) ) &&
                     ( heartbeat.NodeNumber.Equals( this.ParentNode.NodeNumber ) ) )
                {
                    HeartbeatReceived( source );
                }
            }
        }

        public void OnTimerExpiry( object state )
        {
            this.IsVisibleOnNetwork.Value = false;

            this.NetworkOfflineHandler?.Invoke( this, EventArgs.Empty );
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnIsVisiblePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof( this.IsVisibleOnNetwork) );
            this.CurrentAddress.Text.IsDefault = !this.IsVisibleOnNetwork.Value;
        }
    }
}
