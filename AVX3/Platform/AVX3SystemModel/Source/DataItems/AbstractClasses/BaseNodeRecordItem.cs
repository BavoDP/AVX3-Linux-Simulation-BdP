using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // A base class for items in a Node Record
    // Corresponds to the RecordItem in the NodeRecordGen NodeRecordModel
    public class BaseNodeRecordItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        protected BaseNodeRecordItem()
        {
            // A parameterless constructor is required to make inheriting classes Serializable
            this.Name = "";
        }

        public BaseNodeRecordItem(string name)
        {
            this.Name = name;
            // PENDING: Other possible properties are count and option.
            // For now these have been left out
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "Name" )]
        public string Name { get; set; }
    }
}
