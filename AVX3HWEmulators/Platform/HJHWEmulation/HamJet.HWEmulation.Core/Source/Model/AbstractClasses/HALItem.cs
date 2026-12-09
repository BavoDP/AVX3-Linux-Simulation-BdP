using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public abstract class HALItem : ObservableModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HALItem()
        {
            this.Description = String.Empty;
            this.Scope = HALScope.Public;
            this.Name = String.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "description" )]
        public string Description { get; set; }

        [XmlAttribute( "scope" )]
        public HALScope Scope { get; set; }

        [XmlAttribute( "name" )]
        public string Name { get; set; }
    }
}
