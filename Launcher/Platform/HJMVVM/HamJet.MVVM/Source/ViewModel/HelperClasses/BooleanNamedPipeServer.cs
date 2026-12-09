using System;
using System.ComponentModel;
using System.IO;
using System.IO.Pipes;
using System.Runtime.InteropServices;
using System.Runtime.Versioning;
using System.Threading;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HamJet.MVVM
{

    public class BooleanNamedPipeServer
    {
        private readonly NamedPipeServerStream _pipeServer;
        private readonly string _pipeName;
        private readonly BackgroundWorker _pipeWorker;

        // Disable Remove unread private members warning
#pragma warning disable IDE0052
        private Timer _updateTimer;
        //Enable Remove unread private members warning
#pragma warning restore IDE0052


        private int _updateIntervalInMs;
        private bool _waitingForConnection;
        private bool _isCancelled;
        private bool _isSending;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// <param name="pipeName">Name of pipe</param>
        /// <param name="updateIntervalInMs">Interval updated state is sent. Should be equal to or longer than any pipe Client reading Interval</param>
        /// <param name="initialState"></param>
        /// </summary>
        public BooleanNamedPipeServer( string pipeName, int updateIntervalInMs = 1000, bool initialState = false )
        {
            if ( !RuntimeInformation.IsOSPlatform( OSPlatform.Windows ) )
            {
                throw new PlatformNotSupportedException( $"Not running on Windows - this method is unsupported: {StringHelpers.MethodName()}" );
            }

            this.State = initialState;
            _updateIntervalInMs = updateIntervalInMs;
            _pipeName = pipeName;
            _pipeServer = new NamedPipeServerStream( _pipeName );

            _pipeWorker = new BackgroundWorker() { WorkerSupportsCancellation = true };
            _pipeWorker.DoWork += this.DoSending;
            _pipeWorker.RunWorkerAsync();
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public bool State { get; set; }

        public void ShutDown()
        {
            try
            {
                _updateTimer.Change( Timeout.Infinite, Timeout.Infinite );
                _isCancelled = true;
                _pipeWorker?.Dispose();

                if ( _pipeServer?.IsConnected == true )
                {
                    _pipeServer?.Disconnect();
                }

                _pipeServer?.Dispose();
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private void DoSending( object sender, DoWorkEventArgs e )
        {
            _pipeServer.WaitForConnectionAsync();
            _waitingForConnection = true;

            // Updating the pipe with status every second
            _updateTimer = new Timer( this.SendState, null, _updateIntervalInMs, _updateIntervalInMs );
        }

        [SupportedOSPlatform("windows")]
        private void SendState( object _ )
        {
            // Sometimes the cancelled thread will still be running once the pipe is disposed
            if ( _isCancelled )
            {
                return;
            }

            try
            {
                if ( _pipeServer.IsConnected )
                {
                    _waitingForConnection = false;

                    if ( !_isSending )
                    {
                        _isSending = true;
                        // Wait for drain - only keep one byte in the pipe at a time
                        _pipeServer.WaitForPipeDrain();
                        // 1 for true, 0 for false - ez pz
                        _pipeServer.WriteByte( this.State ? (byte)0b00000001 : (byte)0b00000000 );
                        _pipeServer.Flush();
                        _isSending = false;
                    }
                }
                else
                {
                    // Not connected, listen for connections
                    if ( !_waitingForConnection )
                    {
                        _ = _pipeServer.WaitForConnectionAsync();
                        _waitingForConnection = true;
                    }
                }
            }
            catch ( IOException )
            {
                // A pipe will throw an IOException when the client drops off uncleanly, but can continue if handled
                _pipeServer.Disconnect();
                _ = _pipeServer.WaitForConnectionAsync();
                _waitingForConnection = true;
                _isSending = false;
            }
            catch ( ObjectDisposedException )
            {
                // This is fine, we 're shutting down, just a side effect of multi-threading
                return;
            }
        }
    }
}
