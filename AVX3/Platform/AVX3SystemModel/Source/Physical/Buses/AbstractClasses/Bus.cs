using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "Bus" )]
    public abstract class Bus : ReferencedItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Bus()
        {
            this.Cables = new Collection<Cable>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "Cables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> Cables { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void RemoveCable()
        {
            if ( this.Cables.Count > 0 )
            {
                this.Cables.RemoveAt( 0 );
            }
        }
    }
}
