using System;
using System.IO;
using System.Linq;
using System.Diagnostics;
using System.Threading;
using System.Threading.Tasks;

using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Diagnostics.App;
using HamJet.SystemAccess.AVX3.NetworkAccess;

namespace HamJet.SystemAccess.AVX3
{
    public class LogCaptureService
    {
        private const string _LogCategory = "LogCapture";

        private const int _LogCaptureWaitTimeoutInMilliseconds = 3000;

        private static bool _active = false;

        private static LogCaptureRequestQueue _logCaptureRequestQueue;
        private static Thread _logCaptureThread;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public static event EventHandler<CaptureCompleteEventArgs> SystemLogFileCaptureCompleteHandler;

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public static bool IsActive => _active;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void Start()
        {
            if ( !_active )
            {
                int taskId = Record.TaskStart( "Starting Log Capture Service...", "Startup" );

                if ( _logCaptureRequestQueue == null )
                {
                    _logCaptureRequestQueue = new LogCaptureRequestQueue();
                }

                _logCaptureThread = new System.Threading.Thread( ServiceLogCaptureRequestQueue )
                {
                    Name = "LOG_CAPTURE_THREAD",
                    IsBackground = true
                };

                _active = true;

                _logCaptureThread.Start();

                Record.TaskEnd( taskId );
            }
        }

        public static void Stop()
        {
            Record.Detail( "Stopping Log Capture Service...", "Shutdown" );

            // Stop processing thread
            _active = false;

            _logCaptureRequestQueue?.RequestIsPending.Set();

            if ( _logCaptureThread != null )
            {
                SDUClientService.CancelSDULogFileCapture();

                if ( !_logCaptureThread.Join( _LogCaptureWaitTimeoutInMilliseconds ) )
                {
                    Record.Detail( "_logCaptureThread did not stop within timeout", "ThreadControl" );
                }
            }

            Record.Detail( "_logCaptureThread STOPPED", "ThreadControl" );
        }

        public static void StartCapture( string SDUIdentifier, string systemLogRecorderFolderPath, SystemLogFileSummary systemLogFileSummary, bool isHighPriority )
        {
            if ( _active )
            {
                _logCaptureRequestQueue?.Enqueue( SDUIdentifier, systemLogRecorderFolderPath, systemLogFileSummary, isHighPriority );
            }
        }

