using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Corresponds to the Data in the NodeRecordGen NodeRecordModel
    public class NodeRecordDataItem : BaseNodeRecordItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        private NodeRecordDataItem()
            : base()
        {
            // A parameterless constructor is required to make inheriting classes Serializable
            this.InitialiseProperties();
        }

        public NodeRecordDataItem(string name)
            : base(name)
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.Fields = new Collection<NodeRecordFieldItem>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Field" )]
        public Collection<NodeRecordFieldItem> Fields { get; set; }
        
    }
}
