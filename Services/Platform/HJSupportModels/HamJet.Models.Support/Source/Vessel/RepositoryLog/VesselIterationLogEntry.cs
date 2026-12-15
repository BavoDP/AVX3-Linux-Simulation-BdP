using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support.Vessels
{
    public class VesselIterationLogEntry : RepositoryLogEntry
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselIterationLogEntry()

        {
        }

        public VesselIterationLogEntry( VesselIterationEvent iterationEvent )
        {
            this.Event = iterationEvent;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Event" )]
        public VesselIterationEvent Event { get; set; }
    }
}
