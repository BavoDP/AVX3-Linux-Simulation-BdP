using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support.Vessels
{
    [XmlType( "EngineersLogEntry" )]
    public class EngineersLogEntry : VesselLogEntry
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public EngineersLogEntry()
        {
            this.TimeStamp = DataHelpers.RoundToSeconds( DateTime.UtcNow );

            this.Text = string.Empty;
        }

        public EngineersLogEntry( string text, string engineer, bool isVisitReason = false )
        {
            this.TimeStamp = DataHelpers.RoundToSeconds( DateTime.UtcNow );

            this.Text = text;

            this.Engineer = engineer;
            
            this.IsVisitReason = isVisitReason;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "TimeStamp" )]
        public DateTime TimeStamp { get; set; }

        [XmlElement( "Text" )]
        public string Text { get; set; }

        [XmlElement( "Engineer" )]
        public string Engineer { get; set; }

        [XmlElement( "IsVisitReason" )]
        public bool IsVisitReason { get; set; }

        [XmlIgnore()]
        public DateTime AdjustedTimeStamp => DataHelpers.ConvertToTimezone( TimeZoneInfo.Local.Id, this.TimeStamp );

        [XmlIgnore()]
        public ObservableModelItem Parent { get; set; }
    }
}
