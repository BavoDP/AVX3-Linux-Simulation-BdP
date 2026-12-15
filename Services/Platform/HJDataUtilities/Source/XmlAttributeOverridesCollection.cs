using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Serialization;

namespace HamJet.Data.Utilities
{
    public class XmlAttributeOverridesCollection
    {
        public Dictionary<Type, XmlAttributes> Items { get; } = new Dictionary<Type, XmlAttributes>();

        public XmlAttributeOverrides GetOverrides()
        {
            XmlAttributeOverrides overrides = new XmlAttributeOverrides();
            foreach ( var item in this.Items )
            {
                overrides.Add( item.Key, item.Value );
            }
            return overrides;
        }

        // Add any attributes for types that don't already exist in our Dictionary
        public void Add(XmlAttributeOverridesCollection other)
        {
            foreach( var item in other.Items )
            {
                if (!this.Items.Keys.Contains(item.Key))
                {
                    this.Items[item.Key] = item.Value;
                }
            }
        }

    }
}
