using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support
{
    public abstract class RepositoryLogEntry : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public RepositoryLogEntry()
        {
            this.EventDateAndTime = DataHelpers.RoundToMinutes( DateTime.UtcNow );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "EventDateAndTime" )]
        public DateTime EventDateAndTime;

        [XmlElement( "ComputerTimezone" )]
        public string ComputerTimezone { get; set; }
    }
}
