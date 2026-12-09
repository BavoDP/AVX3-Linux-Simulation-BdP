using System;
using System.Xml.Serialization;

using HamJet.Diagnostics.App;
using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredRingBus" )]
    public class DiscoveredRingBus : DiscoveredBus
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredRingBus()
            : base( BusType.RingBus )
        {
            this.CrossSegment = new DiscoveredCrossSegment( this );
            this.PropulsionSegment = new DiscoveredPropulsionSegment( this );

            this.VCUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CrossSegment" )]
        public DiscoveredCrossSegment CrossSegment { get; set; }

        [XmlElement( "PropulsionSegment" )]
        public DiscoveredPropulsionSegment PropulsionSegment { get; set; }

        [XmlElement( "VCUCollection" )]
        public CollectionOfDiscoveredUnit VCUs { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( ( discoveredUnit is DiscoveredACU ) ||
                 ( discoveredUnit is DiscoveredCIU<HWUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<HTUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredHRIU ) ||
                 ( discoveredUnit is DiscoveredMBU ) ||
                 ( discoveredUnit is DiscoveredMJU ) ||
                 ( discoveredUnit is DiscoveredSMJU ) ||
                 ( discoveredUnit is DiscoveredSJU ) ||
                 ( discoveredUnit is DiscoveredSDU ) ||
                 ( discoveredUnit is DiscoveredVDRIU ) ||
                 ( discoveredUnit is DiscoveredXCIU ) ||
                 ( discoveredUnit is DiscoveredXIU ) )
            {
                // Assign this ring bus as the cross-segment parent if it is not already set
                if ( this.CrossSegment.ParentBus != this )
                {
                    this.CrossSegment.ParentBus = this;
                }

                this.CrossSegment.AddUnit( discoveredUnit );
            }
            else if ( discoveredUnit is DiscoveredPCU )
            {
                // Assign this ring bus as the propulsion-segment parent if it is not already set
                if ( this.PropulsionSegment.ParentBus != this )
                {
                    this.PropulsionSegment.ParentBus = this;
                }

                this.PropulsionSegment.AddUnit( discoveredUnit );
            }
            else if ( discoveredUnit is DiscoveredVCU )
            {
                base.AddUnit( discoveredUnit, this.VCUs, UnitType.VCU );
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( ( discoveredUnit is DiscoveredACU ) ||
                 ( discoveredUnit is DiscoveredCIU<HWUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<HTUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> ) ||
                 ( discoveredUnit is DiscoveredHRIU ) ||
                 ( discoveredUnit is DiscoveredMBU ) ||
                 ( discoveredUnit is DiscoveredMJU ) ||
                 ( discoveredUnit is DiscoveredSMJU ) ||
                 ( discoveredUnit is DiscoveredSJU ) ||
                 ( discoveredUnit is DiscoveredSDU ) ||
                 ( discoveredUnit is DiscoveredVDRIU ) ||
                 ( discoveredUnit is DiscoveredXCIU ) ||
                 ( discoveredUnit is DiscoveredXIU ) )
            {
                // Assign this ring bus as the cross-segement parent if it is not already set
                if ( this.CrossSegment.ParentBus != this )
                {
                    this.CrossSegment.ParentBus = this;
                }

                this.CrossSegment.RemoveUnit( discoveredUnit );
            }
            else if ( discoveredUnit is DiscoveredPCU )
            {
                // Assign this ring bus as the propulsion-segement parent if it is not already set
                if ( this.PropulsionSegment.ParentBus != this )
                {
                    this.PropulsionSegment.ParentBus = this;
                }

                this.PropulsionSegment.RemoveUnit( discoveredUnit );
            }
            else if ( discoveredUnit is DiscoveredVCU )
            {
                base.RemoveUnit( discoveredUnit, this.VCUs, UnitType.VCU );
            }
        }
    }
}
