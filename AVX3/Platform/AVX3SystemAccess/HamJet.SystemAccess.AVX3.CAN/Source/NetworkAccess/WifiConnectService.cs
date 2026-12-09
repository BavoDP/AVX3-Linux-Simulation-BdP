using System;
using System.Collections.Generic;
using System.Linq;
using System.Security;
using System.Threading;
using System.Threading.Tasks;

using ManagedNativeWifi;

using HamJet.Comms.Internet;
using HamJet.Diagnostics.App;
using System.Diagnostics;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{

    public static class WifiConnectService
    {
        private const string _RecordCategory = "WifiConnectService";
        private const string _SDUWifiPrefix = "SDU-";

        private static volatile SDUCANTunnelsEndpoint _tunnelsEndpoint;

        private static volatile AvailableNetworkPack _connectedAccessPoint;
        public static event EventHandler ConnectedAccessPointChangedHandler;

        private static Dictionary<Guid,InterfaceConnectionInfo> _recordedAdapters = [];

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public static string ConnectedAccessPointIdentifier => _connectedAccessPoint?.Ssid.ToString();

        public static bool IsActive => ConnectedAccessPointIdentifier != null;

        public static bool SDULogFileCaptureIsEnabled { get; set; } = true;

        public static bool CANForwardingIsEnabled => _tunnelsEndpoint?.ForwardingIsEnabled ?? false;

        public static bool PermissionErrorIsPresent { get; private set; } = false;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public static (int CompatibleAdapters, int AvailableAdapters) WifiAdapterInfo()
        {
            try
            {
                PermissionErrorIsPresent = false;
                return (CompatibleAdapters().Count(), AvailableAdapters().Count());
            }
            catch ( UnauthorizedAccessException )
            {
                // UnauthorizedAccessException is thrown when the app doesn't have location permission
                PermissionErrorIsPresent = true;
                return (0, 0);
            }
            catch ( System.Reflection.TargetInvocationException )
            {
                // Occurs when WLANSVC (WLAN Auto Config Service) is disabled
                // Machine is likely a VM or doesn't have WiFi
                // WiFi status will be reported as "Not available"
                Record.Error( "TargetInvocationException detected - if the device has Wifi, it's possible WLANSVC is disabled", _RecordCategory );
                return (0, 0);
            }
        }

        public static int GetSignalQuality( string accessPointIdentifier )
        {
            try
            {
                // Find the network with the given Identifier on the expected interface
                var availableNetworks = NativeWifi.EnumerateAvailableNetworks().ToList();

                PermissionErrorIsPresent = false;
                return availableNetworks.FirstOrDefault( network => $"{network.Ssid}" == accessPointIdentifier )?.SignalQuality ?? 0;
            }
            catch ( UnauthorizedAccessException )
            {
                // UnauthorizedAccessException is thrown when the app doesn't have location permission
                PermissionErrorIsPresent = true;
                return 0;
            }
            catch ( System.Reflection.TargetInvocationException )
            {
                // Occurs when WLANSVC (WLAN Auto Config Service) is disabled
                // Machine is likely a VM or doesn't have WiFi
                // WiFi status will be reported as "Not available"
                Record.Error( "TargetInvocationException detected - if the device has Wifi, it's possible WLANSVC is disabled", _RecordCategory );
                return 0;
            }

        }

        public static void ForceDisconnectFromExistingSDUWifi()
        {
            try
            {
                var connectedSDUs = NativeWifi.EnumerateInterfaceConnections()
                                              .Where( c => ( c.IsConnected && c.ProfileName.Contains( _SDUWifiPrefix ) ) );

                foreach ( var connectedSDU in connectedSDUs )
                {
                    Record.Error( $"SDU Wifi connection detected at startup - {connectedSDU.ProfileName} - disconnecting", _RecordCategory );

                    NativeWifi.DisconnectNetwork( connectedSDU.Id );
                }
            }
            catch ( Exception e )
            {
                // This is likely because the wireless LAN auto-config service is disabled. Or the device has no wifi
                // This is fine
                Record.Error( $"{e.GetType()} detected - if the device has Wifi, it's possible WLANSVC is disabled", _RecordCategory );
            }
        }

        // Note that this returns the available SDU access points only
        public static async Task<IEnumerable<AvailableNetworkPack>> EnumerateAvailableAccessPoints()
        {
            try
            {
                _ = await NativeWifi.ScanNetworksAsync( TimeSpan.FromSeconds( 5 ) );

                IEnumerable<Guid> availableAdapters = AvailableAdapters().Select( i => i.Id ).ToList();

                var networks = NativeWifi.EnumerateAvailableNetworks()
                                         .Where( n => $"{n.Ssid}".StartsWith( _SDUWifiPrefix ) )
                                         // Filter any networks that that come from the in-use wifi adapters
                                         // (we don't want to use them, as a connection attempt will cause the existing connection to be closed)
                                         .Where( n => availableAdapters.Any( a => a == n.Interface.Id ) )
                                         .Where( x => string.IsNullOrWhiteSpace( x.ProfileName ) )
                                         .ToList();

                Record.Info( "Visible SDUs:", _RecordCategory );

                if ( networks.Count == 0 )
                {
                    Record.Info( " None", _RecordCategory );
                }

                foreach ( var network in networks )
                {
                    Record.Info( $" {network.Ssid}", _RecordCategory );
                    Record.Info( $"  - {network.Interface.Id}", _RecordCategory );
                    Record.Info( $"  - {network.Interface.State}", _RecordCategory );
                    Record.Info( $"  - {network.Interface.Description}", _RecordCategory );
                }

                PermissionErrorIsPresent = false;
                // Filter out our self-created profiles (via SetProfile())
                return networks;
            }
            catch ( UnauthorizedAccessException )
            {
                // UnauthorizedAccessException is thrown when the app doesn't have location permission
                PermissionErrorIsPresent = true;
                return [];
            }
            catch ( System.Reflection.TargetInvocationException )
            {
                // Occurs when WLANSVC (WLAN Auto Config Service) is disabled
                // Machine is likely a VM or doesn't have WiFi
                // WiFi status will be reported as "Not available"
                Record.Error( "TargetInvocationException detected - if the device has Wifi, it's possible WLANSVC is disabled", _RecordCategory );
                return [];
            }
        }

        public static async Task<bool> Connect( AvailableNetworkPack ap, string accessCode )
        {
            string accessPointIdentifier = $"{ap.Ssid}";
            Guid interfaceId = ap.Interface.Id;
            string profileName = $"HJ-{accessPointIdentifier}";

            // The SDU is using the default pepper for now, so we should too.
            string authKey = WPA2Passkey.GenerateSDUPasskey( accessCode, accessPointIdentifier );

            // Replace any existing profile with a new one
            _ = SetProfile( interfaceId, profileName, accessPointIdentifier, authKey );

            bool connected = await NativeWifi.ConnectNetworkAsync( interfaceId, profileName, ap.BssType, TimeSpan.FromSeconds( 20 ) );

            if ( connected )
            {
                // Setup CAN Tunnels (which breaks can frames out of SDU UDP packets and forwards to the Interact CANA/B UDP ports)
                var oldTunnelsEndpoint = Interlocked.Exchange( ref _tunnelsEndpoint, null );
                oldTunnelsEndpoint?.Dispose();
                _tunnelsEndpoint = new SDUCANTunnelsEndpoint();

                await Task.Delay( 2000 );

                _tunnelsEndpoint.ForwardingIsEnabled = await SDUClientService.EnableCANForwarding();

                _connectedAccessPoint = ap;
                _ = Task.Run( () => ConnectedAccessPointChangedHandler?.Invoke( null, EventArgs.Empty ) );
            }
            return connected;
        }

        public static bool AccessPointIsConnected()
        {
            try
            {
                AvailableNetworkPack connectedAccessPoint = _connectedAccessPoint;
                if ( connectedAccessPoint == null )
                {
                    return false;
                }

                var connectedNetworks = NativeWifi.EnumerateConnectedNetworkSsids().ToList();
                bool connected = connectedNetworks.Any( n => n.ToString() == connectedAccessPoint.Ssid.ToString() );
                if ( !connected )
                {
                    Record.Info( $"{connectedAccessPoint.Ssid} is no longer connected - tidying up", _RecordCategory, outputToDebug: true );

                    // Shutdown the CAN tunnels
                    var oldTunnelsEndpoint = Interlocked.Exchange( ref _tunnelsEndpoint, null );
                    oldTunnelsEndpoint?.Dispose();

                    _connectedAccessPoint = null;
                    _ = Task.Run( () => ConnectedAccessPointChangedHandler?.Invoke( null, EventArgs.Empty ) );
                }
                PermissionErrorIsPresent = false;
                return connected;
            }
            catch ( UnauthorizedAccessException )
            {
                PermissionErrorIsPresent = true;
                return false;
            }
        }

        public static async Task Disconnect()
        {
            if ( _connectedAccessPoint == null )
            {   // Nothing connected, bug out
                return;
            }

            bool result = await SDUClientService.DisableCANForwarding();

            // If there is a spontaneous disconnect, AccessPointIsConnected() may have set
            // _connectedAccessPoint to null during the DisableCANForwarding() call
            Record.Info( $"Disconnecting {_connectedAccessPoint?.Ssid}", _RecordCategory, outputToDebug: true );

            // Shutdown the CAN tunnels
            var oldTunnelsEndpoint = Interlocked.Exchange( ref _tunnelsEndpoint, null );
            oldTunnelsEndpoint?.Dispose();

            Guid? interfaceId = _connectedAccessPoint?.Interface.Id;
            _connectedAccessPoint = null;
            if ( interfaceId.HasValue )
            {
                NativeWifi.DisconnectNetwork( interfaceId.Value );
            }

            _ = Task.Run( () => ConnectedAccessPointChangedHandler?.Invoke( null, EventArgs.Empty ) );
        }

        public static async Task SuspendCANForwarding()
        {
            // We do our best to disable CAN forwarding at the SDU (via SDUClientService.DisableCANForwarding()) as
            // that saves bandwidth, which is our goal. But if the call fails, we still behave as if CAN forwarding
            // is disabled by setting ForwardingIsEnabled = false
            _tunnelsEndpoint?.ForwardingIsEnabled = false;
            await SDUClientService.DisableCANForwarding();
        }

        public static async Task ResumeCANForwarding()
        {
            _tunnelsEndpoint?.ForwardingIsEnabled = await SDUClientService.EnableCANForwarding();
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        private static bool InterfaceHasSDUCompatibleRadio( InterfaceInfo wifiInterface )
        {
            RadioInfo radioInfo = NativeWifi.GetInterfaceRadio( wifiInterface.Id );

            // A RadioSet is the wifi PHY type ( basically the 802.11x type ) - see here:
            // https://support.metageek.com/hc/en-us/articles/202162320-WiFi-PHY-Types
            // We require 802.11n (PhyType.Ht) for SDU access
            // According to the source radioSet.On is both software-on and hardware-on
            // See https://github.com/emoacht/ManagedNativeWifi/blob/master/Source/ManagedNativeWifi/RadioSet.cs
            return radioInfo.RadioSets.Where( radioSet => radioSet.Type == PhyType.Ht )
                                      .Any( radioSet => radioSet.On == true );
        }

        private static IEnumerable<InterfaceConnectionInfo> CompatibleAdapters()
        {
            var adapters = NativeWifi.EnumerateInterfaceConnections()
                                     .Where( i => InterfaceHasSDUCompatibleRadio( i ) );

            foreach ( var adapter in adapters )
            {
                // PENDING: In the future, track adapters being removed so that we can also log when they are re-added.
                // For now just having a record of what adapters are present in the field is useful to help with
                // any troubleshooting we need to do.
                if ( _recordedAdapters.TryGetValue( adapter.Id, out var recordedAdapter ) )
                {
                    if ( ( adapter.State != recordedAdapter.State ) ||
                         ( adapter.IsConnected != recordedAdapter.IsConnected ) ||
                         ( adapter.IsRadioOn != recordedAdapter.IsRadioOn ) )
                    {
                        RecordAdapterInfo( adapter );

                        _recordedAdapters[adapter.Id] = adapter;
                    }
                }
                else
                {
                    RecordAdapterInfo( adapter );

                    _recordedAdapters.Add( adapter.Id, adapter );
                }
            }

            return adapters;
        }

        private static void RecordAdapterInfo( InterfaceConnectionInfo adapterInfo )
        {
            Record.Info( $"{adapterInfo.Description}", _RecordCategory );
            Record.Info( $"{adapterInfo.State}", _RecordCategory );
            Record.Info( $"{adapterInfo.ConnectionMode}", _RecordCategory );
            Record.Info( $"Is connected: {adapterInfo.IsConnected}", _RecordCategory );
            Record.Info( $"Radio on: {adapterInfo.IsRadioOn}", _RecordCategory );
            Record.Info( $"{adapterInfo.Id}", _RecordCategory );
            Record.Info( $"{adapterInfo.ProfileName}", _RecordCategory );
        }

        private static IEnumerable<InterfaceInfo> AvailableAdapters()
        {
            // Eliminate any wifi adapters that are in use by others (e.g. the user's internet connection)
            // But retain any interface that is connected to an SDU (as we can reuse it)
            return CompatibleAdapters().Where( i => i.State == InterfaceState.Disconnected ||
                                                    i.ProfileName?.StartsWith( "HJ-SDU" ) == true );
        }

        private static bool SetProfile( Guid interfaceId, string profileName, string ssid, string authKey )
        {
            authKey = SecurityElement.Escape( authKey );

            string profileXML =
                $"<?xml version=\"1.0\"?>" +
                $"<WLANProfile xmlns =\"http://www.microsoft.com/networking/WLAN/profile/v1\">" +
                    $"<name>{profileName}</name>" +
                    $"<SSIDConfig>" +
                        $"<SSID>" +
                             $"<name>{ssid}</name>" +
                        $"</SSID>" +
                    $"</SSIDConfig>" +
                    $"<connectionType>ESS</connectionType>" +
                    $"<connectionMode>manual</connectionMode>" +
                    $"<MSM>" +
                        $"<security>" +
                            $"<authEncryption>" +
                                $"<authentication>WPA2PSK</authentication>" +
                                $"<encryption>AES</encryption>" +
                                $"<useOneX>false</useOneX>" +
                            $"</authEncryption>" +
                            $"<sharedKey>" +
                                $"<keyType>passPhrase</keyType>" +
                                $"<protected>false</protected>" +
                                $"<keyMaterial>{authKey}</keyMaterial>" +
                            $"</sharedKey>" +
                        $"</security>" +
                    $"</MSM>" +
                $"</WLANProfile>";

            Record.Detail( $"Creating WPA2 profile {profileName} for {ssid}", _RecordCategory, outputToDebug: true );

            var profiles = NativeWifi.EnumerateProfiles().Where( p => p.Document.Ssid.ToString() == ssid );

            _ = NativeWifi.DeleteProfile( interfaceId, profileName );

            return NativeWifi.SetProfile( interfaceId, ProfileType.AllUser, profileXML, null, true );
        }

    }
}
