using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class LayoutApproval
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LayoutApproval()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Approver" )]
        public string Approver { get; set; }

        [XmlElement( "Date" )]
        public DateTime Date { get; set; }

        [XmlArray( "Conditions" )]
        [XmlArrayItem( "Condition" )]
        public Collection<RestrictedLayoutConditionType> Conditions { get; set; }

        [XmlElement( "Justification" )]
        public string Justification { get; set; }
    }
}
