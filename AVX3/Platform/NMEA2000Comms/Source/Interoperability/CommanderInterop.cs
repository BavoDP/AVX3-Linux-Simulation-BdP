using System;
using System.Collections.Generic;

namespace HamJet.Comms.NMEA2000
{
    /// <summary>
    /// Reliably runs a complex command on a target
    /// </summary>
    public class CommanderInterop : Commander
    {
        /// <summary>
        /// Fires when an error occurs with this command
        /// </summary>
        public event System.EventHandler Error;

        /// <summary>
        /// Fires when this command successfully completes
        /// </summary>
        public event System.EventHandler Success;

        public object Tag;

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

        public static string ErrorMessage(ErrorNo err)
        {
            string message;
            switch (err)
            {
                case ErrorNo.ErrorTimeout:
                    message = "Module didn't respond!";
                    break;

                case ErrorNo.ErrorAccess:
                    message = "Module denied access to this field or PGN!";
                    break;

                case ErrorNo.ErrorAgain:
                    message = "Module didn't want to apply setting now, try again later!";
                    break;

                case ErrorNo.ErrorNotSupported:
                    message = "Module doesn't support this field or PGN!";
                    break;

                case ErrorNo.ErrorInternal:
                    message = "Module had a global state change!";
                    break;

                case ErrorNo.ErrorIllegal:
                    message = "Illegal parameter (out of range, bad PGN/instance, or bad zone)!";
                    break;

                default:
                    message = String.Format("Unknown group function error {0}!", err);
                    break;
            }
            return message;
        }

        private static List<Commander> _running = new List<Commander>();
    }
}
