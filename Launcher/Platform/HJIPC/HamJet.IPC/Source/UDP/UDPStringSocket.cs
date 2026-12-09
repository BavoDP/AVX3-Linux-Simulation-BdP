using System;
using System.Text;
using System.Threading;

namespace HamJet.Services.IPC
{
    public class TextEventArgs( string text ) : EventArgs
    {
        public string Text { get; } = text;
    }

    public class UDPStringSocket : ISocket<string>, IDisposable
    {
        private UDPSocket _socket;
        private bool _isDisposed = false;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Raised when a Message is received and converted to a string
        /// </summary>
        public event EventHandler<TextEventArgs> MessageReceivedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UDPStringSocket( int port, bool useSenderAsEndPoint = false, bool prependHeaderOnSend = false, bool isListener = true )
        {
            _socket = new UDPSocket( port, useSenderAsEndPoint, isListener, prependHeaderOnSend );
            _socket.MessageReceivedHandler += ( s, e ) =>
            {
                // Any exception thrown by subscribers to this event needs to be caught here,
                // and attempting to Encode the buffer to UTF-8 may throw a DecoderFallbackException
                try
                {
                    var message = new string( Encoding.UTF8.GetChars( e.Bytes ) );
                    MessageReceivedHandler?.Invoke( this, new TextEventArgs( message ) );
                }
                catch ( Exception )
                {
                    // Either the message is not decode-able or a subscriber Excepted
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

        public bool Send( string message )
        {
            return _socket?.Send( Encoding.UTF8.GetBytes( message ) ) ?? false;
        }
    }
}
