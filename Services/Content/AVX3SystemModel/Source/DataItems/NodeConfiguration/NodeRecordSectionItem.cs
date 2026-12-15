using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Corresponds to the Section in the NodeRecordGen NodeRecordModel
    public class NodeRecordSectionItem : BaseNodeRecordItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        private NodeRecordSectionItem()
            : base()
        {
            // A parameterless constructor is required to make inheriting classes Serializable
            this.InitialiseProperties();
        }

        public NodeRecordSectionItem(string name)
            : base( name )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.Sections = new Collection<NodeRecordSectionItem>();
            this.Datas = new Collection<NodeRecordDataItem>();
            this.PreviousItem = null;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Section" )]
        public Collection<NodeRecordSectionItem> Sections { get; set; }
        [XmlElement( "Data" )]
        public Collection<NodeRecordDataItem> Datas { get; set; }

        [XmlIgnore()]
        public BaseNodeRecordItem PreviousItem { get; set; }
    }
}
