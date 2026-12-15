using System;
using System.Linq;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support.Vessels

{
    [XmlType( "VisitLogDetail" )]
    public class VisitLogDetail
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public VisitLogDetail()
        {
        }

        public VisitLogDetail(string name, string value)
        {
            this.Name = name;
            this.Value = value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Name" )]
        public string Name { get; set; }

        [XmlElement( "Value" )]
        public string Value { get; set; }
    }

}
