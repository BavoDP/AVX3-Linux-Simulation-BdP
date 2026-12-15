using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace CWFHamilton.AVX.DomainModel.Vessel.Layout
{
    public class CollectionOfJet : CollectionOfModelItem<Jet> { }

    public class Jet : LayoutItem
    {
        public Jet()
        {
            this.ReferenceKey = Reference.GetKey( this.GetType() );
            this.Position = bA2.Protocol.HJ.JetPosition.Centre;

            this.PCU = new PCU();

            this.Engine = new Engine();
        }

        [XmlElement( "Model" )]
        public JetModel Model { get; set; }

        [XmlElement( "Role" )]
        public bA2.Protocol.HJ.SystemRole Role { get; set; }

        [XmlElement( "Position" )]
        public bA2.Protocol.HJ.JetPosition Position { get; set; }

        [XmlElement( "Properties" )]
        public JetProperties Properties { get; set; }

        [XmlElement( "PCU" )]
        public PCU PCU { get; set; }

        [XmlElement( "Engine" )]
        public Engine Engine { get; set; }
    }
}
