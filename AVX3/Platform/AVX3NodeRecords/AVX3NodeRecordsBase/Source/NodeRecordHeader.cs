using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.Data.Utilities;
using HamJet.Types.AVX3Types;

namespace HamJet.Data.NodeRecords.AVX3.Base
{
    public class NodeRecordHeader
    {
        public const int PackedLength = 12;

        public NodeRecordHeader()
        {
            this.Checksum = 0;
            this.BindingKey = 0;
            this.NodeType = NodeType.Invalid;
            this.Version = 0;
            this.DesignReference = Byte.MaxValue;
        }

        public UInt32 Checksum { get; set; }

        public UInt32 BindingKey { get; set; }

        public NodeType NodeType { get; set; }

        public byte Version { get; set; }

        // PENDING: Once this is moved out of the AVX3NodeRecords branch structure,
        // this should be changed to be an AVX3Types.DesignReference.
        // See changesets 17456 and 17460 for the implementation of this change.
        // This had to be backed out to retain compatibility with branches that are set to use
        // older/other AVX3Types branches.
        public byte DesignReference { get; set; }

        public byte[] Packed
        {
            get
            {
                byte[] headerData = new byte[NodeRecordHeader.PackedLength];

                Packer packer = new Packer( headerData );

                // Reserve space for Checksum
                packer.Add( 0, 32 );
                // Pack rest of header
                packer.Add( this.BindingKey, 32 );
                packer.Add( System.Convert.ToUInt16( this.NodeType ), 16 );
                packer.Add( this.Version, 8 );
                packer.Add( this.DesignReference, 8 );

                return headerData;
            }
        }

        public void Unpack( byte[] headerData )
        {
            Unpacker unpacker = new Unpacker( headerData, NodeRecordHeader.PackedLength );

            this.Checksum = unpacker.Get( 32 );
            this.BindingKey = unpacker.Get( 32 );
            var nodeType = System.Convert.ToUInt32(unpacker.Get( 16 ));

            // NodeType from both versions of AVX3Types are binary compatible.
            // It is safe to check on v2 only.
            if ( typeof( NodeType ).IsEnumDefined( nodeType ) )
            {
                this.NodeType = (NodeType)nodeType;
            }
            else
            {
                this.NodeType = NodeType.Unknown;
            }
            this.Version = (byte)unpacker.Get( 8 );
            this.DesignReference = (byte)unpacker.Get( 8 );
        }
    }
}
