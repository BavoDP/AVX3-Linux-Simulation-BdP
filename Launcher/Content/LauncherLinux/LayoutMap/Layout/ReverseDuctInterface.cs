using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ReverseDuctInterface : SystemFunction
    {
        // A Reverse Duct Interface consists of:
        //     Reverse Duct Hydraulic Output
        //     Reverse Duct Position Input
        //                

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ReverseDuctInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}