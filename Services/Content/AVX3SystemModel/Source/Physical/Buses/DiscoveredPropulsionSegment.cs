using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredPropulsionSegment" )]
    public class DiscoveredPropulsionSegment : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredPropulsionSegment()
        {
            this.Initialise();
        }

        public DiscoveredPropulsionSegment( DiscoveredBus parentBus )
        {
            this.ParentBus = parentBus;

            this.Initialise();
        }

        private void Initialise()
        {
            this.PCUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PCUCollection" )]
        public CollectionOfDiscoveredUnit PCUs { get; set; }

        [XmlIgnore()]
        public DiscoveredBus ParentBus { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( this.ParentBus != null )
            {
                if ( discoveredUnit is DiscoveredPCU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.PCUs, UnitType.PCU );
                }
            }
            else
            {
                Record.Error( "Parent bus is NULL: Unable to add discovered unit to propulsion-segment", "ModelConstruction" );
            }
        }

        public void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( this.ParentBus != null )
            {
                if ( discoveredUnit is DiscoveredPCU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.PCUs, UnitType.PCU );
                }
            }
            else
            {
                Record.Error( "Parent bus is NULL: Unable to add discovered unit to propulsion-segment", "ModelConstruction" );
            }
        }

        public bool HasUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredPCU )
            {
                return this.PCUs.Exists(discoveredUnit.UnitGUID);
            }
            else
            {
                return false;
            }
        }
    }
}
