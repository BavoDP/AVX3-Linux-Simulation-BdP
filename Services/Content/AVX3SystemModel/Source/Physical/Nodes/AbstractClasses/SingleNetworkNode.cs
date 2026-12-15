using System.Xml.Serialization;
using System.ComponentModel;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class SingleNetworkNode : DiscoveredNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SingleNetworkNode()
        {
            this.NetworkInterface = new NetworkInterface( this, NetworkIdentifier.Network0 );
            this.NetworkInterface.PropertyChanged += OnNetworkInterfacePropertyChanged;
            this.NetworkInterface.PGReceivedHandler += OnPGReceived;
            this.NetworkInterface.IsVisibleOnNetwork.PropertyChanged += this.OnIsVisibleOnNetworkPropertyChanged;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "NetworkInterface" )]
        public NetworkInterface NetworkInterface { get; set; }

        // Status
        [XmlIgnore()]
        public override bool IsVisible => this.NetworkInterface.IsVisibleOnNetwork.Value;

        [XmlIgnore()]
        public override NetworkInterface VisibleNetworkInterface
        {
            get
            {
                NetworkInterface networkInterface = null;
                if (this.NetworkInterface.IsVisibleOnNetwork.Value)
                {
                    networkInterface = this.NetworkInterface;
                }
                else
                {
                    // Interface not visible - leave at null
                }
                return networkInterface;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();
        }

        public override NetworkInterface GetNetworkInterface(NetworkIdentifier network)
        {
            return this.NetworkInterface;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override string DetermineFaultSummaryStatus()
        {
            if ( this.NetworkInterface.IsVisibleOnNetwork.Value )
            {
                return base.FaultSummaryValue;
            }
            else
            {
                return $"STALE_{base.FaultSummaryValue}";
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnPGReceived( object sender, PGReceivedArgs arguments )
        {
            this.ProcessMonitoredPG( arguments.SourceAddress, arguments.ParameterGroup );
        }

        private void OnNetworkInterfacePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof(this.NetworkInterface) );
        }
    }
}

