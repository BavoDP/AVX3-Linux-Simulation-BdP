using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml;
using System.Text;
using System.Threading.Tasks;
using HamJet.Data.Utilities;
using System.IO;
using HamJet.Diagnostics.App;

namespace HamJet.Models.Support
{
    public static class ParameterDefaults
    {
        private const bool _Trace = false;
        private const string Category = "ParameterDefaults";
        private static Dictionary<(string PGName, string FieldName), XmlElement> _parameterDefinitionsDictionary;

        public static bool Initialise(string filename)
        {
            _parameterDefinitionsDictionary = ParameterDefaults.LoadParameterDefaults(filename);
            return _parameterDefinitionsDictionary != null;
        }

        public static BaseNumericType NumericDefault<T, TEnum>(string pg, string field, bool isNumericArrayParameter=false) where TEnum : struct where T : BaseNumericType, new()
        {
            BaseNumericType defaultValue = new T();

            if ( _parameterDefinitionsDictionary == null )
            {
                Record.Error( $"No parameter defaults loaded", Category, outputToDebug: _Trace );
                TEnum defaultEnumValue = EnumHelpers.DeserialiseValueName<TEnum>( "Error" );
                defaultValue.BaseValue = System.Convert.ToInt64( defaultEnumValue );
                return defaultValue;
            }
            XmlElement parameterDefinitionXML = _parameterDefinitionsDictionary.TryGetValue( (pg, field), out XmlElement parameterDefinition ) ? parameterDefinition : null;

            if ( parameterDefinitionXML != null )
            {
                string stringDefault = parameterDefinitionXML.GetAttribute( "Default" );

                if ( isNumericArrayParameter )
                {
                    // Numeric Array Parameter defaults are decoded in the same way as Numeric Parameters but need further string operations
                    int index = stringDefault.IndexOf( ",..." );
                    string arrayDefault = stringDefault.Substring( 0, index );
                    stringDefault = arrayDefault;
                }

                // DeserialiseValueName returns False if it's not a known enum value
                if ( !EnumHelpers.DeserialiseValueName<TEnum>( stringDefault, out TEnum defaultEnumValue ) )
                {
                    if ( double.TryParse( stringDefault, out double doubleResult ) )
                    {
                        defaultValue.Value = doubleResult;
                    }
                    else
                    {
                        // We've failed to decode the default value as an enum string or as a double
                        defaultEnumValue = EnumHelpers.DeserialiseValueName<TEnum>( "Error" );
                        defaultValue.BaseValue = System.Convert.ToInt64( defaultEnumValue );
                        Record.Error( $"{pg} {field} unable to be decoded as a NumericParameter", Category, outputToDebug: _Trace );
                    }
                }
                else
                {
                    // DeserialiseValueName returned True - it's a known enum value
                    defaultValue.BaseValue = System.Convert.ToInt64( defaultEnumValue );
                }
            }
            else
            {
                // We've failed to find the parameter definition for this parameter
                TEnum defaultEnumValue = EnumHelpers.DeserialiseValueName<TEnum>( "Error" );
                defaultValue.BaseValue = System.Convert.ToInt64( defaultEnumValue );

                Record.Error( $"Unable to find parameter definition for {pg} {field}", Category, outputToDebug: _Trace );
            }
            return defaultValue;
        }

        public static bool BooleanDefault( string pg, string field )
        {
            if ( _parameterDefinitionsDictionary == null )
            {
                Record.Error( $"No parameter defaults loaded", Category, outputToDebug: _Trace );
                return false;
            }
            XmlElement parameterDefinitionXML = _parameterDefinitionsDictionary.TryGetValue( (pg, field), out XmlElement parameterDefinition ) ? parameterDefinition : null;

            bool boolDefault;

            if ( parameterDefinitionXML != null )
            {
                string stringDefault = parameterDefinitionXML.GetAttribute( "Default" );

                if ( !Boolean.TryParse( stringDefault, out boolDefault ) )
                {
                    // default bool is False (C#)
                    boolDefault = false;
                    Record.Error( $"{pg} {field} unable to be decode [{stringDefault}] as a BooleanParameter", Category, outputToDebug: _Trace );
                }
            }
            else
            {
                // We've failed to find the parameter definition for this parameter
                boolDefault = false;

                Record.Error( $"Unable to find parameter definition for {pg} {field}", Category, outputToDebug: _Trace );
            }
            return boolDefault;
        }

        public static TEnum EnumDefault<TEnum>( string pg, string field ) where TEnum : struct
        {
            TEnum defaultValue;

            if ( _parameterDefinitionsDictionary == null )
            {
                Record.Error( $"No parameter defaults loaded", Category, outputToDebug: _Trace );
                // PENDING: Is this the correct error value for an Enum?
                defaultValue = default;
                return defaultValue;
            }
            XmlElement parameterDefinitionXML = _parameterDefinitionsDictionary.TryGetValue( (pg, field), out XmlElement parameterDefinition ) ? parameterDefinition : null;

            if ( parameterDefinitionXML != null )
            {
                string stringDefault = parameterDefinitionXML.GetAttribute( "Default" );
                // DeserialiseValueName returns False if it's not a known enum value
                if ( !EnumHelpers.DeserialiseValueName<TEnum>( stringDefault, out TEnum defaultEnumValue ) )
                {
                    // We've failed to decode the default value as an enum string
                    // PENDING: Is this the correct error value for an Enum?
                    defaultValue = default;
                    Record.Error( $"{pg} {field} unable to be decoded as an EnumParameter", Category, outputToDebug: _Trace );
                }
                else
                {
                    // DeserialiseValueName returned True - it's a known enum value
                    defaultValue = defaultEnumValue;
                }
            }
            else
            {
                // We've failed to find the parameter definition for this parameter
                // PENDING: Is this the correct error value for an Enum?
                defaultValue = default;

                Record.Error( $"Unable to find the parameter definition for {pg} {field}", Category, outputToDebug: _Trace );
            }
            return defaultValue;
        }

