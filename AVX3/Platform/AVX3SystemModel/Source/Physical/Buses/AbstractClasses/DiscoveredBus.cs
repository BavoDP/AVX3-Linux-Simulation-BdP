using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredBus" )]
    public abstract class DiscoveredBus : ModelItem
    {
        public event EventHandler<DiscoveredUnitEventArgs> DiscoveredUnitAddedHandler;
        public event EventHandler<DiscoveredUnitEventArgs> DiscoveredUnitRemovedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredBus()
        {
            this.BusType = BusType.Unknown;
            this.Identifier = 0xFF;
        }

        public DiscoveredBus( BusType busType ) : this (busType, _nextIdentifier)
        {
        }

        public DiscoveredBus( BusType busType, byte identifier )
        {
            this.BusType = busType;
            this.Identifier = identifier;
            _nextIdentifier = (byte) (identifier+1);
            if (_nextIdentifier==byte.MaxValue)
            {
                Record.Error("NEXT BUS IDENTIFIER IS byte.MaxValue!", "ModelConstruction");
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusType" )]
        public BusType BusType { get; set; }

        [XmlElement( "Identifier" )]
        public byte Identifier { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public abstract void AddUnit( DiscoveredUnit discoveredUnit );

        public abstract void RemoveUnit( DiscoveredUnit discoveredUnit );

        public void AddUnit( DiscoveredUnit discoveredUnit,
                             CollectionOfDiscoveredUnit discoveredUnits,
                             UnitType unitType )
        {
            if ( discoveredUnits.AddUnit( discoveredUnit ) )
            {
                Record.Detail( String.Format( "Added {0} to discovered bus", unitType ), "ModelConstruction" );

                discoveredUnit.UnitType = unitType;

                this.SignalUnitAdded( discoveredUnit );
            }
            else
            {
                Record.Error( String.Format( "Unable to add {0} to discovered bus", unitType ), "ModelConstruction" );
            }
        }

        public void RemoveUnit( DiscoveredUnit discoveredUnit,
                                CollectionOfDiscoveredUnit discoveredUnits,
                                UnitType unitType )
        {
            if ( discoveredUnits.TryRemove( String.Format( "{0}", discoveredUnit.UnitGUID ), out discoveredUnit ) )
            {
                Record.Detail( String.Format( "Removed {0} from discovered bus", unitType ), "ModelConstruction" );

                this.SignalUnitRemoved( discoveredUnit );
            }
            else
            {
                Record.Error( String.Format( "Unable to remove {0} from discovered bus", unitType ), "ModelConstruction" );
            }
        }

        public void SignalUnitAdded( DiscoveredUnit discoveredUnit )
        {
            if ( DiscoveredUnitAddedHandler != null )
            {
                DiscoveredUnitAddedHandler( this, new DiscoveredUnitEventArgs( discoveredUnit ) );
            }
            else
            {
                Record.Detail( "DiscoveredUnitAddedHandler is NULL", "ModelConstruction" );
            }
        }

        public void SignalUnitRemoved( DiscoveredUnit discoveredUnit )
        {
            if ( DiscoveredUnitRemovedHandler != null )
            {
                DiscoveredUnitRemovedHandler( this, new DiscoveredUnitEventArgs( discoveredUnit ) );
            }
            else
            {
                Record.Detail( "DiscoveredUnitRemovedHandler is NULL", "ModelConstruction" );
            }
        }

        private static byte _nextIdentifier = 0;
    }
}
