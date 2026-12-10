using System;
using System.Collections.ObjectModel;
using System.Linq;

using HamJet.Diagnostics.App;
using HamJet.Models.SystemModels.AVX3;

namespace HamJet.SystemAccess.AVX3
{
    public class VesselIdentifier
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public VesselIdentifier( Collection<DiscoveredUnit> discoveredVesselControlProviders, int index )
        {
            VesselIdentity vesselIdentity0 = null;
            VesselIdentity vesselIdentity1 = null;

            DiscoveredUnit vesselControlProvider = null;

            if ( discoveredVesselControlProviders.Count > index )
            {
                vesselControlProvider = discoveredVesselControlProviders.ElementAt( index );

                if ( vesselControlProvider is DiscoveredVCU discoveredVCU )
                {
                    vesselIdentity0 = discoveredVCU.ControlNode.VesselIdentity;
                    this.ProviderType = "VCU";
                }
                else if ( vesselControlProvider is DiscoveredCCU discoveredCCU )
                {
                    vesselIdentity0 = discoveredCCU.ControlNodeA.VesselIdentity;
                    vesselIdentity1 = discoveredCCU.ControlNodeB.VesselIdentity;
                    this.ProviderType = "CCU";
                }
                else
                {
                    Record.Error( "Unknown Vessel Identifier Provider Type", "VesselIdentity" );
                    this.ProviderType = "Unknown";
                }

                if ( ( vesselIdentity0 != null ) &&
                     ( vesselIdentity0.VesselGUIDData.IsRetrieved.HasValue ) &&
                     ( vesselIdentity0.VesselGUIDData.IsRetrieved == true ) )
                {
                    this.VesselID0 = LiveControlSystemService.ConvertToGUID( vesselIdentity0.VesselGUID );
                }
                else
                {
                    this.VesselID0 = null;
                }

                if ( ( vesselIdentity1 != null ) &&
                     ( vesselIdentity1.VesselGUIDData.IsRetrieved.HasValue ) &&
                     ( vesselIdentity1.VesselGUIDData.IsRetrieved == true ) )
                {
                    this.VesselID1 = LiveControlSystemService.ConvertToGUID( vesselIdentity1.VesselGUID );
                }
                else
                {
                    this.VesselID1 = null;
                }
            }

        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public bool VesselIDsMatch => ( VesselID0.GetValueOrDefault() == VesselID1.GetValueOrDefault() );

        public Guid? VesselID0 { get; set; } = null;
        public Guid? VesselID1 { get; set; } = null;

        public bool IsNull => ( ( this.VesselID0 == null ) && ( this.VesselID1 == null ) );

        public bool IsBlank
        {
            get
            {
                if ( this.VesselID1 == null )
                {
                    return ( ( this.VesselID0 != null ) &&
                           ( this.VesselID0 == Guid.Empty ) );
                }
                else
                {
                    return ( ( this.VesselID0 != VesselID1 ) ||
                             ( ( this.VesselID0 == Guid.Empty ) &&
                               ( this.VesselID1 == Guid.Empty ) ) );
                }
            }
        }

        public Guid? Value
        {
            get
            {
                Guid? value = null;

                if ( this.VesselID0 != null )
                {
                    value = this.VesselID0.Value;
                }

                if ( this.IsBlank )
                {
                    value = Guid.Empty;
                }
                else if ( this.IsNull )
                {
                    value = null;
                }

                return value;
            }
        }

        public string ProviderType { get; private set; }
    }

}
