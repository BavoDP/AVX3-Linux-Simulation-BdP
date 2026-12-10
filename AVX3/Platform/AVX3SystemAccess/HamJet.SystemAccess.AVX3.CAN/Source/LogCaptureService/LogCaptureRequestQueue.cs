using System;
using System.Collections.Generic;
using System.Collections.Concurrent;
using System.Threading;

using HamJet.Diagnostics.App;

using HamJet.Models.Support.Vessels;
using HamJet.Data.Utilities;

namespace HamJet.SystemAccess.AVX3
{
    public class LogCaptureRequestQueue
    {
        private ConcurrentPriorityQueue<LogCaptureRequest> _queue;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public LogCaptureRequestQueue()
        {
            _queue = new ConcurrentPriorityQueue<LogCaptureRequest>();

            this.RequestIsPending = new AutoResetEvent( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public AutoResetEvent RequestIsPending { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Enqueue( string SDUIdentifier, string systemLogRecorderFolderPath, SystemLogFileSummary systemLogFileSummary, bool isHighPriority )
        {
            var captureRequest = new LogCaptureRequest( SDUIdentifier, systemLogRecorderFolderPath, systemLogFileSummary );

            Record.Detail( "Queuing System Log capture request", "LogCapture" );
            int priority = isHighPriority ? 0 : 1;
            _queue.Enqueue( captureRequest, priority );

            systemLogFileSummary.IsQueued = true;

            Record.Detail( "Setting OperationIsPending event", "LogCapture" );

            this.RequestIsPending.Set();
        }

        public bool TryDequeue( out LogCaptureRequest captureRequest )
        {
            return _queue.TryDequeue( out captureRequest );
        }

        public bool Remove(string SDUIdentifier, string systemLogRecorderFolderPath, SystemLogFileSummary systemLogFileSummary)
        {
            var captureRequest = new LogCaptureRequest( SDUIdentifier, systemLogRecorderFolderPath, systemLogFileSummary );

            Record.Detail( "Removing System Log capture request", "LogCapture" );

            bool success = _queue.Remove( captureRequest );
            if ( success )
            {
                systemLogFileSummary.IsQueued = false;
            }
            else
            {
                Record.Error( "Removing System Log capture request failed", "LogCapture" );
            }
            return success;
        }
    }
}
