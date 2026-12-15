using System;
using System.IO;
using System.Xml.Serialization;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class NumericDataValueTests
{
    private const string _ExpectedSerialisedDataValueSet1 = "<?xml version=\"1.0\" encoding=\"utf-16\"?>\r\n<NumericDataValueSet xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\">\r\n  <Identifier IsDefault=\"true\" Value=\"Invalid\" />\r\n  <Voltage IsDefault=\"true\" Value=\"4.7\" />\r\n  <Current IsDefault=\"true\" Value=\"18.43\" />\r\n  <Signal IsDefault=\"true\" Value=\"Error\" />\r\n  <NodeNumber IsDefault=\"true\" Value=\"4\" />\r\n</NumericDataValueSet>";
    private const string _ExpectedSerialisedDataValueSet2 = "<?xml version=\"1.0\" encoding=\"utf-16\"?>\r\n<NumericDataValueSet xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\">\r\n  <Identifier IsDefault=\"true\" Value=\"Invalid\" />\r\n  <Voltage IsDefault=\"false\" Value=\"5.4\" />\r\n  <Current IsDefault=\"true\" Value=\"18.43\" />\r\n  <Signal IsDefault=\"false\" IsRetrieved=\"true\" Value=\"47.5\" />\r\n  <NodeNumber IsDefault=\"true\" Value=\"4\" />\r\n</NumericDataValueSet>";

    public class NumericDataValueSet
    {
        public NumericDataValueSet()
        {
            this.Identifier = new NumericDataValue<GUID28, GUID28.Values>();
            var voltage = new Voltage();
            voltage.Value = 4.7;
            this.Voltage = new NumericDataValue<Voltage, Voltage.Values>( voltage );
            this.Current = new NumericDataValue<Current, Current.Values>( 18.43 );
            this.Signal = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.Error );
            this.NodeNumber = new NumericDataValue<NodeNumber, NodeNumber.Values>( (double)4 );
        }

        [XmlElement( "Identifier" )]
        public NumericDataValue<GUID28, GUID28.Values> Identifier { get; set; }

        [XmlElement("Voltage")]
        public NumericDataValue<Voltage, Voltage.Values> Voltage { get; set; }

        [XmlElement( "Current" )]
        public NumericDataValue<Current, Current.Values> Current { get; set; }

        [XmlElement( "Signal" )]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Signal { get; set; }

        [XmlElement( "NodeNumber" )]
        public NumericDataValue<NodeNumber, NodeNumber.Values> NodeNumber { get; set; }
    }

    [TestMethod()]
    public void TestConstructor1WithUnsignedType()
    {
        var voltage = new NumericDataValue<Voltage, Voltage.Values>();

        Assert.AreEqual( "NotFitted", voltage.SerialisedValue );
        Assert.AreEqual( double.NaN, voltage.Value );
        Assert.AreEqual( "NotFitted", voltage.State );
        Assert.IsTrue( voltage.IsDefault );
        Assert.IsNull( voltage.IsRetrieved );
        Assert.IsNull( voltage.IsOwnedByPLSRepo );
        Assert.IsFalse( voltage.IsInRange );
        Assert.IsTrue( voltage.IsValid );
        // Used to be Assert.AreEqual("V", voltage.Units);
        Assert.AreEqual( " V", voltage.Units );
        Assert.AreEqual( 0.0, voltage.Minimum );
        Assert.AreEqual( 65.5, voltage.Maximum );
        Assert.AreEqual( 0.0, voltage.NominalMinimum );
        Assert.AreEqual( 65.5, voltage.NominalMaximum );
        Assert.AreEqual( 0.001, voltage.Resolution );
        Assert.IsFalse( voltage.IsSigned );
        Assert.AreEqual( (uint)16, voltage.BaseWidth );
        Assert.AreEqual( 65535, voltage.BaseValue );
        Assert.IsTrue( voltage.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestConstructor1WithNonFullWidthType()
    {
        var guid28 = new NumericDataValue<GUID28, GUID28.Values>();

        Assert.AreEqual( "Invalid", guid28.SerialisedValue );
        Assert.AreEqual( double.NaN, guid28.Value );
        Assert.AreEqual( "Invalid", guid28.State );
        Assert.IsTrue( guid28.IsDefault );
        Assert.IsNull( guid28.IsRetrieved );
        Assert.IsNull( guid28.IsOwnedByPLSRepo );
        Assert.IsFalse( guid28.IsInRange );
        Assert.IsFalse( guid28.IsValid );
        Assert.AreEqual( "", guid28.Units );
        Assert.AreEqual( 1, guid28.Minimum );
        Assert.AreEqual( 268435454, guid28.Maximum );
        Assert.AreEqual( 1, guid28.NominalMinimum );
        Assert.AreEqual( 268435454, guid28.NominalMaximum );
        Assert.AreEqual( 1, guid28.Resolution );
        Assert.IsFalse( guid28.IsSigned );
        Assert.AreEqual( (uint)28, guid28.BaseWidth );
        Assert.AreEqual( 268435455, guid28.BaseValue );
        Assert.IsTrue( guid28.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestConstructor2WithNullArgument()
    {
        Assert.Throws<ArgumentNullException>( () => new NumericDataValue<Voltage, Voltage.Values>( null ) );
    }

    [TestMethod()]
    public void TestConstructor2WithSignedType()
    {
        var signalField = new SignalBipolar();
        signalField.Value = 63.4;

        var signal = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( signalField );

        Assert.AreEqual( "63.4", signal.SerialisedValue );
        Assert.AreEqual( 63.4, signal.Value );
        Assert.IsNull( signal.State );
        Assert.IsTrue( signal.IsDefault );
        Assert.IsNull( signal.IsRetrieved );
        Assert.IsNull( signal.IsOwnedByPLSRepo );
        Assert.IsTrue( signal.IsInRange );
        Assert.IsTrue( signal.IsValid );
        Assert.AreEqual( "%", signal.Units );
        Assert.AreEqual( -120.0, signal.Minimum );
        Assert.AreEqual( 120.0, signal.Maximum );
        Assert.AreEqual( -100.0, signal.NominalMinimum );
        Assert.AreEqual( 100.0, signal.NominalMaximum );
        Assert.AreEqual( 0.005, signal.Resolution );
        Assert.IsTrue( signal.IsSigned );
        Assert.AreEqual( (uint)16, signal.BaseWidth );
        Assert.AreEqual( 12680, signal.BaseValue );
        Assert.IsFalse( signal.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestConstructor3WithNonFullWidthType()
    {
        var nodeNumber = new NumericDataValue<NodeNumber, NodeNumber.Values>( (double)4 );

        Assert.AreEqual( "4", nodeNumber.SerialisedValue );
        Assert.AreEqual( 4, nodeNumber.Value );
        Assert.IsNull( nodeNumber.State );
        Assert.IsTrue( nodeNumber.IsDefault );
        Assert.IsNull( nodeNumber.IsRetrieved );
        Assert.IsNull( nodeNumber.IsOwnedByPLSRepo );
        Assert.IsTrue( nodeNumber.IsInRange );
        Assert.IsTrue( nodeNumber.IsValid );
        Assert.AreEqual( "", nodeNumber.Units );
        Assert.AreEqual( 0, nodeNumber.Minimum );
        Assert.AreEqual( 14, nodeNumber.Maximum );
        Assert.AreEqual( 0, nodeNumber.NominalMinimum );
        Assert.AreEqual( 14, nodeNumber.NominalMaximum );
        Assert.AreEqual( 1, nodeNumber.Resolution );
        Assert.IsFalse( nodeNumber.IsSigned );
        Assert.AreEqual( (uint)4, nodeNumber.BaseWidth );
        Assert.AreEqual( 4, nodeNumber.BaseValue );
        Assert.IsFalse( nodeNumber.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestConstructor4WithInvalidState()
    {
        var fieldValue = new NumericDataValue<FieldValue, FieldValue.Values>( FieldValue.Values.InvalidCalibration );

        Assert.AreEqual( "InvalidCalibration", fieldValue.SerialisedValue );
        Assert.AreEqual( double.NaN, fieldValue.Value );
        Assert.AreEqual( "InvalidCalibration", fieldValue.State );
        Assert.IsTrue( fieldValue.IsDefault );
        Assert.IsNull( fieldValue.IsRetrieved );
        Assert.IsNull( fieldValue.IsOwnedByPLSRepo );
        Assert.IsFalse( fieldValue.IsInRange );
        Assert.IsFalse( fieldValue.IsValid );
        Assert.AreEqual( "", fieldValue.Units );
        Assert.AreEqual( 0, fieldValue.Minimum );
        Assert.AreEqual( 65535, fieldValue.Maximum );
        Assert.AreEqual( 0, fieldValue.NominalMinimum );
        Assert.AreEqual( 65535, fieldValue.NominalMaximum );
        Assert.AreEqual( 1, fieldValue.Resolution );
        Assert.IsFalse( fieldValue.IsSigned );
        Assert.AreEqual( (uint)17, fieldValue.BaseWidth );
        Assert.AreEqual( 131066, fieldValue.BaseValue );
        Assert.IsFalse( fieldValue.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestConstructor4WithDefaultState()
    {
        var fieldValue = new NumericDataValue<FieldValue, FieldValue.Values>( FieldValue.Values.NotFitted );

        Assert.AreEqual( "NotFitted", fieldValue.SerialisedValue );
        Assert.AreEqual( double.NaN, fieldValue.Value );
        Assert.AreEqual( "NotFitted", fieldValue.State );
        Assert.IsTrue( fieldValue.IsDefault );
        Assert.IsNull( fieldValue.IsRetrieved );
        Assert.IsNull( fieldValue.IsOwnedByPLSRepo );
        Assert.IsFalse( fieldValue.IsInRange );
        Assert.IsTrue( fieldValue.IsValid );
        Assert.AreEqual( "", fieldValue.Units );
        Assert.AreEqual( 0, fieldValue.Minimum );
        Assert.AreEqual( 65535, fieldValue.Maximum );
        Assert.AreEqual( 0, fieldValue.NominalMinimum );
        Assert.AreEqual( 65535, fieldValue.NominalMaximum );
        Assert.AreEqual( 1, fieldValue.Resolution );
        Assert.IsFalse( fieldValue.IsSigned );
        Assert.AreEqual( (uint)17, fieldValue.BaseWidth );
        Assert.AreEqual( 131071, fieldValue.BaseValue );
        Assert.IsTrue( fieldValue.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestBaseValuePropertyWithLowRangeStateType()
    {
        var guid28 = new NumericDataValue<GUID28, GUID28.Values>();

        guid28.BaseValue = 0;

        Assert.AreEqual( "None", guid28.SerialisedValue );
        Assert.AreEqual( double.NaN, guid28.Value );
        Assert.AreEqual( "None", guid28.State );
        Assert.IsFalse( guid28.IsDefault );
        Assert.IsNull( guid28.IsRetrieved );
        Assert.IsNull( guid28.IsOwnedByPLSRepo );
        Assert.IsFalse( guid28.IsInRange );
        // Used to be Assert.IsFalse( guid28.IsValid );
        Assert.IsTrue( guid28.IsValid );
        Assert.AreEqual( "", guid28.Units );
        Assert.AreEqual( 1, guid28.Minimum );
        Assert.AreEqual( 268435454, guid28.Maximum );
        Assert.AreEqual( 1, guid28.NominalMinimum );
        Assert.AreEqual( 268435454, guid28.NominalMaximum );
        Assert.AreEqual( 1, guid28.Resolution );
        Assert.IsFalse( guid28.IsSigned );
        Assert.AreEqual( (uint)28, guid28.BaseWidth );
        Assert.AreEqual( 0, guid28.BaseValue );
        Assert.IsFalse( guid28.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestAssignRetrievedValue()
    {
        var fieldValue = new NumericDataValue<FieldValue, FieldValue.Values>();

        var pgField = new FieldValue();
        pgField.Value = 12345;

        fieldValue.AssignRetrievedValue( pgField );

        Assert.AreEqual( "12345", fieldValue.SerialisedValue );
        Assert.AreEqual( 12345, fieldValue.Value );
        Assert.IsNull( fieldValue.State );
        Assert.IsFalse( fieldValue.IsDefault );
        Assert.IsTrue( fieldValue.IsRetrieved );
        Assert.IsNull( fieldValue.IsOwnedByPLSRepo );
        Assert.IsTrue( fieldValue.IsInRange );
        Assert.IsTrue( fieldValue.IsValid );
        Assert.AreEqual( 12345, fieldValue.BaseValue );
        Assert.IsFalse ( fieldValue.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestAssignDefaultStateValue()
    {
        var signal = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

        signal.AssignDefaultValue( SignalBipolar.Values.Error );

        Assert.AreEqual( "Error", signal.SerialisedValue );
        Assert.AreEqual( double.NaN, signal.Value );
        Assert.AreEqual( "Error", signal.State );
        Assert.IsTrue( signal.IsDefault );
        Assert.IsNull( signal.IsRetrieved );
        Assert.IsNull( signal.IsOwnedByPLSRepo );
        Assert.IsFalse( signal.IsInRange );
        Assert.IsFalse( signal.IsValid );
        Assert.AreEqual( 32766, signal.BaseValue );
        Assert.IsFalse( signal.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestAssignDefaultWithNumericTypeDefaultValue()
    {
        var signal = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

        signal.AssignDefaultValue( SignalBipolar.Values.NotFitted );

        Assert.AreEqual( "NotFitted", signal.SerialisedValue );
        Assert.AreEqual( double.NaN, signal.Value );
        Assert.AreEqual( "NotFitted", signal.State );
        Assert.IsTrue( signal.IsDefault );
        Assert.IsNull( signal.IsRetrieved );
        Assert.IsNull( signal.IsOwnedByPLSRepo );
        Assert.IsFalse( signal.IsInRange );
        Assert.IsTrue( signal.IsValid );
        Assert.AreEqual( 32767, signal.BaseValue );
        Assert.IsTrue( signal.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestAssignDefaultValue()
    {
        var signal = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

        signal.AssignDefaultValue( -27.6 );

        Assert.AreEqual( "-27.6", signal.SerialisedValue );
        Assert.AreEqual( -27.6, signal.Value );
        Assert.IsNull( signal.State );
        Assert.IsTrue( signal.IsDefault );
        Assert.IsNull( signal.IsRetrieved );
        Assert.IsNull( signal.IsOwnedByPLSRepo );
        Assert.IsTrue( signal.IsInRange );
        Assert.IsTrue( signal.IsValid );
        Assert.AreEqual( -5520, signal.BaseValue );
        Assert.IsFalse( signal.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestIsEqualTo1WithSameValues()
    {
        var signal1 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
        signal1.AssignDefaultValue( -58.2 );

        var signal2 = new SignalBipolar();
        signal2.Value = -58.2;

        Assert.IsTrue( signal1.IsEqualTo( signal2 ) );
    }

    [TestMethod()]
    public void TestIsEqualTo1WithDifferentValues()
    {
        var signal1 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
        signal1.AssignDefaultValue( -58.2 );

        var signal2 = new SignalBipolar();
        signal2.Value = 33.7;

        Assert.IsFalse( signal1.IsEqualTo( signal2 ) );
    }

    [TestMethod()]
    public void TestIsEqualTo2WithSameValues()
    {
        var signal1 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
        signal1.AssignDefaultValue( 98.7 );

        var signal2 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( 98.7 );

        Assert.IsTrue( signal1.IsEqualTo( signal2 ) );
    }

    [TestMethod()]
    public void TestIsEqualTo2WithDifferentValues()
    {
        var signal1 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
        signal1.AssignDefaultValue( -58.2 );

        var signal2 = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( 98.7 );

        Assert.IsFalse( signal1.IsEqualTo( signal2 ) );
    }

    [TestMethod()]
    public void TestSerialisation1()
    {
        var dataValueSet = new NumericDataValueSet();

        string serialisedDataValueSet = Serialise<NumericDataValueSet>( dataValueSet );

        Assert.AreEqual( _ExpectedSerialisedDataValueSet1, serialisedDataValueSet );
    }

    [TestMethod()]
    public void TestSerialisation2()
    {
        var dataValueSet = new NumericDataValueSet();

        dataValueSet.Voltage.Value = 5.4;

        var signalField = new SignalBipolar();
        signalField.Value = 47.5;

        dataValueSet.Signal.AssignRetrievedValue( signalField );

        string serialisedDataValueSet = Serialise<NumericDataValueSet>( dataValueSet );

        Assert.AreEqual( _ExpectedSerialisedDataValueSet2, serialisedDataValueSet );
    }

    [TestMethod()]
    public void TestDeserialisation1()
    {
        NumericDataValueSet dataValueSet = Deserialise<NumericDataValueSet>( _ExpectedSerialisedDataValueSet1 );

        Assert.AreEqual( "Invalid", dataValueSet.Identifier.SerialisedValue );
        Assert.AreEqual( double.NaN, dataValueSet.Identifier.Value );
        Assert.AreEqual( "Invalid", dataValueSet.Identifier.State );
        Assert.IsTrue( dataValueSet.Identifier.IsDefault );
        Assert.IsNull( dataValueSet.Identifier.IsRetrieved );
        Assert.IsNull( dataValueSet.Identifier.IsOwnedByPLSRepo );
        Assert.IsFalse( dataValueSet.Identifier.IsInRange );
        Assert.IsFalse( dataValueSet.Identifier.IsValid );
        Assert.AreEqual( 268435455, dataValueSet.Identifier.BaseValue );
        Assert.IsTrue( dataValueSet.Identifier.IsNumericTypeDefault );

        Assert.AreEqual( "4.7", dataValueSet.Voltage.SerialisedValue );
        Assert.AreEqual( 4.7, dataValueSet.Voltage.Value );
        Assert.IsNull( dataValueSet.Voltage.State );
        Assert.IsTrue( dataValueSet.Voltage.IsDefault );
        Assert.IsNull( dataValueSet.Voltage.IsRetrieved );
        Assert.IsNull( dataValueSet.Voltage.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.Voltage.IsInRange );
        Assert.IsTrue( dataValueSet.Voltage.IsValid );
        Assert.AreEqual( 4700, dataValueSet.Voltage.BaseValue );
        Assert.IsFalse( dataValueSet.Voltage.IsNumericTypeDefault );

        Assert.AreEqual( "18.43", dataValueSet.Current.SerialisedValue );
        Assert.AreEqual( 18.43, dataValueSet.Current.Value );
        Assert.IsNull( dataValueSet.Current.State );
        Assert.IsTrue( dataValueSet.Current.IsDefault );
        Assert.IsNull( dataValueSet.Current.IsRetrieved );
        Assert.IsNull( dataValueSet.Current.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.Current.IsInRange );
        Assert.IsTrue( dataValueSet.Current.IsValid );
        Assert.AreEqual( 18430, dataValueSet.Current.BaseValue );
        Assert.IsFalse( dataValueSet.Current.IsNumericTypeDefault );

        Assert.AreEqual( "Error", dataValueSet.Signal.SerialisedValue );
        Assert.AreEqual( double.NaN, dataValueSet.Signal.Value );
        Assert.AreEqual( "Error", dataValueSet.Signal.State );
        Assert.IsTrue( dataValueSet.Signal.IsDefault );
        Assert.IsNull( dataValueSet.Signal.IsRetrieved );
        Assert.IsNull( dataValueSet.Signal.IsOwnedByPLSRepo );
        Assert.IsFalse( dataValueSet.Signal.IsInRange );
        Assert.IsFalse( dataValueSet.Signal.IsValid );
        Assert.AreEqual( 32766, dataValueSet.Signal.BaseValue );
        Assert.IsFalse( dataValueSet.Signal.IsNumericTypeDefault );

        Assert.AreEqual( "4", dataValueSet.NodeNumber.SerialisedValue );
        Assert.AreEqual( 4, dataValueSet.NodeNumber.Value );
        Assert.IsNull( dataValueSet.NodeNumber.State );
        Assert.IsTrue( dataValueSet.NodeNumber.IsDefault );
        Assert.IsNull( dataValueSet.NodeNumber.IsRetrieved );
        Assert.IsNull( dataValueSet.NodeNumber.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.NodeNumber.IsInRange );
        Assert.IsTrue( dataValueSet.NodeNumber.IsValid );
        Assert.AreEqual( 4, dataValueSet.NodeNumber.BaseValue );
        Assert.IsFalse( dataValueSet.NodeNumber.IsNumericTypeDefault );
    }

    [TestMethod()]
    public void TestDeserialisation2()
    {
        NumericDataValueSet dataValueSet = Deserialise<NumericDataValueSet>( _ExpectedSerialisedDataValueSet2 );

        Assert.AreEqual( "Invalid", dataValueSet.Identifier.SerialisedValue );
        Assert.AreEqual( double.NaN, dataValueSet.Identifier.Value );
        Assert.AreEqual( "Invalid", dataValueSet.Identifier.State );
        Assert.IsTrue( dataValueSet.Identifier.IsDefault );
        Assert.IsNull( dataValueSet.Identifier.IsRetrieved );
        Assert.IsNull( dataValueSet.Identifier.IsOwnedByPLSRepo );
        Assert.IsFalse( dataValueSet.Identifier.IsInRange );
        Assert.IsFalse( dataValueSet.Identifier.IsValid );
        Assert.AreEqual( 268435455, dataValueSet.Identifier.BaseValue );
        Assert.IsTrue( dataValueSet.Identifier.IsNumericTypeDefault );

        Assert.AreEqual( "5.4", dataValueSet.Voltage.SerialisedValue );
        Assert.AreEqual( 5.4, dataValueSet.Voltage.Value );
        Assert.IsNull( dataValueSet.Voltage.State );
        Assert.IsFalse( dataValueSet.Voltage.IsDefault );
        Assert.IsNull( dataValueSet.Voltage.IsRetrieved );
        Assert.IsNull( dataValueSet.Voltage.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.Voltage.IsInRange );
        Assert.IsTrue( dataValueSet.Voltage.IsValid );
        Assert.AreEqual( 5400, dataValueSet.Voltage.BaseValue );
        Assert.IsFalse( dataValueSet.Voltage.IsNumericTypeDefault );

        Assert.AreEqual( "18.43", dataValueSet.Current.SerialisedValue );
        Assert.AreEqual( 18.43, dataValueSet.Current.Value );
        Assert.IsNull( dataValueSet.Current.State );
        Assert.IsTrue( dataValueSet.Current.IsDefault );
        Assert.IsNull( dataValueSet.Current.IsRetrieved );
        Assert.IsNull( dataValueSet.Current.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.Current.IsInRange );
        Assert.IsTrue( dataValueSet.Current.IsValid );
        Assert.AreEqual( 18430, dataValueSet.Current.BaseValue );
        Assert.IsFalse( dataValueSet.Current.IsNumericTypeDefault );

        Assert.AreEqual( "47.5", dataValueSet.Signal.SerialisedValue );
        Assert.AreEqual( 47.5, dataValueSet.Signal.Value );
        Assert.IsNull( dataValueSet.Signal.State );
        Assert.IsFalse( dataValueSet.Signal.IsDefault );
        Assert.IsTrue( dataValueSet.Signal.IsRetrieved );
        Assert.IsNull( dataValueSet.Signal.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.Signal.IsInRange );
        Assert.IsTrue( dataValueSet.Signal.IsValid );
        Assert.AreEqual( 9500, dataValueSet.Signal.BaseValue );
        Assert.IsFalse( dataValueSet.Signal.IsNumericTypeDefault );

        Assert.AreEqual( "4", dataValueSet.NodeNumber.SerialisedValue );
        Assert.AreEqual( 4, dataValueSet.NodeNumber.Value );
        Assert.IsNull( dataValueSet.NodeNumber.State );
        Assert.IsTrue( dataValueSet.NodeNumber.IsDefault );
        Assert.IsNull( dataValueSet.NodeNumber.IsRetrieved );
        Assert.IsNull( dataValueSet.NodeNumber.IsOwnedByPLSRepo );
        Assert.IsTrue( dataValueSet.NodeNumber.IsInRange );
        Assert.IsTrue( dataValueSet.NodeNumber.IsValid );
        Assert.AreEqual( 4, dataValueSet.NodeNumber.BaseValue );
        Assert.IsFalse( dataValueSet.NodeNumber.IsNumericTypeDefault );
    }

    ///////////////////////////////////////////////////////////////////////
    // Private Helper Rouintes
    ///////////////////////////////////////////////////////////////////////
    private static string Serialise<T>( T data )
    {
        string serialisedData = String.Empty;

        XmlSerializer xmlSerializer = new XmlSerializer( data.GetType() );

        using ( StringWriter textWriter = new StringWriter() )
        {
            xmlSerializer.Serialize( textWriter, data );

            serialisedData = textWriter.ToString();
        }

        return serialisedData;
    }

    public T Deserialise<T>( string serialisedData )
    {
        T data = default( T );

        using ( StringReader textReader = new StringReader( serialisedData ) )
        {
            XmlSerializer serializer = new XmlSerializer( typeof( T ) );

            data = (T)serializer.Deserialize( textReader );
        }

        return data;
    }
}
