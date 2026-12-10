using System;
using System.Net;
using System.Linq;
using System.Text;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Diagnostics.App;
using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.SystemAccess.AVX3.NetworkAccess;

namespace HamJet.SystemAccess.AVX3
{
    using static StringHelpers;
    using static HamJet.Protocols.AVX3Protocol.PGNumber;

    using JetThrustEnvelope = Protocols.AVX3Protocol.JetThrustEnvelope;
    using MaximumVelocityMeasurements = Protocols.AVX3Protocol.MaximumVelocityMeasurements;
    using ThreeAxisControlSwayMeasurements = Protocols.AVX3Protocol.ThreeAxisControlSwayMeasurements;
    using ThreeAxisControlThrottleMeasurements = Protocols.AVX3Protocol.ThreeAxisControlThrottleMeasurements;
    using VesselKinematicsMeasurements = Protocols.AVX3Protocol.VesselKinematicsMeasurements;
    using VesselThrustAllocationEnvelope = Protocols.AVX3Protocol.VesselThrustAllocationEnvelope;

    using FieldMapping = List<(decimal FirstPackage,
                               PGNumber ParametersPGN,
                               FieldMetadata ParametersField,
                               PGNumber LegacyMeasurementsPGN,
                               FieldMetadata LegacyMeasurementsField)>;

    internal class LegacyMeasurements : PGNBasedDataItem
    {
        private const bool _Trace = false;

        protected readonly LayoutMap _layoutMap;
        protected readonly string _layoutLocation;
        protected readonly ParameterInstance _instance;
        protected readonly DesignReference _designReference;
        protected readonly uint _nodeNumber;

        private static decimal _configuredPackageVersion;
        private static SystemPackageInfo _configuredPackageInfo;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public LegacyMeasurements( LayoutMap layoutMap,
                                   string layoutLocation,
                                   ParameterInstance instance,
                                   DesignReference designReference,
                                   uint nodeNumber,
                                   PGNumber legacyMeasurementsPGN,
                                   DiscoveredNode parent ) :
            base( parent, (uint)legacyMeasurementsPGN )
        {
            _layoutMap = layoutMap;
            _layoutLocation = layoutLocation;
            _instance = instance;
            _designReference = designReference;
            _nodeNumber = nodeNumber;
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            // For each field in our mapping
            foreach ( var (_, parametersPGN, parametersField, _, LegacyMeasurementsField) in _fieldMappings.Where( f => _configuredPackageVersion >= f.FirstPackage )
                                                                                                           .Where( f => parameterGroup.PGN() == (uint)f.LegacyMeasurementsPGN ) )
            {
                var fieldValue = parameterGroup.FieldString( LegacyMeasurementsField );

                if ( _Trace )
                {
#pragma warning disable CS0162 // Unreachable code detected
                    Record.Detail( $"DR{_designReference}.{_nodeNumber} {parametersField.Name}='{fieldValue ?? string.Empty}'", "Parameter Retrieval", outputToDebug: true );
#pragma warning restore CS0162 // Unreachable code detected
                }

                var candidateParameters = _layoutMap.SystemLayout.SystemOptions.FindParameters( parametersPGN, parametersField.FieldNo, _instance );

                var assigned = false;

                assigned = candidateParameters.Any( candidateParameter =>
                {
                    return ( candidateParameter is ArrayParameter numericArrayParameter ) ?
                    numericArrayParameter.AssignRetrievedValue( parameterGroup, _designReference, _nodeNumber, _layoutLocation, fieldValue ) :
                    candidateParameter.AssignRetrievedValue( _designReference, _nodeNumber, fieldValue );
                } );

                candidateParameters.ForEach( p => p.CaptureAsRequired() );

                if ( !assigned && _Trace )
                {
#pragma warning disable CS0162 // Unreachable code detected
                    Record.Detail( "WARNING: Retrieved Parameter Not Assigned", "Parameter Retrieval", outputToDebug: true );
#pragma warning restore CS0162 // Unreachable code detected
                }
            }

            return true;
        }

