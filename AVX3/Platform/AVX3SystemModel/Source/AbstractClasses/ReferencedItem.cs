using System;
using System.Xml.Serialization;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class ReferencedItem : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ReferencedItem()
        {
            this.ReferenceKey = String.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ReferenceKey" )]
        public string ReferenceKey { get; set; }

        [XmlIgnore()]
        public Byte ReferenceNumber
        {
            get
            {
                Byte referenceNumber = Byte.MaxValue;

                string[] unitReferenceElements = this.ReferenceKey.Split( '_' );

                if ( unitReferenceElements.Length > 1 )
                {
                    referenceNumber = System.Convert.ToByte( unitReferenceElements[1] );
                }

                return referenceNumber;
            }
        }
    }
}
