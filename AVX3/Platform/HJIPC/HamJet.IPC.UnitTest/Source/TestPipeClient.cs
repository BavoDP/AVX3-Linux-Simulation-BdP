using System;
using System.Threading;
using System.IO.Pipes;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Protocols.IPCProtocol;
using HamJet.IPC.NamedPipes;
using HamJet.Data.Utilities;
using System.Runtime.InteropServices;

namespace HamJet.IPC.UnitTest
{
    [TestClass]
    public class TestPipeClient
    {
        private AutoResetEvent _canMessageReceived;
        private AutoResetEvent _wireMessageReceived;
        private AutoResetEvent _clientConnected;
        private AutoResetEvent _clientDisconnnected;

        private PipeServer _pipeServer;

        private CANMessage _receivedCANMessage = null;
        private LevelWireMessage _receivedWireMessage = null;
        private string _pipeName;

        private const string _PipeNamePrefix = "UNITTEST.PIPESERVER";

        [TestInitialize]
        public void InitialiseTest()
        {
            _canMessageReceived = new AutoResetEvent( false );
            _wireMessageReceived = new AutoResetEvent( false );
            _clientConnected = new AutoResetEvent( false );
            _clientDisconnnected = new AutoResetEvent( false );

            // Create PipeServer with unique name
            // The OS takes its time closing the pipe, this forces the next test to use
            // a new pipe.
            _pipeName = $"{_PipeNamePrefix}.{Guid.NewGuid():N}";
            _pipeServer = new PipeServer( _pipeName );
            _pipeServer.Start();
            _pipeServer.ClientConnectedEvent += this.OnClientConnected;
            _pipeServer.ClientDisconnectedEvent += this.OnClientDisconnected;
        }

        [TestCleanup]
        public void CleanupTest()
        {
            _pipeServer.Stop();
        }

        [TestMethod]
        public void TestConnect()
        {
            // Create PipeClient
            var pipeClient = new PipeClient( _pipeName );

            if ( !_clientConnected.WaitOne( 3000 ) )
            {
                Assert.Fail( "Client did not connect within the timeout" );
            }

            // Check that it is connected
            Assert.IsTrue( pipeClient.IsConnected );

            pipeClient.Stop();
        }

        [TestMethod]
        public void TestReceive()
        {
            if ( !RuntimeInformation.IsOSPlatform( OSPlatform.Windows ) )
            {
                throw new PlatformNotSupportedException( $"Not running on Windows - this method is unsupported: {StringHelpers.MethodName()}" );
            }

            var decoder = new FormattedMessageDecoder();
            decoder.CANEvent += this.OnCANMessageReceived;

            var pipeClient = new PipeClient( _pipeName, readMode: PipeTransmissionMode.Message );


            if ( !_clientConnected.WaitOne( 3000 ) )
            {
                Assert.Fail( "Client did not connect within the timeout" );
            }

            pipeClient.MessageReceivedEvent += decoder.OnMessageReceived;

            // Send data
            byte[] data = new byte[5];
            data[0] = 0x05;
            data[1] = 0x06;
            data[2] = 0x07;
            data[3] = 0x08;
            data[4] = 0x09;

            var canMessage = new CANMessage( 12345, 5, data, 5, 66 );
            _pipeServer.Write( canMessage.ToBytes() );

            // Wait on MessageReceived event from the event handler (with timeout of 10 seconds)
            // The threshold was previously 3 seconds, but this is too low for buildbot when
            // running all the nightly builds in parallel.
            if ( !_canMessageReceived.WaitOne( 10000 ) )
            {
                // Check if message has been received and that it is the correct message
                Assert.Fail( "Message not received" );
            }

            Assert.IsNotNull( _receivedCANMessage );
            Assert.AreEqual( (uint)5, _receivedCANMessage.DLC );
            Assert.AreEqual( (uint)12345, _receivedCANMessage.Arbitrator );
            Assert.AreEqual( (byte)0x05, _receivedCANMessage.Data[0] );
            Assert.AreEqual( (byte)0x06, _receivedCANMessage.Data[1] );
            Assert.AreEqual( (byte)0x07, _receivedCANMessage.Data[2] );
            Assert.AreEqual( (byte)0x08, _receivedCANMessage.Data[3] );
            Assert.AreEqual( (byte)0x09, _receivedCANMessage.Data[4] );

            _canMessageReceived.Reset();

            pipeClient.MessageReceivedEvent -= decoder.OnMessageReceived;
            pipeClient.Stop();
        }

