using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    public class TestUSARTLinkViewModel
    {
        [TestMethod]
        public void TestExample()
        {
            USART u1 = new USART();
            USART u2 = new USART();
            u1.Port = "USART1";
            u2.Port = "USART2";
            USARTLinkViewModel uVM = new USARTLinkViewModel( u1, u2 );
            Byte expectedByte = 0x42;
            u1.AddByteToRXBuffer( expectedByte );
            u1.SignalNewRXData();
            Assert.IsEmpty( u1.RXBuffer );
            Assert.AreEqual( expectedByte, u2.TXBuffer[0] );

            expectedByte = 0x66;
            u2.AddByteToRXBuffer( expectedByte );
            u2.SignalNewRXData();
            Assert.IsEmpty( u2.RXBuffer );
            Assert.AreEqual( expectedByte, u1.TXBuffer[0] );
        }
    }
}
