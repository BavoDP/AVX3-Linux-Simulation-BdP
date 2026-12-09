using System;
using System.Windows;
using System.Windows.Data;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewResources.Converters;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestSizeInBytesToStringConverter
    {
        [TestMethod]
        public void TestConvertBytes()
        {
            double Byte = 1.0;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 0 * Byte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "0 B", size );

            size = (string)converter.Convert( 42 * Byte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "42 B", size );

            size = (string)converter.Convert( 1023 * Byte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1023 B", size );

        }

        [TestMethod]
        public void TestConvertKiloBytes()
        {
            double KiloByte = 1024.0;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 1 * KiloByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1.00 KB", size);

            size = (string)converter.Convert( 42 * KiloByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "42.00 KB", size );

            size = (string)converter.Convert( 1024 * KiloByte - 1, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1024.00 KB", size );
        }

        [TestMethod]
        public void TestConvertMegaBytes()
        {
            double MegaByte = 1024.0 * 1024.0;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 1 * MegaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1.00 MB", size );

            size = (string)converter.Convert( 42 * MegaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "42.00 MB", size );

            size = (string)converter.Convert( 1024 * MegaByte - 1, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1024.00 MB", size );
        }

        [TestMethod]
        public void TestConvertGigaBytes()
        {
            double GigaByte = 1024.0 * 1024.0 * 1024.0;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 1 * GigaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1.00 GB", size );

            size = (string)converter.Convert( 42 * GigaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "42.00 GB", size );

            size = (string)converter.Convert( 1024 * GigaByte - 1, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1024.00 GB", size );
        }

        [TestMethod]
        public void TestConvertTeraBytes()
        {
            double TeraByte = 1024.0 * 1024.0 * 1024.0 * 1024.0;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 1 * TeraByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1.00 TB", size );

            size = (string)converter.Convert( 42 * TeraByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "42.00 TB", size );

            size = (string)converter.Convert( 1024 * TeraByte - 1, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1024.00 TB", size );
        }

        [TestMethod]
        public void TestConvertPetaBytes()
        {
            double PetaByte = 1024.0 * 1024.0 * 1024.0 * 1024.0 * 1024;

            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( 1 * PetaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1024.00 TB", size );

            size = (string)converter.Convert( 42 * PetaByte, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "43008.00 TB", size );

            size = (string)converter.Convert( 1024 * PetaByte - 1, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "1048576.00 TB", size );
        }

        [TestMethod]
        public void TestConvertNegativeBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -0.0, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "0 B", size );

            size = (string)converter.Convert( -42.0, null, null, System.Globalization.CultureInfo.InvariantCulture );
            Assert.AreEqual( "-42 B", size );
        }

        [TestMethod]
        public void TestConvertNegativeKiloBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -42.0 * 1024, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual( "-42.00 KB", size );
        }

        [TestMethod]
        public void TestConvertNegativeMegaBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -42.0 * 1024 * 1024, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual( "-42.00 MB", size );
        }

        [TestMethod]
        public void TestConvertNegativeGigaBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -42.0 * 1024 * 1024 * 1024, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual( "-42.00 GB", size );
        }

        [TestMethod]
        public void TestConvertNegativeTeraBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -42.0 * 1024 * 1024 * 1024 * 1024, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual( "-42.00 TB", size );
        }

        [TestMethod]
        public void TestConvertNegativePetaBytes()
        {
            var converter = new SizeInBytesToStringConverter();

            string size = (string)converter.Convert( -42.0 * 1024 * 1024 * 1024 * 1024 * 1024, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual( "-43008.00 TB", size );
        }
    }
}
