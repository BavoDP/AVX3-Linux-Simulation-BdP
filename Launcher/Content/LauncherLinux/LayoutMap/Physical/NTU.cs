using System;
using System.Xml.Serialization;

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
            this.CANTermination = "Error";
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CrossBus" )]
        public String CrossBus { get; set; }

        [XmlElement( "CANTermination" )]
        public String CANTermination { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {

            base.LinkSystemFunction( systemFunction );
        }
    }
}
