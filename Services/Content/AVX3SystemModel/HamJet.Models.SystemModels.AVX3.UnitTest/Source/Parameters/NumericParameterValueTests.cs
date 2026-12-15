
using System.Xml;
using Microsoft.VisualStudio.TestTools.UnitTesting;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3.UnitTest
{
    // Regression tests motivated by: http://hamctl/trac/ticket/10823
    //
    // Enum entries are authored with spaces in the Types definitions (eg <entry name="XCI 1" value="208"/>)
    // but codegen emits them without spaces (eg Address.Values.XCI1). AllowEnums has always tolerated
    // either spelling, but the intended value did not: a spaced name failed EnumHelpers.IsEnumValueName
    // and was then silently reinterpreted as a number by BaseNumericType.BaseValue, so "XCI 1" resolved
    // to 1 rather than 208 and was bound to the unit as address 1.
    [TestClass]
    public class NumericParameterValueTests
    {
        private const string _AddressAllowEnums = "First,XCI 1,XCI 2,Station 1,Station 2,LastAssigned,Global";

        private static XmlElement MakeDefinition( string allowEnums )
        {
            var document = new XmlDocument();
            var definition = document.AddElement( "NumericParameter" );

            var allowEnumsAttribute = document.CreateAttribute( "AllowEnums" );
            allowEnumsAttribute.Value = allowEnums;
            definition.Attributes.Append( allowEnumsAttribute );

            return definition;
        }

        private static NumericParameterValue MakeAddressValue( string allowEnums = _AddressAllowEnums )
        {
            return new NumericParameterValue( typeof( Types.XCTypes.Address ), 8, MakeDefinition( allowEnums ) );
        }

        // The specific failure: "XCI 1" must resolve to 208, not 1
        [TestMethod()]
        public void TestSpacedEnumNameResolvesToEnumBaseValue()
        {
            var value = MakeAddressValue();

            value.SerialisedValue = "XCI 1";

            Assert.AreEqual( "XCI1", value.SerialisedValue );
            Assert.AreEqual( 208L, value.BaseValue );
        }

        // The spelling emitted by codegen must keep working
        [TestMethod()]
        public void TestUnspacedEnumNameResolvesToEnumBaseValue()
        {
            var value = MakeAddressValue();

            value.SerialisedValue = "XCI1";

            Assert.AreEqual( "XCI1", value.SerialisedValue );
            Assert.AreEqual( 208L, value.BaseValue );
        }

        // An intended value of "XCI 1" must match a retrieved value of 208, which is what the
        // Mismatched/Matched parameter state is derived from
        [TestMethod()]
        public void TestSpacedEnumNameEqualsRetrievedEnumBaseValue()
        {
            var value = MakeAddressValue();

            value.SerialisedValue = "XCI 1";

            Assert.IsTrue( value.EqualsRetrievedValue( "208" ) );
            Assert.IsFalse( value.EqualsRetrievedValue( "1" ) );
        }

        // Free-form numeric entry must be left completely alone
        [TestMethod()]
        public void TestNumericValueIsNotNormalised()
        {
            var value = MakeAddressValue();

            value.SerialisedValue = "100";

            Assert.AreEqual( "100", value.SerialisedValue );
            Assert.AreEqual( 100L, value.BaseValue );
            Assert.IsTrue( value.EqualsRetrievedValue( "100" ) );
        }

        // Normalisation is deliberately narrow: it only applies to names that are actually declared in
        // AllowEnums, so it cannot change the meaning of any other value
        [TestMethod()]
        public void TestUndeclaredEnumNameIsNotNormalised()
        {
            // "Station 1" is a real Address entry, but is not allowed by this definition
            var value = MakeAddressValue( "First,XCI 1,XCI 2" );

            value.SerialisedValue = "Station 1";

            Assert.AreEqual( "Station 1", value.SerialisedValue );
        }

        // A parameter with no AllowEnums has no declared names, so nothing is ever rewritten
        [TestMethod()]
        public void TestValueIsNotNormalisedWhenNoEnumsAreAllowed()
        {
            var value = MakeAddressValue( string.Empty );

            value.SerialisedValue = "XCI 1";

            Assert.AreEqual( "XCI 1", value.SerialisedValue );
        }
    }
}
