
using System.Threading;

namespace HamJet.Models.Support
{
    public class NetworkLatcher
    {
        private const int _DefaultLatchedNetworkExpiryTimeoutInMilliseconds = 1000;

        private readonly Timer _latchedNetworkExpiryTimer;
        private readonly int _LatchedNetworkExpiryTimeoutInMilliseconds;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public NetworkLatcher( int latchedNetworkExpiryTimeoutInMilliseconds = _DefaultLatchedNetworkExpiryTimeoutInMilliseconds )
        {
            _LatchedNetworkExpiryTimeoutInMilliseconds = latchedNetworkExpiryTimeoutInMilliseconds;

            _latchedNetworkExpiryTimer = new Timer( this.OnLatchedNetworkExpiryTimerExpired );
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public NetworkIdentifier LatchedNetwork { get; private set; } = NetworkIdentifier.None;


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void RefreshLatchedNetwork( NetworkIdentifier networkIdentifier )
        {
            if ( this.LatchedNetwork == NetworkIdentifier.None )
            {
                // If no Network is latched, latch to this one
                this.LatchedNetwork = networkIdentifier;
            }

            if ( this.LatchedNetwork == networkIdentifier )
            {
                // Reset the Timer if this is the latched Network
                _latchedNetworkExpiryTimer.Change( _LatchedNetworkExpiryTimeoutInMilliseconds, Timeout.Infinite );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        private void OnLatchedNetworkExpiryTimerExpired( object state )
        {
            // We have timed out. Unlatch so we can latch to the next received NetworkIdentifier
            this.LatchedNetwork = NetworkIdentifier.None;
        }
    }
}
