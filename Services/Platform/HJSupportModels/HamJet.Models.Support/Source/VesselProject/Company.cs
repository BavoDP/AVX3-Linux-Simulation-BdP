using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class Company : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public Company()
        {
            this.Name = new TextDataValue();
            this.Country = new EnumDataValue<Country>();
            this.ContactName = new TextDataValue();
            this.TelephoneNumber = new TextDataValue();
            this.Email = new TextDataValue();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Name" )]
        public TextDataValue Name { get; set; }

        [XmlElement( "Country" )]
        public EnumDataValue<Country> Country { get; set; }

        [XmlElement( "ContactName" )]
        public TextDataValue ContactName { get; set; }

        [XmlElement( "TelephoneNumber" )]
        public TextDataValue TelephoneNumber { get; set; }

        [XmlElement( "Email" )]
        public TextDataValue Email { get; set; }
    }
}
