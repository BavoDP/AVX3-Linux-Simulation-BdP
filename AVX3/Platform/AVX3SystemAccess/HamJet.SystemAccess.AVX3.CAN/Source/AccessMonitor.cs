using System;
using System.Threading;

using HamJet.Diagnostics.App;

using HamJet.SystemAccess.AVX3.NetworkAccess;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3
{
    public enum SystemAccessState
    {
        SystemOffline = 0,
        SystemOnline = 1,
        SystemDroppedOut = 2
    }

    public class AccessMonitor
    {
        private const bool _Trace = false;

        private const string _LogCategory = "SystemAccess";

        private const uint _PollingPeriodInMilliseconds = 1000;
        private readonly Timer _pollingTimer;
        private DateTime _lastPollTime;
        private uint _lastNetwork0ReceivedFrameCount;
        private uint _lastNetwork1ReceivedFrameCount;
        // The minimum expected framerate is 1fps - one node with one HeartBeat per second
        // See: http://hamctl/trac/ticket/10737
        private const uint _minimumExpectedFrameRate = 1;

        private static readonly Lazy<AccessMonitor> _lazyAccessMonitor = new Lazy<AccessMonitor>( () => new AccessMonitor() );

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> AccessStateChangedEventHandler;
        public event EventHandler<EventArgs> AccessTypeChangedEventHandler;

        public event EventHandler<EventArgs> UpdatedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        // PENDING BK - One day we should rename this to VesselConnectionMonitor,
        //              but avoiding this for now to make merges easier
        private AccessMonitor()
        {
            _pollingTimer = new Timer( this.OnPollingTick, null, Timeout.Infinite, Timeout.Infinite );
            _lastNetwork0ReceivedFrameCount = 0;
            _lastNetwork1ReceivedFrameCount = 0;
            _lastPollTime = DateTime.Now;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public SystemAccessType AccessType { get; private set; }

        public SystemAccessState State { get; private set; }

        public bool SystemOnline => this.State == SystemAccessState.SystemOnline;

        public int Network0FrameRate { get; private set; }

        public int Network1FrameRate { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Singleton Accessor
        public static AccessMonitor Instance => _lazyAccessMonitor.Value;

        public void Start()
        {
            Record.Info( $"Starting AccessMonitor", _LogCategory );

            this.State = SystemAccessState.SystemOffline;
            this.AccessStateChangedEventHandler?.Invoke( this, EventArgs.Empty );

            this.Network0FrameRate = 0;
            this.Network1FrameRate = 0;
            _lastNetwork0ReceivedFrameCount = 0;
            _lastNetwork1ReceivedFrameCount = 0;
            _lastPollTime = DateTime.Now;

            // Direct or WiFi - start polling
            _ = _pollingTimer.Change( _PollingPeriodInMilliseconds, _PollingPeriodInMilliseconds );
        }

        public void Stop()
        {
            Record.Info( $"Stopping AccessMonitor", _LogCategory );

            // Stop polling, keep the timer around as we can re-start anytime
            _ = _pollingTimer?.Change( Timeout.Infinite, Timeout.Infinite );

            this.State = SystemAccessState.SystemOffline;
            this.AccessStateChangedEventHandler?.Invoke( this, EventArgs.Empty );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////




        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        private void OnPollingTick( object state )
        {
            uint network0ReceivedFrameCount = NetworkAccessService.ReceivedFrameCount( NetworkIdentifier.Network0 );
            uint network1ReceivedFrameCount = NetworkAccessService.ReceivedFrameCount( NetworkIdentifier.Network1 );

            DateTime now = DateTime.Now;
            double deltaT = ( now - _lastPollTime ).TotalSeconds;
            this.Network0FrameRate = (int)( ( network0ReceivedFrameCount - _lastNetwork0ReceivedFrameCount ) / deltaT );
            this.Network1FrameRate = (int)( ( network1ReceivedFrameCount - _lastNetwork1ReceivedFrameCount ) / deltaT );

            _lastNetwork0ReceivedFrameCount = network0ReceivedFrameCount;
            _lastNetwork1ReceivedFrameCount = network1ReceivedFrameCount;
            _lastPollTime = now;

            bool connected = ( this.Network0FrameRate > _minimumExpectedFrameRate ) ||
                             ( this.Network1FrameRate > _minimumExpectedFrameRate );

            if ( connected )
            {
                switch ( this.State )
                {
                    case SystemAccessState.SystemOnline:
                        // No change - nothing to do!
                        break;
                    case SystemAccessState.SystemOffline:
                        Record.Detail( "System Access ESTABLISHED", _LogCategory, outputToDebug: _Trace );
                        this.State = SystemAccessState.SystemOnline;
                        this.AccessStateChangedEventHandler?.Invoke( this, EventArgs.Empty );
                        break;
                    case SystemAccessState.SystemDroppedOut:
                        Record.Detail( "System Access RESTORED", _LogCategory, outputToDebug: _Trace );
                        this.State = SystemAccessState.SystemOnline;
                        this.AccessStateChangedEventHandler?.Invoke( this, EventArgs.Empty );
                        break;
                }
            }
            else
            {
                switch ( this.State )
                {
                    case SystemAccessState.SystemOffline:
                    case SystemAccessState.SystemDroppedOut:
                        // No change - nothing to do!
                        break;
                    case SystemAccessState.SystemOnline:
                        this.State = SystemAccessState.SystemDroppedOut;
                        this.AccessStateChangedEventHandler?.Invoke( this, EventArgs.Empty );
                        Record.Detail( "System Access DROPPED", _LogCategory, outputToDebug: _Trace );
                        break;
                }
            }

            var previousAccessType = this.AccessType;
            this.AccessType = DirectConnectService.IsActive ? SystemAccessType.Direct :
                              WifiConnectService.IsActive ? SystemAccessType.Wifi :
                              SystemAccessType.Simulation;

            if ( previousAccessType != this.AccessType )
            {
                this.AccessTypeChangedEventHandler?.Invoke( this, EventArgs.Empty );
            }

            this.UpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

    }
}
