using System.IO;
using System.Text;
using System.Xml.Serialization;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    // Corresponds to the NodeRecord in the NodeRecordGen NodeRecordModel
    public class NodeRecordItem : BaseNodeRecordItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NodeRecordItem() 
            : base()
        {
            // A parameterless constructor is required to make inheriting classes Serializable
            this.InitialiseProperties();
        }

        public NodeRecordItem(string name)
            : base(name)
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.Sections = new List<NodeRecordSectionItem>();
            this.Version = 0;
            this.IsRetrieved = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("Section")]
        public List<NodeRecordSectionItem> Sections { get; set; }

        [XmlAttribute( "Version" )]
        public byte Version { get; set; }

        [XmlAttribute( "IsRetrieved" )]
        public bool IsRetrieved { get; set; }

        public override string ToString()
        {
            StringBuilder result = new StringBuilder();

            var serializer = new XmlSerializer( typeof( NodeRecordItem ) );
            var writer = new StringWriter( result );

            serializer.Serialize( writer, this );

            return result.ToString();
        }
    }
}
