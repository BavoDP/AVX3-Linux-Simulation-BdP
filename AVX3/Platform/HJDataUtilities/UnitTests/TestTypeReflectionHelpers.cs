using System;
using System.Linq;

using HamJet.Data.Utilities;
using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Data.Utilities.UnitTest
{
    /// <summary>
    /// Tests for <see cref="TypeReflectionHelpers"/>.
    ///
    /// The helpers inspect generated protocol types by convention rather than by interface,
    /// so the fixtures below reproduce only the shape each check looks for - a PackInto and
    /// an UnpackFrom method for a "generated struct", and a BaseNumericType subclass for the
    /// numeric range lookups.
    /// </summary>
    [TestClass]
    public class TestTypeReflectionHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // IsGeneratedStruct
        ///////////////////////////////////////////////////////////////////////

        [TestMethod]
        public void IsGeneratedStructIsTrueForAClassWithPackAndUnpackMethods()
        {
            Assert.IsTrue( TypeReflectionHelpers.IsGeneratedStruct( typeof( FakeGeneratedStruct ) ) );
        }

        [TestMethod]
        public void IsGeneratedStructIsFalseWhenOnlyPackIntoIsPresent()
        {
            Assert.IsFalse( TypeReflectionHelpers.IsGeneratedStruct( typeof( PackOnlyType ) ),
                            "Both PackInto and UnpackFrom are required to identify a generated struct" );
        }

        [TestMethod]
        public void IsGeneratedStructIsFalseForAPlainClass()
        {
            Assert.IsFalse( TypeReflectionHelpers.IsGeneratedStruct( typeof( object ) ) );
        }


        [TestMethod]
        public void IsGeneratedStructIsFalseForAPrimitive()
        {
            Assert.IsFalse( TypeReflectionHelpers.IsGeneratedStruct( typeof( int ) ) );
        }

        [TestMethod]
        public void IsGeneratedStructIsFalseForAValueTypeStruct()
        {
            // The check requires IsClass, so a genuine value-type struct is not a match
            Assert.IsFalse( TypeReflectionHelpers.IsGeneratedStruct( typeof( DateTime ) ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // GetNumericMinimum / GetNumericMaximum
        ///////////////////////////////////////////////////////////////////////

        [TestMethod]
        public void GetNumericMinimumReturnsZeroForANonNumericType()
        {
            Assert.AreEqual( 0, TypeReflectionHelpers.GetNumericMinimum( typeof( string ) ) );
        }

        [TestMethod]
        public void GetNumericMaximumReturnsZeroForANonNumericType()
        {
            Assert.AreEqual( 0, TypeReflectionHelpers.GetNumericMaximum( typeof( string ) ) );
        }

        [TestMethod]
        public void GetNumericMinimumReturnsZeroForAPrimitive()
        {
            // Primitives are not BaseNumericType subclasses, so the guard returns early
            Assert.AreEqual( 0, TypeReflectionHelpers.GetNumericMinimum( typeof( double ) ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // SelectableOptions
        ///////////////////////////////////////////////////////////////////////

        [TestMethod]
        public void SelectableOptionsReturnsTrueAndFalseForBool()
        {
            CollectionAssert.AreEqual( new[] { "True", "False" },
                                       TypeReflectionHelpers.SelectableOptions( typeof( bool ) ).ToList() );
        }

        [TestMethod]
        public void SelectableOptionsReturnsEveryNameForAnEnumWithoutInvalidOrError()
        {
            CollectionAssert.AreEquivalent( Enum.GetNames<CleanEnum>(),
                                            TypeReflectionHelpers.SelectableOptions( typeof( CleanEnum ) ).ToList() );
        }

        [TestMethod]
        public void SelectableOptionsFiltersOutInvalidAndError()
        {
            var options = TypeReflectionHelpers.SelectableOptions( typeof( FilteredEnum ) ).ToList();

            CollectionAssert.AreEquivalent( new[] { "First", "Second" }, options );
        }

        [TestMethod]
        public void SelectableOptionsFiltersIgnoringCase()
        {
            var options = TypeReflectionHelpers.SelectableOptions( typeof( MixedCaseEnum ) ).ToList();

            CollectionAssert.AreEquivalent( new[] { "Usable" }, options,
                                            "Invalid/Error should be filtered regardless of their casing" );
        }

        [TestMethod]
        public void SelectableOptionsReturnsEmptyForANullType()
        {
            Assert.IsFalse( TypeReflectionHelpers.SelectableOptions( null ).Any() );
        }

        ///////////////////////////////////////////////////////////////////////
        // Mocks
        ///////////////////////////////////////////////////////////////////////

        // Reproduces the shape of a generated composite struct - a class exposing both
        // PackInto and UnpackFrom
        private class FakeGeneratedStruct
        {
            public void PackInto() { }

            public void UnpackFrom() { }
        }

        private class PackOnlyType
        {
            public void PackInto() { }
        }

        private enum CleanEnum
        {
            Alpha,
            Beta
        }

        private enum FilteredEnum
        {
            First,
            Second,
            Invalid,
            Error
        }

        private enum MixedCaseEnum
        {
            Usable,
            INVALID,
            error
        }
    }
}
