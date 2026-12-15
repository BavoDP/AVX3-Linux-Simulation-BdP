using System;
using System.Text;
using System.Xml.Serialization;
using System.Diagnostics;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using AVX3Protocol = HamJet.Protocols.AVX3Protocol;

using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HamJet.Protocols.BaseProtocol;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class NodeRecord : PGNBasedDataItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler NodeRecordRetrievedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NodeRecord()
            : base()
        {
            this.InitialiseProperties();
        }

        public NodeRecord( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.PGN = (uint)Protocols.AVX3Protocol.PGNumber.PGNNodeRecord;
            this.UnitGUID = (uint)HJTypes.GUID28.Values.Invalid;
            this.NodeNumber = uint.MaxValue;
            this.HasMembers = false;
            this.IsDirty = false;
            this.NodeRecordData = new BlobDataValue();
            this.NodeRecordItem = new NodeRecordItem();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "UnitGUID" )]
        public HJTypes.GUID28 UnitGUID { get; set; }

        [XmlElement( "NodeNumber" )]
        public uint NodeNumber { get; set; }

        // We use the node 0 node record on node 1 (this is an optimisation to reduce the delivery time)
        // Because of this, the node number retrieved from Node1 retrieval will be 0!
        // So, this is here for when we want the True node number, not the node number stored in the node record.
        [XmlIgnore()]
        public uint TrueNodeNumber => (uint)( this.Parent as DiscoveredNode ).NodeNumber.BaseValue;

        [XmlElement( "HasMembers" )]
        public bool HasMembers { get; set; }

        [XmlElement( "IsDirty" )]
        public bool IsDirty { get; set; }

        [XmlElement( "NodeRecordBytes" )]
        public string NodeRecordText
        {
            get
            {
                if ( ( this.NodeRecordData.IsRetrieved.HasValue ) &&
                     ( this.NodeRecordData.IsRetrieved == true ) )
                {
                    var nodeRecordTextBuilder = new StringBuilder("{");

                    for ( uint index = 0; index < this.NodeRecordData.Value.Length; index++ )
                    {
                        // Using the decimal ToString is more space efficient than using 0xXX for each byte, while still allowing
                        // a direct copy+paste into C# to decode manaully if required.
                        // On average with byte count n, this uses 3.57n + 1 chars, vs 5n + 1 for hex display
                        nodeRecordTextBuilder.Append(this.NodeRecordData.Value[index].ToString() );
                        if (index < this.NodeRecordData.Value.Length - 1)
                        {
                            nodeRecordTextBuilder.Append( "," );
                        }
                    }
                    nodeRecordTextBuilder.Append( "}" );
                    return nodeRecordTextBuilder.ToString();
                }
                else
                {
                    return null;
                }
            }

            set
            {
                // Do nothing, this only exists to make the Serializer happy
            }
        }

        [XmlIgnore()]
        public BlobDataValue NodeRecordData { get; set; }

        [XmlElement( "NodeRecordItem" )]
        public NodeRecordItem NodeRecordItem { get; set; }

        [XmlIgnore()]
        public AVX3Types.UnitType UnitType => ( (DiscoveredNode)this.Parent ).Unit.UnitType;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is AVX3Protocol.NodeRecord nodeRecord )
            {
                var node = this.Parent as DiscoveredNode;

                Debug.WriteLine( $"{this.UnitType}.{node.NodeNumber} node record received (with internal node number={nodeRecord.NodeNumber.BaseValue})" );

                Record.Info( $"{this.UnitType} node record received from {nodeRecord.GUID.Value}.{nodeRecord.NodeNumber.BaseValue}", "NodeRecordRetrieval" );

                this.UnitGUID.Value = nodeRecord.GUID.Value;
                this.NodeNumber = (uint) nodeRecord.NodeNumber.BaseValue;
                this.HasMembers = nodeRecord.HasMembers;
                this.IsDirty = nodeRecord.IsDirty;
                this.NodeRecordData.AssignRetrievedValue( this.ExtractDataFromBlob( nodeRecord.NodeRecordData ) );

                // The NodeRecordItem will be populated by the Handler by unpacking the NodeRecordData
                NodeRecordRetrievedHandler?.Invoke( this, EventArgs.Empty );

                return true;
            }
            else
            {
                return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private byte[] ExtractDataFromBlob( Blob blob )
        {
            byte[] blobBytes = new byte[blob.Count()];

            for ( uint index = 0; index < blob.Count(); index++ )
            {
                blobBytes[index] = blob.Byte( index );
            }

            return blobBytes;
        }
    }
}