        public static PGFieldList CreateLegacySelectionFields( bool isCommand, PGNumber legacyPGN, string layoutLocation, ParameterInstance instance )
        {
            switch ( legacyPGN )
            {
                case PGNumber.PGNAxisControllerCoefficients:
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( AxisControllerCoefficients.AxisMetadata, (long)instance.ToVesselAxis(), instance.ToVesselAxis().ToString() ),
                                           new PGValueField( AxisControllerCoefficients.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : new PGFieldList()
                                       {
                                           new PGValueField( AxisControllerCoefficients.AxisMetadata, (long)instance.ToVesselAxis(), instance.ToVesselAxis().ToString() ),
                                       };

                case PGNumber.PGNEngineSetupThrottleResponseMeasurements:
                    // Selection fields for Command and Retrieval are the same for this PG
                    if ( instance == ParameterInstance.None )
                    {
                        // The parameters PG that carries these measurements (PGNThrottleResponse) has
                        // ParameterInstance.None, but the PGNEngineSetupThrottleResponseMeasurements used on Legacy vessels requires
                        // ThrottleSurface.Primary - EngineSetupThrottleResponseMeasurements were only ever created for the Primary
                        // throttle - the ThrottleSurface.Secondary measurements are not supported by AVX system code
                        return new PGFieldList()
                               {
                                   new PGValueField( EngineSetupThrottleResponseMeasurements.SurfaceMetadata, (long)ThrottleSurface.Primary, ThrottleSurface.Primary.ToString() ),
                               };
                    }
                    else
                    {
                        throw new NotImplementedException( $"ERROR - {MethodName()} ParameterInstance {instance} not supported" );
                    }

                case PGNumber.PGNGPSCharacteristics:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( GPSCharacteristics.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNJetSetupAxisMeasurements:
                    // Selection fields for Command and Retrieval are the same for this PG
                    return new PGFieldList()
                           {
                               new PGValueField( JetSetupAxisMeasurements.AxisMetadata, (long)instance.ToJetAxis(), instance.ToJetAxis().ToString() ),
                           };

                case PGNumber.PGNJetThrustEnvelope:
                    PropulsionLineLocation location = (PropulsionLineLocation)BaseParameter.ConvertToPropulsionLineLocation( layoutLocation );
                    // Need to set the P-line Location
                    return new PGFieldList()
                           {
                                new PGValueField( JetThrustEnvelope.LocationMetadata, (long)location, location.ToString() ),
                           };

                case PGNumber.PGNMaximumVelocityMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( MaximumVelocityMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNPropulsionLineSetupAxisMeasurements:
                    // Selection fields for Command and Retrieval are the same for this PG
                    return new PGFieldList()
                           {
                               new PGValueField( PropulsionLineSetupAxisMeasurements.AxisMetadata, (long)instance.ToJetAxis(), instance.ToJetAxis().ToString() ),
                           };

                case PGNumber.PGNStaticCavitationProtectionMeasurements:
                    // No selection fields required
                    return null;

                case PGNumber.PGNThreeAxisControlSwayMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( ThreeAxisControlSwayMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNThreeAxisControlThrottleMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( ThreeAxisControlThrottleMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNVesselKinematicsMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( VesselKinematicsMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNVesselThrustAllocationEnvelope:
                    var controlAllocationMethod = instance.ToControlAllocationMethod();
                    var fields = new PGFieldList()
                                 {
                                    new PGValueField( VesselThrustAllocationEnvelope.ControlAllocationMethodMetadata, (long)controlAllocationMethod, controlAllocationMethod.ToString() ),
                                 };

                    if ( _configuredPackageInfo.SwayAllocationMethodIsAvailable )
                    {
                        var swayAllocationMethod = instance.ToSwayAllocationMethod();
                        fields.Add( new PGValueField( VesselThrustAllocationEnvelope.SwayAllocationMethodMetadata, (long)swayAllocationMethod, swayAllocationMethod.ToString() ) );
                    }

                    if ( isCommand )
                    {
                        fields.Add( new PGValueField( VesselThrustAllocationEnvelope.ValuesArePermanentMetadata, 1 ) );
                    }

                    return fields;
                case PGNumber.PGNEngineSetupThrottleControllerCoefficients:
                    // No selection fields required
                    return null;

                case PGNumber.PGNPropulsionLineThrottleMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( Protocols.AVX3Protocol.PropulsionLineThrottleMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;

                case PGNumber.PGNVesselThrottleMeasurements:
                    // global -> no selection fields required
                    return isCommand ? new PGFieldList()
                                       {
                                           new PGValueField( Protocols.AVX3Protocol.VesselThrottleMeasurements.ValuesArePermanentMetadata, 1 ),
                                       }
                                     : null;
                case PGNumber.PGNDPInterfaceCalibrationMeasurements:
                    // No selection fields required
                    return null;

                case PGNumber.PGNBowThrusterThrustEnvelope:
                    // No selection fields required
                    // PENDING: BT: multi Bow Thruster Support.
                    return null;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} {legacyPGN} not supported" );
            }
        }

        public static bool RetrieveLegacyMeasurements( LayoutMap layoutMap,
                                                       IPlaceable parameter,
                                                       DesignReference designReference,
                                                       uint nodeNumber )
        {
            // This should really use the TargetPackageVersion from VesselSummary but that is
            // not available easily here so using the one from SystemOptions
            var targetPackageVersion = layoutMap.SystemLayout.SystemOptions.TargetPackageVersion;
            var targetPackageInfo = layoutMap.SystemLayout.SystemOptions.TargetPackageInfo;
            ConfigureForTargetPackage( targetPackageVersion, targetPackageInfo );

            // NOTE: In cases where the Parameter(s) given are mapped to multiple Legacy Measurements, we want to retrieve ONLY ONE of them.
            // This is to support delivering both the current and DEPRECATED Legacy Measurements, in cases where this is still required.
            // However, we need to choose only one canonical source when retrieving. We choose the *LAST*: DEPRECATED mappings can remain where they are,
            // and new mappings can be conditionally added at the end.
            var (_, parametersPGN, parametersField, legacyMeasurementsPGN, legacyMeasurementsField)
                                         = _fieldMappings.Where( f => _configuredPackageVersion >= f.FirstPackage )
                                                         .LastOrDefault( m => m.ParametersPGN == parameter.PGN &&
                                                                              m.ParametersField.FieldNo == parameter.FieldNum );
            if ( parametersPGN != default )
            {
                PGFieldList selectionFields = CreateLegacySelectionFields( false, legacyMeasurementsPGN, parameter.LayoutLocation, parameter.Instance );

                var retrievalNode = LiveControlSystemService.DiscoveredNodeFrom( designReference, nodeNumber );
                var retrievalAddress = retrievalNode?.VisibleNetworkInterface?.CurrentAddress;
                if ( retrievalAddress is null )
                {
                    Record.Error( $"Can't find discovered node for DR{designReference}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
                }
                else
                {
                    var request = new LegacyMeasurements( layoutMap,
                                                          parameter.LayoutLocation,
                                                          parameter.Instance,
                                                          designReference,
                                                          nodeNumber,
                                                          legacyMeasurementsPGN,
                                                          retrievalNode );

                    var retrievalResult = NetworkOperationService.Retrieve( request, retrievalAddress, selectionFields, blockCaller: true );

                    if ( retrievalResult == PGNBasedOperationResult.Successful )
                    {
                        Record.Info( $"{legacyMeasurementsPGN} retrieved from address={retrievalAddress} DR{designReference}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
                    }
                    else
                    {
                        Record.Error( $"{retrievalResult} retrieving {legacyMeasurementsPGN} from address={retrievalAddress} DR{designReference}.{nodeNumber}", "Parameter Retrieval", outputToDebug: _Trace );
                    }
                }
                return true;
            }
            else
            {
                return false;
            }
        }

        public static PGField CreatePGFields( FieldMetadata fieldMetadata, BaseParameter baseParameter, string layoutLocation )
        {
            if ( baseParameter is ArrayParameter arrayParameter )
            {
                // Legacy Measurements only supports arrays of numeric parameters
                if ( arrayParameter.Proxies.FirstOrDefault()?.IntendedValue is NumericParameterValue )
                {
                    int bufferSize = ( ( fieldMetadata.Width * fieldMetadata.Count ) + 7 ) / 8;
                    byte[] packed = new byte[bufferSize];
                    Packer packer = new Packer( packed );

                    if ( fieldMetadata.Count == 1 )
                    {
                        // Only expecting a specific field - fetch value by layout location
                        var value = arrayParameter.ParameterValue( layoutLocation ) as NumericParameterValue;
                        packer.Add( (uint)value.BaseValue, fieldMetadata.Width );
                    }
                    else
                    {
                        // Pack the entire array
                        for ( int i = 0; i < fieldMetadata.Count; i++ )
                        {
                            var numericValue = arrayParameter.GetElementProxy( i ).IntendedValue as NumericParameterValue;
                            packer.Add( (uint)numericValue.BaseValue, fieldMetadata.Width );
                        }
                    }

                    return new PGByteArrayField( fieldMetadata, packed );
                }

            }
            else if ( baseParameter is Parameter parameter )
            {
                switch( parameter.IntendedValue )
                {
                    case IScalarParameterValue scalarParameter:
                    {
                        if ( scalarParameter.TryGetBaseValue( fieldMetadata.Type, out long baseValue ) )
                        {
                            return new PGValueField( fieldMetadata, baseValue );
                        }
                        else
                        {
                            throw new NotImplementedException( $"Unsupported parameter conversion: {parameter.PGName}.{parameter.FieldName} is {scalarParameter.Type}, cannot be delivered as {fieldMetadata.Type}" );
                        }
                    }

                    case TextParameterValue textParameter:
                    {
                        // Need to Null-terminate the Byte Array it doesn't have a content length
                        byte[] packed = Encoding.ASCII.GetBytes( textParameter.SerialisedValue );
                        Array.Resize<byte>( ref packed, packed.Length + 1 );
                        packed[packed.Length - 1] = 0x00;
                        return new PGByteArrayField( fieldMetadata, packed );
                    }

                    case IPAddressParameterValue ipAddressParameter:
                    {
                        // Will throw exception on failure to Parse
                        var address = IPAddress.Parse( ipAddressParameter.SerialisedValue );
                        // Must be IPv4 (4 bytes)
                        if ( address.AddressFamily != System.Net.Sockets.AddressFamily.InterNetwork )
                        {
                            throw new NotImplementedException( $"Unsupported IP Address: {address}" );
                        }
                        return new PGByteArrayField( fieldMetadata, address.GetAddressBytes() );
                    }
                }
            }

            throw new NotImplementedException( $"Unsupported parameter type in {MethodName()} - {baseParameter?.GetType()?.ToString() ?? "(null)"}" );
        }

        public static bool DeliverLegacyMeasurements( LayoutMap layoutMap,
                                                      IEnumerable<(IPlaceable Parameter,
                                                      DesignReference DesignReference,
                                                      uint NodeNumber)> measurementDeliveriesRequested )
        {
            // This should really use the TargetPackageVersion from VesselSummary but that is
            // not available easily here so using the one from SystemOptions
            var targetPackageVersion = layoutMap.SystemLayout.SystemOptions.TargetPackageVersion;
            var targetPackageInfo = layoutMap.SystemLayout.SystemOptions.TargetPackageInfo;
            ConfigureForTargetPackage( targetPackageVersion, targetPackageInfo );

            // Figure out which Legacy PGs we need to deliver and their associated instances, designReference and nodeNumber
            // NOTE: In cases where the Parameter(s) given are mapped to multiple Legacy Measurements, we want to deliver ALL of them.
            // This is to support delivering both the current and DEPRECATED Legacy Measurements, in cases where this is still required.
            // If we need the DEPRECATED Measurement to no longer be delivered to certain Packages, then it needs to be added conditionally.
            var legacyParameterDeliveries = _fieldMappings.Join( measurementDeliveriesRequested,
                                                                 mapping => (mapping.ParametersPGN, mapping.ParametersField.FieldNo),
                                                                 requested => (requested.Parameter.PGN, requested.Parameter.FieldNum),
                                                                 ( mapping, requested ) => (mapping.LegacyMeasurementsPGN,
                                                                                            requested.Parameter,
                                                                                            requested.DesignReference,
                                                                                            requested.NodeNumber) );

            var legacyPGDeliveries = legacyParameterDeliveries.Select( p => (p.LegacyMeasurementsPGN,
                                                                             p.Parameter.LayoutLocation,
                                                                             p.Parameter.Instance,
                                                                             p.DesignReference,
                                                                             p.NodeNumber) )
                                                              .Distinct();


            // Everything is OK until we hit a wall.
            bool success = true;

            if ( legacyPGDeliveries.Count() == 0 )
            {
                Record.Error( $"Can't find any legacy PG for delivery", "Parameter Delivery", outputToDebug: _Trace );
            }

            foreach ( var (legacyMeasurementsPGN, layoutLocation, instance, designReference, nodeNumber) in legacyPGDeliveries )
            {
                PGFieldList fields = CreateLegacySelectionFields( true, legacyMeasurementsPGN, layoutLocation, instance ) ?? new PGFieldList();

                var deliveryNode = LiveControlSystemService.DiscoveredNodeFrom( designReference, nodeNumber );
                var deliveryAddress = deliveryNode?.VisibleNetworkInterface?.CurrentAddress;
                if ( deliveryAddress is null )
                {
                    Record.Error( $"Can't find discovered node for DR.N={designReference}.{nodeNumber}", "Parameter Delivery", outputToDebug: _Trace );
                    success = false;
                }
                else
                {
                    // add parameter values to our delivery fields
                    // NOTE: This code builds and delivers the *entire* Legacy PG based on the current
                    //       IntendedValues - i.e. fields not included in the legacyDeliveriesRequired will also be written
                    //       !!EXCEPT!! the fields for the ignored parameters. This is to remain backwards compatible.
                    foreach ( var (_, parametersPGN, parametersField, _, LegacyMeasurementsField) in _fieldMappings.Where( f => _configuredPackageVersion >= f.FirstPackage )
                                                                                                                   .Where( f => f.LegacyMeasurementsPGN == legacyMeasurementsPGN ) )
                    {
                        BaseParameter parameter = layoutMap.SystemLayout.SystemOptions.FindParameter( parametersPGN, parametersField.FieldNo, instance, designReference, nodeNumber );

                        if ( !parameter.Ignore )
                        {
                            fields.Add( CreatePGFields( LegacyMeasurementsField, parameter, layoutLocation ) );
                        }
                    }

                    var deliveryResult = NetworkOperationService.Deliver( (uint)legacyMeasurementsPGN, fields, deliveryAddress, 3000 );
                    if ( deliveryResult == PGNBasedOperationResult.Successful )
                    {
                        Record.Info( $"{legacyMeasurementsPGN} delivered to address={deliveryAddress} DR{designReference}.{nodeNumber}", "Parameter Delivery", outputToDebug: _Trace );
                    }
                    else
                    {
                        Record.Error( $"{deliveryResult} ParameterFile delivery for {legacyMeasurementsPGN} to address={deliveryAddress} DR{designReference}.{nodeNumber}", "Parameter Delivery", outputToDebug: _Trace );
                        success = false;
                    }
                }
            }

            // Trigger a retrieval for each parameter we've just delivered
            foreach ( var delivery in legacyParameterDeliveries )
            {
                delivery.Parameter.ClearRetrieval( delivery.DesignReference, delivery.NodeNumber );
            }

            return success;
        }

        private bool PGMapsToNumericArrayIndex( IParameterGroup parameterGroup, out int numericArrayIndex )
        {
            bool pgMapsToNumericArrayIndex = false;

            numericArrayIndex = -1;

            if ( parameterGroup.PGN() == (uint)PGNumber.PGNJetThrustEnvelope )
            {
                FieldMetadata selectionField = JetThrustEnvelope.LocationMetadata;

                var location = EnumHelpers.DeserialiseValueName<PropulsionLineLocation>( parameterGroup.FieldString( selectionField ) );

                numericArrayIndex = (int)location;

                pgMapsToNumericArrayIndex = true;
            }

            return pgMapsToNumericArrayIndex;
        }


        private static void ConfigureForTargetPackage( decimal targetPackageVersion, SystemPackageInfo targetPackageInfo )
        {
            _configuredPackageVersion = targetPackageVersion;
            _configuredPackageInfo = targetPackageInfo;
        }

        ////////////////////////////////////////////////////////////////////////
        // Data
        ////////////////////////////////////////////////////////////////////////
        private static readonly FieldMapping _fieldMappings = new FieldMapping()
        {
            //PENDING: change the PG names for the legacy set of measurements to DEPRECATED?
            // Legacy=Jet Setup Axis Measurements (JetAxis.Steering and .Reverse) -> Jet Axis Measurements (Instance.Steering and .Reverse)
            (0.0m, PGNJetAxisIDeadband, JetAxisIDeadband.PlusIdeadbandMetadata, PGNJetSetupAxisMeasurements, JetSetupAxisMeasurements.PlusIdeadbandMetadata),
            (0.0m, PGNJetAxisIDeadband, JetAxisIDeadband.MinusIdeadbandMetadata, PGNJetSetupAxisMeasurements, JetSetupAxisMeasurements.MinusIdeadbandMetadata),

            (0.0m, PGNJetAxisEndStops, JetAxisEndStops.LowPointMetadata, PGNJetSetupAxisMeasurements, JetSetupAxisMeasurements.LowPointMetadata),
            (0.0m, PGNJetAxisEndStops, JetAxisEndStops.CentreMetadata, PGNJetSetupAxisMeasurements, JetSetupAxisMeasurements.CentreMetadata),
            (0.0m, PGNJetAxisEndStops, JetAxisEndStops.HighPointMetadata, PGNJetSetupAxisMeasurements, JetSetupAxisMeasurements.HighPointMetadata),

            // Legacy=Propulsion Line Setup Axis Measurements -> Propulsion Controller Jet Axis Setup (Instance.Steering and .Reverse)
            // This was introduced in Package 18 for Jet Axis linearisation
            ( 18.0m, PGNPropulsionControllerJetAxisSetup, PropulsionControllerJetAxisSetup.MidStrokeMetadata, PGNPropulsionLineSetupAxisMeasurements, PropulsionLineSetupAxisMeasurements.MidMetadata ),

            // Legacy=Jet Thrust Envelope [PerPropulsionLine] -> Jet Thrust Envelope Parameters [ArrayPerPropulsionLine]
            (0.0m, PGNAdvancedControlJetThrustEnvelope, AdvancedControlJetThrustEnvelope.JetThrustEnvelopeAheadMaxMetadata, PGNJetThrustEnvelope, JetThrustEnvelope.AheadMaxMetadata),
            (0.0m, PGNAdvancedControlJetThrustEnvelope, AdvancedControlJetThrustEnvelope.JetThrustEnvelopeAsternMaxMetadata, PGNJetThrustEnvelope, JetThrustEnvelope.AsternMaxMetadata),
            (0.0m, PGNAdvancedControlJetThrustEnvelope, AdvancedControlJetThrustEnvelope.JetThrustEnvelopeSwayMaxMetadata, PGNJetThrustEnvelope, JetThrustEnvelope.SwayMaxMetadata),

            // Legacy=Engine Setup Throttle Response Measurements (Surface.Primary only) -> Throttle Response [PerPropulsionLine]
            (0.0m, PGNThrottleResponse, ThrottleResponse.ThrottleDemandMetadata, PGNEngineSetupThrottleResponseMeasurements, EngineSetupThrottleResponseMeasurements.ThrottleOutputMetadata),
            (0.0m, PGNThrottleResponse, ThrottleResponse.JetShaftSpeedMetadata, PGNEngineSetupThrottleResponseMeasurements, EngineSetupThrottleResponseMeasurements.JetShaftSpeedMetadata),

            // Legacy=Maximum Velocity Measurements -> Advanced Control
            (0.0m, PGNAdvancedControl, AdvancedControl.MaximumSwayVelocityMetadata, PGNMaximumVelocityMeasurements, MaximumVelocityMeasurements.MaximumSwayVelocityMetadata),
            (0.0m, PGNAdvancedControl, AdvancedControl.MaximumYawVelocityMetadata, PGNMaximumVelocityMeasurements, MaximumVelocityMeasurements.MaximumYawVelocityMetadata),
            (0.0m, PGNAdvancedControl, AdvancedControl.MaximumSurgeAheadVelocityMetadata, PGNMaximumVelocityMeasurements, MaximumVelocityMeasurements.MaximumSurgeAheadVelocityMetadata),
            (0.0m, PGNAdvancedControl, AdvancedControl.MaximumSurgeAsternVelocityMetadata, PGNMaximumVelocityMeasurements, MaximumVelocityMeasurements.MaximumSurgeAsternVelocityMetadata),

            // Legacy=Three Axis Control Sway Measurements -> Three Axis Control
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.SwayHeadingCompensationMetadata, PGNThreeAxisControlSwayMeasurements, ThreeAxisControlSwayMeasurements.SwayHeadingCompensationMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.SwaySurgeCompensationMetadata, PGNThreeAxisControlSwayMeasurements, ThreeAxisControlSwayMeasurements.SwaySurgeCompensationMetadata),

            // Legacy=GPSCharacteristics -> Advanced Controller Configuration
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.GPSSoftwareVersionMetadata, PGNGPSCharacteristics, GPSCharacteristics.SoftwareVersionMetadata),

            // Legacy=Three Axis Control Throttle Measurements -> Three Axis Control
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumSwayThrottleMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumSwayThrottleMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumSwayThrottleWithBowThrusterMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumSwayThrottleWithBowThrusterMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumAheadThrottleMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumAheadThrottleMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumAsternThrottleMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumAsternThrottleMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumYawThrottleMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumYawThrottleMetadata),
            (0.0m, PGNThreeAxisControl, ThreeAxisControl.MaximumThrottleMetadata, PGNThreeAxisControlThrottleMeasurements, ThreeAxisControlThrottleMeasurements.MaximumThrottleMetadata),

            // Legacy=Vessel Thrust Allocation Envelope (ControlAllocationMethod. Steering, .Reverse and .Both) -> Vessel Thrust Allocation Envelope Parameters
            // (Instance.Steering, .Reverse and .SteeringAndReverse)
            // Instance.YawUsingSteeringSwayUsingJetOnly
            // Instance.YawUsingDifferentialSwayUsingJetOnly
            // Instance.YawUsingDifferentialAndSteeringSwayUsingJetOnly
            // Instance.YawUsingSteeringSwayUsingJetAndBowThruster
            // Instance.YawUsingDifferentialSwayUsingJetAndBowThruster
            // Instance.YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster
            // Package <29 uses the DEPRECATED 32-bit fields; package >=29 uses the extended fields.
            (0.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SurgeAsternMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.DEPRECATEDSurgeAsternMaxMetadata),
            (0.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SwayMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.DEPRECATEDSwayMaxMetadata),
            (0.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.YawMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.DEPRECATEDYawMaxMetadata),
            (0.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SurgeAheadMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.DEPRECATEDSurgeAheadMaxMetadata),
            (29.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SurgeAsternMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.SurgeAsternMaxMetadata),
            (29.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SwayMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.SwayMaxMetadata),
            (29.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.YawMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.YawMaxMetadata),
            (29.0m, PGNAdvancedControlVesselThrustEnvelope, AdvancedControlVesselThrustEnvelope.SurgeAheadMaxMetadata, PGNVesselThrustAllocationEnvelope, VesselThrustAllocationEnvelope.SurgeAheadMaxMetadata),

            // Legacy=Axis Controller Coefficients (VesselAxis.Surge, .Sway and .Yaw) -> Advanced Controls Gains (Instance.Surge, .Sway and .Yaw)
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.PositionKpMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.PositionProportionalGainMetadata),
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKpMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.DEPRECATEDRateProportionalGainMetadata),
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKiMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.DEPRECATEDRateIntegralGainMetadata),
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKawMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.RateAntiWindupFactorMetadata),
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKfftbMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.RateFeedforwardTargetBiasGainMetadata),
            (0.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKffMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.RateFeedforwardGainMetadata),
            (27.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKpMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.RateProportionalGainMetadata),
            (27.0m, PGNAdvancedControlGain, AdvancedControlGain.RateKiMetadata, PGNAxisControllerCoefficients, AxisControllerCoefficients.RateIntegralGainMetadata),

            // Legacy=Vessel Kinematics Measurements (pkg 16.2) -> Advanced Controller Configuration
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.GPSAntennaOffsetXMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.GPSAntennaOffsetXMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.GPSAntennaOffsetYMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.GPSAntennaOffsetYMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.GPSAntennaOffsetZMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.GPSAntennaOffsetZMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.LatitudeDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.LatitudeDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.LongitudeDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.LongitudeDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.RollDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.RollDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.PitchDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.PitchDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.YawDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.YawDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.RollVelocityDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.RollVelocityDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.PitchVelocityDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.PitchVelocityDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.YawVelocityDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.YawVelocityDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.NorthVelocityDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.NorthVelocityDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.EastVelocityDelayMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.EastVelocityDelayMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.RollFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.RollFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.PitchFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.PitchFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.RollVelocityFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.RollVelocityFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.PitchVelocityFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.PitchVelocityFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.NorthVelocityFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.NorthVelocityFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControllerInterface.EastVelocityFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.EastVelocityFilterTimeConstantMetadata),

