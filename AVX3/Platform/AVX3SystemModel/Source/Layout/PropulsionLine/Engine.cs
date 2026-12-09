using System;
using System.Xml.Serialization;

namespace CWFHamilton.AVX.DomainModel.Vessel.Layout
{
    public class Engine : ModelItem
    {
        public Engine()
        {
            this.Model = String.Empty;
        }

        [XmlElement( "Model" )]
        public string Model { get; set; }
    }
}
