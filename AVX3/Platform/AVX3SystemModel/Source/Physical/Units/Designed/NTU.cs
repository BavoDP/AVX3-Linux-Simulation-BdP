using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    // NetworkTee Unit
    //
    public class NTU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NTU()
        {
            this.CANTermination = Discrete.Error;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CrossBus" )]
        public BusReference CrossBus { get; set; }

        [XmlElement( "CANTermination" )]
        public Discrete CANTermination { get; set; }

        [XmlIgnore()]
        public RemoteNetworkExtender RemoteNetworkExtender { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if (systemFunction is RemoteNetworkExtender)
            {
                this.RemoteNetworkExtender = systemFunction as RemoteNetworkExtender;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
