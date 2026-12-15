using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support.VesselProjects
{
    public class VesselProjectProposalLogEntry : RepositoryLogEntry
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselProjectProposalLogEntry()

        {
        }

        public VesselProjectProposalLogEntry( VesselProjectProposalEvent proposalEvent )
        {
            this.Event = proposalEvent;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Event" )]
        public VesselProjectProposalEvent Event { get; set; }
    }
}