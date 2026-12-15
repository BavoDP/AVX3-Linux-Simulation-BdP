using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BackupBus : Bus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BackupBus()
        {
            this.BIUs = new Collection<BIU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "BIUs" )]
        [XmlArrayItem( "BIU" )]
        public Collection<BIU> BIUs { get; set; }

        [XmlElement( "PCU" )]
        public UnitReference PCU { get; set; }
    }
}
