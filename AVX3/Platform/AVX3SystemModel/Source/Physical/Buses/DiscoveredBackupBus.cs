using System;
using System.Xml.Serialization;

using HamJet.Services.App.Diagnostics;
using HamJet.Types.AVX3Types;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.SystemModels.AVX3
{
    [XmlType( "DiscoveredBackupBus" )]
    public class DiscoveredBackupBus : DiscoveredBus
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredBackupBus()
            : base( BusType.BackupBus )
        {
            this.Initialise();
        }

        public DiscoveredBackupBus( byte identifier )
            : base( BusType.BackupBus, identifier )
        {
            this.Initialise();
        }

        private void Initialise()
        {
            this.BIUs = new CollectionOfDiscoveredUnit();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BIUCollection" )]
        public CollectionOfDiscoveredUnit BIUs { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredBIU )
            {
                base.AddUnit( discoveredUnit, this.BIUs, UnitType.BIU );
            }
        }

        public override void RemoveUnit( DiscoveredUnit discoveredUnit )
        {
            if ( discoveredUnit is DiscoveredBIU )
            {
                base.RemoveUnit( discoveredUnit, this.BIUs, UnitType.BIU );
            }
        }
    }
}
