
using System.Xml.Serialization;
using System.ComponentModel;
using HamJet.Models.Support;
using System.Collections.Generic;
using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class DualNetworkNode : DiscoveredNode
    {
        // Dictionary<PGN, NetworkLatcher>
        private Dictionary<uint, NetworkLatcher> _networkLatchingPGNs;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public DualNetworkNode()
        {
            this.Network0Interface = new NetworkInterface( this, NetworkIdentifier.Network0 );
            this.Network0Interface.PropertyChanged += OnNetwork0PortPropertyChanged;
            this.Network0Interface.PGReceivedHandler += OnNetwork0PGReceived;

            this.Network1Interface = new NetworkInterface( this, NetworkIdentifier.Network1 );
            this.Network1Interface.PropertyChanged += OnNetwork1PortPropertyChanged;
            this.Network1Interface.PGReceivedHandler += OnNetwork1PGReceived;

            this.Network0Interface.IsVisibleOnNetwork.PropertyChanged += this.OnIsVisibleOnNetworkPropertyChanged;
            this.Network1Interface.IsVisibleOnNetwork.PropertyChanged += this.OnIsVisibleOnNetworkPropertyChanged;

            _networkLatchingPGNs = new Dictionary<uint, NetworkLatcher>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "Network0Interface" )]
        public NetworkInterface Network0Interface { get; set; }

        [XmlElement( "Network1Interface" )]
        public NetworkInterface Network1Interface { get; set; }

        [XmlIgnore()]
        public override bool IsVisible => ( this.Network0Interface.IsVisibleOnNetwork.Value || this.Network1Interface.IsVisibleOnNetwork.Value );

        [XmlIgnore()]
        public override NetworkInterface VisibleNetworkInterface
        {
            get
            {
                NetworkInterface networkInterface = null;

                if ( this.Network0Interface.IsVisibleOnNetwork.Value )
                {
                    networkInterface = this.Network0Interface;
                }
                else if ( this.Network1Interface.IsVisibleOnNetwork.Value )
                {
                    networkInterface = this.Network1Interface;
                }
                else
                {
                    // Neither interface visible - leave at null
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

        public override NetworkInterface GetNetworkInterface( NetworkIdentifier network )
        {
            NetworkInterface networkInterface = null;

            if ( network == NetworkIdentifier.Network0 )
            {
                networkInterface = this.Network0Interface;
            }
            else if ( network == NetworkIdentifier.Network1 )
            {
                networkInterface = this.Network1Interface;
            }
            else
            {
                // Neither interface visible - leave at null
            }

            return networkInterface;
        }

        ////////////////////////////////////////////////////////////////////////
        // Protected & Private Routines
        ////////////////////////////////////////////////////////////////////////

        protected override string DetermineFaultSummaryStatus()
        {
            if ( ( this.Network0Interface.IsVisibleOnNetwork.Value ) ||
                 ( this.Network1Interface.IsVisibleOnNetwork.Value ) )
            {
                return this.FaultSummaryValue;
            }
            else
            {
                return $"STALE_{this.FaultSummaryValue}";
            }
        }

        private NetworkIdentifier AddOrUpdateNetworkLatchingPGN( uint pgn, NetworkIdentifier networkIdentifier )
        {

            if ( !_networkLatchingPGNs.TryGetValue( pgn, out NetworkLatcher latcher ) )
            {
                // New PGN! Add it
                latcher = new NetworkLatcher();
                _networkLatchingPGNs.Add( pgn, latcher );
            }

            // Now safe to update the PGN Latching
            latcher.RefreshLatchedNetwork( networkIdentifier );

            return latcher.LatchedNetwork;
        }

        private void UpdateLatchAndTriggerProcessing( NodeAddress sourceAddress, IParameterGroup parameterGroup, NetworkIdentifier networkIdentifier )
        {
            var pgn = parameterGroup.PGN();

            if ( AddOrUpdateNetworkLatchingPGN( pgn, networkIdentifier ) == networkIdentifier )
            {
                this.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////

        private void OnNetwork0PGReceived( object sender, PGReceivedArgs arguments )
        {
            this.UpdateLatchAndTriggerProcessing( arguments.SourceAddress, arguments.ParameterGroup, NetworkIdentifier.Network0 );
        }

        private void OnNetwork1PGReceived( object sender, PGReceivedArgs arguments )
        {
            this.UpdateLatchAndTriggerProcessing( arguments.SourceAddress, arguments.ParameterGroup, NetworkIdentifier.Network1 );
        }

        private void OnNetwork0PortPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof(this.Network0Interface) );
        }

        private void OnNetwork1PortPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof(this.Network1Interface) );
        }
    }
}
