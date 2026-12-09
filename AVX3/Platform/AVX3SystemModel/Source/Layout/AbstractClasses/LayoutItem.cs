using System.Xml.Serialization;

using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
{
    public abstract class LayoutItem : ModelItem
    {
        public LayoutItem()
        {
            this.ReferenceKey = "";
        }

        [XmlElement( "ReferenceKey" )]
        public string ReferenceKey { get; set; }
    }
}
