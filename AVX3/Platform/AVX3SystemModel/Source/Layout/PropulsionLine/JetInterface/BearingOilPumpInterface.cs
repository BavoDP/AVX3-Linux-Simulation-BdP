using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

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
            this.BearingOilPressureInputIsFitted = new BooleanDataValue( false );
            this.BearingOilPumpOutputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "BearingOilPressureInputIsFitted" )]
        public BooleanDataValue BearingOilPressureInputIsFitted { get; set; }

        [XmlElement( "BearingOilPumpOutputIsFitted" )]
        public BooleanDataValue BearingOilPumpOutputIsFitted { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}