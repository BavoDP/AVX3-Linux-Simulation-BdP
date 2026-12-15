using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredExtensionBus" )]
    public class DiscoveredExtensionBus : DiscoveredBus
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredExtensionBus()
            : base( BusType.ExtensionBus )
        {
            this.Initialise();
        }

        public DiscoveredExtensionBus( byte identifier )
            : base( BusType.ExtensionBus, identifier )
        {
            this.Initialise();
        }

        private void Initialise()
        {
            this.NTUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "NTUCollection" )]
        public CollectionOfDiscoveredUnit NTUs { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredNTU )
            {
                base.AddUnit( discoveredUnit, this.NTUs, UnitType.NTU );
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredNTU )
            {
                base.RemoveUnit( discoveredUnit, this.NTUs, UnitType.NTU );
            }
        }
    }
}
