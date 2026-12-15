using System;
using System.Net;
using System.Net.Sockets;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;

using HamJet.IPC;
using HamJet.IPC.NamedPipes;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HamJet.Services.IPC
{
    public class UDPSocket : ISocket<byte[]>, IDisposable
    {
        public const string _DefaultEndPointIPAddress = "127.255.255.255";

        private readonly int _HeaderSize = 4;

        private Thread _listenerThread;
        private CancellationTokenSource _cancellationTokenSource;
        private bool _isDisposed = false;
        private UdpClient _udpClient;
        private IPEndPoint _sendEndPoint;
        private int _port;
        private readonly bool _useSenderAsEndPoint;
        private readonly bool _prependHeaderOnSend;
        private readonly uint _filterId;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Raised when a Message is received
        /// </summary>
        public event EventHandler<MessageReceivedEventArgs> MessageReceivedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public UDPSocket( int port, bool useSenderAsEndPoint = false, bool isListener = true, bool prependHeaderOnSend = true, bool isSecondSocket = false, string endPointIPAddress = _DefaultEndPointIPAddress )
        {
            _useSenderAsEndPoint = useSenderAsEndPoint;
            _prependHeaderOnSend = prependHeaderOnSend;
            // secondSocket is set when a process opens the same port a second time
            // This use-case is present in Interact, where the task that splits NIL frames from the SDU
            // then rebroadcasts the CAN frames which in-turn are received by the main Interact Comms stack
            // GetCurrentProcess().Id is always even, so we can add 1 to our filterId and ensure that:
            //  1) messages sent on a socket are not received on that same socket (this is the main function of
            //     including filterId in the message header), and
            //  2) messages sent on our first socket are received by the second (and vice versa)
            _filterId = (uint)(Process.GetCurrentProcess().Id + (isSecondSocket ? 1 : 0));

            this.Init( port, _useSenderAsEndPoint ? null : endPointIPAddress );

            if ( isListener )
            {
                this.RunListenerTask();
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Dispose()
        {
            // Ignore multiple Dispose() calls
            if ( Interlocked.Exchange( ref _isDisposed, true ) != false )
            {
                return;
            }

            // Clean shutdown order:
            //  1) signal the listener thread to stop
            _cancellationTokenSource.Cancel();
            //  2) Close the UDP socket, which will cause the in-flight _udpClient.Receive()
            //     call in ListenerThread to abort and cause a SocketException
            _udpClient?.Close();

            //  3) Wait for the listener thread to stop
            _listenerThread?.Join();
            _listenerThread = null;

            //  4) Now that the listener thread has stopped, we can safely dispose the UDP client
            _udpClient?.Dispose();
            _udpClient = null;

            _cancellationTokenSource?.Dispose();
            _cancellationTokenSource = null;

            GC.SuppressFinalize( this );
        }

        public bool Send( byte[] bytes )
        {
            return this.Send( bytes.AsSpan() );
        }

        public bool Send( Span<byte> bytes )
        {
            IPEndPoint sendEndPoint = _sendEndPoint;
            if ( sendEndPoint == null )
            {
                return false;
            }
            else
            {
                long totalLength = _prependHeaderOnSend ? ( bytes.Length + _HeaderSize ) : bytes.Length;
                byte[] buffer = new byte[totalLength];
                var packer = new Packer( buffer );
                if ( _prependHeaderOnSend )
                {
                    packer.Add( _filterId, _HeaderSize * 8 );
                }
                packer.AddRange( bytes );
                try
                {
                    int bytesSent = _udpClient.Send( buffer, buffer.Length, sendEndPoint );
                    bool success = ( bytesSent == totalLength );
                    if ( success && PipeLog.VerboseMessages )
                    {
                        PipeLog.Message( "TX", $"UDP:{_port}", bytes.ToArray(), bytes.Length );
                    }
                    // PENDING: Log failure?
                    return success;
                }
                catch ( SocketException exception )
                {
                    this.HandleSendException( exception );
                    return false;
                }
            }
        }

        public async Task<bool> SendAsync( byte[] bytes )
        {
            IPEndPoint sendEndPoint = _sendEndPoint;
            if ( sendEndPoint == null )
            {
                return false;
            }
            else
            {
                long totalLength = _prependHeaderOnSend ? ( bytes.Length + _HeaderSize ) : bytes.Length;
                byte[] buffer = new byte[totalLength];
                var packer = new Packer( buffer );
                if ( _prependHeaderOnSend )
                {
                    packer.Add( _filterId, _HeaderSize * 8 );
                }
                packer.AddRange( bytes );
                try
                {
                    int bytesSent = await _udpClient.SendAsync( buffer, buffer.Length, sendEndPoint );
                    bool success = ( bytesSent == totalLength );
                    if ( success && PipeLog.VerboseMessages )
                    {
                        PipeLog.Message( "TX", $"UDP:{_port}", bytes, bytes.Length );
                    }
                    // PENDING: Log failure?
                    return success;
                }
                catch ( SocketException exception )
                {
                    this.HandleSendException( exception );
                    return false;
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private and Protected Routines
        ////////////////////////////////////////////////////////////////////////

         private void HandleSendException( SocketException exception )
        {
            Record.Exception( exception, outputToDebug: true );

            // The destination was learned from the last received packet and is no longer reachable,
            // It should be re-learned from the next packet received from the sender
            if ( _useSenderAsEndPoint )
            {
                _sendEndPoint = null;
            }
        }
        private void Init( int port, string endPointIPAddress )
        {
            _port = port;

            _cancellationTokenSource = new CancellationTokenSource();

            _udpClient = new UdpClient();
            _udpClient.Client.SetSocketOption( SocketOptionLevel.Socket, SocketOptionName.ReuseAddress, true );
            _udpClient.Client.Bind( new IPEndPoint( IPAddress.Any, _port ) );

            _sendEndPoint = ( endPointIPAddress == null ) ? null
                                                          : new IPEndPoint( IPAddress.Parse( endPointIPAddress ), _port );
        }

        private void RunListenerTask()
        {
            void ListenerThread()
            {
                while ( !_cancellationTokenSource.IsCancellationRequested )
                {
                    try
                    {
                        IPEndPoint remoteEndPoint = null;
                        byte[] receivedData = _udpClient.Receive( ref remoteEndPoint );

                        byte[] message = null;
                        if ( _prependHeaderOnSend )
                        {
                            // Buffer length needs to be at least 4 bytes for the ProcessID
                            // If it is not, we have been sent nonsense
                            if ( receivedData?.Length >= _HeaderSize )
                            {
                                var unpacker = new Unpacker( receivedData );
                                long sendingFilterId = (long)unpacker.GetULong( _HeaderSize * 8 );
                                if ( sendingFilterId != _filterId )
                                {
                                    message = new byte[unpacker.Remaining()];
                                    Array.Copy( receivedData, _HeaderSize, message, 0, message.Length );
                                }
                            }
                            // else: Didn't even receive a process-able header - stop shooting holes in my ship!
                        }
                        else
                        {
                            // Take the message as it is
                            message = receivedData;
                        }

                        if ( message != null )
                        {
                            PipeLog.Message( "RX", $"UDP:{_port}", message, message.Length );
                            if ( _useSenderAsEndPoint )
                            {
                                _sendEndPoint = remoteEndPoint;
                            }

                            try
                            {
                                MessageReceivedHandler?.SignalEvent( this, new MessageReceivedEventArgs { Bytes = message } );
                            }
                            catch ( Exception )
                            {
                                // A subscriber Excepted
                                // Carry on and hope we do better next time
                            }
                        }
                        // else swallow the message because we sent it (or it couldn't be processed)!
                    }
                    catch ( SocketException )
                    {
                        // This is expected to occur when Dispose() closes the _udpClient which will cause
                        // the in-flight _udpClient.Receive() call to abort and throw a SocketException ...
                        // ... so exit the thread without logging an error
                         break;
                    }
                    catch ( Exception exception )
                    {
                        Record.Exception( exception );
                        // Unexpected exceptions - exit the thread
                        break;
                    }
                }
            };

            _listenerThread = new( () => ListenerThread() )
            {
                // Use a background thread, so the thread terminates on app exit
                // (and doesn't block the app exit waiting for the thread to terminate, which is the foreground behaviour)
                IsBackground = true,
                Priority = ThreadPriority.Highest
            };

            _listenerThread.Start();
        }
    }
}
