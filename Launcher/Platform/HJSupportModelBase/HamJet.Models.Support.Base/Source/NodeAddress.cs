using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class NodeAddress : ObservableModelItem
    {
        Byte _address;
        NetworkIdentifier _network;
        public const char NetworkAddressSeparator = '.';

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public NodeAddress()
        {
            _network = NetworkIdentifier.Network0;
            // Hardcoded to be the same as:
            // HamJet.Protocols.ISO11783Protocol.Address.AddressInvalid;
            // To avoid introducing a dependency on ISO11783Protocol here.
            _address = 253;
            this.Text = new TextDataValue("Invalid");
        }

        public NodeAddress( NetworkIdentifier network, Byte address )
        {
            _network = network;
            _address = address;
            this.Text = new TextDataValue( this.ToString() );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute("Network")]
        public NetworkIdentifier Network {
            get
            {
                return _network;
            }

            set
            {
                _network = value;
                Text.Value = this.ToString();
                base.SignalPropertyChanged( "Text" );
            }
        }

        [XmlAttribute("Address")]
        public Byte Address {
            get
            {
                return _address;
            }

            set
            {
                _address = value;
                Text.Value = this.ToString();
                base.SignalPropertyChanged( "Text" );
            }
        }

        [XmlIgnore()]
        public TextDataValue Text { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void AssignFromPG( NodeAddress nodeAddress )
        {

            this.Address = nodeAddress.Address;
            this.Network = nodeAddress.Network;

            this.Text.AssignRetrievedValue(this.ToString());
        }

        public override string ToString()
        {
            UInt32 address = (UInt32)this.Address;
            int network;
            if (this.Network == NetworkIdentifier.Network0)
            {
                network = 0;
            }
            else
            {
                network = 1;
            }

            return ( network.ToString() + NetworkAddressSeparator + address.ToString() );
        }
    }
}
