using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VCU()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Instance" )]
        public UInt32 Instance { get; set; }

        [XmlElement( "ExtensionBus" )]
        public String ExtensionBus { get; set; }

        [XmlIgnore()]
        public RemoteDemandController RemoteDemandController { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {

            base.LinkSystemFunction( systemFunction );
        }
    }
}
