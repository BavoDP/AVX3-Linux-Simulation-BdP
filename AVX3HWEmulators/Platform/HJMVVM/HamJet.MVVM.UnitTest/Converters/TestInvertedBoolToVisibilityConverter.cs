using System;
using System.Windows;
using System.Windows.Data;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewResources.Converters;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestInvertedBoolToVisibilityConverter
    {
        [TestMethod]
        public void TestConvertTrue()
        {
            var invertedBoolToVisibilityConverter = new InvertedBoolToVisibilityConverter();

            Visibility visibility = (Visibility)invertedBoolToVisibilityConverter.Convert( true, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Collapsed, visibility);
        }

        [TestMethod]
        public void TestConvertFalse()
        {
            var invertedBoolToVisibilityConverter = new InvertedBoolToVisibilityConverter();

            Visibility visibility = (Visibility)invertedBoolToVisibilityConverter.Convert( false, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Visible, visibility);
        }

        [TestMethod]
        public void TestConvertNull()
        {
            var invertedBoolToVisibilityConverter = new InvertedBoolToVisibilityConverter();

            Visibility visibility = (Visibility)invertedBoolToVisibilityConverter.Convert( null, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Collapsed, visibility);
        }
    }
}
