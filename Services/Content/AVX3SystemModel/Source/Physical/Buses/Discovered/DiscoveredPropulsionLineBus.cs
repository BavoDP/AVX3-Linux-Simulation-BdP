using System;
using System.Xml.Serialization;

using HamJet.Diagnostics.App;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredPropulsionLineBus" )]
    public class DiscoveredPropulsionLineBus : DiscoveredBus
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredPropulsionLineBus()
            : base( BusType.PropulsioneLinBus )
        {
            this.Initialise();
        }

        public DiscoveredPropulsionLineBus( byte identifier )
            : base( BusType.PropulsioneLinBus, identifier )
        {
            this.Initialise();
        }

        private void Initialise()
        {
            this.JCUs = new CollectionOfDiscoveredUnit();
            this.ESIUs = new CollectionOfDiscoveredUnit();
            this.PCXUs = new CollectionOfDiscoveredUnit();
            this.DPIUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "JCUCollection" )]
        public CollectionOfDiscoveredUnit JCUs { get; set; }

        [XmlElement( "ESIUCollection" )]
        public CollectionOfDiscoveredUnit ESIUs { get; set; }

        [XmlElement( "PCXUCollection" )]
        public CollectionOfDiscoveredUnit PCXUs { get; set; }

        [XmlElement( "DPIUCollection" )]
        public CollectionOfDiscoveredUnit DPIUs { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredJCU )
            {
                base.AddUnit( discoveredUnit, this.JCUs, UnitType.JCU );
            }
            else if ( discoveredUnit is DiscoveredESIU )
            {
                base.AddUnit( discoveredUnit, this.ESIUs, UnitType.ESIU );
            }
            else if ( discoveredUnit is DiscoveredPCXU )
            {
                base.AddUnit( discoveredUnit, this.PCXUs, UnitType.PCXU );
            }
            else if ( discoveredUnit is DiscoveredDPIU )
            {
                base.AddUnit( discoveredUnit, this.DPIUs, UnitType.DPIU );
            }
            else
            {
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredJCU )
            {
                base.RemoveUnit( discoveredUnit, this.JCUs, UnitType.JCU );
            }
            else if ( discoveredUnit is DiscoveredESIU )
            {
                base.RemoveUnit( discoveredUnit, this.ESIUs, UnitType.ESIU );
            }
            else if ( discoveredUnit is DiscoveredPCXU )
            {
                base.RemoveUnit( discoveredUnit, this.PCXUs, UnitType.PCXU );
            }
            else if ( discoveredUnit is DiscoveredDPIU )
            {
                base.RemoveUnit( discoveredUnit, this.DPIUs, UnitType.DPIU );
            }
            else
            {
            }
        }
    }
}
