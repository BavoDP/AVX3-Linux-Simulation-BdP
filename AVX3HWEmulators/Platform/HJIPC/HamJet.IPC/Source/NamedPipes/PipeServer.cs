using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Threading;

namespace HamJet.IPC.NamedPipes
{
    public class PipeServer : IPipe
    {
        private const int _MaxNumberOfServerInstances = 10;

        private readonly string _pipeName;
        private readonly SynchronizationContext _synchronizationContext;
        private readonly ConcurrentDictionary<string, PipeServerStream> _serverStreams;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<MessageReceivedEventArgs> MessageReceivedEvent;
        public event EventHandler<EventArgs> WriteCompletedEvent;
        public event EventHandler<EventArgs> ClientConnectedEvent;
        public event EventHandler<EventArgs> ClientDisconnectedEvent;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PipeServer( string name )
        {
            _pipeName = name;
            _synchronizationContext = AsyncOperationManager.SynchronizationContext;
            _serverStreams = new ConcurrentDictionary<string, PipeServerStream>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string PipeName
        {
            get { return _pipeName; }
        }

        public bool IsConnected
        {
            get
            {
                bool isConnected = false;

                foreach ( KeyValuePair<string, PipeServerStream> dictionaryItem in _serverStreams )
                {
                    isConnected |= dictionaryItem.Value.IsConnected;
                }

                return isConnected;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Start()
        {
            this.StartServerStream();
        }

        public void Stop()
        {
            foreach ( KeyValuePair<string, PipeServerStream> dictionaryItem in _serverStreams )
            {
                this.StopServerStream( dictionaryItem.Key );
            }
        }

        public void Write( byte[] message )
        {
            foreach ( KeyValuePair<string, PipeServerStream> dictionaryItem in _serverStreams )
            {
                this.WriteToServerStream( message, dictionaryItem.Key );
            }
        }

        public void TryWrite( byte[] message )
        {
            try
            {
                this.Write( message );
            }
            catch( IOException )
            {
                // Ignore
            }
        }

        #region private methods

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Starts a new NamedPipeServerStream that waits for connection
        /// </summary>
        private void StartServerStream()
        {
            var serverStream = new PipeServerStream(_pipeName, _MaxNumberOfServerInstances);

            _serverStreams[serverStream.ID] = serverStream;

            serverStream.ConnectedEvent += this.OnServerStreamConnected;
            serverStream.DisconnectedEvent += this.OnServerStreamDisconnected;
            serverStream.MessageReceivedEvent += this.OnMessageReceived;
            serverStream.WriteCompletedEvent += this.OnWriteCompleted;

            PipeLog.Write( $"Waiting for client on pipe '{_pipeName}'" );
            serverStream.Start();
        }

        /// <summary>
        /// Stops the server stream that belongs to the given id
        /// </summary>
        /// <param name="id"></param>
        private void StopServerStream( string id )
        {
            PipeServerStream serverStream;

            _serverStreams.TryRemove( id, out serverStream );

            if ( serverStream != null )
            {
                serverStream.ConnectedEvent -= this.OnServerStreamConnected;
                serverStream.DisconnectedEvent -= this.OnServerStreamDisconnected;
                serverStream.MessageReceivedEvent -= this.OnMessageReceived;

                serverStream.Stop();
            }
        }

        private void WriteToServerStream( byte[] message, string streamID )
        {
            PipeServerStream serverStream = _serverStreams[streamID];

            if ( ( serverStream != null ) &&
                 ( serverStream.IsConnected ) )
            {
                serverStream.Write( message );
            }
        }

        /////////////////////////////////////////////////////////////////////////
        // Event Handlers
        /////////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Handles a connection to the server stream. Fires the relevant event and prepares for new connection.
        /// </summary>
        private void OnServerStreamConnected( object sender, ServerStreamEventArgs eventArgs )
        {
            PipeLog.Write( $"Client connected to pipe '{_pipeName}'" );
            _synchronizationContext.Post( e => ClientConnectedEvent?.Invoke( this, (EventArgs)e ), eventArgs );

            // Create a additional server stream as a preparation for new connection
            this.StartServerStream();
        }

        /// <summary>
        /// Handles a client disconnection. Fires the relevant event and removes its server from the pool
        /// </summary>
        private void OnServerStreamDisconnected( object sender, ServerStreamEventArgs eventArgs )
        {
            PipeLog.Write( $"Client disconnected from pipe '{_pipeName}'" );
            _synchronizationContext.Post( e => ClientDisconnectedEvent?.Invoke( this, (EventArgs)e ), eventArgs );

            this.StopServerStream( eventArgs.StreamID );
        }

        /// <summary>
        /// Handles a message that is received from the client. Fires the relevant event in the current thread.
        /// </summary>
        private void OnMessageReceived(object sender, MessageReceivedEventArgs eventArgs)
        {
            _synchronizationContext.Post( e => MessageReceivedEvent?.Invoke( this, (MessageReceivedEventArgs)e ), eventArgs );
        }

        private void OnWriteCompleted( object sender, EventArgs eventArgs )
        {
            _synchronizationContext.Post( e => WriteCompletedEvent?.Invoke( this, (EventArgs)e ), eventArgs );
        }

        #endregion
    }
}
