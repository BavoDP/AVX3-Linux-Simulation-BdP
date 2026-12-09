using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.Models.Simulation
{
    [XmlType("group")]
    public class ProgramGroupModel : NamedElement
    {
        public ProgramGroupModel()
        {
            this.Tags = String.Empty;
            this.Environment = String.Empty;
            this.ChildGroups = new List<ProgramGroupModel>();
            this.ChildPrograms = new List<ProgramModel>();
        }

        [XmlAttribute( "tags" )]
        public string Tags { get; set; }

        [XmlElement( "env" )]
        public string Environment { get; set; }

        [XmlElement("group")]
        public List<ProgramGroupModel> ChildGroups { get; set; }

        [XmlElement("program")]
        public List<ProgramModel> ChildPrograms { get; set; }
    }
}