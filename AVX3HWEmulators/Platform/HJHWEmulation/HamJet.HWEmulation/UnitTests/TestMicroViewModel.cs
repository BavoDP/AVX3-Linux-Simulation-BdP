using Microsoft.VisualStudio.TestTools.UnitTesting;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    [DeploymentItem( @"UnitTests\HAL.xml" )]
    public class TestMicroViewModel
    {
        [TestMethod]
        public void TestMicroViewModelCreation()
        {
            MicroViewModel micro = new MicroViewModel( "HAL.xml", 0, 1 );
            Assert.AreEqual( "MON_48V", micro.ADCChannel( "ADC2", "MON_48V" ).Name );
            Assert.AreEqual( "DBG_GPIO", micro.IOPin( "GPIOB", "DBG_GPIO" ).Name );
            Assert.AreEqual( "Debug", micro.USART( "USART1" ).Name );
        }

        [TestMethod]
        public void TestMicroViewModelBadArgs()
        {
            MicroViewModel micro = new MicroViewModel( "HAL.xml", 0, 1 );
            Assert.IsNull( micro.ADCChannel( "ADC42", "MON_48V" ) );
            Assert.IsNull( micro.IOPin( "GPIOB", "DBG_GPIOOOO" ) );
            Assert.IsNull( micro.USART( "USART1000" ) );
        }
    }
}
