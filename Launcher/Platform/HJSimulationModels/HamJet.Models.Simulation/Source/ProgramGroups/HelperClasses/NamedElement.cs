using System;
using System.Xml.Serialization;

namespace HamJet.Models.Simulation
{
    public class NamedElement
    {
        public NamedElement()
        {
            this.Name = String.Empty;
        }

        [XmlAttribute("name")]
        public string Name { get; set; }
    }
}