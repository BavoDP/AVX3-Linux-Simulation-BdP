using System;

using HamJet.Diagnostics.App;
using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CollectionOfDiscoveredUnit : LookupCollection<string, DiscoveredUnit>
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler DiscoveredUnitAddedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CollectionOfDiscoveredUnit()
            : base()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool AddUnit( DiscoveredUnit discoveredUnit )
        {
            bool addOk = false;

            if ( discoveredUnit != null )
            {
                string key = String.Format( "{0}", discoveredUnit.UnitGUID );

                if ( this.TryAdd( key, discoveredUnit ) )
                {
                    addOk = true;
                    this.SignalUnitAdded( discoveredUnit );
                }
            }

            return addOk;
        }

        public DiscoveredUnit Get( uint unitGUID )
        {
            return base.Get( GetKeyFromGuid(unitGUID) );
        }

        public bool Exists( uint unitGUID )
        {
            return base.ContainsKey( GetKeyFromGuid(unitGUID) );
        }

        public DiscoveredUnit Unit( GUID28 unitGUID )
        {
            DiscoveredUnit discoveredUnit = null;

            base.TryGetValue( String.Format( "{0}", unitGUID ), out discoveredUnit );

            return discoveredUnit;
        }

        public void Dump()
        {
            foreach ( DiscoveredUnit discoveredUnit in base.Items )
            {
                Record.Detail( String.Format( "{0} {1}", discoveredUnit.UnitType, discoveredUnit.UnitGUID ), "ModelConstruction" );
            }
        }

        public static string GetKeyFromGuid( uint unitGUID )
        {
            string key = String.Format( "{0}", unitGUID );

            return key;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override string GetKey( DiscoveredUnit discoveredUnit )
        {
            string key = String.Empty;

            if ( discoveredUnit != null )
            {
                key = String.Format( "{0}", discoveredUnit.UnitGUID );
            }

            return key;
        }

        private void SignalUnitAdded( DiscoveredUnit discoveredUnit )
        {
            if ( this.DiscoveredUnitAddedHandler != null )
            {
                this.DiscoveredUnitAddedHandler( discoveredUnit, EventArgs.Empty );
            }
        }
    }
}
