using System;
using System.Windows;
using System.Windows.Data;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewResources.Converters;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestBoolToVisibilityConverter
    {
        [TestMethod]
        public void TestConvertTrue()
        {
            var boolToVisibilityConverter = new BoolToVisibilityConverter();

            Visibility visibility = (Visibility)boolToVisibilityConverter.Convert( true, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Visible, visibility);
        }

        [TestMethod]
        public void TestConvertFalse()
        {
            var boolToVisibilityConverter = new BoolToVisibilityConverter();

            Visibility visibility = (Visibility)boolToVisibilityConverter.Convert( false, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Collapsed, visibility);
        }

        [TestMethod]
        public void TestConvertNull()
        {
            var boolToVisibilityConverter = new BoolToVisibilityConverter();

            Visibility visibility = (Visibility)boolToVisibilityConverter.Convert( null, null, null, System.Globalization.CultureInfo.InvariantCulture );

            Assert.AreEqual(Visibility.Collapsed, visibility);
        }
    }
}