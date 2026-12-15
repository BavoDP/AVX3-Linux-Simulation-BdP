using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AuxiliaryHydraulicOilPumpInterface : SystemFunction
    {
        // An Auxiliary Hydraulic Oil Pump Interface consists of:
        //    Auxiliary Hydraulic Oil Pump Input
        //    Optional Auxiliary Hydraulic Oil Pump Output
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public AuxiliaryHydraulicOilPumpInterface()
        {
            this.AuxiliaryHydraulicOilPumpOutputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "AuxiliaryHydraulicOilPumpOutputIsFitted" )]
        public BooleanDataValue AuxiliaryHydraulicOilPumpOutputIsFitted { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}