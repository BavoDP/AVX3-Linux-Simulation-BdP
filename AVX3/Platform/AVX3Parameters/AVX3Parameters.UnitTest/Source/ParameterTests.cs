using System.Xml;
using System.Xml.Schema;
using System.Text.RegularExpressions;
using System.Text;

using HamJet.Data.Utilities;

namespace HamJet.Data.AVX3Parameters.UnitTest
{
    [TestClass]
    public class ParameterTests
    {
        private enum XMLValidationTestResult
        {
            Passed,
            Failed,
            NotRun,
        };

        private const string _ParameterDefinitionsFile = "ParameterDefinitions2.xml";
        private const string _ParameterDefinitionsSchemaFile = "ParameterDefinitions2.xsd";
        private const string _ParameterDefinitionsPath = @"..\..\Platform\AVX3ParameterDefinitions\ParameterDefinitions2.xml";
        private const string _ParameterDefinitionsSchemaPath = @"..\..\Platform\AVX3ParameterDefinitions\ParameterDefinitions2.xsd";

        private const string _ParameterViewDefinitionsPath = @"..\..\Platform\AVX3ParameterDefinitions\ParameterViewDefinitions.xml";
        private const string _ParameterViewDefinitionsSchemaPath = @"..\..\Platform\AVX3ParameterDefinitions\ParameterViewDefinitions.xsd";

        private const string _NodeParameterPGsPath = @"..\..\Platform\AVX3ParameterDefinitions\NodeParameterPGs.xml";
        private const string _NodeParameterPGsSchemaPath = @"..\..\Platform\AVX3ParameterDefinitions\NodeParameterPGs.xsd";

        private const string _AVX3ProtocolDefinitionPath = @"..\..\Platform\AVX3Protocol\Definitions\Protocol.xml";


        // NOTE: This needs to be set to NotRun at the start of every test
        private XMLValidationTestResult _lastTestResult = XMLValidationTestResult.NotRun;

        ///////////////////////////////////////////////////////////////////////
        // Utility Methods
        ///////////////////////////////////////////////////////////////////////

        private static XmlDocument OpenDocument( string path, XmlReaderSettings settings = null )
        {
            XmlReader xmlReader = settings == null ? XmlReader.Create( path ) : XmlReader.Create( path, settings );
            var doc = new XmlDocument();
            doc.Load( xmlReader );
            return doc;
        }


        private static IEnumerable<XmlElement> GetAllDefinedParameterElements()
        {
            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            return defDoc.SelectNodes( "/AVXParameterDefinitions/*[contains(name(),\'Parameter')]" )
                         .Cast<XmlElement>();
        }

        private static IEnumerable<XmlElement> GetAllDefinedElements()
        {
            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            return defDoc.SelectNodes( "/AVXParameterDefinitions/*[contains(name(),\'Parameter') or contains(name(),\'Property') ]" )
                         .Cast<XmlElement>();
        }

        private static IEnumerable<XmlElement> GetAllDefinedPropertyElements()
        {
            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            return defDoc.SelectNodes( "/AVXParameterDefinitions/*[contains( name(), 'Property' )]" )
                         .Cast<XmlElement>();
        }


        private static IEnumerable<XmlElement> GetAllDefinedParameterViewElements()
        {
            var viewDefDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            return viewDefDoc.SelectNodes( $"/AVXParameterViews//Parameter" ).Cast<XmlElement>();
        }

        // This returns the subset of protocol PGN elements that are used for Parameter PGs (i.e. the 'System Parameters' collection)
        private static IEnumerable<XmlElement> GetProtocolPGNElements()
        {
            var protocolDoc = OpenDocument( "Protocol.xml" );
            return protocolDoc.SelectNodes( $"/protocol/collection[@name='System Parameters']/pgn" ).Cast<XmlElement>();
        }

        private static IEnumerable<XmlElement> GetAllNodeParameterPGElements()
        {
            var nodeParameterPGDoc = OpenDocument( "NodeParameterPGs.xml" );
            return nodeParameterPGDoc.SelectNodes( $"/package//pg" ).Cast<XmlElement>();
        }


        /// <summary>
        /// Method to use as a validation callback when expecting successful XML validation
        /// </summary>
        private void ExpectPassValidationEventCallback( object sender, ValidationEventArgs e )
        {
            Console.WriteLine( $"XML Validation: {e.Severity}: {e.Message}" );

            switch ( e.Severity )
            {
                case XmlSeverityType.Error:
                case XmlSeverityType.Warning:
                    _lastTestResult = XMLValidationTestResult.Failed;
                    break;

                default:
                    _lastTestResult = XMLValidationTestResult.Passed;
                    break;
            }

            Assert.AreEqual( XMLValidationTestResult.Passed, _lastTestResult );
        }


        /// <summary>
        /// Method to use as a validation callback when expecting a failure to validate the XML
        /// </summary>
        private void ExpectFailValidationEventCallback( object sender, ValidationEventArgs e )
        {
            Console.WriteLine( $"XML Validation: {e.Severity}: {e.Message}" );

            switch ( e.Severity )
            {
                case XmlSeverityType.Error:
                case XmlSeverityType.Warning:
                    _lastTestResult = XMLValidationTestResult.Failed;
                    break;

                default:
                    _lastTestResult = XMLValidationTestResult.Passed;
                    break;
            }

            Assert.AreEqual( XMLValidationTestResult.Failed, _lastTestResult );
        }


        ///////////////////////////////////////////////////////////////////////
        // Parameter Definition Tests
        ///////////////////////////////////////////////////////////////////////

