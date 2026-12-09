using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    [DeploymentItem( @"UnitTests\HAL.xml" )]
    public class TestModel
    {
        static string HALPath = "HAL.xml";

        [TestMethod]
        public void TestHALLoadFromFile()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 5, model.GPIOs );
            Assert.AreEqual( "NTU", model.Unit );
            Assert.AreEqual( "main", model.Micro );
        }

        [TestMethod]
        public void TestADC()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            // Test the model creation
            Assert.HasCount( 1, model.ADCs );
            ADC adc = model.ADCs[0];
            Assert.AreEqual( "ADC2", adc.Port );
            Assert.AreEqual( "MON_48V", adc.Channels[0].Name );
            Assert.AreEqual( "MON_5V", adc.Channels[1].Name );
            Assert.AreEqual( "1_VTS", adc.Channels[2].Name );
            Assert.AreEqual( "1_VREFINT", adc.Channels[3].Name );
            Assert.AreEqual( "1_VBAT", adc.Channels[4].Name );

            Assert.AreEqual( (UInt32)8, adc.Channels[0].Identifier );
            Assert.AreEqual( (UInt32)42, adc.Channels[0].Value );

            // Test the get functions
            Assert.AreEqual( adc.Channels[1], model.ADCChannel( "ADC2", "MON_5V" ) );
            Assert.AreEqual( adc.Channels[1], model.ADCChannel( "ADC2", 9 ) );
            Assert.AreEqual( adc.Channels[0], model.ADCChannel( "ADC2", 8 ) );
        }

        [TestMethod]
        public void TestCAN()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 2, model.CANs );
            // We do not emulate CAN in HWEmulators so just making sure it's in our model is enough
        }

        [TestMethod]
        public void TestGPIO()
        {
            // Test the model creation
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 5, model.GPIOs );
            GPIO gpioB = model.GPIOs[1];
            Assert.AreEqual( "GPIOB", gpioB.Port );

            Assert.AreEqual( "MON_48V", gpioB.Channels[0].Name );
            Assert.AreEqual( (UInt32)0, gpioB.Channels[0].Identifier );
            Assert.AreEqual( GPIOPinType.Analog, gpioB.Channels[0].Type );

            Assert.AreEqual( "DBG_GPIO", gpioB.Channels[5].Name );
            Assert.AreEqual( (UInt32)5, gpioB.Channels[5].Identifier );
            Assert.AreEqual( GPIOPinType.Output, gpioB.Channels[5].Type );
            Assert.AreEqual( GPIOPinMode.PushPull, gpioB.Channels[5].Mode );
            Assert.AreEqual( GPIOPinSense.Normal, gpioB.Channels[5].Sense );

            // Test the get functions
            Assert.AreEqual( gpioB.Channels[5], model.IOPin( "GPIOB", "DBG_GPIO" ) );
            Assert.AreEqual( gpioB.Channels[5], model.IOPin( "GPIOB", 5 ) );
            Assert.AreEqual( gpioB.Channels[5], model.IOPin( gpioB.PortNumber, 5 ) );

            GPIOChannel debug = model.IOPin( "GPIOB", "DBG_GPIO" );
            Assert.AreEqual( GPIOPinState.Active, debug.InitialState );
            Assert.AreEqual( GPIOPinLevel.Hi, debug.DefaultLevel );
            Assert.AreEqual( GPIOPinLevel.Hi, debug.Level );
            debug.Level = GPIOPinLevel.Lo;
            Assert.AreEqual( GPIOPinLevel.Lo, debug.Level );
            debug.Level = GPIOPinLevel.Hi;
            Assert.AreEqual( GPIOPinLevel.Hi, debug.Level );
        }

        [TestMethod]
        public void TestI2C()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 1, model.I2Cs );
            // We do not currently emulate I2C in HWEmulators so just making sure it's in our model is enough
        }

        [TestMethod]
        public void TestPWM()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 1, model.PWMs );
            // We do not currently emulate PWM in HWEmulators so just making sure it's in our model is enough
        }

        [TestMethod]
        public void TestSPI()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 1, model.SPIs );
            SPI spi1 = model.SPIs[0];

            Assert.AreEqual( "SPI1", spi1.Port );
            Assert.AreEqual( "Mem", spi1.Name );
            Assert.AreEqual( CommsMethod.Blocking, spi1.Method );
            Assert.AreEqual( BusForm.Master, spi1.Form );
            Assert.AreEqual( CommsTransferMode.FullDuplex, spi1.TransferMode );
            Assert.AreEqual( (UInt32)18000000, spi1.BitRate );
            Assert.AreEqual( (UInt32)0, spi1.ClockMode );
        }

        [TestMethod]
        public void TestuPClocks()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 1, model.uPClockSource );
            uPClockSource source = model.uPClockSource[0];

            Assert.AreEqual( (UInt32)24000000, source.Clock );
            Assert.AreEqual( (UInt32)72000000, source.SystemClock );

            Assert.AreEqual( "hclk", source.Clocks[0].Name );
            Assert.AreEqual( (UInt32)72000000, source.Clocks[0].Frequency );

            Assert.AreEqual( "pclk1", source.Clocks[1].Name );
            Assert.AreEqual( (UInt32)36000000, source.Clocks[1].Frequency );

            Assert.AreEqual( "pclk2", source.Clocks[2].Name );
            Assert.AreEqual( (UInt32)72000000, source.Clocks[2].Frequency );

            Assert.AreEqual( "adcclk", source.Clocks[3].Name );
            Assert.AreEqual( (UInt32)36000000, source.Clocks[3].Frequency );
        }

        [TestMethod]
        public void TestUSARTs()
        {
            // Test model creation
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 2, model.USARTs );
            USART usart1 = model.USARTs[0];
            USART usart2 = model.USARTs[1];
            Assert.AreEqual( "Debug", usart1.Name );
            Assert.AreEqual( "USART1", usart1.Port );
            Assert.AreEqual( USARTMode.Asynchronous, usart1.Mode );
            Assert.AreEqual( CommsTransferMode.FullDuplex, usart1.TransferMode );
            Assert.AreEqual( (UInt32)115200, usart1.Baud );

            // Test get functions
            Assert.AreEqual( usart1, model.USARTPort( "USART1" ) );
            Assert.AreEqual( usart1, model.USARTPort( 0 ) );

            Assert.AreEqual( usart2, model.USARTPort( "USART2" ) );
            Assert.AreEqual( usart2, model.USARTPort( 1 ) );
        }

        private bool _usart1eventTriggeredCorrectly;
        [TestMethod]
        public void TestUSARTEvents()
        {
            HAL model = HAL.LoadFromFile( HALPath, false );
            Assert.HasCount( 2, model.USARTs );
            USART usart1 = model.USARTs[0];
            usart1.PropertyChanged += usart1_PropertyChanged;
            usart1.DataReceivedEvent += usart1_DataReceived;
            _usart1eventTriggeredCorrectly = false;
            usart1.AddByteToTXBuffer( 0x42 );
            usart1.FlushTXBuffer();
            Assert.IsTrue( _usart1eventTriggeredCorrectly );

            _usart1eventTriggeredCorrectly = false;
            usart1.AddByteToRXBuffer( 0x11 );
            usart1.SignalNewRXData();
            Assert.IsTrue( _usart1eventTriggeredCorrectly );
        }

        private void usart1_PropertyChanged( object sender, System.ComponentModel.PropertyChangedEventArgs e )
        {
            USART u = sender as USART;
            if ( e.PropertyName == "TXBuffer" && u.TXBuffer[0] == 0x42 )
            {
                _usart1eventTriggeredCorrectly = true;
            }
            else if ( e.PropertyName == "RXBuffer" && u.RXBuffer[0] == 0x11 )
            {
                _usart1eventTriggeredCorrectly = true;
            }
            else
            {
                _usart1eventTriggeredCorrectly = false;
            }
        }

        private void usart1_DataReceived( object sender, System.EventArgs e )
        {
            USART u = sender as USART;
            if ( u.RXBuffer[0] == 0x11 )
            {
                _usart1eventTriggeredCorrectly = true;
            }
            else
            {
                _usart1eventTriggeredCorrectly = false;
            }
        }
    }
}
