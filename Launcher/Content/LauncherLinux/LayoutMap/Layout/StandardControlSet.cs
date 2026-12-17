using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class StandardControlSet : RemoteControlSet
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public StandardControlSet()
        {
            this.Helm = new Helm();
            this.ThrottleInputs = new Collection<TargetedInput>();
            this.ReverseInputs = new Collection<TargetedInput>();
            this.CombinedInputs = new Collection<TargetedInput>();
            this.IsJETsenseControlPoint = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Helm" )]
        public Helm Helm { get; set; }

        [XmlArray( "ThrottleInputs" )]
        [XmlArrayItem( "ThrottleInput" )]
        public Collection<TargetedInput> ThrottleInputs { get; }

        [XmlArray( "ReverseInputs" )]
        [XmlArrayItem( "ReverseInput" )]
        public Collection<TargetedInput> ReverseInputs { get; }

        [XmlArray( "CombinedInputs" )]
        [XmlArrayItem( "CombinedInput" )]
        public Collection<TargetedInput> CombinedInputs { get; }

        [XmlElement( "IsJETsenseControlPoint" )]
        public string IsJETsenseControlPoint { get; set; }

    }
}
