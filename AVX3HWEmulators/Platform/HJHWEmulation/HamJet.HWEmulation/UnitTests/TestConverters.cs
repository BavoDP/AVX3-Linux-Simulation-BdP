using System.Windows.Media;
using System.Windows;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel.Converters;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    public class TestConverters
    {
        [TestMethod]
        public void TestLEDColourToBrushConverter()
        {
            LEDColourToBrushConverter conv = new LEDColourToBrushConverter();
            SolidColorBrush brush = conv.Convert( LEDColour.Green, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.Green, brush.Color );
            brush = conv.Convert( LEDColour.Red, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.Red, brush.Color );
            brush = conv.Convert( LEDColour.White, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.White, brush.Color );
            brush = conv.Convert( LEDColour.Orange, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.Orange, brush.Color );

            // Test non-existent colour reverts to Transparent
            brush = conv.Convert( (LEDColour)55, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.Transparent, brush.Color );

            brush = conv.Convert( null, typeof( SolidColorBrush ), null, null ) as SolidColorBrush;
            Assert.AreEqual( Colors.Transparent, brush.Color );

            // No convert back
            Assert.IsNull( conv.ConvertBack( brush, typeof( LEDColour ), null, null ) );

        }

        [TestMethod]
        public void TestLEDStateToVisibilityConverter()
        {
            LEDStateToVisibilityConverter conv = new LEDStateToVisibilityConverter();
            Visibility vis = (Visibility)conv.Convert( LEDState.Off, typeof( Visibility ), null, null );
            Assert.AreEqual( Visibility.Collapsed, vis );
            vis = (Visibility)conv.Convert( LEDState.On, typeof( Visibility ), null, null );
            Assert.AreEqual( Visibility.Visible, vis );

            // test non existent state reverts to collapsed
            vis = (Visibility)conv.Convert( (LEDState)2, typeof( Visibility ), null, null );
            Assert.AreEqual( Visibility.Collapsed, vis );

            vis = (Visibility)conv.Convert( null, typeof( Visibility ), null, null );
            Assert.AreEqual( Visibility.Collapsed, vis );

            // no convert back
            Assert.IsNull( conv.ConvertBack( vis, typeof( LEDState ), null, null ) );

        }
    }
}
