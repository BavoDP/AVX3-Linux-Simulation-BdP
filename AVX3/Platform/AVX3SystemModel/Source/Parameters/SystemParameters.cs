using System;
using System.Linq;
using System.Xml;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.IO;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlType( "Parameters" )]
    public class SystemParameters : ObservableModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SystemParameters()
        {
            this.Defaulted = true;
            this.VesselParameters = new VesselParameters();
            this.ControlParameters = new ControlParameters();
            this.ExternalInterfaceParameters = new ExternalInterfaceParameters();
            this.ElectricalSystemInterfaceParametersCollection = new Collection<ElectricalSystemInterfaceParameters>();
            this.VoyageDataRecorderInterfaceParameters = new VoyageDataRecorderInterfaceParameters();
            this.HMIParameters = new HMIParameters();
            this.SecurityParameters = new SecurityParameters();
            this.PhysicalPropertiesParameters = new PhysicalPropertiesParameters();
            this.OperatingPositionParametersCollection = new Collection<OperatingPositionParameters>();
            this.EngineeringStationParametersCollection = new Collection<EngineeringStationParameters>();
            this.PropulsionLineParametersCollection = new Collection<PropulsionLineParameters>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool Defaulted { get; set; }

        [XmlElement( "VesselParameters" )]
        public VesselParameters VesselParameters { get; set; }

        [XmlElement( "ControlParameters" )]
        public ControlParameters ControlParameters { get; set; }

        [XmlElement( "ExternalInterfaceParameters" )]
        public ExternalInterfaceParameters ExternalInterfaceParameters { get; set; }

        [XmlArray( "ElectricalSystemInterfaceParametersCollection" )]
        [XmlArrayItem( "ElectricalSystemInterfaceParameters" )]
        public Collection<ElectricalSystemInterfaceParameters> ElectricalSystemInterfaceParametersCollection { get; set; }

        [XmlElement( "VoyageDataRecorderInterfaceParameters" )]
        public VoyageDataRecorderInterfaceParameters VoyageDataRecorderInterfaceParameters { get; set; }

        [XmlElement( "HMIParameters" )]
        public HMIParameters HMIParameters { get; set; }

        [XmlElement( "SecurityParameters" )]
        public SecurityParameters SecurityParameters { get; set; }

        [XmlElement( "PhysicalPropertiesParameters" )]
        public PhysicalPropertiesParameters PhysicalPropertiesParameters { get; set; }

        [XmlArray( "OperatingPositionParametersCollection" )]
        [XmlArrayItem( "OperatingPositionParameters" )]
        public Collection<OperatingPositionParameters> OperatingPositionParametersCollection { get; set; }

        [XmlArray( "EngineeringStationParametersCollection" )]
        [XmlArrayItem( "EngineeringStationParameters" )]
        public Collection<EngineeringStationParameters> EngineeringStationParametersCollection { get; set; }

        [XmlArray( "PropulsionLineParametersCollection" )]
        [XmlArrayItem( "PropulsionLineParameters" )]
        public Collection<PropulsionLineParameters> PropulsionLineParametersCollection { get; set; }

        [XmlIgnore]
        public uint ParametersSignature
        {
            get
            {
                byte[] dataBlock = null;

                using ( var buffer = new MemoryStream() )
                using ( var writer = new StreamWriter( buffer ) )
                {
                    var serializer = new XmlSerializer( typeof( SystemParameters ) );
                    serializer.Serialize( writer, this );

                    dataBlock = buffer.ToArray();
                }

                var hashProvider = new DataHelpers.Jenkins96();
                return hashProvider.ComputeHash( dataBlock );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.VesselParameters.WaterlineLength.IsOwnedByPLSRepo = isOwnedByPLSRepo;

            foreach ( var propulsionLineParameters in this.PropulsionLineParametersCollection )
            {
                propulsionLineParameters.VectoredControlParameters.JetDeadrise.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            }
        }

        public void UpdateDefaultedParameters()
        {
            this.VesselParameters.UpdateDefaultedParameters();
            this.ControlParameters.UpdateDefaultedParameters();
            this.ExternalInterfaceParameters.UpdateDefaultedParameters();
            this.VoyageDataRecorderInterfaceParameters.UpdateDefaultedParameters();
            this.HMIParameters.UpdateDefaultedParameters();
            this.SecurityParameters.UpdateDefaultedParameters();
            this.PhysicalPropertiesParameters.UpdateDefaultedParameters();

            foreach ( var electricMachineInterfaceParameters in this.ElectricalSystemInterfaceParametersCollection )
            {
                electricMachineInterfaceParameters.UpdateDefaultedParameters();
            }

            foreach ( var operatingPositionParameters in this.OperatingPositionParametersCollection )
            {
                operatingPositionParameters.UpdateDefaultedParameters();
            }

            foreach ( var engineeringStationParameters in this.EngineeringStationParametersCollection )
            {
                engineeringStationParameters.UpdateDefaultedParameters();
            }

            foreach ( var propulsionLineParameters in this.PropulsionLineParametersCollection )
            {
                propulsionLineParameters.UpdateDefaultedParameters();
            }
        }

        public SystemParameterPairs PairWith( SystemParameters parameters,
                                              bool gearboxIsFitted,
                                              bool centrePropulsionLineIsFitted,
                                              bool advancedControlIsFitted,
                                              bool threeAxisControlIsFitted,
                                              bool autopilotIsFitted,
                                              bool emergencyDisengageIsAllowed,
                                              bool voyageDataRecorderInterfaceIsFitted,
                                              bool electricalSystemIsFitted,
                                              bool usesCombinedControl,
                                              bool externalControlInterfaceIsFitted)
        {
            var parameterPairs = new SystemParameterPairs();

            if ( advancedControlIsFitted )
            {
                parameterPairs.VesselParameters.AddRange( this.VesselParameters.PairWith( parameters.VesselParameters, electricalSystemIsFitted ) );
            }

            parameterPairs.StandardControlParameters.AddRange( this.ControlParameters.ControlRampParameters.PairWith( parameters.ControlParameters.ControlRampParameters ) );
            parameterPairs.StandardControlParameters.AddRange( this.ControlParameters.StandardControlParameters.PairWith( parameters.ControlParameters.StandardControlParameters, centrePropulsionLineIsFitted ) );
            parameterPairs.StandardControlParameters.AddRange( this.ControlParameters.BackupControlParameters.PairWith( parameters.ControlParameters.BackupControlParameters ) );
            parameterPairs.StandardControlParameters.AddRange( this.ControlParameters.PropulsionLineControlParameters.PairWith( parameters.ControlParameters.PropulsionLineControlParameters ) );

            if ( gearboxIsFitted )
            {
                parameterPairs.StandardControlParameters.AddRange( this.ControlParameters.GearboxControlParameters.PairWith( parameters.ControlParameters.GearboxControlParameters ) );
            }

            if ( autopilotIsFitted )
            {
                parameterPairs.AutopilotControlParameters.AddRange( this.ControlParameters.AutopilotParameters.PairWith( parameters.ControlParameters.AutopilotParameters ) );
            }

            if ( threeAxisControlIsFitted )
            {
                parameterPairs.ThreeAxisControlParameters.AddRange( this.ControlParameters.ThreeAxisControlParameters.PairWith( parameters.ControlParameters.ThreeAxisControlParameters ) );
            }

            if ( advancedControlIsFitted )
            {
                parameterPairs.AdvancedControlParameters.AddRange( this.ControlParameters.AdvancedControlParameters.PairWith( parameters.ControlParameters.AdvancedControlParameters,
                                                                                                                              externalControlInterfaceIsFitted ) );
            }

            if ( voyageDataRecorderInterfaceIsFitted )
            {
                parameterPairs.VoyageDataRecorderInterfaceParameters.AddRange( this.VoyageDataRecorderInterfaceParameters.PairWith( parameters.VoyageDataRecorderInterfaceParameters ) );
            }

            // PENDING: At this stage we don't need to check these. They can be set at commissioning time or are not yet implemented.
            //parameterPairs.OtherParameterResults.AddRange( this.ExternalInterfaceParameters.CompareTo( parameters.ExternalInterfaceParameters ) );
            //parameterPairs.OtherParameterResults.AddRange( this.HMIParameters.CompareTo( parameters.HMIParameters ) );
            //parameterPairs.OtherParameterResults.AddRange( this.SecurityParameters.CompareTo( parameters.SecurityParameters ) );
            //parameterPairs.OtherParameterResults.AddRange( this.PhysicalPropertiesParameters.CompareTo( parameters.PhysicalPropertiesParameters ) );

            //foreach ( OperatingPositionParameters operatingPositionParameters in this.OperatingPositionParametersCollection )
            //{
            //    OperatingPositionParameters operatingPositionParametersToPairWith = parameters.OperatingPositionParameters( operatingPositionParameters.AreaIndex,
            //                                                                                                                operatingPositionParameters.ControlStationIndex,
            //                                                                                                                operatingPositionParameters.OperatingPositionIndex );
            //    if ( operatingPositionParametersToPairWith != null )
            //    {
            //        parameterPairs.OtherParameterResults.AddRange( operatingPositionParameters.PairWith( operatingPositionParametersToPairWith ) );
            //    }
            //}

            foreach ( var electricalSystemParameters in this.ElectricalSystemInterfaceParametersCollection )
            {
                ElectricalSystemInterfaceParameters toPairWith = parameters.ElectricalSystemInterfaceParameters( electricalSystemParameters.Index );
                if ( toPairWith != null )
                {
                    parameterPairs.ElectricalSystemInterfaceParameters.AddRange( electricalSystemParameters.PairWith( toPairWith ) );
                }
            }

            foreach ( PropulsionLineParameters propulsionLineParameters in this.PropulsionLineParametersCollection )
            {
                PropulsionLineParameters propulsionLineParametersToPairWith = parameters.PropulsionLineParameters( propulsionLineParameters.Location );

                if ( propulsionLineParametersToPairWith != null )
                {
                    // PENDING(FPH): Passing electricalSystemIsFitted for
                    // electricMachineIsFitted. Will this be ok on systems
                    // where some plines have electric machines and some don't?
                    parameterPairs.PropulsionLineParameters.Add( propulsionLineParameters.Location, propulsionLineParameters.PairWith( propulsionLineParametersToPairWith,
                                                                                                                                       gearboxIsFitted,
                                                                                                                                       advancedControlIsFitted,
                                                                                                                                       emergencyDisengageIsAllowed,
                                                                                                                                       electricalSystemIsFitted,
                                                                                                                                       usesCombinedControl,
                                                                                                                                       externalControlInterfaceIsFitted ) );
                }
            }

            return parameterPairs;
        }

        public OperatingPositionParameters OperatingPositionParameters( uint areaIndex,
                                                                        uint controlStationIndex,
                                                                        uint operatingPositionIndex )
        {
            return this.OperatingPositionParametersCollection.FirstOrDefault( ( opParams ) =>
                                                              ( opParams.AreaIndex == areaIndex ) &&
                                                              ( opParams.ControlStationIndex == controlStationIndex ) &&
                                                              ( opParams.OperatingPositionIndex == operatingPositionIndex ) );
        }

        public PropulsionLineParameters PropulsionLineParameters( PropulsionLineLocation location )
        {
            return this.PropulsionLineParametersCollection.FirstOrDefault( ( plineParam ) => plineParam.Location == location );
        }

        public ElectricalSystemInterfaceParameters ElectricalSystemInterfaceParameters( uint index )
        {
            return this.ElectricalSystemInterfaceParametersCollection.FirstOrDefault( ( esInterfaceParams ) => esInterfaceParams.Index == index );
        }
    }
}