        // This isn't actually a test - it's used to output a list of all Parameters for a set of packages
        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        public void DummyTestExportPackageParameters()
        {
            // This should remain false in all committed versions - only use for outputting text
            bool doExport = false;

            if ( doExport )
            {
                decimal[] packageVersions = { 16m, 18m, 19m, 20m };
                decimal lastpackageVersion = 15m;

                var allParameterElements = GetAllDefinedParameterElements();
                var definedParameterViewElements = GetAllDefinedParameterViewElements();
                var allPropertyElements = GetAllDefinedPropertyElements();

                // Log all the package versions we're looking for
                Array.ForEach( packageVersions, p => Console.WriteLine( $"Included Package: {p}" ) );
                // Log the last package version
                Console.WriteLine( $"Last Package: {lastpackageVersion}" );

                // All of the removed Parameters are the Parameters with a LackPackage version of the last package
                var removedParameterElements = allParameterElements.Where( e =>
                {
                    decimal lastPackage = 0m;
                    var eLastPackage = e.GetAttribute( "LastPackage" );
                    try
                    {
                        lastPackage = Convert.ToDecimal( eLastPackage );
                    }
                    catch ( Exception )
                    {
                    }

                    return ( lastpackageVersion == lastPackage );
                }
                );

                Console.WriteLine( "-------------------------------------------------------------------------------------" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );
                Console.WriteLine( $"Removed Parameters" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );

                foreach ( var removedParameterElement in removedParameterElements )
                {
                    var pg = removedParameterElement.GetAttribute( "PG" );
                    var field = removedParameterElement.GetAttribute( "Field" );

                    Console.WriteLine( "-------------------------------------------------------------------------------------" );
                    Console.WriteLine( $"Parameter: {field}" );
                    Console.WriteLine( $"PG: {pg}" );
                }

                Console.WriteLine( "-------------------------------------------------------------------------------------" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );
                Console.WriteLine( $"Added Properties" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );

                foreach ( var propertyElement in allPropertyElements )
                {
                    // Find all Property elements with a FirstPackage attribute that is in
                    // the list of queried package versions
                    var package = propertyElement.GetAttribute( "FirstPackage" );

                    if ( packageVersions.Contains( Convert.ToDecimal( package ) ) )
                    {
                        var field = propertyElement.GetAttribute( "Field" );

                        // Pull the Description if it has one
                        var lines = propertyElement.GetElementsByTagName( "Description" )
                                                    .Cast<XmlElement>()
                                                    .Select( e => e.InnerText );

                        string parameterDescription = string.Join( Environment.NewLine, lines );

                        // Pull the value description if it has one
                        lines = propertyElement.GetElementsByTagName( "ValueDescription" )
                                                .Cast<XmlElement>()
                                                .Select( e => e.InnerText );

                        string valueDescription = string.Join( Environment.NewLine, lines );

                        // Find out if the Property is defined in the view definitions -
                        // This is a guide as to what Parameters are visible or otherwise set by Properties/Setters
                        // But not 100% as some Parameters/Measurements exist as editable on other screens
                        bool isInView = definedParameterViewElements.Any( e => e.GetAttribute( "Field" ) == field );

                        Console.WriteLine( "-------------------------------------------------------------------------------------" );
                        Console.WriteLine( $"Property: {field}" );
                        Console.WriteLine( $"Description: {parameterDescription}" );
                        Console.WriteLine( $"ValueDescription: {valueDescription}" );
                        Console.WriteLine( $"In Parameter View Defs: {isInView}" );
                    }
                }

                Console.WriteLine( "-------------------------------------------------------------------------------------" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );
                Console.WriteLine( $"Added Parameters" );
                Console.WriteLine( $"+++++++++++++++++++++++++++++++" );

                foreach ( var parameterElement in allParameterElements )
                {
                    // Find all Parameter elements with a FirstPackage attribute that is in
                    // the list of queried package versions
                    var package = parameterElement.GetAttribute( "FirstPackage" );

                    if ( packageVersions.Contains( Convert.ToDecimal( package ) ) )
                    {
                        var pg = parameterElement.GetAttribute( "PG" );
                        var field = parameterElement.GetAttribute( "Field" );

                        // Pull the Description if it has one
                        var lines = parameterElement.GetElementsByTagName( "Description" )
                                                    .Cast<XmlElement>()
                                                    .Select( e => e.InnerText );

                        string parameterDescription = string.Join( Environment.NewLine, lines );

                        // Pull the value description if it has one
                        lines = parameterElement.GetElementsByTagName( "ValueDescription" )
                                                .Cast<XmlElement>()
                                                .Select( e => e.InnerText );

                        string valueDescription = string.Join( Environment.NewLine, lines );

                        // Find out if the Parameter is defined in the view definitions -
                        // This is a guide as to what Parameters are visible or otherwise set by Properties/Setters
                        // But not 100% as some Parameters/Measurements exist as editable on other screens
                        bool isInView = definedParameterViewElements.Any( e => ( e.GetAttribute( "Field" ) == field ) &&
                                                                               ( e.GetAttribute( "PG" ) == pg ) );

                        Console.WriteLine( "-------------------------------------------------------------------------------------" );
                        Console.WriteLine( $"Package: {package}" );
                        Console.WriteLine( $"Parameter: {field}" );
                        Console.WriteLine( $"PG: {pg}" );
                        Console.WriteLine( $"Description: {parameterDescription}" );
                        Console.WriteLine( $"ValueDescription: {valueDescription}" );
                        Console.WriteLine( $"In Parameter View Defs: {isInView}" );
                    }
                }
            }

            // Always OK
#pragma warning disable MSTEST0032 // Assertion condition is always true
            Assert.IsTrue( true );
#pragma warning restore MSTEST0032 // Assertion condition is always true
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsSchemaPath )]
        public void TestParameterDefinitionsValidates()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( _ParameterDefinitionsSchemaFile );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            defDoc.Schemas.Add( schema );
            defDoc.Validate( new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsSchemaPath )]
        public void TestParameterDefinitionsIncorrectAttributeFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( _ParameterDefinitionsSchemaFile );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            defDoc.Schemas.Add( schema );

            // Add an Element with an unexpected Attribute
            var testElement = defDoc.CreateElement( "ValueParameter" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var notpgAttribute = defDoc.CreateAttribute( "UnexpectedAttribute" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            pgAttribute.Value = "TestPG";
            notpgAttribute.Value = "TestUnexpectedAttribute";
            fieldAttribute.Value = "TestField";
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( notpgAttribute );
            testElement.Attributes.Append( fieldAttribute );
            defDoc.DocumentElement.AppendChild( testElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsSchemaPath )]
        public void TestParameterDefinitionsMissingPGFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( _ParameterDefinitionsSchemaFile );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            defDoc.Schemas.Add( schema );

            // Add an Element with no PG Attribute
            var testElement = defDoc.CreateElement( "ValueParameter" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            fieldAttribute.Value = "FakeField";
            testElement.Attributes.Append( fieldAttribute );
            defDoc.DocumentElement.AppendChild( testElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsSchemaPath )]
        public void TestParameterDefinitionsMissingFieldFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( _ParameterDefinitionsSchemaFile );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            defDoc.Schemas.Add( schema );

            // Add an Element with no Field Attribute
            var testElement = defDoc.CreateElement( "ValueParameter" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            pgAttribute.Value = "TestPG";
            testElement.Attributes.Append( pgAttribute );
            defDoc.DocumentElement.AppendChild( testElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsSchemaPath )]
        public void TestUnsupportedParameterDefinitionFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( _ParameterDefinitionsSchemaFile );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( _ParameterDefinitionsFile );
            defDoc.Schemas.Add( schema );

            // Add a Element name with an unsupported Name
            var testElement = defDoc.CreateElement( "UnsupportedElement" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            pgAttribute.Value = "TestPG";
            fieldAttribute.Value = "TestField";
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( fieldAttribute );
            defDoc.DocumentElement.AppendChild( testElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestNoDuplicateParameterDefinitionsExist()
        {
            var allParameterElements = GetAllDefinedParameterElements();

            bool duplicateFound = false;

            foreach ( var element in allParameterElements )
            {
                var pg = element.GetAttribute( "PG" );
                var field = element.GetAttribute( "Field" );

                if ( allParameterElements.Where( e => ( e.GetAttribute( "PG" ) == pg ) &&
                                                      ( e.GetAttribute( "Field" ) == field ) )
                                         .Count() > 1 )
                {
                    duplicateFound = true;
                    Console.WriteLine( $"Duplicate PG Definition Found for PG: {pg}, Field: {field}" );
                }
            }

            Assert.IsFalse( duplicateFound );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestJetAnchorDesignDefaults()
        {
            AssertDefinitionDefault( "", "ACU Orientation", "NotSet" );

            AssertDefinitionDefault( "Advanced Control", "Maximum JETanchor Surge Velocity", "2.0" );
            AssertDefinitionDefault( "Vessel Control", "Settle Timeout", "4.5" );
            AssertDefinitionDefault( "Advanced Control", "Net Rotational Velocity Limit", "0.9" );
            AssertDefinitionDefault( "Advanced Control", "Position Jump Limit", "15" );
            AssertDefinitionDefault( "Advanced Control", "Heading Jump Limit", "30" );
            AssertDefinitionDefault( "Advanced Control", "Anti Sway Position Kp", "0.0" );
            AssertDefinitionDefault( "Advanced Control", "Controller Envelope Proportion", "1" );
            AssertDefinitionDefault( "Advanced Control", "GPS Major Event Recovery Time", "60" );
            AssertDefinitionDefault( "Advanced Control", "GPS Minor Event Recovery Time", "15" );
            AssertDefinitionDefault( "Advanced Control", "GPS HDOP Limit", "2.5" );
            AssertDefinitionDefault( "Advanced Control", "Full Thrust Steering Allocation Limiter Margin", "NotFitted" );
            AssertDefinitionDefault( "Advanced Control", "Low Speed Mode Maximum Velocity", "4" );
            AssertDefinitionDefault( "Advanced Control", "High Speed Mode Minimum Velocity", "3" );
            AssertDefinitionDefault( "Advanced Control", "Maximum Sway Velocity", "0.65" );
            AssertDefinitionDefault( "Advanced Control", "Maximum Yaw Velocity", "0.3" );
            AssertDefinitionDefault( "Advanced Control", "Maximum Surge Ahead Velocity", "2.0" );
            AssertDefinitionDefault( "Advanced Control", "Maximum Surge Astern Velocity", "2.0" );

            AssertDefinitionDefault( "Advanced Controller Interface", "Latitude Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Longitude Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "North Velocity Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "East Velocity Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Roll Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Pitch Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Yaw Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Roll Velocity Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Pitch Velocity Delay", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Yaw Velocity Delay", "0" );

            AssertDefinitionDefault( "Vessel Control", "Surge Stationary Limit", "0" );
            AssertDefinitionDefault( "Vessel Control", "Sway Stationary Limit", "0" );
            AssertDefinitionDefault( "Vessel Control", "Yaw Stationary Limit", "0" );
            AssertDefinitionDefault( "Advanced Control Gain", "Position Kp", "0" );
            AssertDefinitionDefault( "Advanced Control Gain", "Rate Kp", "0" );
            AssertDefinitionDefault( "Advanced Control Gain", "Rate Ki", "0" );
            AssertDefinitionDefault( "Advanced Control Gain", "Rate Kaw", "0.01" );
            AssertDefinitionDefault( "Advanced Control Gain", "Rate Kfftb", "1.0" );
            AssertDefinitionDefault( "Advanced Control Gain", "Rate Kff", "1.0" );

            AssertDefinitionDefault( "Advanced Controller Interface", "Roll Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Pitch Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Roll Velocity Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "Pitch Velocity Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "North Velocity Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Controller Interface", "East Velocity Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Set Point Surge Filter Time Constant", "0.25" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Set Point Sway Filter Time Constant", "0.5" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Set Point Yaw Filter Time Constant", "0.25" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Velocity Surge Filter Time Constant", "0.25" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Velocity Sway Filter Time Constant", "0.5" );
            AssertDefinitionDefault( "Advanced Control", "Vessel Velocity Yaw Filter Time Constant", "0.25" );
            AssertDefinitionDefault( "Advanced Control", "Three Axis Input Surge Filter Time Constant", "0.5" );
            AssertDefinitionDefault( "Advanced Control", "Three Axis Input Sway Filter Time Constant", "0.5" );
            AssertDefinitionDefault( "Advanced Control", "Three Axis Input Yaw Filter Time Constant", "0.5" );
            AssertDefinitionDefault( "Advanced Control", "Standard Input Surge Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Control", "Standard Input Sway Filter Time Constant", "0" );
            AssertDefinitionDefault( "Advanced Control", "Standard Input Yaw Filter Time Constant", "0" );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestDefinedParametersExistForParameterPGFields()
        {
            bool missingDefinitions = false;

            var protocolPGNs = GetProtocolPGNElements();
            var allParameterElements = GetAllDefinedParameterElements();

            foreach ( var pgn in protocolPGNs )
            {
                var pgName = pgn.GetAttribute( "name" );

                var fields = pgn.SelectNodes( "field|array" ).OfType<XmlElement>();
                foreach ( var field in fields )
                {
                    var fieldName = field.GetAttribute( "name" );
                    var haveMatchingParameter = allParameterElements.Where( pg => pg.GetAttribute( "PG" ) == pgName &&
                                                                                  pg.GetAttribute( "Field" ) == fieldName ).Any();
                    if ( !haveMatchingParameter )
                    {
                        Console.WriteLine( $"Unable to find Parameter Definition for PG='{pgName}' Field='{fieldName}'" );
                        missingDefinitions = true;
                    }
                }
            }
            Assert.IsFalse( missingDefinitions );
        }

        // These are here for an easy, cheap and concise way of ensuring the (otherwise unused) type assemblies are loaded,
        // so the following GetType() calls work
#pragma warning disable IDE0044 // Add readonly modifier
#pragma warning disable IDE0052 //  Un-used member
        private Type test = typeof( HamJet.Types.HJTypes.AccelerationBipolar );
        private Type test2 = typeof( HamJet.Types.AVX3Types.AlertState );
        private Type test3 = typeof( HamJet.Types.NMEA0183Types.AngleDegreesBipolarHighLongish );
        private Type test4 = typeof( HamJet.Types.XCTypes.Address );
#pragma warning restore IDE0044 // Add readonly modifier
#pragma warning restore IDE0052 // Un-used member
        public static Type GetParameterType( string typeName )
        {
            // Remove the commas, whitespace, and '-'
            typeName = Regex.Replace( typeName, @"[, -]", "" );
            // Replace the '::' with '.'
            var parts = Regex.Split( typeName, @"::" );
            if ( parts.Length != 2 )
            {
                return null;
            }
            switch ( parts[0] )
            {
                case "HJTypes":
                    return Type.GetType( $"HamJet.Types.HJTypes.{parts[1]}, HamJet.Types.HJ.v1" );
                case "AVX3Types":
                    return Type.GetType( $"HamJet.Types.AVX3Types.{parts[1]}, HamJet.Types.AVX3.v2" );
                case "NMEA0183Types":
                    return Type.GetType( $"HamJet.Types.NMEA0183Types.{parts[1]}, HamJet.Types.NMEA0183.v1" );
                case "XCTypes":
                    return Type.GetType( $"HamJet.Types.XCTypes.{parts[1]}, HamJet.Types.XC.v1" );
                default:
                    Console.WriteLine( $"Unknown types library '{parts[0]}'" );
                    return null;
            }
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestDefinedParametersHaveCorrectType()
        {
            bool badDefinition = false;

            var protocolPGNs = GetProtocolPGNElements();
            var allParameterElements = GetAllDefinedParameterElements();

            foreach ( var definition in allParameterElements )
            {
                var pgName = definition.GetAttribute( "PG" );
                var fieldName = definition.GetAttribute( "Field" );

                var protocolPG = protocolPGNs.FirstOrDefault( p => p.GetAttribute( "name" ) == pgName );
                var protocolField = protocolPG?.SelectSingleNode( $"*[@name='{fieldName}']" ) as XmlElement;
                var protocolFieldTypeName = protocolField?.GetAttribute( "type" );
                var protocolFieldType = GetParameterType( protocolFieldTypeName );
                switch ( definition.Name )
                {
                    case "NumericParameter":
                        if ( protocolFieldType is null ||
                             !protocolFieldType.IsSubclassOf(typeof( BaseNumericType ) ) )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a NumericParameter, but has a protocol type of {protocolFieldTypeName}, which is not a descendant of BaseNumericType" );
                            badDefinition = true;
                        }
                        break;
                    case "EnumParameter":
                        if ( !protocolFieldType.IsEnum )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a EnumParameter, but has a protocol type of {protocolFieldTypeName}, which is not an Enum" );
                            badDefinition = true;
                        }
                        break;
                    case "BoolParameter":
                        if ( protocolFieldTypeName != "bool" )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a BoolParameter, but has a protocol type of {protocolFieldTypeName}" );
                            badDefinition = true;
                        }
                        break;
                    case "TextParameter":
                        if ( protocolField.Name != "array" ||
                             protocolFieldTypeName != "u8" )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a TextParameter. The protocol field must be an array element with type='u8' (unsigned, 8-bit)" );
                            badDefinition = true;
                        }
                        break;
                    case "NumericArrayParameter":
                        if ( protocolField.Name != "array" ||
                             protocolFieldTypeName == "u8" )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a NumericArrayParameter. The protocol field must NOT be an array element with type='u8' (unsigned, 8-bit)" );
                            badDefinition = true;
                        }
                        break;
                    case "EnumArrayParameter":
                        if ( protocolField.Name != "array" ||
                             protocolFieldType is null ||
                             !protocolFieldType.IsEnum )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as an EnumArrayParameter. The protocol field must be an array element of a Codegen'd type" );
                            badDefinition = true;
                        }
                        break;
                    case "IPAddressParameter":
                        if ( !( protocolField.Name == "array" && protocolFieldTypeName == "u8" && protocolField.GetAttribute( "count" ) == "4" ) &&
                             !( protocolFieldType == typeof( Types.HJTypes.IPv4Address ) ) )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as an IPAddressParameter. The protocol field must be an array of 4 u8s (unsigned, 8-bit)" );
                            badDefinition = true;
                        }
                        break;
                    case "IPAddressArrayParameter":
                        if ( protocolField.Name != "array" || !( protocolFieldType == typeof( Types.HJTypes.IPv4Address ) ) )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined an IPAddressArrayParameter. The protocol field must be an array of IPv4Address" );
                            badDefinition = true;
                        }
                        break;
                    case "CurveParameter":
                        if ( protocolField.Name != "array" ||
                            !( protocolFieldType.GetFields().Length == 2 ) ||
                            !( protocolFieldType.GetFields().All( f => f.FieldType.IsSubclassOf( typeof( BaseNumericType ) ) ) ) )
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined an CurveParameter. The protocol field must be an array of Pairs of a Codegen'd type" );
                            badDefinition = true;
                        }
                        break;
                    default:
                        {
                            Console.WriteLine( $"'{pgName}'.'{fieldName}' is defined as a {definition.Name}, which is not supported by this unit test" );
                            badDefinition = true;
                        }
                        break;
                }
            }
            Assert.IsFalse( badDefinition );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestParameterDefaultIsAllowed()
        {
            var allParameterElements = GetAllDefinedParameterElements();

            foreach ( var element in allParameterElements )
            {
                var parameterDefault = element.GetAttribute( "Default" );
                var disallowedValues = element.GetAttribute( "Disallowed" ).Split(',').Where( x => x.NullIfEmpty() != null );

                Assert.IsFalse( disallowedValues.Contains( parameterDefault ),
                    $"Default: {parameterDefault} for {element.GetAttribute("PG")}: {element.GetAttribute("Field")} is Disallowed" );

                var ignoreWhitespace = new StringEqualityComparer( x => x.RemoveWhitespace() );
                // If we can't parse it as a double, assume it's an enum and we have to check that it's explicitly allowed
                if ( element.Name == "NumericParameter" &&
                    !double.TryParse( parameterDefault, out _ ) &&
                    element.GetAttribute( "Hidden" ) != "true" )
                {
                    var allowedValues = element.GetAttribute( "AllowEnums" ).Split( ',' ).Where( x => x.NullIfEmpty() != null );
                    Assert.IsTrue( allowedValues.Contains( parameterDefault, ignoreWhitespace ),
                        $"Default: {parameterDefault} for {element.GetAttribute( "PG" )}: {element.GetAttribute( "Field" )} is not Allowed" );
                }
            }
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestParameterDefaultResolvesToIntendedEnumValue()
        {
            // TestParameterDefaultIsAllowed only checks the Default appears in AllowEnums, and it does so
            // ignoring whitespace. That is not enough: enum entries are authored with spaces in the Types
            // definitions (eg <entry name="XCI 1" value="208"/>) but codegen emits them without spaces
            // (eg Address.Values.XCI1), so a Default authored as "XCI 1" passes that test yet fails
            // EnumHelpers.IsEnumValueName at runtime and is then silently scraped into the number 1 by
            // BaseNumericType.BaseValue instead of resolving to 208. See http://hamctl/trac/ticket/10823.
            //
            // This test pushes the authored Default through the real type and asserts it lands on the
            // value the author actually meant.
            var badDefinitions = new List<string>();

            var protocolPGNs = GetProtocolPGNElements();
            var allParameterElements = GetAllDefinedParameterElements();

            foreach ( var definition in allParameterElements )
            {
                if ( definition.GetAttribute( "Hidden" ) == "true" )
                {
                    continue;
                }

                // Only definitions that declare AllowEnums can have an enum name as their Default. Other
                // definitions (eg CurveParameters) use placeholder Defaults that are not enum references.
                if ( definition.GetAttribute( "AllowEnums" ).NullIfEmpty() == null )
                {
                    continue;
                }

                var pgName = definition.GetAttribute( "PG" );
                var fieldName = definition.GetAttribute( "Field" );

                var protocolPG = protocolPGNs.FirstOrDefault( p => p.GetAttribute( "name" ) == pgName );
                var protocolField = protocolPG?.SelectSingleNode( $"*[@name='{fieldName}']" ) as XmlElement;
                var protocolFieldType = GetParameterType( protocolField?.GetAttribute( "type" ) );

                if ( protocolFieldType is null || !protocolFieldType.IsSubclassOf( typeof( BaseNumericType ) ) )
                {
                    // Covered by TestDefinedParametersHaveCorrectType
                    continue;
                }

                var enumType = protocolFieldType.GetNestedType( "Values" );

                if ( enumType is null )
                {
                    continue;
                }

                // Array parameters carry a default per element
                var defaultValues = definition.GetAttribute( "Default" ).Split( ',' )
                                              .Where( x => x.NullIfEmpty() != null );

                foreach ( var defaultValue in defaultValues )
                {
                    // Array parameters use '...' to mean 'remaining elements unspecified'
                    if ( defaultValue.Trim() == "..." )
                    {
                        continue;
                    }

                    // Numeric defaults are free-form values, not enum members
                    if ( double.TryParse( defaultValue, out _ ) )
                    {
                        continue;
                    }

                    if ( !EnumHelpers.IsEnumValueName( defaultValue.RemoveWhitespace(), enumType ) )
                    {
                        badDefinitions.Add( $"'{pgName}'.'{fieldName}' has a Default of '{defaultValue}', which is not a member of {enumType.DeclaringType.Name}.Values" );
                        continue;
                    }

                    var expectedBaseValue = EnumHelpers.EnumLong( defaultValue.RemoveWhitespace(), enumType );

                    var instance = Activator.CreateInstance( protocolFieldType ) as BaseNumericType;
                    instance.SerialisedValue = defaultValue;

                    if ( instance.BaseValue != expectedBaseValue )
                    {
                        badDefinitions.Add( $"'{pgName}'.'{fieldName}' has a Default of '{defaultValue}', which resolves to {instance.BaseValue} rather than {expectedBaseValue}. " +
                                            $"Spell it exactly as the generated enum member (ie '{defaultValue.RemoveWhitespace()}')." );
                    }
                }
            }

            Assert.IsFalse( badDefinitions.Any(),
                            $"{badDefinitions.Count} Parameter Default(s) do not resolve to their intended value:{Environment.NewLine}" +
                            string.Join( Environment.NewLine, badDefinitions ) );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestProtocolPGsExistForAllDefinedParameters()
        {
            var allParameterElements = GetAllDefinedParameterElements();
            var protocolPGNs = GetProtocolPGNElements();

            foreach ( var parameterElement in allParameterElements )
            {
                var parameterPG = parameterElement.GetAttribute( "PG" );

                // match the PG name
                var matchingPGNs = protocolPGNs.Where( pgn => pgn.GetAttribute( "name" ) == parameterPG );

                var matchingPGCount = matchingPGNs.Count();

                if ( matchingPGCount == 0 )
                {
                    Console.WriteLine( $"Unable to find Protocol PG '{parameterPG}' for '{parameterElement.Name}' definition" );
                }
                else if ( matchingPGCount > 1 )
                {
                    Console.WriteLine( $"Too many matching Protocol PGs ('{parameterPG}') for '{parameterElement.Name}' definition. Wtf?" );
                }

                // There can be only one!
                Assert.AreEqual( 1, matchingPGCount );

                var parameterField = parameterElement.GetAttribute( "Field" );

                // Match the field - We want the Element called "field" that has an Attribute
                // called 'name' with a value that matches the defined parameter field
                var matchingPGN = matchingPGNs.First();
                var matchingField = matchingPGN.SelectSingleNode( $"field[@name='{parameterField}']" ) ??
                                    matchingPGN.SelectSingleNode( $"array[@name='{parameterField}']" );

                if ( matchingField == null )
                {
                    Console.WriteLine( $"Unable to find match for Defined Parameter \"{parameterPG}.{parameterField}\" in Protocol PG \"{matchingPGN.GetAttribute( "name" )}\"" );
                }

                Assert.IsNotNull( matchingField );
            }
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestPropertyDefinitionsOrderedAlphabetically()
        {
            var allPropertyElements = GetAllDefinedPropertyElements();

            bool orderingOk = true;

            string lastField = "";
            foreach ( var propertyElement in allPropertyElements )
            {
                var propertyField = propertyElement.GetAttribute( "Field" );

                if ( string.Compare( lastField, propertyField, true ) > 0 )
                {
                    Console.WriteLine( $"'{propertyField}' is not ordered alphabetically - '{propertyField}' should proceed '{lastField}'" );
                    orderingOk = false;
                }

                lastField = propertyField;
            }
            Assert.IsTrue( orderingOk );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestParameterDefinitionsOrderedAlphabetically()
        {
            var allParameterElements = GetAllDefinedParameterElements();

            bool orderingOk = true;

            string lastPG = "";
            foreach ( var parameterElement in allParameterElements )
            {
                var parameterPG = parameterElement.GetAttribute( "PG" );
                var parameterField = parameterElement.GetAttribute( "Field" );

                if ( string.Compare( lastPG, parameterPG, true ) > 0 )
                {
                    Console.WriteLine( $"PG '{parameterPG}' is not ordered alphabetically - '{parameterPG}' should precede '{lastPG}'" );
                    orderingOk = false;
                }

                lastPG = parameterPG;
            }
            Assert.IsTrue( orderingOk );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestParameterDefinitionFieldsOrderedSameAsProtocolPG()
        {
            var allParameterElements = GetAllDefinedParameterElements();
            var protocolPGNs = GetProtocolPGNElements();

            var pgs = allParameterElements.Select( e => e.GetAttribute( "PG" ) )
                                          .Distinct();

            bool orderingOk = true;

            foreach ( var pg in pgs )
            {
                if ( !string.IsNullOrEmpty( pg ) )
                {
                    var protocolPG = protocolPGNs.FirstOrDefault( p => p.GetAttribute( "name" ) == pg );
                    var protocolFields = protocolPG.SelectNodes( "field|array" )
                                                   .OfType<XmlElement>()
                                                   .Select( e => e.GetAttribute( "name" ) );

                    var definitionFields = allParameterElements.Where( d => d.GetAttribute( "PG" ) == pg )
                                                               .Select( e => e.GetAttribute( "Field" ) );


                    if ( !protocolFields.SequenceEqual( definitionFields ) )
                    {
                        Console.WriteLine( $"PG '{pg}' has field definitions that do not match the protocol order" );
                        orderingOk = false;
                    }
                }
            }
            Assert.IsTrue( orderingOk );
        }

        // This test checks that any parameter or property definition that features an
        // <IsEnabled> element has either a Default or DisabledDefault.
        // This is necessary so that, when a parameter is being disabled, we can set it to one of the default's
        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestParameterDefinitionIsEnabledHasDefaults()
        {
            bool defaultMissing = false;

            foreach (var definition in GetAllDefinedElements() )
            {
                var isEnabledNodes = definition.SelectNodes( "IsEnabled" ).OfType<XmlElement>();
                if ( isEnabledNodes.Any() )
                {
                    // definition has an <IsEnabled> element - check that we have a default
                    if ( string.IsNullOrWhiteSpace( definition.GetAttribute( "Default" ) ) &&
                         string.IsNullOrWhiteSpace( definition.GetAttribute( "DisabledDefault" ) ) )
                    {
                        var pg = definition.GetAttribute( "PG" );
                        var field = definition.GetAttribute( "Field" );
                        Console.WriteLine( $"Default missing for '{pg}.{field}' - 'Default' or 'DisabledDefault' attribute required as this parameter uses <IsEnabled>" );

                        defaultMissing = true;
                    }
                }
            }

            Assert.IsFalse( defaultMissing );
        }

        // Test all ParamterDefinitions "ExcludedPackages" are Formatted correctly
        [TestMethod()]
        public void TestExcludedPackagesFormat()
        {
            var allParameterElements = GetAllDefinedParameterElements();

            bool badFormat = false;

            foreach ( var parameterElement in allParameterElements )
            {
                var excludedPackagesAttribute = parameterElement.GetAttribute( "ExcludedPackages" );

                if ( !string.IsNullOrWhiteSpace( excludedPackagesAttribute ) )
                {
                    // It should be a CSV where each item can be parsed to a Decimal
                    var excludedPackagesText = excludedPackagesAttribute.Split( ',' );

                    foreach ( var excludedPackageText in excludedPackagesText )
                    {
                        bool parseOK = decimal.TryParse( excludedPackageText, out _ );

                        if ( !parseOK )
                        {
                            var pg = parameterElement.GetAttribute( "PG" );
                            var field = parameterElement.GetAttribute( "Field" );
                            Console.WriteLine( $"Bad ExcludedPackages format: {excludedPackageText} cannot be parsed to a Decimal for: {pg} - {field}" );
                            badFormat = true;
                        }
                    }
                }
                else
                {
                    // Excluded Packages is optional. This is fine.
                }
            }

            Assert.IsFalse( badFormat );
        }

        [TestMethod()]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestFirstExcludedLastPackageOrdering()
        {
            // The expected relative ordering of the package attributes
            string[] expectedOrder = { "FirstPackage", "ExcludedPackages", "LastPackage" };
            var padLength = expectedOrder.Max( name => name.Length );
            var elements = GetAllDefinedElements().ToArray();
            var unexpectedOrderDetected = false;

            foreach ( var definition in elements )
            {
                // Attributes are returned in document order, so just pick out the package ones
                var packageAttributeNames = definition.Attributes
                                                      .Cast<XmlAttribute>()
                                                      .Select( a => a.Name )
                                                      .Where( name => expectedOrder.Contains( name ) )
                                                      .ToArray();

                var sortedAttributeNames = packageAttributeNames.OrderBy( name => Array.IndexOf( expectedOrder, name ) );
                // Padding for display purposes
                var paddedAttributeNames = packageAttributeNames.Select( name => name.PadRight( padLength ) );
                var paddedSortedAttributeNames = sortedAttributeNames.Select( name => name.PadRight( padLength ) );

                if ( !packageAttributeNames.SequenceEqual( sortedAttributeNames ) )
                {
                    var pg = definition.GetAttribute( "PG" );
                    var field = definition.GetAttribute( "Field" );

                    var message = new StringBuilder( $"Unexpected ordering for \"{pg}.{field}\": {Environment.NewLine}");
                    message.Append( "Order:    " );
                    message.AppendJoin( "|", paddedAttributeNames ).AppendLine();
                    message.Append( "Expected: " );
                    message.AppendJoin( "|", paddedSortedAttributeNames ).AppendLine();

                    Console.WriteLine( message.ToString() );

                    unexpectedOrderDetected = true;
                }
            }

            Assert.IsFalse( unexpectedOrderDetected );
        }

        ///////////////////////////////////////////////////////////////////////
        // Parameter View Definition Tests
        ///////////////////////////////////////////////////////////////////////


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestParameterDefinitionsExistForAllParameterViewDefinitions()
        {
            var definedElements = GetAllDefinedElements();
            var definedParameterViewElements = GetAllDefinedParameterViewElements();

            foreach ( var definedViewParameterElement in definedParameterViewElements )
            {
                var viewPG = definedViewParameterElement.GetAttribute( "PG" );
                var viewField = definedViewParameterElement.GetAttribute( "Field" );

                // There are elements here that don't have a PG attribute, but this works anyway because
                // the .GetAttribute( "PG" ) calls both return string.Empty
                var matchingDefinedParameters = definedElements.Where( e => ( e.GetAttribute( "PG" ) == viewPG ) &&
                                                                            ( e.GetAttribute( "Field" ) == viewField ) );

                var matchingParameterCount = matchingDefinedParameters.Count();

                if ( matchingParameterCount == 0 )
                {
                    Console.WriteLine( $"Unable to find matched Defined Parameter for Defined Parameter View \"{viewPG}.{viewField}\"" );
                }
                else if ( matchingParameterCount > 1 )
                {
                    Console.WriteLine( $"Too many matching Defined Parameters for Defined Parameter View \"{viewPG}.{viewField}\". Wtf?" );
                }

                // There can be only one!
                Assert.AreEqual( 1, matchingParameterCount );
            }
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestProtocolPGsExistForAllDefinedParameterViews()
        {
            var allParameterViewElements = GetAllDefinedParameterViewElements();
            var protocolPGNs = GetProtocolPGNElements();

            foreach ( var parameterViewElement in allParameterViewElements )
            {
                var viewPG = parameterViewElement.GetAttribute( "PG" );
                var viewField = parameterViewElement.GetAttribute( "Field" );

                if ( string.IsNullOrEmpty( viewPG ) )
                {
                    // It's probably a property - they don't have PGs.
                    // This is expected
                    continue;
                }

                // match the PG name
                var matchingPGNs = protocolPGNs.Where( pgn => pgn.GetAttribute( "name" ) == viewPG );

                var matchingPGCount = matchingPGNs.Count();

                if ( matchingPGCount == 0 )
                {
                    Console.WriteLine( $"Unable to find matched Protocol PG for Defined Parameter View \"{viewPG}.{viewField}\"" );
                }
                else if ( matchingPGCount > 1 )
                {
                    Console.WriteLine( $"Too many matching Protocol PGs for Defined Parameter View \"{viewPG}.{viewField}\". Wtf?" );
                }

                // There can be only one!
                Assert.AreEqual( 1, matchingPGCount );

                // Match the field - We want the Element called "field" that has an Attribute called "name"
                //                   with a value that matches the defined parameter field
                var matchingPGN = matchingPGNs.First();
                var matchingField = matchingPGN.SelectSingleNode( $"field[@name='{viewField}']" ) ??
                                    matchingPGN.SelectSingleNode( $"array[@name='{viewField}']" );

                if ( matchingField == null )
                {
                    Console.WriteLine( $"Unable to find match for Defined Parameter \"{viewPG}.{viewField}\" in Protocol PG \"{matchingPGN.GetAttribute( "name" )}\"" );
                }

                Assert.IsNotNull( matchingField );
            }
        }

        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterDefinitionsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        [DeploymentItem( _NodeParameterPGsPath )]
        public void TestNodeParameterPGScopeMatchesParameterViewDefinitionsColumnScope()
        {
            var allNodeParameterPGElements = GetAllNodeParameterPGElements();
            var definedParameterViewElements = GetAllDefinedParameterViewElements();
            var definedParameters = GetAllDefinedParameterElements();
            var protocolPGNs = GetProtocolPGNElements();

            foreach ( var definedViewParameterElement in definedParameterViewElements )
            {
                var viewPG = definedViewParameterElement.GetAttribute( "PG" );
                if ( viewPG == string.Empty )
                {
                    // Not bound to a PG, must be a Property
                    continue;
                }

                List<XmlNode> parents = new List<XmlNode>();
                {
                    XmlNode parent = definedViewParameterElement.ParentNode;
                    while ( parent != null )
                    {
                        parents.Add( parent );
                        parent = parent.ParentNode;
                    }
                }
                var parentCollections = parents.Where( p => p.Name == "Collection" );

                var nodeParameterGroups = allNodeParameterPGElements.Where( e => e.GetAttribute( "name" ) == viewPG );

                // match the PG name
                var matchingPGNs = protocolPGNs.Where( pgn => pgn.GetAttribute( "name" ) == viewPG );
                Assert.AreEqual( 1, matchingPGNs.Count() );
                var matchingPGN = matchingPGNs.First();

                if ( parentCollections.Count() == 0 )
                {
                    // Not in a View Collection, cannot have a scope
                    foreach ( var nodeParameterGroup in nodeParameterGroups )
                    {
                        var scope = nodeParameterGroup.GetAttribute( "scope" );
                        Assert.AreEqual( string.Empty, scope, $"{viewPG} must be in a Collection with a ColumnScope of {scope}" );
                    }
                }
                else if ( parentCollections.Count() > 1 )
                {
                    // Nested Collection: unsupported
                    Assert.Fail( "Nested Collections are unsupported" );
                }
                else
                {
                    // The View has a ColumnScope, which could either mean:
                    // The entire NodeParameterGroup has a scope, or just the Field itself is an Array, indexed by Scope.
                    var parentCollectionColumnScope = parentCollections.First().Attributes.GetNamedItem( "ColumnScope" ).Value;

                    foreach ( var nodeParameterGroup in nodeParameterGroups )
                    {
                        var scope = nodeParameterGroup.GetAttribute( "scope" );
                        // Find the corresponding Parameter Definition to check whether it has a Scope Override
                        var matchingDefinedParameter = definedParameters.Where( e => ( e.GetAttribute( "PG" ) == viewPG ) &&
                                                                                     ( e.GetAttribute( "Field" ) == definedViewParameterElement.GetAttribute( "Field" ) ) )
                                                                        .FirstOrDefault();
                        if ( matchingDefinedParameter != null )
                        {
                            if ( matchingDefinedParameter.GetAttribute( "ScopeOverride" ) != String.Empty )
                            {
                                // Scope is overridden for a reason, so ignore the NodeParameterGroup scope - all bets are off...
                                // This will likely be an Array in the Parameter Definition anyway - so go down that path...
                                scope = String.Empty;
                            }
                        }

                        if ( scope != string.Empty )
                        {
                            if ( scope == "PerDPInterface" )
                            {
                                Assert.AreEqual( "PerPropulsionLine", parentCollectionColumnScope, $"{viewPG} is defined to have a Scope of PerDPInterface and requires a View Collections with PerPropulsionLine scope. Current but scope is {parentCollectionColumnScope}" );
                                var parentContainerWithUnitIndex = parents.Where( p => p.Name == "Container" )
                                                                          .OfType<XmlElement>()
                                                                          .FirstOrDefault( p => !string.IsNullOrWhiteSpace( p.GetAttribute( "UnitIndexes" ) ) );
                                Assert.IsNotNull( parentContainerWithUnitIndex, $"{viewPG} requires a parent Container with a UnitIndex defined" );
                            }
                            else
                            {
                                var possibleScopes = nodeParameterGroups.Select( node => node.GetAttribute( "scope" ) );

                                // At least one of the defined scopes for this Parameter should match the parent
                                // This allows for multi-scope parameter PGs
                                bool matchPresent = possibleScopes.Contains( parentCollectionColumnScope );

                                // The entire Node Parameter group has a scope, in which case it must match:
                                Assert.IsTrue( matchPresent, $"{viewPG} is defined to have a Scope of {scope}, but the View Collection has Scope {parentCollectionColumnScope}" );
                            }
                        }
                        else
                        {
                            // Just the Field itself must be an Array (we can't check whether it's scoped correctly, as that's determined by usage)
                            var viewField = definedViewParameterElement.GetAttribute( "Field" );
                            var matchingArray = matchingPGN.SelectSingleNode( $"array[@name='{viewField}']" );
                            Assert.IsNotNull( matchingArray, $"{viewPG}.{viewField} is not an Array, and the PG has no scope, however it is contained in a View Collection with Scope {parentCollectionColumnScope}" );
                        }

                    }
                }
            }
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsValidates()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );
            defDoc.Validate( new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsIncorrectAttributeFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View with a Container then an Element with an extra attribute PG
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            viewKeyAttribute.Value = "TestView";
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( viewKeyAttribute );
            viewElement.Attributes.Append( filterAttribute );

            var containerElement = defDoc.CreateElement( "Container" );
            var containerLabelAttribute = defDoc.CreateAttribute( "Label" );
            containerLabelAttribute.Value = "TestLabel";
            containerElement.Attributes.Append( containerLabelAttribute );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var notpgAttribute = defDoc.CreateAttribute( "NotPG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            notpgAttribute.Value = "TestNotPG";
            fieldAttribute.Value = "TestField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( notpgAttribute );
            testElement.Attributes.Append( fieldAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsMissingPGFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a correct View with a correct Container then an Element with no PG
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            viewKeyAttribute.Value = "TestView";
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( viewKeyAttribute );
            viewElement.Attributes.Append( filterAttribute );

            var containerElement = defDoc.CreateElement( "Container" );
            var containerLabelAttribute = defDoc.CreateAttribute( "Label" );
            containerLabelAttribute.Value = "TestLabel";
            containerElement.Attributes.Append( containerLabelAttribute );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            fieldAttribute.Value = "TestField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( fieldAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsMissingFieldFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View with a Container then an Element with no Field
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            viewKeyAttribute.Value = "TestView";
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( viewKeyAttribute );
            viewElement.Attributes.Append( filterAttribute );

            var containerElement = defDoc.CreateElement( "Container" );
            var containerLabelAttribute = defDoc.CreateAttribute( "Label" );
            containerLabelAttribute.Value = "TestLabel";
            containerElement.Attributes.Append( containerLabelAttribute );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsViewMissingViewKeyFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View no ViewKey, with a Container then an Element
            var viewElement = defDoc.CreateElement( "View" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( filterAttribute );

            var containerElement = defDoc.CreateElement( "Container" );
            var containerLabelAttribute = defDoc.CreateAttribute( "Label" );
            containerLabelAttribute.Value = "TestLabel";
            containerElement.Attributes.Append( containerLabelAttribute );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            fieldAttribute.Value = "TesteField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( fieldAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsViewMissingFilterFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View no ViewKey, with a Container then an Element
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            viewKeyAttribute.Value = "TestView";
            viewElement.Attributes.Append( viewKeyAttribute );

            var containerElement = defDoc.CreateElement( "Container" );
            var containerLabelAttribute = defDoc.CreateAttribute( "Label" );
            containerLabelAttribute.Value = "TestLabel";
            containerElement.Attributes.Append( containerLabelAttribute );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            fieldAttribute.Value = "TesteField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( fieldAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsViewContainerMissingLabelFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View no ViewKey, with a Container without a Label then an Element
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            viewKeyAttribute.Value = "TestView";
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( viewKeyAttribute );
            viewElement.Attributes.Append( filterAttribute );

            var containerElement = defDoc.CreateElement( "Container" );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            fieldAttribute.Value = "TesteField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( fieldAttribute );

            containerElement.AppendChild( testElement );
            viewElement.AppendChild( containerElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        [DeploymentItem( _ParameterViewDefinitionsSchemaPath )]
        public void TestParameterViewDefinitionsViewCollectionMissingLabelFailsToValidate()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "ParameterViewDefinitions.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            defDoc.Schemas.Add( schema );

            // // Add a View no ViewKey, with a Container without a Label then an Element
            var viewElement = defDoc.CreateElement( "View" );
            var viewKeyAttribute = defDoc.CreateAttribute( "ViewKey" );
            var filterAttribute = defDoc.CreateAttribute( "Filter" );
            viewKeyAttribute.Value = "TestView";
            filterAttribute.Value = "TestFilter";
            viewElement.Attributes.Append( viewKeyAttribute );
            viewElement.Attributes.Append( filterAttribute );

            var collectionElement = defDoc.CreateElement( "Collection" );

            var testElement = defDoc.CreateElement( "Parameter" );
            var labelAttribute = defDoc.CreateAttribute( "Label" );
            var pgAttribute = defDoc.CreateAttribute( "PG" );
            var fieldAttribute = defDoc.CreateAttribute( "Field" );
            labelAttribute.Value = "TestLabel";
            pgAttribute.Value = "TestPG";
            fieldAttribute.Value = "TesteField";
            testElement.Attributes.Append( labelAttribute );
            testElement.Attributes.Append( pgAttribute );
            testElement.Attributes.Append( fieldAttribute );

            collectionElement.AppendChild( testElement );
            viewElement.AppendChild( collectionElement );
            defDoc.DocumentElement.AppendChild( viewElement );

            defDoc.Validate( new ValidationEventHandler( this.ExpectFailValidationEventCallback ) );
        }

        // This test checks that any CollectionByIndex element has either a ContainerScope or Count attribute but not both.
        [TestMethod()]
        [DeploymentItem( _ParameterViewDefinitionsPath )]
        public void TestParameterViewDefinitionCollectionByIndexHasScopeOrCount()
        {
            var viewDefDoc = OpenDocument( "ParameterViewDefinitions.xml" );
            var collectionByIndexElements = viewDefDoc.SelectNodes( $"/AVXParameterViews//CollectionByIndex" ).Cast<XmlElement>();

            foreach ( var collectionByIndexElement in collectionByIndexElements )
            {
                var hasScopeAttribute = !string.IsNullOrEmpty( collectionByIndexElement.GetAttribute( "ContainerScope" ) );
                var hasCountAttribute = !string.IsNullOrEmpty( collectionByIndexElement.GetAttribute( "Count" ) );

                Assert.AreNotEqual( hasCountAttribute, hasScopeAttribute,
                                    $"Collection {collectionByIndexElement.GetAttribute("Label")} must have either ContainerScope or Count attribute set."  );
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Node Parameter PG Tests
        ///////////////////////////////////////////////////////////////////////


        [TestMethod()]
       [DeploymentItem( _NodeParameterPGsPath )]
       [DeploymentItem( _NodeParameterPGsSchemaPath )]
        public void TestNodeParameterPGsValidates()
        {
            _lastTestResult = XMLValidationTestResult.NotRun;

            XmlTextReader schemaReader = new XmlTextReader( "NodeParameterPGs.xsd" );
            XmlSchema schema = XmlSchema.Read( schemaReader, new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );

            var defDoc = OpenDocument( "NodeParameterPGs.xml" );
            defDoc.Schemas.Add( schema );
            defDoc.Validate( new ValidationEventHandler( this.ExpectPassValidationEventCallback ) );
        }


        [TestMethod()]
        [DeploymentItem( _NodeParameterPGsPath )]
        [DeploymentItem( _ParameterDefinitionsPath )]
        public void TestDefinedParametersExistForAllNodeParameterPGs()
        {
            var allParameterElements = GetAllDefinedParameterElements();
            var allNodeParameterPGElements = GetAllNodeParameterPGElements();

            foreach ( var nodeParameterPGElement in allNodeParameterPGElements )
            {
                var nodeParameterPG = nodeParameterPGElement.GetAttribute( "name" );

                // match the PG name, for the first match, as long as there's one, there's a matching Defined Parameter
                var haveMatchingParameter = allParameterElements.Where( pg => pg.GetAttribute( "PG" ) == nodeParameterPG ).Any();

                if ( !haveMatchingParameter )
                {
                    Console.WriteLine( $"Unable to find matched Defined Parameter for Node Parameter PG \"{nodeParameterPG}\"" );
                }

                Assert.IsTrue( haveMatchingParameter );
            }
        }

        [TestMethod()]
        [DeploymentItem( _NodeParameterPGsPath )]
        [DeploymentItem( _AVX3ProtocolDefinitionPath )]
        public void TestProtocolPGsExistForAllNodeParameterPGs()
        {
            var allProtocolPGNElements = GetProtocolPGNElements();
            var allNodeParameterPGElements = GetAllNodeParameterPGElements();

            foreach ( var nodeParameterPGElement in allNodeParameterPGElements )
            {
                var nodeParameterPG = nodeParameterPGElement.GetAttribute( "name" );

                // match the PG name, the first or default is fine - Protocol should only have unique PG names, and it's not our job to check that here
                var haveMatchingProtocolPGN = allProtocolPGNElements.Where( pg => pg.GetAttribute( "name" ) == nodeParameterPG ).Any();

                if ( !haveMatchingProtocolPGN )
                {
                    Console.WriteLine( $"Unable to find matched Protocol PGN for Node Parameter PG \"{nodeParameterPG}\"" );
                }

                Assert.IsTrue( haveMatchingProtocolPGN );
            }
        }

        private static void AssertDefinitionDefault( string pg, string field, string expectedDefault )
        {
            Assert.AreEqual( expectedDefault, GetDefinedElement( pg, field ).GetAttribute( "Default" ) );
        }

        private static XmlElement GetDefinedElement( string pg, string field )
        {
            return GetAllDefinedElements()
                .Single( e => e.GetAttribute( "PG" ) == pg &&
                             e.GetAttribute( "Field" ) == field );
        }

    }
}
