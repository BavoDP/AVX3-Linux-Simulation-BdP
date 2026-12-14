using System;
using System.Buffers.Binary;
using System.IO;
using System.IO.Pipes;
using System.Threading;
using System.Threading.Tasks;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.IPC.NamedPipes
{
    public interface IPipe
    {
        event EventHandler<MessageReceivedEventArgs> MessageReceivedEvent;
        void Write( byte[] message );

        // Write, but ignore IOExceptions
        void TryWrite( byte[] message );
    }

    public abstract class Pipe : IPipe
    {
        private PipeStream _stream;

        // The size of the Buffer has a strong and direct impact on performance.
        // For example, a size of 255 will introduce a rate limit of around 300 messages per second.
        // Therefore where the size can be determined (for example, when there are a limited number of types of Message),
        // it is strongly recommended to do so.
        public static uint RequiredBufferSize<T>() where T : FormattedMessage, new()
        {
            var message = new T();
            return message.Length;
        }

        protected class Data
        {
            public byte[] Buffer { get; set; }

            public int WriteIndex { get; set; } = 0;

            public Data( uint bufferSize )
            {
                this.Buffer = new byte[bufferSize];
            }
        }

        private uint _receiveBufferSize;
        private readonly SemaphoreSlim _framedWriteLock = new SemaphoreSlim( 1, 1 );

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ServerStreamEventArgs> DisconnectedEvent;
        public event EventHandler<MessageReceivedEventArgs> MessageReceivedEvent;
        public event EventHandler WriteCompletedEvent;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Creates a new Pipe ontop of the given PipeStream
        /// </summary>
        public Pipe( uint receiveBufferSize )
        {
            _receiveBufferSize = receiveBufferSize;
            // Stream must be set by an inheriting class before calling any other methods
            this.ID = Guid.NewGuid().ToString();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string ID { get; private set; }

        /// <summary>Pipe name used when logging messages (-verbose).</summary>
        protected string LogName { get; set; } = string.Empty;

        public bool IsConnected => this.Stream?.IsConnected ?? false;

        protected PipeStream Stream
        {
            get => _stream;
            set => _stream = value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// This method disconnects, closes and disposes the server stream
        /// </summary>
        public abstract void Stop();

        public void Write( byte[] message )
        {
            var data = new Data( (uint)message.Length )
            {
                Buffer = message
            };

            this.BeginWrite( data );
        }

        public void TryWrite( byte[] message )
        {
            // PENDING BK - this method is effectively pointless as Write()
            // calls BeginWrite(), and BeginWrite() handles exceptions.
            // I'm leaving it here for now as I don't want to break the class interface
            this.Write( message );
        }

        protected void DisposeOfStream()
        {
            var stream = Interlocked.Exchange( ref _stream, null );

            try
            {
                stream?.Close();
            }
            finally
            {
                stream?.Dispose();
            }
        }

        #region private methods

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected void BeginWrite( Data data )
        {
            if ( PipeFraming.UseLengthPrefix )
            {
                _ = this.FramedWriteAsync( data.Buffer );
                return;
            }

            if ( !this.IsConnected )
            {
                // Nothing to send to yet; avoids a first-chance InvalidOperationException on every write.
                return;
            }

            PipeLog.Message( "TX", this.LogName, data.Buffer, data.Buffer.Length );
            try
            {
                this.Stream?.BeginWrite( data.Buffer, 0, data.Buffer.Length, this.EndWriteCallBack, data );
            }
            // These exceptions probably indicate that the stream is closed or not connected.
            // Ignore.
            catch ( System.IO.IOException )
            {
            }
            catch ( InvalidOperationException )
            {
            }
        }

        /// <summary>
        /// This method begins an asynchronous read operation.
        /// </summary>
        protected void BeginRead()
        {
            if ( PipeFraming.UseLengthPrefix )
            {
                _ = this.FramedReadLoopAsync();
                return;
            }

            var data = new Data( _receiveBufferSize );
            try
            {
                this.Stream?.BeginRead( data.Buffer, 0, data.Buffer.Length, this.EndReadCallBack, data );
            }
            catch ( System.ObjectDisposedException )
            {
                // Our Stream has been disposed but hasn't been nulled out yet
                // Nothing we can do...
            }
        }

        protected void ContinueRead( Data data )
        {
            this.Stream?.BeginRead( data.Buffer, data.WriteIndex, data.Buffer.Length - data.WriteIndex, this.EndReadCallBack, data );
        }

        private void EndWriteCallBack( IAsyncResult result )
        {
            try
            {
                this.Stream?.EndWrite( result );
            }
            // These exceptions probably indicate that the stream is closed or not connected.
            // Ignore.
            catch ( System.IO.IOException )
            {
            }
            catch ( InvalidOperationException )
            {
            }

            this.WriteCompletedEvent?.Invoke( this, EventArgs.Empty );
        }

        /// <summary>
        /// This callback is called when the BeginRead operation is completed.
        /// We can arrive here whether the connection is valid or not
        /// </summary>
        private void EndReadCallBack( IAsyncResult result )
        {
            try
            {
                var readBytes = this.Stream?.EndRead( result ) ?? 0;

                if ( ( readBytes > 0 ) && ( this.Stream?.IsConnected ?? false ) )
                {
                    var data = (Data)result.AsyncState;

                    if ( ( this.Stream.ReadMode == PipeTransmissionMode.Message ) &&
                         ( !this.Stream.IsMessageComplete ) )
                    {
                        data.WriteIndex += readBytes;
                        if ( data.WriteIndex < data.Buffer.Length )
                        {
                            // Message is not complete, continue reading
                            this.ContinueRead( data );
                        }
                        else
                        {
                            // Drop the message, we're in trouble.
                            // We'll read the rest of the message as junk but should at least catch up for the next message.
                            // Begin a new reading operation
                            this.BeginRead();
                        }
                    }
                    else
                    {
                        // Message is completed
                        PipeLog.Message( "RX", this.LogName, data.Buffer, data.Buffer.Length );
                        this.MessageReceivedEvent?.SignalEvent( this, new MessageReceivedEventArgs { Bytes = data.Buffer } );

                        // Begin a new reading operation
                        this.BeginRead();
                    }
                }
                else
                {
                    if ( this.Stream != null )
                    {
                        // No bytes were read. This probably means that the client has disconnected.
                        // If the Stream is null on the other hand, that probably means we've been Stopped (and therefore shouldn't raise the event).
                        this.DisconnectedEvent?.SignalEvent( this, new ServerStreamEventArgs { StreamID = this.ID } );
                    }
                }
            }
            // These exceptions probably indicate that the stream is closed or not connected.
            // Ignore.
            catch ( System.IO.IOException )
            {
            }
            catch ( InvalidOperationException )
            {
            }
        }

        #endregion

        #region length-prefixed framing (byte-mode pipes, i.e. non-Windows)

        private async Task FramedWriteAsync( byte[] message )
        {
            var stream = this.Stream;
            if ( stream == null )
            {
                return;
            }

            var frame = PipeFraming.Frame( message );
            PipeLog.Message( "TX", this.LogName, message, message.Length );

            try
            {
                // Serialise writes so that frames are never interleaved on the wire
                await _framedWriteLock.WaitAsync().ConfigureAwait( false );
                try
                {
                    await stream.WriteAsync( frame, 0, frame.Length ).ConfigureAwait( false );
                }
                finally
                {
                    _framedWriteLock.Release();
                }
            }
            // These exceptions probably indicate that the stream is closed or not connected.
            // Ignore.
            catch ( IOException )
            {
            }
            catch ( InvalidOperationException )
            {
            }

            this.WriteCompletedEvent?.Invoke( this, EventArgs.Empty );
        }

        private static async Task<bool> ReadExactAsync( PipeStream stream, byte[] buffer, int count )
        {
            int offset = 0;
            while ( offset < count )
            {
                int read = await stream.ReadAsync( buffer, offset, count - offset ).ConfigureAwait( false );
                if ( read <= 0 )
                {
                    return false;
                }

                offset += read;
            }

            return true;
        }

        private async Task FramedReadLoopAsync()
        {
            var stream = this.Stream;
            if ( stream == null )
            {
                return;
            }

            var header = new byte[PipeFraming.HeaderSize];

            try
            {
                while ( true )
                {
                    if ( !await ReadExactAsync( stream, header, header.Length ).ConfigureAwait( false ) )
                    {
                        break;
                    }

                    int length = BinaryPrimitives.ReadInt32LittleEndian( header );
                    if ( ( length < 0 ) || ( length > PipeFraming.MaxFrameSize ) )
                    {
                        // Corrupt stream - we can't resynchronise, so treat as a disconnect
                        break;
                    }

                    var payload = new byte[length];
                    if ( ( length > 0 ) && !await ReadExactAsync( stream, payload, length ).ConfigureAwait( false ) )
                    {
                        break;
                    }

                    if ( !stream.IsConnected )
                    {
                        break;
                    }

                    PipeLog.Message( "RX", this.LogName, payload, length );

                    // Consistent with message mode: messages are delivered in a buffer of the receive size,
                    // and anything larger than that is dropped.
                    if ( ( length > 0 ) && ( length <= _receiveBufferSize ) )
                    {
                        var buffer = new byte[_receiveBufferSize];
                        Buffer.BlockCopy( payload, 0, buffer, 0, length );
                        this.MessageReceivedEvent?.SignalEvent( this, new MessageReceivedEventArgs { Bytes = buffer } );
                    }
                }
            }
            catch ( IOException )
            {
            }
            catch ( InvalidOperationException )
            {
            }

            // If our Stream has been nulled out or replaced we've been Stopped, and shouldn't raise the event.
            if ( ReferenceEquals( this.Stream, stream ) )
            {
                this.DisconnectedEvent?.SignalEvent( this, new ServerStreamEventArgs { StreamID = this.ID } );
            }
        }

        #endregion
    }
}

