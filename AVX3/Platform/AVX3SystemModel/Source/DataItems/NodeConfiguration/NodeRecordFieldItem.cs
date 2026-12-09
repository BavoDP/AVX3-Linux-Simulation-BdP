using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Corresponds to the Field in the NodeRecordGen NodeRecordModel
    public class NodeRecordFieldItem : BaseNodeRecordItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        private NodeRecordFieldItem()
            : base()
        {
            // A parameterless constructor is required to make inheriting classes Serializable
            this.InitialiseProperties("", "");
        }

        public NodeRecordFieldItem(string name, string type, string value)
            : base( name )
        {
            this.InitialiseProperties(type, value);
        }

        private void InitialiseProperties(string type, string value)
        {
            this.Type = type;
            this.Value = value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute("Type")]
        public string Type { get; set; }

        [XmlAttribute("Value")]
        public string Value { get; set; }
    }
}
