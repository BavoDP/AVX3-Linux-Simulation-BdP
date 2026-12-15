using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

// PENDING: HydraulicOilPumpInterface is both for BowThruster and JetInterface. Its suggested that this can be move to appropriate location (out of JetInterface ).
// http://hamctl-reviewboard/reviews/r/6992/
//
namespace HamJet.Models.SystemModels.AVX3
{
    public class HydraulicOilPumpInterface : SystemFunction
    {
        // A Hydraulic Oil Pump Interface consists of:
        //    Hydraulic Oil Level Input
        //    Hydraulic Oil Temperature Input
        //    Optional Hydraulic Oil Pressure Input
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HydraulicOilPumpInterface()
        {
            this.HydraulicOilPressureInputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "HydraulicOilPressureInputIsFitted" )]
        public BooleanDataValue HydraulicOilPressureInputIsFitted { get; set; }

        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }

        [XmlIgnore()]
        public BowThrusterInterface ParentBowThrusterInterface { get; set; }
    }
}