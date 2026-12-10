using System;
using System.Xml.Serialization;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class InstancedPGNBasedDataItem : PGNBasedDataItem
    {
        public const byte NoInstance = 255;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public InstancedPGNBasedDataItem()
            : base()
        {
            this.Instance = NoInstance;
        }

        public InstancedPGNBasedDataItem( DiscoveredNode parent, UInt32 PGN )
            : base( parent, PGN )
        {
            this.Instance = NoInstance;
        }

        public InstancedPGNBasedDataItem( DiscoveredNode parent, UInt32 PGN, byte instance )
            : base( parent, PGN )
        {
            this.Instance = instance;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Instance" )]
        public byte Instance { get; set; }
    }
}
