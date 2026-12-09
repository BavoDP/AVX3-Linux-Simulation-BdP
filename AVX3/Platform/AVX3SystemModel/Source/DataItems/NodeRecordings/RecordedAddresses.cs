using System;
using System.Collections.Generic;
using System.Xml.Serialization;

using HamJet.Models.Support;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class RecordedAddresses : PGNBasedDataItem
    {
        public RecordedAddresses()
            : base()
        {
            InitialiseProperties( NetworkIdentifier.Network0 );
        }

        public RecordedAddresses( DiscoveredNode parent, uint PGN, NetworkIdentifier retrievalNetwork )
            : base( parent, PGN )
        {
            InitialiseProperties( retrievalNetwork );
        }

        private void InitialiseProperties( NetworkIdentifier retrievalNetwork )
        {
            this.PortNumber = new UnsignedIntegerDataValue();
            this.PortIndex = new UnsignedIntegerDataValue();
            this.Addresses = new List<UnsignedIntegerDataValue>();
            this.RetrievalNetwork = retrievalNetwork;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PortNumber" )]
        public UnsignedIntegerDataValue PortNumber { get; set; }

        [XmlElement( "PortIndex" )]
        public UnsignedIntegerDataValue PortIndex { get; set; }

        [XmlElement( "Addresses" )]
        public List<UnsignedIntegerDataValue> Addresses { get; set; }

        [XmlElement( "RetrievalNetwork" )]
        public NetworkIdentifier RetrievalNetwork { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var recordedAddresses = parameterGroup as HamJet.Protocols.AVX3Protocol.RecordedAddresses;

            if ( recordedAddresses != null )
            {
                this.PortNumber.AssignRetrievedValue( recordedAddresses.PortNumber );
                this.PortIndex.AssignRetrievedValue( recordedAddresses.PortIndex );

                this.Addresses.Clear();
                for (var i = 0; i < recordedAddresses.Addresses.Count(); i++ )
                {
                    var address = new UnsignedIntegerDataValue();
                    address.AssignRetrievedValue( recordedAddresses.Addresses.Byte((uint)i) );
                    this.Addresses.Add(address);
                }

                var node = base.Parent as DiscoveredNode;

                if ( node != null )
                {
                    node.OnPGNRetrieved( base.PGN );
                }

                return true;
            }
            else
            {
                return false;
            }
        }

    }
}
