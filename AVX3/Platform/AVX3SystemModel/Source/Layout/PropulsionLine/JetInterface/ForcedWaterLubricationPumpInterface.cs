using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ForcedWaterLubricationPumpInterface : SystemFunction
    {
        // A Forced-Water-Lubrication Pump Interface consists of:
        //     Forced-Water Lubrication Pump Input
        //                

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ForcedWaterLubricationPumpInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}