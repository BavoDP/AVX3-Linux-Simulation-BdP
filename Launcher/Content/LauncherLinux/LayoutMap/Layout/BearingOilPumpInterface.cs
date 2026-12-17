using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BearingOilPumpInterface : SystemFunction
    {
        // A Bearing Oil Pump Interface consists of:
        //    Optional Bearing Oil Pressure Input
        //    Optional Bearing Oil Pump Output
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BearingOilPumpInterface()
        {
            this.BearingOilPressureInputIsFitted = string.Empty;
            this.BearingOilPumpOutputIsFitted = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "BearingOilPressureInputIsFitted" )]
        public string BearingOilPressureInputIsFitted { get; set; }

        [XmlElement( "BearingOilPumpOutputIsFitted" )]
        public string BearingOilPumpOutputIsFitted { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}