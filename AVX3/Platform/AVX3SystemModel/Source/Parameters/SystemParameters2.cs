
using System.Linq;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.App;
using HamJet.Protocols.AVX3Protocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SystemParameters2
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public SystemParameters2()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public bool DoUpdate { get; set; } = false;

        [XmlIgnore()]
        public Dictionary<ParameterKeyType, Parameter> Parameters { get; } = new Dictionary<ParameterKeyType, Parameter>();

        // Non-PG Parameters
        [XmlIgnore()]
        public List<IParameter> Properties { get; } = new List<IParameter>();

        [XmlIgnore()]
        public IEnumerable<Parameter> ParametersList => this.Parameters.Values;

        // Non-PG Parameters
        [XmlIgnore()]
        public IEnumerable<IParameter> PropertyList => this.Properties;

        [XmlIgnore()]
        public IEnumerable<SetterProperty> SetterList => this.Properties.OfType<SetterProperty>();


        public decimal TargetPackageVersion { get; set; }

        // For the System Package Info Lookup, we need a proper Package Version, not just a decimal.
        // However, the decimal is only the Set and Patch, we don't know the Build number or Stage.
        // Fortunately the Lookup doesn't need to know the Build or Stage, so we'll be OK with defaulting them,
        // as long as this isn't used improperly for anything else (hence the unwieldy and specific name).
        [XmlIgnore()]
        public PackageVersion TargetPackageVersionForSystemPackageInfoLookup
        {
            get
            {
                var target = this.TargetPackageVersion.ToString().Split( '.' );
                if ( ushort.TryParse( target[0], out ushort set ) )
                {
                    if ( target.Length == 1 )
                    {
                        return new PackageVersion( set, 0 );
                    }
                    else if ( ( target.Length == 2 ) &&
                              byte.TryParse( target[1], out byte patch ) )
                    {
                        return new PackageVersion( set, patch );
                    }
                }

                // Failed to Parse
                return null;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public IParameter GetParameter( string parameterPG, string parameterField, string layoutLocation, ParameterInstance instance = ParameterInstance.None )
        {
            IParameter matchingParameter = null;

            var fieldName = parameterField.RemoveWhitespaceAndPunctuation();
            if ( string.IsNullOrEmpty( layoutLocation ) )
            {
                layoutLocation = null;
            }

            // Need a Field to match to a Parameter
            if ( !string.IsNullOrEmpty( parameterField ) )
            {
                // Empty PG fields could be a Property - they don't have PGs
                if ( string.IsNullOrEmpty( parameterPG ) )
                {
                    matchingParameter = this.PropertyList.FirstOrDefault( f => ( f.FieldName == fieldName ) &&
                                                                               ( f.LayoutLocation == layoutLocation ) );
                }
                else
                {
                    var (PGN, FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( parameterPG.RemoveWhitespaceAndPunctuation(),
                                                                          parameterField.RemoveWhitespaceAndPunctuation() );

                    if ( ( PGN != 0 ) &&
                         ( FieldNo != 0 ) )
                    {
                        matchingParameter = this.FindParameter( PGN, FieldNo, layoutLocation, instance );

                        if ( ( matchingParameter is null ) &&
                              !string.IsNullOrEmpty( layoutLocation ) )
                        {
                            // Could be a NumericArrayParameter
                            if ( this.FindParameter( PGN, FieldNo, null, instance ) is NumericArrayParameter arrayParameter )
                            {
                                matchingParameter = arrayParameter.GetElementProxy( layoutLocation );
                            }
                        }
                    }
                    else
                    {
                        Record.Error( $"Failed to match requested Parameter: {parameterPG}:{parameterField} at {layoutLocation} to an existing Parameter or Property", "SystemLayout" );
                        matchingParameter = null;
                    }
                }
            }
            else
            {
                Record.Error( $"No Given Field for Parameter: {parameterPG} at {layoutLocation}", "SystemLayout" );
                matchingParameter = null;
            }

            return matchingParameter;
        }

        public IParameter GetProperty( string parameterField, string layoutLocation = null )
        {
            return this.GetParameter( null, parameterField, layoutLocation );
        }


        public IParameter FindParameterWithLocationTolerance( PGNumber pgn, uint fieldNumber, string layoutLocation, ParameterInstance instance )
        {
            var parameter = this.FindParameter( pgn, fieldNumber, layoutLocation, instance );

            // Didn't get it, try for Non-Instanced version
            if ( parameter == null )
            {
                parameter = this.FindParameter( pgn, fieldNumber, layoutLocation, Types.HJTypes.ParameterInstance.None );
            }

            // Didn't get it, try for No-layoutLocation version
            if ( parameter == null )
            {
                parameter = this.FindParameter( pgn, fieldNumber, string.Empty, Types.HJTypes.ParameterInstance.None );
            }

            return parameter;
        }

        public IParameter FindParameterWithLocationTolerance( string pg, string field, string layoutLocation, ParameterInstance instance )
        {
            var parameter = this.GetParameter( pg, field, layoutLocation, instance );

            // Didn't get it, try for Non-Instanced version
            if ( parameter == null )
            {
                parameter = this.GetParameter( pg, field, layoutLocation, Types.HJTypes.ParameterInstance.None );
            }

            // Didn't get it, try for No-layoutLocation version
            if ( parameter == null )
            {
                parameter = this.GetParameter( pg, field, string.Empty, Types.HJTypes.ParameterInstance.None );
            }

            return parameter;
        }

        public IParameter FindParameter( PGNumber pgn, uint fieldNumber, string layoutLocation, ParameterInstance instance = ParameterInstance.None )
        {
            if ( string.IsNullOrEmpty( layoutLocation ) )
            {
                layoutLocation = null;
            }

            return this.ParametersList.FirstOrDefault( param => ( param.Key.PGN == pgn ) &&
                                                                ( param.Key.FieldNum == fieldNumber ) &&
                                                                ( param.LayoutLocation == layoutLocation ) &&
                                                                ( param.Instance == instance ) ) as IParameter;
        }

        public IParameter FindParameter( PGNumber pgn, string fieldName, string layoutLocation, ParameterInstance instance = ParameterInstance.None )
        {
            var metaData = AVX3ProtocolMap.GetFieldMetaData( pgn );
            var field = metaData.FirstOrDefault( f => f.Name == fieldName.RemoveWhitespaceAndPunctuation() );

            return this.FindParameter( pgn, field.FieldNo, layoutLocation, instance );
        }

        public IEnumerable<Parameter> FindParameters( PGNumber pgn, uint fieldNum, ParameterInstance instance )
        {
            return this.ParametersList.Where( p => p.PGN == pgn && p.FieldNum == fieldNum && p.Instance == instance );
        }

        public IEnumerable<Parameter> FindParameters( PGNumber pgn, uint fieldNum )
        {
            return this.ParametersList.Where( p => p.PGN == pgn && p.FieldNum == fieldNum );
        }

        public Parameter FindParameter( PGNumber pgn, uint fieldNumber, ParameterInstance instance, DesignReference designReference, uint nodeNumber )
        {
            return this.ParametersList.FirstOrDefault( p => p.PGN == pgn &&
                                                            p.FieldNum == fieldNumber &&
                                                            p.Instance == instance &&
                                                            p.PlacementExists( designReference, nodeNumber ) );
        }

        // Sensor name should match the Field name from ParameterDefinitions2.xml
        public bool SensorIsFitted( PropulsionLineLocation location, string sensorName )
        {
            string layoutLocation = SystemLayout.GenerateLayoutLocation( location );
            var sensor = this.GetParameter( null, sensorName, layoutLocation );

            return ( sensor.IntendedValue.RemoveWhitespaceAndPunctuation() != "NotFitted" );
        }
    }
}
