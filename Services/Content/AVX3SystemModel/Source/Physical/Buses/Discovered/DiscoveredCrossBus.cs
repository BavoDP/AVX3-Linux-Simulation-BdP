using System;
using System.Xml.Serialization;

using HamJet.Diagnostics.App;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredCrossBus" )]
    public class DiscoveredCrossBus : DiscoveredBus
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredCrossBus()
            : base( BusType.CrossBus )
        {
            this.InitialiseProperties();
            this.DiscoveredUnitAddedHandler += HandleDiscoveredUnitAdded;
        }

        public DiscoveredCrossBus( byte identifier )
            : base( BusType.CrossBus, identifier )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.CrossSegment = new DiscoveredCrossSegment( this );
            this.CCUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CrossSegment" )]
        public DiscoveredCrossSegment CrossSegment { get; set; }

        [XmlElement( "CCUCollection" )]
        public CollectionOfDiscoveredUnit CCUs { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            // Assign this cross bus as the segment parent if it is not already set
            if ( discoveredUnit is DiscoveredCCU )
            {
                base.AddUnit( discoveredUnit, this.CCUs, UnitType.CCU );
            }
            else
            {
                if ( this.CrossSegment.ParentBus != this )
                {
                    this.CrossSegment.ParentBus = this;
                }
                this.CrossSegment.AddUnit( discoveredUnit );
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            // Assign this cross bus as the segment parent if it is not already set
            if ( discoveredUnit is DiscoveredCCU )
            {
                base.RemoveUnit( discoveredUnit, this.CCUs, UnitType.CCU );
            }
            else if ( this.CrossSegment.ParentBus != this )
            {
                this.CrossSegment.ParentBus = this;
                this.CrossSegment.RemoveUnit( discoveredUnit );
            }
        }

        public void HandleDiscoveredUnitAdded(object sender, DiscoveredUnitEventArgs args)
        {

        }
    }
}
