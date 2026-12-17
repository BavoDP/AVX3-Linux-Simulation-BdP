using System.Xml.Serialization;
using System.Collections.Generic;


namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineParameters()
        {
            this.Location = "Unknown";

            this.JetLocationParameters = String.Empty;

            this.EngineInterfaceParameters = String.Empty;
            this.GearboxInterfaceParameters = String.Empty;
            this.JetInterfaceParameters = String.Empty;

            this.EmergencyDisengageParameters = String.Empty;

            this.VectoredControlParameters = String.Empty;

            this.PropulsionLineStateDetectionParameters = String.Empty;

            this.RelayParameters = String.Empty;

            this.ElectricMachineInterfaceParameters = String.Empty;

            this.HybridPropulsionParameters = String.Empty;

            this.StaticCavitationProtectionParameters = String.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Location" )]
        public String Location { get; set; }

        [XmlElement( "JetLocationParameters" )]
        public String JetLocationParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "EngineInterfaceParameters" )]
        public String EngineInterfaceParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "GearboxInterfaceParameters" )]
        public String GearboxInterfaceParameters { get; set; }

        [XmlElement( "JetInterfaceParameters" )]
        public String JetInterfaceParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "EmergencyDisengageParameters" )]
        public String EmergencyDisengageParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "VectoredControlParameters" )]
        public String VectoredControlParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "PropulsionLineStateDetectionParameters" )]
        public String PropulsionLineStateDetectionParameters { get; set; }

        [XmlElement( "RelayParameters" )]
        public String RelayParameters { get; set; }

        [XmlElement( "ElectricMachineInterfaceParameters" )]
        public String ElectricMachineInterfaceParameters { get; set; }

        [XmlElement( "HybridPropulsionParameters" )]
        public String HybridPropulsionParameters { get; set; }

        [XmlElement( "StaticCavitationProtectionParameters" )]
        public String StaticCavitationProtectionParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
