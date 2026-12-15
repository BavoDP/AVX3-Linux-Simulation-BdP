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
        public BusReference ExtensionBus { get; set; }

        [XmlIgnore()]
        public RemoteDemandController RemoteDemandController { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is RemoteDemandController )
            {
                this.RemoteDemandController = systemFunction as RemoteDemandController;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