        [TestMethod]
        public void TestReceiveTwoMessages()
        {
            var decoder = new FormattedMessageDecoder();
            decoder.CANEvent += this.OnCANMessageReceived;
            decoder.LevelWireEvent += this.OnLevelWireMessageReceived;

            // Note: with readMode = Byte (the previous default behaviour), this test
            // will fail intermittently as sometimes the two messages get received as one
            // set of bytes.
            var pipeClient = new PipeClient( _pipeName );


            if ( !_clientConnected.WaitOne( 3000 ) )
            {
                Assert.Fail( "Client did not connect within the timeout" );
            }

            pipeClient.MessageReceivedEvent += decoder.OnMessageReceived;

            // Send two messages in quick succession
            byte[] data = new byte[5];
            data[0] = 0x05;
            data[1] = 0x06;
            data[2] = 0x07;
            data[3] = 0x08;
            data[4] = 0x09;

            var canMessage = new CANMessage( 12345, 5, data, 5, 66 );
            var wireMessage = new LevelWireMessage( 99, false );

            _pipeServer.Write( canMessage.ToBytes() );
            _pipeServer.Write( wireMessage.ToBytes() );

            // Wait on MessageReceived event from the event handler (with timeout of 10 seconds)
            // The threshold was previously 3 seconds, but this is too low for buildbot when
            // running all the nightly builds in parallel.
            if ( !_canMessageReceived.WaitOne( 10000 ) )
            {
                // Check if message has been received and that it is the correct message
                Assert.Fail( "Message not received" );
            }

            Assert.IsNotNull( _receivedCANMessage );
            Assert.AreEqual( (uint)5, _receivedCANMessage.DLC );
            Assert.AreEqual( (uint)12345, _receivedCANMessage.Arbitrator );
            Assert.AreEqual( (byte)0x05, _receivedCANMessage.Data[0] );
            Assert.AreEqual( (byte)0x06, _receivedCANMessage.Data[1] );
            Assert.AreEqual( (byte)0x07, _receivedCANMessage.Data[2] );
            Assert.AreEqual( (byte)0x08, _receivedCANMessage.Data[3] );
            Assert.AreEqual( (byte)0x09, _receivedCANMessage.Data[4] );

            _canMessageReceived.Reset();

            // Wait again for the second message
            if ( !_wireMessageReceived.WaitOne( 10000 ) )
            {
                // Check if message has been received and that it is the correct message
                Assert.Fail( "Message not received" );
            }

            Assert.IsNotNull( _receivedWireMessage );
            Assert.AreEqual( (uint)99, _receivedWireMessage.Identifier );
            Assert.IsFalse( _receivedWireMessage.IsHigh );

            _wireMessageReceived.Reset();

            pipeClient.MessageReceivedEvent -= decoder.OnMessageReceived;
            pipeClient.Stop();
        }


        private void OnCANMessageReceived( object sender, MessageReceivedArgs<CANMessage> eventArgs )
        {
            _receivedCANMessage = eventArgs.FormattedMessage as CANMessage;

            _canMessageReceived.Set();
        }

        private void OnLevelWireMessageReceived( object sender, MessageReceivedArgs<LevelWireMessage> eventArgs )
        {
            _receivedWireMessage = eventArgs.FormattedMessage as LevelWireMessage;

            _wireMessageReceived.Set();
        }

        private void OnClientConnected( object sender, EventArgs eventArgs )
        {
            _clientConnected.Set();
        }

        private void OnClientDisconnected( object sender, EventArgs eventArgs )
        {
            _clientDisconnnected.Set();
        }
    }
}
