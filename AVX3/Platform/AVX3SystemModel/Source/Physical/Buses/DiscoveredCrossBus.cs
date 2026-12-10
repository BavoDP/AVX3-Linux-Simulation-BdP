using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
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
            this.CrossSegment = new DiscoveredCrossSegment( this );
            this.DiscoveredUnitAddedHandler += HandleDiscoveredUnitAdded;
        }

        public DiscoveredCrossBus( byte identifier )
            : base( BusType.CrossBus, identifier )
        {
            this.CrossSegment = new DiscoveredCrossSegment( this );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CrossSegment" )]
        public DiscoveredCrossSegment CrossSegment { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            // Assign this cross bus as the segement parent if it is not already set
            if ( this.CrossSegment.ParentBus != this )
            {
                this.CrossSegment.ParentBus = this;
            }

            this.CrossSegment.AddUnit( discoveredUnit );
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            // Assign this cross bus as the segement parent if it is not already set
            if ( this.CrossSegment.ParentBus != this )
            {
                this.CrossSegment.ParentBus = this;
            }

            this.CrossSegment.RemoveUnit( discoveredUnit );
        }

        public void HandleDiscoveredUnitAdded(object sender, DiscoveredUnitEventArgs args)
        {

        }
    }
}
