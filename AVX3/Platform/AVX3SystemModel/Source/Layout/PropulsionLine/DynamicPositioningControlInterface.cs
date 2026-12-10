using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DynamicPositioningControlInterface : SystemFunction
    {
        // A Dynamic Positioning Control Interface consists of:
        //     TBD
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DynamicPositioningControlInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }

        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }
    }
}