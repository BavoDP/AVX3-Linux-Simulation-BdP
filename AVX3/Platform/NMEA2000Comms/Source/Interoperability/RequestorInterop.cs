using System;
using System.Collections.Generic;

namespace HamJet.Comms.NMEA2000
{
    /// <summary>
    /// Reliably runs a complex command on a target
    /// </summary>
    public class RequestorInterop : Requestor
    {
        /// <summary>
        /// Fires when an error occurs with this command
        /// </summary>
        public event System.EventHandler Error;

        /// <summary>
        /// Fires when this command successfully completes
        /// </summary>
        public event System.EventHandler Success;

        protected override void OnError()
        {
            if (Error != null)
            {
                Error(this, EventArgs.Empty);
            }
        }

        protected override void OnSuccess()
        {
            if (Success != null)
            {
                Success(this, EventArgs.Empty);
            }
        }

        protected override void OnAdded()
        {
            lock (_running)
            {
                _running.Add(this);
            }
        }

        protected override void OnRemoved()
        {
            lock (_running)
            {
                _running.Remove(this);
            }
        }

        private static List<Requestor> _running = new List<Requestor>();
    }
}
