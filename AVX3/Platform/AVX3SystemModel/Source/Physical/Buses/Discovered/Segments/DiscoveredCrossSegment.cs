using System;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.Linq;

using HamJet.Diagnostics.App;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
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
            this.HTUs = new CollectionOfDiscoveredUnit();
            this.HRIUs = new CollectionOfDiscoveredUnit();
            this.DLUs = new CollectionOfDiscoveredUnit();
            this.MBUs = new CollectionOfDiscoveredUnit();
            this.MJUs = new CollectionOfDiscoveredUnit();
            this.SMJUs = new CollectionOfDiscoveredUnit();
            this.XIUs = new CollectionOfDiscoveredUnit();
            this.ACUs = new CollectionOfDiscoveredUnit();
            this.SDUs = new CollectionOfDiscoveredUnit();
            this.SJUs = new CollectionOfDiscoveredUnit();
            this.XCIUs = new CollectionOfDiscoveredUnit();
            this.ESIUs = new CollectionOfDiscoveredUnit();
            this.VDRIUs = new CollectionOfDiscoveredUnit();
            this.FFCUs = new CollectionOfDiscoveredUnit();
            this.BTCUs = new CollectionOfDiscoveredUnit();
            // When you add a new Unit Type here - remember to add it to 'AllUnits' as well!
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "HWUCollection" )]
        public CollectionOfDiscoveredUnit HWUs { get; set; }

        [XmlElement( "HTUCollection" )]
        public CollectionOfDiscoveredUnit HTUs { get; set; }

        [XmlElement( "HJUCollection" )]
        public CollectionOfDiscoveredUnit HJUs { get; set; }

        [XmlElement( "HRIUCollection" )]
        public CollectionOfDiscoveredUnit HRIUs { get; set; }

        [XmlElement( "DLUCollection" )]
        public CollectionOfDiscoveredUnit DLUs { get; set; }

        [XmlElement("MBUCollection")]
        public CollectionOfDiscoveredUnit MBUs { get; set; }

        [XmlElement( "MJUCollection" )]
        public CollectionOfDiscoveredUnit MJUs { get; set; }

        [XmlElement( "SMJUCollection" )]
        public CollectionOfDiscoveredUnit SMJUs { get; set; }

        [XmlElement( "XIUCollection" )]
        public CollectionOfDiscoveredUnit XIUs { get; set; }

        [XmlElement( "ACUCollection" )]
        public CollectionOfDiscoveredUnit ACUs { get; set; }

        [XmlElement( "SDUCollection" )]
        public CollectionOfDiscoveredUnit SDUs { get; set; }

        [XmlElement( "ESIUCollection" )]
        public CollectionOfDiscoveredUnit ESIUs { get; set; }

        [XmlElement( "SJUCollection" )]
        public CollectionOfDiscoveredUnit SJUs { get; set; }

        [XmlElement( "XCIUCollection" )]
        public CollectionOfDiscoveredUnit XCIUs { get; set; }

        [XmlElement( "VDRIUCollection" )]
        public CollectionOfDiscoveredUnit VDRIUs { get; set; }

        [XmlElement( "FFCUCollection" )]
        public CollectionOfDiscoveredUnit FFCUs { get; set; }

        [XmlElement( "BTCUCollection" )]
        public CollectionOfDiscoveredUnit BTCUs { get; set; }

        [XmlIgnore()]
        public DiscoveredBus ParentBus { get; set; }

        [XmlIgnore()]
        public IEnumerable<DiscoveredUnit> AllUnits
        {
            get
            {
                var result = ( DLUs.Items.Concat( HJUs.Items )
                                         .Concat( HTUs.Items )
                                         .Concat( HWUs.Items )
                                         .Concat( HRIUs.Items )
                                         .Concat( MBUs.Items )
                                         .Concat( MJUs.Items )
                                         .Concat( SMJUs.Items )
                                         .Concat( SDUs.Items )
                                         .Concat( SJUs.Items )
                                         .Concat( ACUs.Items )
                                         .Concat( VDRIUs.Items )
                                         .Concat( XCIUs.Items )
                                         .Concat( ESIUs.Items )
                                         .Concat( XIUs.Items )
                                         .Concat( FFCUs.Items )
                                         .Concat( BTCUs.Items )
                             );
                return result;
            }
        }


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
                else if ( discoveredUnit is DiscoveredCIU<HTUConsoleNode> )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.HTUs, UnitType.HTU );
                }
                else if ( discoveredUnit is DiscoveredHRIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.HRIUs, UnitType.HRIU );
                }
                else if ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.DLUs, UnitType.DLU );
                }
                else if (discoveredUnit is DiscoveredMBU)
                {
                    this.ParentBus.AddUnit(discoveredUnit, this.MBUs, UnitType.MBU);
                }
                else if ( discoveredUnit is DiscoveredMJU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.MJUs, UnitType.MJU );
                }
                else if ( discoveredUnit is DiscoveredSMJU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.SMJUs, UnitType.SMJU );
                }
                else if ( discoveredUnit is DiscoveredXIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.XIUs, UnitType.XIU );
                }
                else if ( discoveredUnit is DiscoveredACU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.ACUs, UnitType.ACU );
                }
                else if ( discoveredUnit is DiscoveredSDU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.SDUs, UnitType.SDU );
                }
                else if ( discoveredUnit is DiscoveredESIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.ESIUs, UnitType.ESIU );
                }
                else if ( discoveredUnit is DiscoveredSJU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.SJUs, UnitType.SJU );
                }
                else if ( discoveredUnit is DiscoveredXCIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.XCIUs, UnitType.XCIU );
                }
                else if ( discoveredUnit is DiscoveredVDRIU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.VDRIUs, UnitType.VDRIU );
                }
                else if ( discoveredUnit is DiscoveredFFCU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.FFCUs, UnitType.FFCU );
                }
                else if ( discoveredUnit is DiscoveredBTCU )
                {
                    this.ParentBus.AddUnit( discoveredUnit, this.BTCUs, UnitType.BTCU );
                }
                else
                {
                    Record.Error( $"Unable to add invalid discovered cross-segment unit {discoveredUnit.UnitType}", "ModelConstruction" );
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
                else if ( discoveredUnit is DiscoveredCIU<HTUConsoleNode> )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.HTUs, UnitType.HTU );
                }
                else if ( discoveredUnit is DiscoveredCIU<HJUConsoleNode> )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.HJUs, UnitType.HJU );
                }
                else if ( discoveredUnit is DiscoveredHRIU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.HRIUs, UnitType.HRIU );
                }
                else if (discoveredUnit is DiscoveredCIU<DLUConsoleNode>)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.DLUs, UnitType.DLU);
                }
                else if (discoveredUnit is DiscoveredMBU)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.MBUs, UnitType.MBU);
                }
                else if ( discoveredUnit is DiscoveredMJU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.MJUs, UnitType.MJU );
                }
                else if ( discoveredUnit is DiscoveredSMJU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.SMJUs, UnitType.SMJU );
                }
                else if (discoveredUnit is DiscoveredXIU)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.XIUs, UnitType.XIU);
                }
                else if ( discoveredUnit is DiscoveredACU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.ACUs, UnitType.ACU );
                }
                else if (discoveredUnit is DiscoveredSDU)
                {
                    this.ParentBus.RemoveUnit(discoveredUnit, this.SDUs, UnitType.SDU);
                }
                else if ( discoveredUnit is DiscoveredESIU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.ESIUs, UnitType.ESIU );
                }
                else if ( discoveredUnit is DiscoveredSJU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.SJUs, UnitType.SJU );
                }
                else if ( discoveredUnit is DiscoveredXCIU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.XCIUs, UnitType.XCIU );
                }
                else if ( discoveredUnit is DiscoveredVDRIU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.VDRIUs, UnitType.VDRIU );
                }
                else if ( discoveredUnit is DiscoveredFFCU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.FFCUs, UnitType.FFCU );
                }
                else if ( discoveredUnit is DiscoveredBTCU )
                {
                    this.ParentBus.RemoveUnit( discoveredUnit, this.BTCUs, UnitType.BTCU );
                }
                else
                {
                    Record.Error( $"Unable to remove invalid discovered cross-segment unit {discoveredUnit.UnitType}", "ModelConstruction" );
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
            else if ( discoveredUnit is DiscoveredCIU<HTUConsoleNode> )
            {
                return this.HTUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredHRIU )
            {
                return this.HRIUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredCIU<DLUConsoleNode> )
            {
                return this.DLUs.Exists(discoveredUnit.UnitGUID);
            }
            else if (discoveredUnit is DiscoveredMBU)
            {
                return this.MBUs.Exists(discoveredUnit.UnitGUID);
            }
            else if ( discoveredUnit is DiscoveredMJU )
            {
                return this.MJUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredSMJU )
            {
                return this.SMJUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredXIU )
            {
                return this.XIUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredACU )
            {
                return this.ACUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredSDU )
            {
                return this.SDUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredESIU )
            {
                return this.ESIUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredSJU )
            {
                return this.SJUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredXCIU )
            {
                return this.XCIUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredVDRIU )
            {
                return this.VDRIUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredFFCU )
            {
                return this.FFCUs.Exists( discoveredUnit.UnitGUID );
            }
            else if ( discoveredUnit is DiscoveredBTCU )
            {
                return this.BTCUs.Exists( discoveredUnit.UnitGUID );
            }
            else
            {
                return false;
            }
        }
    }
}
