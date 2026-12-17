using System;
using System.Xml.Serialization;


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
            this.HydraulicOilPressureInputIsFitted = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("HydraulicOilPressureInputIsFitted")]
        public string HydraulicOilPressureInputIsFitted { get; set; }

    }
}