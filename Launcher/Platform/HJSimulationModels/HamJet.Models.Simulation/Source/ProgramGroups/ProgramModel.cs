using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.Models.Simulation
{
    public class ProgramModel : NamedElement
    {
        public ProgramModel()
        {
            this.Type = ProgramType.Invalid;
            this.Tags = String.Empty;
            this.CommandLine = String.Empty;
        }

        [XmlAttribute( "type" )]
        public ProgramType Type { get; set; }

        [XmlAttribute( "tags" )]
        public string Tags { get; set; }

        [XmlText]
        public string CommandLine { get; set; }
    }
}