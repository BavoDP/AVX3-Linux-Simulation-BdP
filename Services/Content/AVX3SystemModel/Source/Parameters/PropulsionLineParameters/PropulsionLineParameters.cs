using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineParameters()
        {
            this.Location = PropulsionLineLocation.Unknown;

            this.JetLocationParameters = new JetLocationParameters();

            this.EngineInterfaceParameters = new EngineInterfaceParameters();
            this.GearboxInterfaceParameters = new GearboxInterfaceParameters();
            this.JetInterfaceParameters = new JetInterfaceParameters();

            this.EmergencyDisengageParameters = new EmergencyDisengageParameters();

            this.VectoredControlParameters = new VectoredControlParameters();

            this.PropulsionLineStateDetectionParameters = new PropulsionLineStateDetectionParameters();

            this.RelayParameters = new RelayParameters();

            this.ElectricMachineInterfaceParameters = new ElectricMachineInterfaceParameters();

            this.HybridPropulsionParameters = new HybridPropulsionParameters();

            this.StaticCavitationProtectionParameters = new StaticCavitationProtectionParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Location" )]
        public PropulsionLineLocation Location { get; set; }

        [XmlElement( "JetLocationParameters" )]
        public JetLocationParameters JetLocationParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "EngineInterfaceParameters" )]
        public EngineInterfaceParameters EngineInterfaceParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "GearboxInterfaceParameters" )]
        public GearboxInterfaceParameters GearboxInterfaceParameters { get; set; }

        [XmlElement( "JetInterfaceParameters" )]
        public JetInterfaceParameters JetInterfaceParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "EmergencyDisengageParameters" )]
        public EmergencyDisengageParameters EmergencyDisengageParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "VectoredControlParameters" )]
        public VectoredControlParameters VectoredControlParameters { get; set; }

        // PENDING CAP delete - now PG parameters
        [XmlElement( "PropulsionLineStateDetectionParameters" )]
        public PropulsionLineStateDetectionParameters PropulsionLineStateDetectionParameters { get; set; }

        [XmlElement( "RelayParameters" )]
        public RelayParameters RelayParameters { get; set; }

        [XmlElement( "ElectricMachineInterfaceParameters" )]
        public ElectricMachineInterfaceParameters ElectricMachineInterfaceParameters { get; set; }

        [XmlElement( "HybridPropulsionParameters" )]
        public HybridPropulsionParameters HybridPropulsionParameters { get; set; }

        [XmlElement( "StaticCavitationProtectionParameters" )]
        public StaticCavitationProtectionParameters StaticCavitationProtectionParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.JetLocationParameters.UpdateDefaultedParameters();

            this.EngineInterfaceParameters.UpdateDefaultedParameters();

            this.GearboxInterfaceParameters.UpdateDefaultedParameters();

            this.JetInterfaceParameters.UpdateDefaultedParameters();

            this.EmergencyDisengageParameters.UpdateDefaultedParameters();

            this.VectoredControlParameters.UpdateDefaultedParameters();

            this.PropulsionLineStateDetectionParameters.UpdateDefaultedParameters();

            this.RelayParameters.UpdateDefaultedParameters();

            this.ElectricMachineInterfaceParameters.UpdateDefaultedParameters();

            this.HybridPropulsionParameters.UpdateDefaultedParameters();

            this.StaticCavitationProtectionParameters.UpdateDefaultedParameters();
        }

        public List<SystemParameterPair> PairWith( PropulsionLineParameters parameters,
                                             bool gearboxIsFitted,
                                             bool advancedControlIsFitted,
                                             bool emergencyDisengageIsAllowed,
                                             bool electricalSystemIsFitted,
                                             bool usesCombinedControl,
                                             bool externalControlInterfaceIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            if ( advancedControlIsFitted )
            {
                parameterPairs.AddRange( this.JetLocationParameters.PairWith( parameters.JetLocationParameters ) );
            }

            parameterPairs.AddRange( this.EngineInterfaceParameters.PairWith( parameters.EngineInterfaceParameters, usesCombinedControl ) );

            if ( gearboxIsFitted )
            {
                parameterPairs.AddRange( this.GearboxInterfaceParameters.PairWith( parameters.GearboxInterfaceParameters, electricalSystemIsFitted ) );
            }

            parameterPairs.AddRange( this.JetInterfaceParameters.PairWith( parameters.JetInterfaceParameters, advancedControlIsFitted, electricalSystemIsFitted ) );

            if ( emergencyDisengageIsAllowed )
            {
                parameterPairs.AddRange( this.EmergencyDisengageParameters.PairWith( parameters.EmergencyDisengageParameters ) );
            }

            if ( advancedControlIsFitted )
            {
                parameterPairs.AddRange( this.VectoredControlParameters.PairWith( parameters.VectoredControlParameters ) );
            }

            parameterPairs.AddRange( this.PropulsionLineStateDetectionParameters.PairWith( parameters.PropulsionLineStateDetectionParameters ) );

            parameterPairs.AddRange( this.RelayParameters.PairWith( parameters.RelayParameters ) );

            if ( electricalSystemIsFitted )
            {
                parameterPairs.AddRange(this.ElectricMachineInterfaceParameters.PairWith(parameters.ElectricMachineInterfaceParameters));
                parameterPairs.AddRange(this.HybridPropulsionParameters.PairWith(parameters.HybridPropulsionParameters));
            }

            if ( externalControlInterfaceIsFitted && advancedControlIsFitted )
            {
                parameterPairs.AddRange( this.StaticCavitationProtectionParameters.PairWith( parameters.StaticCavitationProtectionParameters ) );
            }

            return parameterPairs;
        }
    }
}
