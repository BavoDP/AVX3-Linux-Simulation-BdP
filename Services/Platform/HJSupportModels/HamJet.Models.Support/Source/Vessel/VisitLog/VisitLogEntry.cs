using System;
using System.Linq;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support.Vessels

{
    [XmlType( "VisitLogEntry" )]
    public class VisitLogEntry : VesselLogEntry
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public VisitLogEntry()
        {
            this.OperationDateAndTime = DataHelpers.RoundToSeconds( DateTime.UtcNow );
        }

        public VisitLogEntry( VisitOperation operation, VisitOperationResult result, Collection<VisitLogDetail> details = null )
        {
            this.OperationDateAndTime = DataHelpers.RoundToSeconds( DateTime.UtcNow );
            this.Operation = operation;
            this.Result = result;
            if (details != null)
            {
                this.Details = details;
            }
            else
            {
                this.Details = new Collection<VisitLogDetail>();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "OperationDateAndTime" )]
        public DateTime OperationDateAndTime { get; set; }

        [XmlIgnore()]
        public DateTime AdjustedOperationDateAndTime { get; set; }

        [XmlElement( "Operation" )]
        public VisitOperation Operation { get; set; }

        [XmlElement( "Result" )]
        public VisitOperationResult Result { get; set; }

        [XmlArray( "Details" )]
        [XmlArrayItem( "Detail" )]
        public Collection<VisitLogDetail> Details { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddDetail( string name, string detail )
        {
            this.Details.Add( new VisitLogDetail( name, detail ) );
        }
    }
}
