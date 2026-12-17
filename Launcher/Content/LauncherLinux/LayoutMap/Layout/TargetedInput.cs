using System;
using System.Xml.Serialization;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class TargetedInput : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public TargetedInput()
        {
            this.ProviderInstance = UInt32.MaxValue;
            this.Target = "None";
            this.Surface = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ProviderInstance" )]
        public UInt32 ProviderInstance { get; set; }

        [XmlElement( "Target" )]
        public string Target { get; set; }

        [XmlIgnore()]
        public string Surface { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public StandardControlSet ParentControlSet { get; set; }
    }

}