            // Legacy=Vessel Kinematics Measurements (pkg 16.2) -> Advanced Control
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselSetPointSurgeFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselSetPointSurgeFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselSetPointSwayFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselSetPointSwayFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselSetPointYawFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselSetPointYawFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselVelocitySurgeFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselVelocitySurgeFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselVelocitySwayFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselVelocitySwayFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.VesselVelocityYawFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.VesselVelocityYawFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.ThreeAxisInputSurgeFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.ThreeAxisInputSurgeFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.ThreeAxisInputSwayFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.ThreeAxisInputSwayFilterTimeConstantMetadata),
            (0.0m, PGNAdvancedControllerInterface, AdvancedControl.ThreeAxisInputYawFilterTimeConstantMetadata, PGNVesselKinematicsMeasurements, VesselKinematicsMeasurements.ThreeAxisInputYawFilterTimeConstantMetadata),

            // Legacy Static Cavitation Protection Measurements -> Static Cavitation Protection
            (0.0m, PGNStaticCavitationProtection, StaticCavitationProtection.CoefficientAMetadata, PGNStaticCavitationProtectionMeasurements, StaticCavitationProtectionMeasurements.CoefficientAMetadata),
            (0.0m, PGNStaticCavitationProtection, StaticCavitationProtection.CoefficientBMetadata, PGNStaticCavitationProtectionMeasurements, StaticCavitationProtectionMeasurements.CoefficientBMetadata),
            (0.0m, PGNStaticCavitationProtection, StaticCavitationProtection.CoefficientCMetadata, PGNStaticCavitationProtectionMeasurements, StaticCavitationProtectionMeasurements.CoefficientCMetadata),

