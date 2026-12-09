using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    [DeploymentItem( @"UnitTests\HAL.xml" )]
    public class TestMicroAndInterfacesViewModel
    {
        [TestMethod]
        public void TestMicroAndInterfacesViewModelCreation()
        {
            var micro = new MicroViewModel("HAL.xml", 0, 1);

            var ledRedPin = new GPIOChannel();
            var ledGreenPin = new GPIOChannel();
            var ledGreen = new LEDViewModel(LEDColour.Green, ledGreenPin);
            var ledRed = new LEDViewModel(LEDColour.Red, ledRedPin);
            var ledGroup = new StatusLampViewModel("TestGroup", ledGreen, ledRed);

            new USARTInterfaceViewModel( micro.USART("USART1") );

            var mon5V = new VoltageInputViewModel("MON_5V", micro.ADCChannel("ADC2", "MON_5V"), 6.6, 3.3, 1000, 1000);

            var microAndInterfaces = new MicroAndInterfacesViewModel(micro);
            microAndInterfaces.AddLEDGroup(ledGroup);
            microAndInterfaces.AddVoltageInput(mon5V);

            // Test accessing micro properties
            Assert.AreEqual("Debug", microAndInterfaces.Micro.USART("USART1").Name);
            Assert.AreEqual("MON_48V", microAndInterfaces.Micro.ADCChannel("ADC2", "MON_48V").Name);

            // Test accessing LED properties
            Assert.AreEqual(LEDColour.Red, microAndInterfaces.LEDGroups[0].RedLED.Colour);
            Assert.AreEqual(LEDColour.Green, microAndInterfaces.LEDGroups[0].GreenLED.Colour);
        }
    }
}