        public static void CancelCapture( string SDUIdentifier, string systemLogRecorderFolderPath, SystemLogFileSummary systemLogFileSummary )
        {
            if (_active)
            {
                _  = _logCaptureRequestQueue?.Remove( SDUIdentifier, systemLogRecorderFolderPath, systemLogFileSummary );
                Debug.Assert( SDUIdentifier == WifiConnectService.ConnectedAccessPointIdentifier );
                SDUClientService.CancelSDULogFileCapture();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private static async void ServiceLogCaptureRequestQueue()
        {
            while ( _active )
            {
                if ( _logCaptureRequestQueue != null )
                {
                    // Wait until a new request is pending in the queue or if there are no new requests,
                    // timeout after 3 seconds and attempt to process a log capture request anyway.
                    // This means that if log file capture is disabled before requests are added to the queue
                    // they will still be processed when log file capture is re-enabled.
                    _logCaptureRequestQueue.RequestIsPending.WaitOne( _LogCaptureWaitTimeoutInMilliseconds );

                    while ( WifiConnectService.SDULogFileCaptureIsEnabled &&
                            _logCaptureRequestQueue.TryDequeue( out LogCaptureRequest queuedLogCaptureRequest ) )
                    {
                        try
                        {
                            await DoLogCapture( queuedLogCaptureRequest );
                        }
                        catch ( Exception exception )
                        {
                            Record.Exception( exception );
                        }
                    }
                }
            }
        }

        private static async Task DoLogCapture( LogCaptureRequest logCaptureRequest )
        {
            if ( logCaptureRequest != null )
            {
                logCaptureRequest.SystemLogFileSummary.IsQueued = false;

                SDUClientService.SDUProgressUpdateHandler += logCaptureRequest.SystemLogFileSummary.OnSDUProgressUpdate;

                Record.Info( $"Capturing {logCaptureRequest.SystemLogFileSummary.FileName} to {logCaptureRequest.SystemLogFileSummary.RepoFileName}", _LogCategory );

                logCaptureRequest.SystemLogFileSummary.OnSDUProgressUpdate( null, new ProgressUpdateArgs( 0 ) );

                string captureFolderPath = logCaptureRequest.SystemLogRecorderFolderPath;

                // For CAN Trace Logs - capture to a temporary location to allow them to be split before being stored
                // in the SystemLog archive.
                if ( logCaptureRequest.SystemLogFileSummary.IsCANTrace )
                {
                    Record.Info( $"Capturing CANTrace File", _LogCategory );

                    string vesselId = ExtractVesselId( logCaptureRequest.SystemLogRecorderFolderPath );
                    Record.Info( $"vesselId path = {vesselId}", _LogCategory );

                    string sduIdentifier = logCaptureRequest.SDUIdentifier;
                    Record.Info( $"sduIdentifier path = {sduIdentifier}", _LogCategory );

                    if ( string.IsNullOrEmpty( vesselId ) ||
                         string.IsNullOrEmpty( sduIdentifier ) )
                    {
                        Record.Error( "Vessel and/or SDU not specified - can't capture file", _LogCategory );

                        captureFolderPath = null;
                    }
                    else
                    {
                        string canTraceLogCachePath = Path.Combine( Environment.GetFolderPath( Environment.SpecialFolder.LocalApplicationData ),
                                                                    "Temp",
                                                                    "CANTraceLogCache" );

                        string traceLogCapturePath = Path.Combine( canTraceLogCachePath, vesselId, sduIdentifier );

                        Directory.CreateDirectory( traceLogCapturePath );

                        Record.Info( $"TraceLogCapture path = {traceLogCapturePath}", _LogCategory );

                        captureFolderPath = traceLogCapturePath;
                    }
                }

                if ( ( captureFolderPath != null ) &&
                     ( logCaptureRequest.SDUIdentifier == WifiConnectService.ConnectedAccessPointIdentifier ) )
                {
                    Record.Info( $"Capturing {logCaptureRequest.SystemLogFileSummary.FileName} to {captureFolderPath}: LogType={logCaptureRequest.SystemLogFileSummary.LogType}", _LogCategory );
                    Record.Info( $"RepoFileName {logCaptureRequest.SystemLogFileSummary.RepoFileName}", _LogCategory );

                    if ( await SDUClientService.CaptureSDULogFile( captureFolderPath,
                                                                   logCaptureRequest.SystemLogFileSummary.FileName,
                                                                   logCaptureRequest.SystemLogFileSummary.RepoFileName ) )
                    {
                        Record.Info( $"{logCaptureRequest.SystemLogFileSummary.FileName} succssfully captured", _LogCategory );

                        var args = new CaptureCompleteEventArgs()
                        {
                            CaptureFolderPath = captureFolderPath,
                            CapturedLogFileKey = logCaptureRequest.SystemLogFileSummary.Key
                        };

                        SystemLogFileCaptureCompleteHandler?.Invoke( null, args );
                    }
                    else
                    {
                        logCaptureRequest.SystemLogFileSummary.OnSDUProgressUpdate( null, new ProgressUpdateArgs( -1 ) );

                        Record.Error( $"Failure when capturing {logCaptureRequest.SystemLogFileSummary.FileName}", _LogCategory );
                    }
                }

                SDUClientService.SDUProgressUpdateHandler -= logCaptureRequest.SystemLogFileSummary.OnSDUProgressUpdate;
            }
        }

        private static string ExtractVesselId( string systemLogRecorderFolderPath )
        {
            string[] pathElements = systemLogRecorderFolderPath.Split( Path.DirectorySeparatorChar );

            var vesselsIndex = pathElements.ToList<string>().FindIndex( e => ( e == "Vessels" ) );

            if ( pathElements.Length > vesselsIndex )
            {
                return pathElements[vesselsIndex + 1];
            }
            else
            {
                return null;
            }
        }
    }
}
