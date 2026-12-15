using System.Linq;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class SystemPackageInfo
    {
        private IEnumerable<decimal> _packages;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemPackageInfo()
        {
            // No default NodeRecordGenerator - always need to specify this
            this.NodeRecordLibraryVersion = new UnsignedIntegerDataValue();

            // Defaults (only need add to the XML file if different from these)
            this.AdvancedControlSetupPositionInputMaxExpiryTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( 65.0 );
            this.ControlSync = "ControlSync";
            this.SystemCredentials = "SystemCredentials";
            this.BindingIsDesignReferenceBased = true;
            this.UsePCUJetsetupAlgorithm = true;
            this.ExtendedSystemSetupIsAvailable = true;
            this.HeadingAndVelocitySetupIsAvailable = true;
            this.IncludeLocationFieldForNewJetThrustEnvelopeRequest = false;
            this.JetControlInterfaceIsLinear = true;
            this.CombinedControlIsAvailable = true;
            this.ExternalControlInterfaceIsAvailable = true;
            this.JetSetupShaftEngagementIsAvailable = false;
            this.SwayAllocationMethodIsAvailable = false;
            this.UsesReconfigurableIOForGearboxInputFunctions = false;
            this.UsesExtendedAdvancedControlsRateGains = false;
            this.UsesPGBasedParameters = false;
            this.ThreeAxisUsesVectoredControl = false;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlAttribute( "PackageVersions" )]
        public string PackageVersions
        {
            get => string.Join( ",", _packages );
            set
            {
                _packages = value.Split( ',' )
                                 .Select( s => decimal.Parse( s ) )
                                 .ToList();
            }
        }

        [XmlAttribute( "DesignSelectable" )]
        // We don't include the dev package and older packages in the selectable list at Design time, can
        // be different to the list allowed at Commissioning time.
        public bool DesignSelectable { get; set; }

        [XmlAttribute( "UserSelectable" )]
        // We don't include the dev package and older packages in the selectable list at Commissioning time
        public bool CommissioningSelectable { get; set; }

        [XmlIgnore()]
        public IEnumerable<decimal> Packages => _packages;

        [XmlElement( "NodeRecordLibraryVersion" )]
        public UnsignedIntegerDataValue NodeRecordLibraryVersion { get; set; }

        [XmlElement( "HasLimitedScope" )]
        public bool HasLimitedScope { get; set; }

        [XmlElement( "AdvancedControlSetupPositionInputMaxExpiryTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> AdvancedControlSetupPositionInputMaxExpiryTime { get; set; }

        [XmlElement( "ControlSync" )]
        public string ControlSync { get; set; }

        [XmlElement( "SystemCredentials" )]
        public string SystemCredentials { get; set; }

        [XmlElement( "BindingIsDesignReferenceBased" )]
        public bool BindingIsDesignReferenceBased { get; set; }

        [XmlElement( "UsePCUJetsetupAlgorithm" )]
        public bool UsePCUJetsetupAlgorithm { get; set; }

        [XmlElement( "ExtendedSystemSetupIsAvailable" )]
        public bool ExtendedSystemSetupIsAvailable { get; set; }

        [XmlElement( "HeadingAndVelocitySetupIsAvailable" )]
        public bool HeadingAndVelocitySetupIsAvailable { get; set; }

        [XmlElement( "IncludeLocationFieldForNewJetThrustEnvelopeRequest" )]
        public bool IncludeLocationFieldForNewJetThrustEnvelopeRequest { get; set; }

        [XmlElement( "JetControlInterfaceIsLinear" )]
        public bool JetControlInterfaceIsLinear { get; set; }

        [XmlElement( "CombinedControlIsAvailable" )]
        public bool CombinedControlIsAvailable { get; set; }

        [XmlElement( "ExternalControlInterfaceIsAvailable" )]
        public bool ExternalControlInterfaceIsAvailable { get; set; }

        [XmlElement( "NightVisionModeIsAvailable" )]
        public bool NightVisionModeIsAvailable { get; set; }

        [XmlElement( "JetSetupShaftEngagementIsAvailable" )]
        public bool JetSetupShaftEngagementIsAvailable { get; set; }

        [XmlElement( "SwayAllocationMethodIsAvailable" )]
        public bool SwayAllocationMethodIsAvailable { get; set; }

        [XmlElement( "UsesReconfigurableIOForGearboxInputFunctions" )]
        public bool UsesReconfigurableIOForGearboxInputFunctions { get; set; }

        [XmlElement( "UsesExtendedAdvancedControlsRateGains" )]
        public bool UsesExtendedAdvancedControlsRateGains { get; set; }

        [XmlElement( "ThreeAxisUsesVectoredControl" )]
        public bool ThreeAxisUsesVectoredControl { get; set; }

        [XmlElement( "UsesPGBasedParameters" )]
        public bool UsesPGBasedParameters { get; set; }

        [XmlElement( "HasExplicitExternalOperatingPositions" )]
        public bool HasExplicitExternalOperatingPositions { get; set; }

        [XmlElement( "PhysicalControlIsOptional" )]
        public bool PhysicalControlIsOptional { get; set; }

        [XmlElement( "DualExternalControlInterfaceIsAvailable" )]
        public bool DualExternalControlInterfaceIsAvailable { get; set; }

        [XmlElement( "DirectPropulsionInterfaceIsAvailable" )]
        public bool DirectPropulsionInterfaceIsAvailable { get; set; }

        public bool Match( decimal targetPackageVersion )
        {
            return _packages.Any( p => targetPackageVersion == p );
        }
    }
}
