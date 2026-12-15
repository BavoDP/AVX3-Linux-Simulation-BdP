using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.Support.VesselProjects
{
    [XmlType( "ProposalLog" )]
    public class VesselProjectProposalLog : ObservableModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselProjectProposalLog()
        {
            this.Entries = new Collection<VesselProjectProposalLogEntry>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlArray( "Entries" )]
        [XmlArrayItem( "Entry" )]
        public Collection<VesselProjectProposalLogEntry> Entries { get; set; }
    }
}