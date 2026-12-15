using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredCrossSegment" )]
    public class DiscoveredCrossSegment : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredCrossSegment()
        {
            this.Initialise();
        }

        public DiscoveredCrossSegment( DiscoveredBus parentBus )
        {
            this.ParentBus = parentBus;

            this.Initialise();
        }

        private void Initialise()
        {
            this.HWUs = new CollectionOfDiscoveredUnit();
            this.HJUs = new CollectionOfDiscoveredUnit();
            this.DLUs = new CollectionOfDiscoveredUnit();
            this.XIUs = new CollectionOfDiscoveredUnit();
            this.SDUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "HWUCollection" )]
        public CollectionOfDiscoveredUnit HWUs { get; set; }

        [XmlElement( "HJUCollection" )]
        public CollectionOfDiscoveredUnit HJUs { get; set; }

        [XmlElement( "DLUCollection" )]
        public CollectionOfDiscoveredUnit DLUs { get; set; }

        [XmlElement( "XIUCollection" )]
        public CollectionOfDiscoveredUnit XIUs { get; set; }

        [XmlElement( "SDUCollection" )]
        public CollectionOfDiscoveredUnit SDUs { get; set; }

        [XmlIgnore()]
        public DiscoveredBus ParentBus { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( this.ParentBus != null )
            {
                if ( discoveredUnit is DiscoveredCIU<HWUConsoleNode> )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.HWUs, UnitType.HWU );
                }
                else if ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.HJUs, UnitType.HJU );
                }
                else if ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.DLUs, UnitType.DLU );
                }
                else if ( discoveredUnit is DiscoveredXIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.XIUs, UnitType.XIU );
                }
                else if ( discoveredUnit is DiscoveredSDU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.SDUs, UnitType.SDU );
                }
            }
            else
            {
                Record.Error( "Parent bus is NULL: Unable to add discovered unit to cross-segment", "ModelConstruction" );
            }
        }

        public void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( this.ParentBus != null )
            {
                if ( discoveredUnit is DiscoveredCIU<HWUConsoleNode> )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.HWUs, UnitType.HWU );
                }
                else if ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.HJUs, UnitType.HJU );
                }
                else if (discoveredUnit is DiscoveredCIU<DLUConsoleNode>)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.DLUs, UnitType.XIU);
                }
                else if (discoveredUnit is DiscoveredXIU)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.XIUs, UnitType.XIU);
                }
                else if (discoveredUnit is DiscoveredSDU)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.SDUs, UnitType.SDU);
                }
            }
            else
            {
                Record.Error( "Parent bus is NULL: Unable to remove discovered unit from cross-sgement", "ModelConstruction" );
            }
        }

        public bool HasUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredCIU<HWUConsoleNode> )
            {
                return this.HWUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> )
            {
                return this.HJUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> )
            {
                return this.DLUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredXIU )
            {
                return this.XIUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredSDU )
            {
                return this.SDUs.Exists(discoveredUnit.UnitGUID);
            }
            else
            {
                return false;
            }
        }
    }
}
