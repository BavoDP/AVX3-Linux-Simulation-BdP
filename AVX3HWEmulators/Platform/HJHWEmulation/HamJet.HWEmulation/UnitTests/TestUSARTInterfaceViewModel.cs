using System.Text;
using System.Windows.Input;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.UnitTest
{
    [TestClass]
    public class TestUSARTInterfaceViewModel : TestWithActiveDispatcher
    {

        USART _testUsart;

        [TestInitialize]
        public void Initialize()
        {
        }

        [TestMethod]
        public void TestUSARTInterface()
        {
            // Need to use the TestWithActiveDispatcher to run the test
            // asynchronously so that the DispatchTimer in USARTInterfaceViewModel
            // can run correctly
            base.BeginExecuteTest();
        }

        protected override void ExecuteTestAsync()
        {
            Assert.IsTrue( base.IsRunningOnWorkerThread );

            _testUsart = new USART();
            _testUsart.PortNumber = 0;
            _testUsart.Port = "USART1";
            _testUsart.Name = "Test";

            USARTInterfaceViewModel usartVM = new USARTInterfaceViewModel( _testUsart );

            usartVM.PropertyChanged += usartVM_PropertyChanged;

            _expectedScreenBuffer = "B";
            _testUsart.AddByteToRXBuffer( 0x42 );
            _testUsart.SignalNewRXData();
            base.WaitWithoutBlockingDispatcher( new System.TimeSpan( 0, 0, 0, 1 ) );
            Assert.IsTrue( _screenBufferUpdatedSuccessfully );

            _expectedScreenBuffer = "BO";
            _testUsart.AddByteToRXBuffer( 0x4F );
            _testUsart.SignalNewRXData();
            base.WaitWithoutBlockingDispatcher( new System.TimeSpan( 0, 0, 0, 1 ) );
            Assert.IsTrue( _screenBufferUpdatedSuccessfully );

            _expectedScreenBuffer = "BOO";
            _testUsart.AddByteToRXBuffer( 0x4F );
            _testUsart.SignalNewRXData();
            base.WaitWithoutBlockingDispatcher( new System.TimeSpan( 0, 0, 0, 1 ) );
            Assert.IsTrue( _screenBufferUpdatedSuccessfully );

            _expectedScreenBuffer = "42 4F 4F ";
            usartVM.ScreenBufferMode = "Hex";
            base.WaitWithoutBlockingDispatcher( new System.TimeSpan( 0, 0, 0, 1 ) );
            Assert.IsTrue( _screenBufferUpdatedSuccessfully );

            // Let the base class know that the test is over
            // so that it can turn off the worker thread's
            // message pump.
            base.EndExecuteTest();
        }

        private bool _screenBufferUpdatedSuccessfully;
        private string _expectedScreenBuffer;

        private void usartVM_PropertyChanged( object sender, System.ComponentModel.PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == "ScreenBufferText" )
            {
                USARTInterfaceViewModel u = sender as USARTInterfaceViewModel;
                if ( u.ScreenBufferText == _expectedScreenBuffer )
                {
                    _screenBufferUpdatedSuccessfully = true;
                }
                else
                {
                    _screenBufferUpdatedSuccessfully = false;
                }
            }
        }

        [TestMethod]
        public void TestUSARTDisplayModes()
        {
            USART testUsart = new USART();
            testUsart.PortNumber = 0;
            testUsart.Port = "USART1";
            testUsart.Name = "Test";
            USARTInterfaceViewModel usartVM = new USARTInterfaceViewModel( testUsart );
            string[] expected = { "ASCII", "Hex" };
            Assert.HasCount( expected.Length, usartVM.ModeNames );
            for ( int i = 0; i < expected.Length; i++ )
            {
                Assert.AreEqual( expected[i], usartVM.ModeNames[i] );
            }

            Assert.AreEqual( expected[0], usartVM.ScreenBufferMode );
            usartVM.ScreenBufferMode = expected[1];
            Assert.AreEqual( expected[1], usartVM.ScreenBufferMode );
        }

        [TestMethod]
        public void TestCommandHandlers()
        {
            USART testUsart = new USART();
            testUsart.PortNumber = 0;
            testUsart.Port = "USART1";
            testUsart.Name = "Test";
            USARTInterfaceViewModel usartVM = new USARTInterfaceViewModel( testUsart );

            usartVM.NewInputCommand.Command.Execute( "h" );
            Assert.AreEqual( Encoding.ASCII.GetBytes( "h" )[0], testUsart.TXBuffer[0] );

            usartVM.SpecialInputCommand.Command.Execute( Key.Space );
            Assert.AreEqual( Encoding.ASCII.GetBytes( " " )[0], testUsart.TXBuffer[1] );

        }
    }
}
