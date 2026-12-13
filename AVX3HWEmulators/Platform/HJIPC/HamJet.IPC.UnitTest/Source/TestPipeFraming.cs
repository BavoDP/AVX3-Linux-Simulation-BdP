using System;
using System.Collections.Concurrent;
using System.Threading;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.IPC.NamedPipes;

namespace HamJet.IPC.UnitTest
{
    /// <summary>
    /// Exercises the length-prefixed framing used on platforms without pipe message mode.
    /// The framing is forced on, so these tests run (and are meaningful) on Windows as well as Linux.
    /// </summary>
    [TestClass]
    public class TestPipeFraming
    {
        private const int _BufferSize = 16;

        private bool _originalFraming;
        private PipeServer _pipeServer;
        private AutoResetEvent _clientConnected;
        private AutoResetEvent _clientDisconnected;

        [TestInitialize]
        public void InitialiseTest()
        {
            _originalFraming = PipeFraming.UseLengthPrefix;
            PipeFraming.UseLengthPrefix = true;

            _clientConnected = new AutoResetEvent( false );
            _clientDisconnected = new AutoResetEvent( false );

            _pipeServer = new PipeServer( $"UNITTEST.FRAMING.{Guid.NewGuid():N}" );
            _pipeServer.ClientConnectedEvent += ( s, e ) => _clientConnected.Set();
            _pipeServer.ClientDisconnectedEvent += ( s, e ) => _clientDisconnected.Set();
            _pipeServer.Start();
        }

        [TestCleanup]
        public void CleanupTest()
        {
            _pipeServer.Stop();
            PipeFraming.UseLengthPrefix = _originalFraming;
        }

        [TestMethod]
        public void TestFrame()
        {
            var frame = PipeFraming.Frame( new byte[] { 1, 2, 3 } );

            CollectionAssert.AreEqual( new byte[] { 3, 0, 0, 0, 1, 2, 3 }, frame );
        }

        [TestMethod]
        public void TestServerToClientPreservesMessageBoundaries()
        {
            var received = new BlockingCollection<byte[]>();
            var client = new PipeClient( _pipeServer.PipeName, _BufferSize );
            client.MessageReceivedEvent += ( s, e ) => received.Add( e.Bytes );

            Assert.IsTrue( _clientConnected.WaitOne( 5000 ), "Client did not connect" );

            // Sent back to back - without framing these could arrive merged
            _pipeServer.Write( new byte[] { 1, 2, 3, 4, 5 } );
            _pipeServer.Write( new byte[] { 9, 8 } );

            Assert.IsTrue( received.TryTake( out var first, 5000 ), "First message not received" );
            Assert.IsTrue( received.TryTake( out var second, 5000 ), "Second message not received" );

            Assert.AreEqual( _BufferSize, first.Length );
            CollectionAssert.AreEqual( new byte[] { 1, 2, 3, 4, 5 }, first[..5] );
            CollectionAssert.AreEqual( new byte[] { 9, 8 }, second[..2] );

            client.Stop();
        }

        [TestMethod]
        public void TestClientToServer()
        {
            var received = new BlockingCollection<byte[]>();
            _pipeServer.MessageReceivedEvent += ( s, e ) => received.Add( e.Bytes );

            var client = new PipeClient( _pipeServer.PipeName, _BufferSize );
            Assert.IsTrue( _clientConnected.WaitOne( 5000 ), "Client did not connect" );

            client.Write( new byte[] { 7, 7, 7 } );

            Assert.IsTrue( received.TryTake( out var message, 5000 ), "Message not received" );
            CollectionAssert.AreEqual( new byte[] { 7, 7, 7 }, message[..3] );

            client.Stop();
        }

        [TestMethod]
        public void TestOversizeMessageIsDroppedAndStreamRecovers()
        {
            var received = new BlockingCollection<byte[]>();
            var client = new PipeClient( _pipeServer.PipeName, _BufferSize );
            client.MessageReceivedEvent += ( s, e ) => received.Add( e.Bytes );

            Assert.IsTrue( _clientConnected.WaitOne( 5000 ), "Client did not connect" );

            _pipeServer.Write( new byte[_BufferSize + 1] );
            _pipeServer.Write( new byte[] { 4, 2 } );

            Assert.IsTrue( received.TryTake( out var message, 5000 ), "Message not received" );
            CollectionAssert.AreEqual( new byte[] { 4, 2 }, message[..2] );
            Assert.AreEqual( 0, received.Count );

            client.Stop();
        }
    }
}
