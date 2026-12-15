using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class Classification : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public Classification()
        {
            this.ClassApproval = new EnumDataValue<ClassApproval>( VesselProjects.ClassApproval.NotApplicable );
            this.ClassNotation = new TextDataValue( "-" );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ClassApproval" )]
        public EnumDataValue<ClassApproval> ClassApproval { get; set; }

        [XmlElement( "ClassNotation" )]
        public TextDataValue ClassNotation { get; set; }
    }
}
