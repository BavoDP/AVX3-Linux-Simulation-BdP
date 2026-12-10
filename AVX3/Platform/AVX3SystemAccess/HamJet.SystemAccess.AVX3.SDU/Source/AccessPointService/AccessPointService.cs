using System;
using System.Text;
using System.Threading;
using System.Runtime.InteropServices;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class AccessPointService
    {
        private static AutoResetEvent _scanComplete;
        private static AutoResetEvent _connectComplete;
        private static AutoResetEvent _disconnectComplete;

        private static bool _connectOk;
        private static bool _connecting;

        private static bool _disconnectOk;
        private static bool _disconnecting;
        private static bool _userRequestedDisconnect;

        private static int _connectedAccessPointCount;

        private static AccessNotificationDispatcher _accessNotificationDispatcher;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public static event EventHandler<AccessPointEventArgs> ConnectionLostHandler;
        public static event EventHandler<AccessPointEventArgs> ConnectionNamedHandler;
        public static event EventHandler<AccessPointEventArgs> TunnelEstablishedHandler;
        public static event EventHandler<AccessPointEventArgs> TunnelLostHandler;

        public static event EventHandler<EventArgs> SystemOfflineHandler;
        public static event EventHandler<EventArgs> SystemOnlineHandler;

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public static bool DeviceIsAvailable => AccessPointServiceInterop.DeviceIsAvailable() == 1;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void Initialise()
        {
            _scanComplete = new AutoResetEvent( false );

            _connectComplete = new AutoResetEvent( false );
            _connectOk = false;
            _connecting = false;

            _disconnectComplete = new AutoResetEvent( false );
            _disconnectOk = false;
            _disconnecting = false;
            _userRequestedDisconnect = false;

            _connectedAccessPointCount = 0;

            _accessNotificationDispatcher = new AccessNotificationDispatcher();

            _accessNotificationDispatcher.WifiNotificationHandler += OnWifiNotification;
            _accessNotificationDispatcher.ConnectionNotificationHandler += OnConnectionNotification;
            _accessNotificationDispatcher.TunnelNotificationHandler += OnTunnelNotification;

            _accessNotificationDispatcher.StartNotificationThread();
        }

        public static void Stop()
        {
            _accessNotificationDispatcher.WifiNotificationHandler -= OnWifiNotification;
            _accessNotificationDispatcher.ConnectionNotificationHandler -= OnConnectionNotification;
            _accessNotificationDispatcher.TunnelNotificationHandler -= OnTunnelNotification;

            Record.Detail( "Stopping AccessNotificationService thread", "Shutdown" );

            _accessNotificationDispatcher.StopNotificationThread();

            Record.Detail( "Stopped AccessNotificationService thread", "Shutdown" );
        }

        public static bool Scan()
        {
            bool scanOk = StartSystemAccessPointScan();

            if ( scanOk )
            {
                Record.Detail( "BLOCK: Scan", "SystemAccess" );

                // Block until scan is complete or until 30 second timeout

                if ( !_scanComplete.WaitOne( 45000 ) )
                {
                    scanOk = false; // Timeout
                }

                Record.Detail( "UNBLOCK: Scan", "SystemAccess" );
            }

            return scanOk;
        }

        public static CollectionOfAccessPointIdentifier GetAccessPointIdentifiers()
        {
            const int MaximumListLength = 2000;

            // Get the identifier list as a byte array
            byte[] identifierListBytes = new byte[MaximumListLength];
            AccessPointServiceInterop.GetAccessPointIdentifierList( identifierListBytes, MaximumListLength );

            // Convert the byte array to a string.
            // The byte array contains a list of identifiers separated by the
            // null character (\0). In C#, strings are NOT null terminated, so we can
            // happily bung the whole list into a single C# string.
            string identifierList = Encoding.ASCII.GetString( identifierListBytes );

            return CollectionOfAccessPointIdentifier.Deserialise( identifierList );
        }

        public static int GetConnectedAccessPointCount()
        {
            return _connectedAccessPointCount;
        }

        public static CollectionOfAccessPointIdentifier GetConnectedAccessPointIdentifiers()
        {
            const int MaximumListLength = 2000;

            StringBuilder serialisedData = new StringBuilder( MaximumListLength );

            AccessPointServiceInterop.GetAccessPointConnectionList( serialisedData, MaximumListLength );

            CollectionOfAccessPointConnection connections = CollectionOfAccessPointConnection.Deserialise( serialisedData.ToString() );

            var connectedSystemAccessPointIdentifiers = new CollectionOfAccessPointIdentifier();

            foreach ( AccessPointConnection connection in connections )
            {
                connectedSystemAccessPointIdentifiers.Add( connection.SystemAccessPointIdentifier );
            }

            return connectedSystemAccessPointIdentifiers;
        }

        public static AccessPointConnection GetAccessPointConnection( string accessPointIdentifier )
        {
            const int MaximumListLength = 2000;

            StringBuilder serialisedData = new StringBuilder( MaximumListLength );

            AccessPointServiceInterop.GetAccessPointConnectionList( serialisedData, MaximumListLength );

            CollectionOfAccessPointConnection connections = CollectionOfAccessPointConnection.Deserialise( serialisedData.ToString() );

            AccessPointConnection matchingConnection = null;

            foreach ( AccessPointConnection connection in connections )
            {
                Record.Detail( $"{connection.SystemAccessPointIdentifier} - {accessPointIdentifier}", "Other" );

                if ( connection.SystemAccessPointIdentifier == accessPointIdentifier )
                {
                    matchingConnection = connection;
                    break;
                }
            }

            return matchingConnection;
        }

        public static bool Connect( string systemAccessPointIdentifier, string systemAccessPointAuthKey )
        {
            if ( !_connecting )
            {
                _connecting = true;

                if ( AccessPointServiceInterop.OpenConnection( systemAccessPointIdentifier, systemAccessPointAuthKey ) == 1 )
                {

                    Record.Detail( "BLOCK: Connect", "SystemAccess" );

                    // Block until connect is complete or until timeout
                    if ( !_connectComplete.WaitOne( 30000 ) )  // 30 second timeout
                    {
                        _connectOk = false;
                    }

                    Record.Detail( "UNBLOCK: Connect", "SystemAccess" );

                    _connecting = false;
                }
                else
                {
                    Record.Detail( "Unable to initiate connection", "SystemAccess" );
                    _connectOk = false;
                    _connecting = false;
                }
            }

            return _connectOk;
        }

        public static bool ReestablishExistingConnection()
        {
            if ( !_connecting )
            {
                _connecting = true;

                if ( AccessPointServiceInterop.ReestablishExistingConnection() == 1 )
                {
                    Record.Detail( "BLOCK: ReestablishExistingConnection", "SystemAccess" );

                    // Block until connect is complete or until timeout
                    // Since the connections is already established we should't need to wait long
                    // We do still have to wait as we have to wait for the ConnectionStateMachine thread to
                    // establish the link.
                    if ( !_connectComplete.WaitOne( 1000 ) )  // 1 second timeout
                    {
                        _connectOk = false; // Timeout
                    }

                    Record.Detail( "UNBLOCK: ReestablishExistingConnection", "SystemAccess" );
                }
                else
                {
                    Record.Detail( "No existing connection found to re-establish", "SystemAccess" );
                    _connectOk = false;
                }

                _connecting = false;
            }

            return _connectOk;
        }

        public static bool Disconnect( string systemAccessPointIdentifier, bool userRequested = true )
        {
            // The userRequested flag is set to false when a software process rather than the user
            // requests the disconnect. In this case when the connection lost event is recieved
            // the connection lost event is not passed to the user. Instead the return value from this
            // routine informs the user that the disconnect has been successful.

            if ( !_disconnecting )
            {
                _disconnecting = true;
                _userRequestedDisconnect = userRequested;

                if ( AccessPointServiceInterop.CloseConnection( systemAccessPointIdentifier ) == 1 )
                {

                    Record.Detail( "BLOCK: Disconnect", "SystemAccess" );

                    // Block until connect is complete or until timeout
                    if ( !_disconnectComplete.WaitOne( 30000 ) )  // 30 second timeout
                    {
                        _disconnectOk = false; // Timeout
                    }

                    Record.Detail( "UNBLOCK: Disconnect", "SystemAccess" );

                }
                else
                {
                    Record.Detail( $"Failed to disconnect {systemAccessPointIdentifier}", "SystemAccess" );
                    _disconnectOk = false;
                }
                _userRequestedDisconnect = false;
                _disconnecting = false;
            }

            return _disconnectOk;
        }

        public static void NameAccessPoint( string systemAccessPointIdentifier, string systemAccessPointName )
        {
            AccessPointService.ConnectionNamedHandler?.Invoke( null, new AccessPointEventArgs( systemAccessPointIdentifier, systemAccessPointName ) );
            }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool StartSystemAccessPointScan()
        {
            Record.Detail( "Vessel access point scan request", "SystemAccess" );

            return ( AccessPointServiceInterop.StartAccessPointScan() == 1 );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private static void OnWifiNotification( object source, WifiNotification notification )
        {
            Record.Detail( $"Wifi notification: {notification.EventType}", "SystemAccess" );

            switch ( notification.EventType )
            {
                case WifiEvent.SDUScanComplete:
                    {
                        _ = _scanComplete.Set();

                        break;
                    }

                default:
                    {
                        break;
                    }
            }
        }

        private static void OnConnectionNotification( object source, ConnectionNotification notification )
        {
            Record.Detail( $"Connection notification: {notification.EventType}", "SystemAccess" );

            switch ( notification.EventType )
            {
                case ConnectionEvent.ConnectionFailed:
                    {
                        _connectOk = false;

                        _ = _connectComplete.Set();

                        break;
                    }

                case ConnectionEvent.ConnectionEstablished:
                    {
                        _connectedAccessPointCount += 1;

                        if ( _connecting )
                        {
                            _connectOk = true;

                            _ = _connectComplete.Set();
                        }

                        if ( _connectedAccessPointCount == 1 )
                        {
                            AccessPointService.SystemOnlineHandler?.Invoke( null, EventArgs.Empty );
                            }

                        break;
                    }

                case ConnectionEvent.ConnectionLost:
                    {
                        _connectedAccessPointCount -= 1;

                        if ( !_userRequestedDisconnect )
                        {
                            AccessPointService.ConnectionLostHandler?.Invoke( null, new AccessPointEventArgs( notification.Connection.SystemAccessPointIdentifier ) );
                            }

                        if ( _disconnecting )
                        {
                            _disconnectOk = true;

                            _ = _disconnectComplete.Set();
                        }

                        if ( _connectedAccessPointCount == 0 )
                        {
                            AccessPointService.SystemOfflineHandler?.Invoke( null, EventArgs.Empty );
                            }

                        break;
                    }

                default:
                    {
                        break;
                    }
            }

        }

        private static void OnTunnelNotification( object source, TunnelNotification notification )
        {
            switch ( notification.EventType )
            {
                case TunnelEvent.TunnelFailed:
                    {
                        break;
                    }

                case TunnelEvent.TunnelEstablished:
                    {
                        AccessPointService.TunnelEstablishedHandler?.Invoke( null, new AccessPointEventArgs( notification.Connection.SystemAccessPointIdentifier ) );

                        break;
                    }

                case TunnelEvent.TunnelLost:
                    {
                        AccessPointService.TunnelLostHandler?.Invoke( null, new AccessPointEventArgs( notification.Connection.SystemAccessPointIdentifier ) );

                        break;
                    }

                case TunnelEvent.TunnelReRouted:
                    {
                        AccessPointService.TunnelEstablishedHandler?.Invoke( null, new AccessPointEventArgs( notification.Connection.SystemAccessPointIdentifier ) );

                        break;
                    }

                default:
                    {
                        break;
                    }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Unmanaged Library Wrapper
        ///////////////////////////////////////////////////////////////////////
        private class AccessPointServiceInterop
        {
            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "DeviceIsAvailableWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int DeviceIsAvailable();

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "StartSystemAccessPointScanWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int StartAccessPointScan();

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "GetSystemAccessPointIdentifierListWrapper", CallingConvention = CallingConvention.Cdecl )]
            // Could use StringBuilder as the first argument here, but in that case the marshalling interprets \0 as the end of the string
            public static extern void GetAccessPointIdentifierList( [Out] byte[] serialisedDataBuffer, int bufferCapacity );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "GetSystemAccessPointConnectionListWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void GetAccessPointConnectionList( StringBuilder serialisedDataString, int stringCapacity );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "OpenConnectionWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int OpenConnection( string systemAccessPointIdentifier, string systemAccessPointAuthKey );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "CloseConnectionWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int CloseConnection( string systemAccessPointIdentifier );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "ReestablishExistingAccessPointConnectionWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int ReestablishExistingConnection();

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "DumpLWIPStatisticsWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void DumpStatistics();
        }
    }
}
