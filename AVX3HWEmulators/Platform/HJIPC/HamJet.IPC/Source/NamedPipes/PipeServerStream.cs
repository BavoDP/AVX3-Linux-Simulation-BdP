using System;
using System.IO;
using System.IO.Pipes;
using System.Runtime.InteropServices;

using HamJet.Data.Utilities;

namespace HamJet.IPC.NamedPipes
{
    internal class PipeServerStream : Pipe
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ServerStreamEventArgs> ConnectedEvent;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Creates a new NamedPipeServerStream
        /// </summary>
        public PipeServerStream( string pipeName, int maxNumberOfStreamInstances, uint receiveBufferSize = 255 ) :
            base( receiveBufferSize )
        {
            // Message mode is only used when framing isn't, which is the case on Windows
#pragma warning disable CA1416
            base.Stream = new NamedPipeServerStream( pipeName, PipeDirection.InOut, maxNumberOfStreamInstances,
                                                     PipeFraming.UseLengthPrefix ? PipeTransmissionMode.Byte : PipeTransmissionMode.Message,
                                                     PipeOptions.Asynchronous );
#pragma warning restore CA1416
            this.LogName = pipeName;
            this.DisconnectedEvent += this.StreamDisconnectedEvent;
            this.Mutex = new object();
            this.IsStopping = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        private object Mutex { get; set; }

        protected bool IsStopping { get; set; }

        private new NamedPipeServerStream Stream => base.Stream as NamedPipeServerStream;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// This method begins an asynchronous operation to wait for a client to connect.
        /// </summary>
        public void Start()
        {
            try
            {
                this.Stream.BeginWaitForConnection( this.WaitForConnectionCallBack, null );
            }
            catch ( Exception )
            {
                throw;
            }
        }

        /// <summary>
        /// This method disconnects, closes and disposes the server stream
        /// </summary>
        public override void Stop()
        {
            this.IsStopping = true;

            var stream = this.Stream;
            if ( stream != null )
            {
                try
                {
                    if ( stream.IsConnected )
                    {
                        stream.Disconnect();
                    }
                }
                // The other end may already be gone, or another thread may have disposed of the handle,
                // we are stopping the pipe now anyway, so swallow exception.
                catch ( IOException )
                {
                }
                catch ( ObjectDisposedException )
                {
                }
                catch ( InvalidOperationException )
                {
                }

                this.DisposeOfStream();
            }
        }

        #region private methods

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// This callback is called when the async WaitForConnection operation is completed,
        /// whether a connection was made or not. WaitForConnection can be completed when the server disconnects.
        /// </summary>
        private void WaitForConnectionCallBack( IAsyncResult result )
        {
            if ( !this.IsStopping )
            {
                lock ( this.Mutex )
                {
                    if ( !this.IsStopping )
                    {
                        // Call EndWaitForConnection to complete the connection operation
                        this.Stream.EndWaitForConnection( result );

                        this.ConnectedEvent?.Invoke( this, new ServerStreamEventArgs { StreamID = this.ID } );

                        this.BeginRead();
                    }
                }
            }
        }

        private void StreamDisconnectedEvent( object sender, ServerStreamEventArgs e )
        {
            if ( !this.IsStopping )
            {
                lock ( this.Mutex )
                {
                    if ( !this.IsStopping )
                    {
                        this.Stop();
                    }
                }
            }
        }
        #endregion
    }
}
