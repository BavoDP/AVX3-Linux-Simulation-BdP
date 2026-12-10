using HamJet.IPC;
using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;

using System;
using System.Threading;

namespace HamJet.Services.IPC
{
    public class UDPFormattedMessageSocket<T> : ISocket<T>, IDisposable
        where T : FormattedMessage, IPackable, new()
    {
        private UDPSocket _socket;
        private bool _isDisposed = false;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Raised when a Formatted Message is received
        /// </summary>
        public event EventHandler<MessageReceivedArgs<T>> MessageReceivedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UDPFormattedMessageSocket( int port, bool useSenderAsEndPoint = false, bool isListener = true, bool prependHeaderOnSend = true, bool isSecondSocket = false )
        {
            _socket = new UDPSocket( port, useSenderAsEndPoint, isListener, prependHeaderOnSend, isSecondSocket );
            _socket.MessageReceivedHandler += ( s, e ) =>
            {
                try
                {
                    var unpacker = new Unpacker( e.Bytes );
                    T message = new();
                    message.Unpack( unpacker );
                    MessageReceivedHandler?.SignalEvent( this, new MessageReceivedArgs<T>( message ) );
                }
                catch ( Exception )
                {
                    // Either the message is not unpack-able or a subscriber Excepted
                    // Carry on and hope we do better next time
                }
            };
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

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

            _socket?.Dispose();
            _socket = null;

            GC.SuppressFinalize( this );
        }

        public bool Send( T formattedMessage )
        {
            return _socket?.Send( formattedMessage.ToBytes() ) ?? false;
        }
    }
}
