
using System;
using System.IO.Pipes;
using System.Threading;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM
{
    public class BooleanNamedPipeClient : IDisposable
    {
        public event EventHandler<bool> StateChanged;

        private readonly NamedPipeClientStream _listenerPipeClient;
        private bool _listenPipeIsConnecting = false;
        private bool _state;
        private int _listenIntervalInMs;
        private string _pipeName;
        private bool _isListening;

        // Disable Remove unread private members
#pragma warning disable IDE0052
        private Timer _listenTimer;
        //Enable Remove unread private members
#pragma warning restore IDE0052

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public BooleanNamedPipeClient( string pipeName, int listenIntervalInMs = 200, bool initialState = false, bool startListeningImmediately = true )
        {
            _pipeName = pipeName;

            Record.Info( $"Creating Boolean Listener Pipe: {_pipeName}", "Startup", outputToDebug: true );
            _listenIntervalInMs = listenIntervalInMs;
            _state = initialState;
            _listenerPipeClient = new NamedPipeClientStream( ".", _pipeName, PipeDirection.In );

            if ( startListeningImmediately )
            {
                this.Start();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public string PipeName => _pipeName;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void Start()
        {
            if ( !_isListening )
            {
                _listenerPipeClient.ConnectAsync();
                _listenTimer = new Timer( this.ListenForMessage, null, _listenIntervalInMs, _listenIntervalInMs );
                _isListening = true;
            }
        }

        public void Dispose()
        {
            _listenTimer?.Change( Timeout.Infinite, Timeout.Infinite );

            if ( _listenerPipeClient?.IsConnected == true )
            {
                _listenerPipeClient?.Close();
            }
            _listenerPipeClient?.Dispose();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        private void ListenForMessage( object state )
        {
            if ( _listenerPipeClient == null )
            {
                // No client - don't do anything
                return;
            }

            // If we have a working pipe, try and update our data
            if (  _listenerPipeClient.IsConnected )

            {
                _listenPipeIsConnecting = false;

                var value = _listenerPipeClient?.ReadByte();

                if ( value != null )
                {
                    var valueNum = (int)value;

                    // 1 for true, 0 for false, -1 for no new data ( nothing sending )
                    if ( ( valueNum == 1 ) || ( valueNum == 0 ) || ( valueNum == -1 ) )
                    {

                        bool receivedState = ( valueNum == 1 );

                        if ( _state != receivedState )
                        {
                            _state = receivedState;
                            StateChanged?.Invoke( this, _state );
                        }
                    }
                    else
                    {
                        // Unsupported - only boolean 0/1
                    }

                }
            }
            else
            {
                if ( !_listenPipeIsConnecting )
                {
                    // Not connected or lost connection - reconnect
                    _listenPipeIsConnecting = true;
                    _listenerPipeClient?.ConnectAsync();
                }
            }
        }
    }
}
