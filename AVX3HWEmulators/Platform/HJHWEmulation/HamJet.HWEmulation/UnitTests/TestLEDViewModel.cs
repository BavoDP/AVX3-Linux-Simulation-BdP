using System;
using System.Collections.Generic;
using System.ComponentModel;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    public class TestLEDViewModel
    {
        [TestMethod]
        public void TestLED()
        {
            GPIOChannel ledPin = new GPIOChannel();
            LEDViewModel led = new LEDViewModel( LEDColour.Red, ledPin );
            Assert.AreEqual( LEDColour.Red, led.Colour );

            ledPin.Level = GPIOPinLevel.Hi;
            Assert.AreEqual( LEDState.On, led.State );

            ledPin.Level = GPIOPinLevel.Lo;
            Assert.AreEqual( LEDState.Off, led.State );

            ledPin.Sense = GPIOPinSense.Inverted;

            ledPin.Level = GPIOPinLevel.Hi;
            Assert.AreEqual( LEDState.Off, led.State );

            ledPin.Level = GPIOPinLevel.Lo;
            Assert.AreEqual( LEDState.On, led.State );
        }

        [TestMethod]
        public void TestLEDEvents()
        {
            GPIOChannel ledPin = new GPIOChannel();
            LEDViewModel led = new LEDViewModel( LEDColour.Red, ledPin );
            Assert.AreEqual( LEDColour.Red, led.Colour );

            List<string> receivedEvents = new List<string>();
            led.PropertyChanged += ( object sender, PropertyChangedEventArgs e ) => receivedEvents.Add( e.PropertyName );

            Assert.IsEmpty( receivedEvents);
            led.Colour = LEDColour.Green;
            Assert.HasCount( 1, receivedEvents );
        }
    }
}
