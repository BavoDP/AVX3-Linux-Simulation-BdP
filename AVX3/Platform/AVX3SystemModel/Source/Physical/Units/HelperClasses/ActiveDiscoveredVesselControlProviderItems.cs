using HamJet.Models.Support;
using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ActiveDiscoveredVesselControlProviderItems
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ActiveDiscoveredVesselControlProviderItems()
        {

        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public uint? UnitGUID { get; set; } = null;

        public IntegerDataValue ActiveParameterKey { get; set; } = null;

        public EnumDataValue<RegistrationStatus> RegistrationStatus { get; set; } = null;

        public PackageVersion PackageVersion { get; set; } = null;

        public NumericDataValue<Key32, Key32.Values> SystemKey { get; set; } = null;

        public EnumDataValue<ControlMode> ControlMode { get; set; } = null;

        public NetworkInterface VisibleNetworkInterface { get; set; } = null;

        public bool ControlNodeIsVisible { get; set; }  = false;
    }
}