        //Setter properties never have an associated PG
        public static TEnum SetterPropertyDefault<TEnum>( string field ) where TEnum : struct
        {
            TEnum defaultValue;

            if ( _parameterDefinitionsDictionary == null )
            {
                Record.Error( $"No parameter defaults loaded", Category, outputToDebug: _Trace );
                // PENDING: Is this the correct error value for an Enum?
                defaultValue = default;
                return defaultValue;
            }
            XmlElement parameterDefinitionXML = _parameterDefinitionsDictionary.TryGetValue( ("", field), out XmlElement parameterDefinition ) ? parameterDefinition : null;

            if ( parameterDefinitionXML != null )
            {
                string stringDefault = parameterDefinitionXML.GetAttribute( "Default" );

                if ( stringDefault == "" )
                {
                    // If the default attribute is empty, a default value has not been defined in the parameter definitions
                    // All setter property enum values have a NotFitted value
                    defaultValue = EnumHelpers.DeserialiseValueName<TEnum>( "NotFitted" );
                }
                else if ( !EnumHelpers.DeserialiseValueName<TEnum>( stringDefault, out TEnum defaultEnumValue ) )
                {
                    // DeserialiseValueName returns False if it's not a known enum value
                    // We've failed to decode the default value as an enum string
                    // PENDING: Is this the correct error value for an Enum?
                    defaultValue = default;
                    Record.Error( $"{field} unable to be decoded as a Setter Property", Category, outputToDebug: _Trace );
                }
                else
                {
                    // DeserialiseValueName returned True - it's a known enum value
                    defaultValue = defaultEnumValue;
                }
            }
            else
            {
                // We've failed to find the parameter definition for this parameter
                // All setter enum values have a NotFitted value
                defaultValue = EnumHelpers.DeserialiseValueName<TEnum>( "NotFitted" );

                Record.Error( $"Unable to find the parameter definition for {field}", Category, outputToDebug: _Trace );
            }
            return defaultValue;
        }

        public static ulong UnsignedNumericDefault( string pg, string field )
        {
            // 0 is the lowest possible unsigned int value
            ulong defaultValue = 0;
            if ( _parameterDefinitionsDictionary == null )
            {
                Record.Error( $"No parameter defaults loaded", Category, outputToDebug: _Trace );
                return defaultValue;
            }
            XmlElement parameterDefinitionXML = _parameterDefinitionsDictionary.TryGetValue( (pg, field), out XmlElement parameterDefinition ) ? parameterDefinition : null;

            if ( parameterDefinitionXML != null )
            {
                string stringDefault = parameterDefinitionXML.GetAttribute( "Default" );

                if ( UInt64.TryParse( stringDefault, out UInt64 uintValue ) )
                {
                    defaultValue = uintValue;
                }
                else
                {
                    // We've failed to decode the default value as an unsigned number - leave set to minimum UInt64 value
                    Record.Error( $"{pg} {field} unable to be decoded as an UnsignedNumericParameter", Category, outputToDebug: _Trace );
                }
            }
            else
            {
                // We've failed to find the parameter definitions for this parameter - leave set to minimum UInt64 value
                Record.Error( $"Unable to find the parameter definition for {pg} {field}", Category, outputToDebug: _Trace );
            }
            return defaultValue;
        }

        public static bool BooleanPropertyDefault( string field )
        {
            return BooleanDefault( "", field );
        }

        public static TEnum EnumPropertyDefault<TEnum>( string field ) where TEnum : struct
        {
            return EnumDefault<TEnum>( "", field );
        }

        private static Dictionary<(string PGName, string FieldName), XmlElement> LoadParameterDefaults( string filename )
        {
            try
            {
                XmlReader xmlReader = XmlReader.Create( filename );
                var parameterDefinitions = new XmlDocument();
                parameterDefinitions.Load( xmlReader );

                return parameterDefinitions.SelectNodes( "/AVXParameterDefinitions/*" )
                                                                  .Cast<XmlElement>()
                                                                  .ToDictionary( e => (( e.Attributes["PG"]?.Value?.RemoveWhitespaceAndPunctuation() ?? "" ), e.Attributes["Field"].Value.RemoveWhitespaceAndPunctuation()), e => e );
            }
            catch ( FileNotFoundException )
            {
                Record.Error( $"Error loading Parameter Definitions (RepositoryPathsLookup.ParameterDefinitionsPath) - File not found", Category, outputToDebug: _Trace );
            }
            catch ( Exception e )
            {
                Record.Error( $"Error loading Parameter Defaults dictionary", Category, outputToDebug: _Trace );
                Record.Exception( e );
            }
            return null;
        }
    }
}
