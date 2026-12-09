
using System;
using System.IO;
using System.Data;
using System.Linq;
using System.Text.RegularExpressions;
using System.Threading;
using System.Collections.Generic;
using System.Collections.ObjectModel;

using HamJet.IPC.ProgramControl;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class SystecCANChannel
    {
        public SystecCANChannel( int serialNumber, int channel )
        {
            this.SerialNumber = serialNumber;
            this.Channel = channel;

            UpdateLastSeen();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public int SerialNumber { get; }

        public int Channel { get; }

        public DateTime LastSeen { get; private set; }

        public string SerialNumberAndChannel => this.SerialNumber + " - " + this.Channel;

        public double AgeSeconds => (DateTime.Now - this.LastSeen).TotalSeconds;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateLastSeen()
        {
            this.LastSeen = DateTime.Now;
        }

        public static bool operator ==( SystecCANChannel lhs, SystecCANChannel rhs )
        {
            if ( lhs is null )
            {
                return rhs is null;
            }
            else
            {
                return lhs.Equals( rhs );
            }
        }

        public static bool operator !=( SystecCANChannel lhs, SystecCANChannel rhs )
        {
            return !( lhs == rhs );
        }

        public override bool Equals( object obj )
        {
            if ( obj is SystecCANChannel systecCANChannel )
            {
                return ( systecCANChannel.SerialNumber == this.SerialNumber ) &&
                       ( systecCANChannel.Channel == this.Channel );
            }

            return false;
        }

        public override int GetHashCode()
        {
            return new { this.SerialNumber, this.Channel }.GetHashCode();
        }
    }



    public static class DirectConnectService
    {
        private static readonly bool _Trace = false;

        public const string DirectConnectNetwork0Name = "CANA";
        public const string DirectConnectNetwork1Name = "CANB";

        private const string _RecordCategory = "DirectConnectService";
        private const string _SystecCANAdapterProgramName = "SystecCANAdapter-Win32";
        private const int _UtilityProgramIndex = (int)Network.None;

        // PENDING: Deploy CANBusEmulator to a place
        private const string _CANBusEmulatorPath = "";
        private const string _CANBusEmulatorProgramName = "CANBusEmulator-Win32";

        private static readonly Regex _StatusRegex = new Regex( @"SystecCANAdapter serial: (\d*) channel: (\d*) Status: (.*)" );
        // Parse the serial number and number of channels
        private static readonly Regex _DiscoveredDeviceRegex = new Regex( @"serial\s*=\s*(\d*).*channels:\s*(\d*)" );

        // Programs are indexed as per HamJet.Diagnostics.App.Network:
        // 0 - Network 0 - CAN A Connection
        // 1 - Network 1 - CAN B Connection
        // 2 - Network None - Used for discovery and other operations
        //
        private static Collection<DirectProgramRunner> _systecCANAdapters;
        private static Collection<DirectProgramRunner> _canBusEmulators;

        // Discovered channels
        //
        private static readonly List<SystecCANChannel> _systecCANChannels = new List<SystecCANChannel>();

        public const int RefreshIntervalSeconds = 5;
        private static Timer _backgroundTimer;
        private static int _timerCount = 0;

        public static event EventHandler DeviceDiscoveryFinishedEventHandler;
        // Update events for CAN A/B status
        public static event EventHandler ConnectionStateChangedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public static string CAN0Status
        {
            get;
            private set
            {
                if ( !field.Equals( value, StringComparison.OrdinalIgnoreCase ) )
                {
                    field = value;
                    ConnectionStateChangedHandler?.Invoke( null, EventArgs.Empty );
                }
            }
        } = "Disconnected";

        public static string CAN1Status
        {
            get;
            private set
            {
                if ( !field.Equals( value, StringComparison.OrdinalIgnoreCase ) )
                {
                    field = value;
                    ConnectionStateChangedHandler?.Invoke( null, EventArgs.Empty );
                }
            }
        } = "Disconnected";

        public static bool CAN0IsConnected => CAN0Status.Equals( "connected", StringComparison.OrdinalIgnoreCase );

        public static bool CAN1IsConnected => CAN1Status.Equals( "connected", StringComparison.OrdinalIgnoreCase );

        public static SystecCANChannel CAN0Channel { get; private set; }

        public static SystecCANChannel CAN1Channel { get; private set; }

        public static IEnumerable<SystecCANChannel> Channels => _systecCANChannels;

        public static bool IsActive => ( CAN0Channel != null ) || ( CAN1Channel != null );

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public static void Start()
        {
            if ( _systecCANAdapters == null )
            {
                Initialise();
            }

            Record.Detail( "Starting Direct Connect Service", _RecordCategory, outputToDebug: _Trace );

            RefreshDeviceList();
        }

        public static void Stop()
        {
            Record.Detail( "Stopping Direct Connect Service", _RecordCategory, outputToDebug: _Trace );
            HaltAllRunningCANAdapters();
        }

        public static void HaltAllRunningCANAdapters()
        {
            _canBusEmulators?.Where( runner => runner.IsRunning ).ForEach( runner => runner.Halt() );
            _systecCANAdapters?.Where( runner => runner.IsRunning ).ForEach( runner => runner.Halt() );
        }

        public static bool Connect( Network network, SystecCANChannel channel )
        {
            if ( ( network != Network.None ) && _systecCANChannels.Contains( channel ) )
            {
                string networkName = ( network == Network.Network0 ) ? DirectConnectNetwork0Name
                                                                     : DirectConnectNetwork1Name;

                return _canBusEmulators[(int)network].Run( $" -p={networkName}BR -b={networkName} -u={networkName}", killOnParentExit: true ) &&
                     _systecCANAdapters[(int)network].Run( $"-device {channel.SerialNumber} -c {channel.Channel} -p {networkName}", killOnParentExit: true );
            }

            return false;
        }

        public static void Disconnect( Network network )
        {
            if ( network != Network.None )
            {
                _systecCANAdapters[(int)network].Halt();
                _canBusEmulators[(int)network].Halt();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        private static void Initialise()
        {
            Record.Detail( "Initialising", _RecordCategory, outputToDebug: _Trace );

            _systecCANAdapters = new Collection<DirectProgramRunner>();
            _canBusEmulators = new Collection<DirectProgramRunner>();

            var canAdapterFullPath = FolderHelpers.ManufacturingAppPath( $"{_SystecCANAdapterProgramName}.exe" );
            // PENDING: Deploy CANBusEmulator to a place
            var canBusEmulatorFullPath = Path.Combine( FolderHelpers.ApplicationFolder, $"{_CANBusEmulatorProgramName}.exe" );

            if ( !File.Exists( canAdapterFullPath ) )
            {
                Record.Error( $"{_SystecCANAdapterProgramName} isn't found at {canAdapterFullPath}", _RecordCategory, outputToDebug: true );
            }

            if ( !File.Exists( canBusEmulatorFullPath ) )
            {
                Record.Error( $"{_CANBusEmulatorProgramName} isn't found at {canBusEmulatorFullPath}", _RecordCategory, outputToDebug: true );
            }

            for ( int i = 0; i <= _UtilityProgramIndex; i++ )
            {
                _systecCANAdapters.Add( new DirectProgramRunner( canAdapterFullPath, arguments: "", createNoWindow: true, handleOutput: true ) );

                _systecCANAdapters[i].OutputAvailable += HandleSystecCANAdapterOutput;
                _systecCANAdapters[i].ProgramStateChanged += HandleSystecCANAdapterStateChanged;

                if ( i < _UtilityProgramIndex )
                {
                    // The last CANAdapter-runner is used for device discovery and not networks comms, so we don't need a bus emulator for it
                    _canBusEmulators.Add( new DirectProgramRunner( canBusEmulatorFullPath, arguments: "", createNoWindow: true, handleOutput: false ) );
            }
            }

            _backgroundTimer = new Timer( TimerElapsed, null, 1000, 1000 );
        }

        private static void TimerElapsed( object state )
        {
            foreach ( SystecCANChannel channel in _systecCANChannels.Where( c => c.AgeSeconds > 2 * RefreshIntervalSeconds )
                                                                    .ToList() )
            {
                _systecCANChannels.Remove( channel );
            }
            if ( ++_timerCount > RefreshIntervalSeconds )
            {
                _timerCount = 0;

                RefreshDeviceList();
            }
        }

        private static void RefreshDeviceList()
        {
            bool isRunning = _systecCANAdapters[_UtilityProgramIndex].Run( "-showall", recordStartResult: false );
            if ( !isRunning )
            {
                CAN0Status = $"{_SystecCANAdapterProgramName}.exe missing";
                CAN1Status = $"{_SystecCANAdapterProgramName}.exe missing";
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private static void HandleSystecCANAdapterOutput( object sender, ProgramOutputEventArgs e )
        {
            if ( sender is DirectProgramRunner systecCANAdapter )
            {
                if ( systecCANAdapter.LastRunArguments.Contains( "-showall" ) )
                {
                    // Parse device info
                    var discoveredDeviceMatch = _DiscoveredDeviceRegex.Match( e.OutputLine );
                    if ( discoveredDeviceMatch.Success &&
                         int.TryParse( discoveredDeviceMatch.Groups[1].Value, out int serialNumber ) &&
                         int.TryParse( discoveredDeviceMatch.Groups[2].Value, out int channelCount ) )
                    {
                        // Create the discovered channels
                        for ( int i = 0; i < channelCount; i++ )
                        {
                            var existingChannel = _systecCANChannels.FirstOrDefault( c => c.SerialNumber == serialNumber && c.Channel == i );
                            if ( existingChannel != null )
                            {
                                existingChannel.UpdateLastSeen();
                            }
                            else
                            {
                                var newChannel = new SystecCANChannel( serialNumber, i );
                                _systecCANChannels.Add( newChannel );
                            }
                        }
                    }
                }
                else
                {
                    bool isNetwork0 = systecCANAdapter.LastRunArguments.Contains( DirectConnectNetwork0Name );
                    bool isNetwork1 = systecCANAdapter.LastRunArguments.Contains( DirectConnectNetwork1Name );

                    HandleSystecStatusOutput( e.OutputLine, isNetwork0, isNetwork1 );
                }
            }
        }

        private static void HandleSystecStatusOutput( string outputLine, bool isNetwork0, bool isNetwork1 )
        {
            var statusMatch = _StatusRegex.Match( outputLine );

            if ( statusMatch.Success &&
                 int.TryParse( statusMatch.Groups[1].Value, out int serialNumber ) &&
                 int.TryParse( statusMatch.Groups[2].Value, out int channel ) )
            {
                if ( isNetwork0 )
                {
                    CAN0Channel = _systecCANChannels.FirstOrDefault( c => c.SerialNumber == serialNumber && c.Channel == channel );
                    CAN0Status = statusMatch.Groups[3].Value.Trim();
                }
                else if ( isNetwork1 )
                {
                    CAN1Channel = _systecCANChannels.FirstOrDefault( c => c.SerialNumber == serialNumber && c.Channel == channel );
                    CAN1Status = statusMatch.Groups[3].Value.Trim();
                }
                else
                {
                    // Not for our standard network name - ignore
                }
            }
        }

        private static void HandleSystecCANAdapterStateChanged( object sender, EventArgs e )
        {
            if ( sender is DirectProgramRunner systecCANAdapter )
            {
                if ( ( systecCANAdapter.ProgramState == ProgramState.Stopped ) &&
                     systecCANAdapter.LastRunArguments.Contains( "-showall" ) )
                {
                    // Note: Trace due to too much logging: http://hamctl-reviewboard/reviews/r/9815/
                    if ( _Trace )
                    {
                        Record.Info( "Device discovery finished!", _RecordCategory, outputToDebug: _Trace );
                    }
                    DeviceDiscoveryFinishedEventHandler?.Invoke( null, EventArgs.Empty );
                }
                else if ( !systecCANAdapter.IsRunning &&
                          systecCANAdapter.LastRunArguments.Contains( DirectConnectNetwork0Name ) )
                {
                    CAN0Channel = null;
                    CAN0Status = "Disconnected";
                }
                else if ( !systecCANAdapter.IsRunning &&
                          systecCANAdapter.LastRunArguments.Contains( DirectConnectNetwork1Name ) )
                {
                    CAN1Channel = null;
                    CAN1Status = "Disconnected";
                }
                else
                {
                    // Not handled
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

    }
}
