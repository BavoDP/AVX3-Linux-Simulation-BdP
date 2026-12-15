using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.Support.Vessels
{
    [XmlType( "IterationLog" )]
    public class VesselIterationLog : ObservableModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselIterationLog()
        {
            this.Entries = new Collection<VesselIterationLogEntry>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlArray( "Entries" )]
        [XmlArrayItem( "Entry" )]
        public Collection<VesselIterationLogEntry> Entries { get; set; }
    }
}
