using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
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
        }

        public DiscoveredPropulsionLineBus( byte identifier )
            : base( BusType.PropulsioneLinBus, identifier )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "JCU" )]
        public DiscoveredJCU JCU { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredJCU )
            {
                if ( this.JCU == null )
                {
                    this.JCU = discoveredUnit as DiscoveredJCU;
                    this.JCU.UnitType = UnitType.JCU;

                    Record.Detail( "Added JCU to discovered propulsionline bus", "ModelConstruction" );
                }
                else
                {
                    Record.Error( String.Format( "Unable to add JCU to discovered propulsionline bus - a JCU has already been added: {0}",
                                                 this.JCU.UnitGUID ), "ModelConstruction" );
                }
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredJCU )
            {
                if ( this.JCU == null )
                {
                    Record.Error( "Unable to remove JCU from discovered propulsionline-bus - the bus has no JCU", "ModelConstruction" );
                }
                else if ( this.JCU.UnitGUID != discoveredUnit.UnitGUID )
                {
                    Record.Error( String.Format( "Unable to remove JCU from discovered propulsionline-bus - the JCU to remove [{0}] is not the JCU on this bus [{1}]",
                                                 discoveredUnit.UnitGUID, this.JCU.UnitGUID ), "ModelConstruction" );
                }
                else
                {
                    this.JCU = null;

                    Record.Detail( "Removed JCU from discovered propulsionline-bus", "ModelConstruction" );
                }
            }
        }
    }
}
