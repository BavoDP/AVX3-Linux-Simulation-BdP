using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class TrimNozzleInterface : SystemFunction
    {
        // A Trim Nozzle Interface consists of:
        //     Trim Nozzle Hydraulic Output
        //     Trim Nozzle Position Input
        //                

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public TrimNozzleInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public JetInterface ParentJetInterface { get; set; }
    }
}