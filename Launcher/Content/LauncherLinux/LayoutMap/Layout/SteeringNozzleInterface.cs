using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SteeringNozzleInterface : SystemFunction
    {
        // A Steering Nozzle Interface consists of:
        //     Steering Nozzle Hydraulic Output
        //     Steering Nozzle Position Input (optionally rotated)
        //                

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SteeringNozzleInterface()
        {
            this.SteeringIsRotated = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "SteeringIsRotated" )]
        public string SteeringIsRotated { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}