            // Legacy Engine Setup Throttle Controller Coefficients -> Engine RPM Controller
            (0.0m, PGNEngineRPMController, EngineRPMController.MaximumTotalContributionMetadata, PGNEngineSetupThrottleControllerCoefficients, EngineSetupThrottleControllerCoefficients.MaximumTotalContributionMetadata),
            (0.0m, PGNEngineRPMController, EngineRPMController.ProportionalGainMetadata, PGNEngineSetupThrottleControllerCoefficients, EngineSetupThrottleControllerCoefficients.ProportionalGainMetadata),
            (0.0m, PGNEngineRPMController, EngineRPMController.IntegralGainMetadata, PGNEngineSetupThrottleControllerCoefficients, EngineSetupThrottleControllerCoefficients.IntegralGainMetadata),
            (0.0m, PGNEngineRPMController, EngineRPMController.AntiWindupMetadata, PGNEngineSetupThrottleControllerCoefficients, EngineSetupThrottleControllerCoefficients.AntiWindupMetadata),

            // Legacy Propulsion Line/Vessel Throttle Measurements (Idle Jack) -> Throttle/Vessel Control
            (0.0m, PGNThrottleControl, ThrottleControl.RemoteDriveIdleThrottleJackMetadata, PGNPropulsionLineThrottleMeasurements, Protocols.AVX3Protocol.PropulsionLineThrottleMeasurements.RemoteDriveIdleThrottleJackMetadata),
            (0.0m, PGNVesselControl, VesselControl.AdvancedControlIdleThrottleJackMetadata, PGNVesselThrottleMeasurements, Protocols.AVX3Protocol.VesselThrottleMeasurements.AdvancedControlsIdleThrottleJackMetadata),

