using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    public class TestLEDGroupViewModel
    {
        [TestMethod]
        public void TestLEDGroup()
        {
            GPIOChannel ledRedPin = new GPIOChannel();
            GPIOChannel ledGreenPin = new GPIOChannel();
            LEDViewModel ledGreen = new LEDViewModel( LEDColour.Green, ledGreenPin );
            LEDViewModel ledRed = new LEDViewModel( LEDColour.Red, ledRedPin );
            StatusLampViewModel ledGroup = new StatusLampViewModel( "TestGroup", ledGreen, ledRed );

            Assert.AreEqual( LEDColour.Red, ledGroup.RedLED.Colour );
            Assert.AreEqual( LEDColour.Green, ledGroup.GreenLED.Colour );

            ledRedPin.Level = GPIOPinLevel.Hi;
            Assert.AreEqual( LEDState.On, ledGroup.RedLED.State );

            ledRedPin.Level = GPIOPinLevel.Lo;
            Assert.AreEqual( LEDState.Off, ledGroup.RedLED.State );

            ledGreenPin.Level = GPIOPinLevel.Hi;
            Assert.AreEqual( LEDState.On, ledGroup.GreenLED.State );

            ledGreenPin.Level = GPIOPinLevel.Lo;
            Assert.AreEqual( LEDState.Off, ledGroup.GreenLED.State );
        }
    }

}
