using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Timers;

namespace HamJet.Models.Support
{
    // We need to XmlInclude the derived classes that we want to be able to serialise
    [XmlInclude(typeof(AdvancedControlSetupSession))]
    [XmlInclude(typeof(PropulsionLineSetupSession))]
    [XmlInclude(typeof(ThreeAxisControlSetupSession))]
    public class Session : ModelItem
    {
        private TimeSpan _expiryPeriod;
        private Timer _expiryTimer;
        private DateTime _expiryTime;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event ElapsedEventHandler SessionExpiredHandler;

        public event EventHandler<EventArgs> SessionModifiedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public Session()
            : base()
        {
            // Parameterless constructor for XmlSerialisation
        }

        public Session( string label )
            : base()
        {
            this.InitialiseProperties( label, null );
        }

        public Session( string label, TimeSpan expiryTime )
            : base()
        {
            this.InitialiseProperties( label, expiryTime );
        }

        private void InitialiseProperties( string label, TimeSpan? expiryTime )
        {
            this.Label = label;
            this.IsNew = true;
            this.IsCompleted = false;
            this.IsExpired = false;
            this.StartTime = DateTime.MinValue;
            this.LastModified = DateTime.MinValue;
            this.CompletedTime = DateTime.MinValue;
            this.InitialiseTimer( expiryTime );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Start()
        {
            if ( this.IsNew )
            {
                this.IsNew = false;
                this.StartTime = DateTime.UtcNow;
                this.StartTimer();

                // Starting a new session doesn't count as modification
            }
            else
            {
                // This session has already been started.
                // The user should have called Restart.
                // Do nothing.
            }
        }

        public void Restart()
        {
            if ( this.IsInProgress == false )
            {
                // Re-start this inactive session
                this.IsCompleted = false;
                this.IsExpired = false;
                this.StartTime = DateTime.UtcNow;
                this.LastModified = DateTime.UtcNow;
                this.CompletedTime = DateTime.MinValue;

                this.StartTimer();
            }
            else
            {
                // This session is still in progress.
                // Do nothing.
            }
        }

        public void UpdateLastModified()
        {
            if ( this.IsInProgress == false )
            {
                // Do nothing, you can't modify a not-started or already completed or expired session
            }
            else
            {
                this.LastModified = DateTime.UtcNow;
                ResetTimer();

                SessionModifiedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void Complete()
        {
            if ( this.IsInProgress == false )
            {
                // Do nothing, you can't complete a not-started or already completed or expired session
            }
            else
            {
                this.IsCompleted = true;
                this.LastModified = DateTime.UtcNow;
                this.CompletedTime = DateTime.UtcNow;

                this.StopTimer();
                SessionModifiedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public string Label { get; private set; }

        [XmlIgnore()]
        public bool IsNew { get; private set; }

        [XmlIgnore()]
        public bool IsInProgress
        {
            get
            {
                return !( this.IsNew || this.IsCompleted || this.IsExpired );
            }
        }

        [XmlIgnore()]
        public TimeSpan RemainingTime
        {
            get
            {
                return ( _expiryTime.Subtract( DateTime.Now ) );
            }
        }

        [XmlAttribute( "IsCompleted" )]
        public bool IsCompleted { get; set; }

        [XmlAttribute( "IsExpired" )]
        public bool IsExpired { get; set; }

        [XmlElement( "StartTime" )]
        public DateTime StartTime { get; set; }

        [XmlElement( "LastModified" )]
        public DateTime LastModified { get; set; }

        [XmlElement( "CompletedTime" )]
        public DateTime CompletedTime { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        private void InitialiseTimer( TimeSpan? expiryPeriod )
        {
            _expiryPeriod = expiryPeriod.GetValueOrDefault();
            if ( expiryPeriod == null )
            {
                // No expiry so no Timer
                _expiryTimer = null;
            }
            else
            {
                _expiryTimer = new Timer( _expiryPeriod.TotalMilliseconds );
            }
            _expiryTime = DateTime.MaxValue;
        }

        private void StartTimer()
        {
            if ( _expiryTimer != null )
            {
                _expiryTimer.Elapsed += this.OnExpiryTimerElapsed;
                _expiryTimer.AutoReset = false;
                _expiryTimer.Start();
                _expiryTime = DateTime.Now.Add( _expiryPeriod );
            }
        }

        private void OnExpiryTimerElapsed( object sender, ElapsedEventArgs e )
        {
            this.Expire();
            this.SessionExpiredHandler?.Invoke( sender, e );
        }

        private void ResetTimer()
        {
            if ( _expiryTimer != null )
            {
                // Setting the interval resets the timer
                _expiryTimer.Interval = _expiryPeriod.TotalMilliseconds;
                _expiryTime = DateTime.Now.Add( _expiryPeriod );
            }
        }

        private void StopTimer()
        {
            if ( _expiryTimer != null )
            {
                _expiryTimer.Elapsed -= SessionExpiredHandler;
                _expiryTimer.Stop();
                _expiryTime = DateTime.MaxValue;
            }
        }

        private void Expire()
        {
            if ( this.IsNew || this.IsCompleted || this.IsExpired )
            {
                // Do nothing, you can't expire a not-started or already completed or expired session
            }
            else
            {
                this.IsCompleted = false;
                this.IsExpired = true;
                this.LastModified = DateTime.UtcNow;

                this.StopTimer();
                SessionModifiedHandler?.Invoke( this, EventArgs.Empty );

                // Now that anyone listening to the SessionModified event has had a chance to
                // deal with this expiry, reset all Measurements.
                // This way, we can keep a record of the Measurements of an Expired Session,
                // but we leave the Session in a state where it can start again.
                this.ResetMeasurements();
            }
        }

        protected virtual void ResetMeasurements()
        {
            // No measurements in the base Session
        }
    }
}