            // Legacy DP Interface Calibration Measurements -> DP Interface Calibration
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthFeedbackLowPointMetadata, PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthFeedbackLowPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthFeedbackCentreMetadata, PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthFeedbackCentreMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthFeedbackHighPointMetadata, PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthFeedbackHighPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.MagnitudeFeedbackLowPointMetadata, PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.MagnitudeFeedbackLowPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.MagnitudeFeedbackHighPointMetadata, PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.MagnitudeFeedbackHighPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthInputLowPointMetadata,PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthInputLowPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthInputCentreMetadata,PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthInputCentreMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.AzimuthInputHighPointMetadata,PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.AzimuthInputHighPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.MagnitudeInputLowPointMetadata,PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.MagnitudeInputLowPointMetadata ),
            ( 24.0m, PGNDPInterfaceCalibration, DPInterfaceCalibration.MagnitudeInputHighPointMetadata,PGNDPInterfaceCalibrationMeasurements, DPInterfaceCalibrationMeasurements.MagnitudeInputHighPointMetadata ),

            // Legacy=Bow Thruster Thrust Envelope [PerBowThruster] -> Bow Thruster Thrust Envelope Parameters [ArrayPerBowThruster] - Waianiwaniwa Release P21
            (21.0m, PGNVectorControlBowThrusterThrustEnvelope, VectorControlBowThrusterThrustEnvelope.MaximumSwayThrustMetadata, PGNBowThrusterThrustEnvelope, Protocols.AVX3Protocol.BowThrusterThrustEnvelope.SwayMaxMetadata),
        };
    }

}