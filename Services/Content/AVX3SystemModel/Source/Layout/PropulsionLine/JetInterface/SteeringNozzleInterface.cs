using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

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
            this.SteeringIsRotated = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "SteeringIsRotated" )]
        public BooleanDataValue SteeringIsRotated { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}