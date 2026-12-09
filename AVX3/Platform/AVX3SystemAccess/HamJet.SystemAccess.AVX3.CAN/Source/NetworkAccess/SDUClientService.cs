using System;
using System.IO;
using System.Net;
using System.Net.Http;
using System.Net.Http.Headers;
using System.Linq;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;
using System.Globalization;

using ICSharpCode.SharpZipLib.BZip2;

using HamJet.Data.Utilities;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HamJet.SystemAccess.AVX3.NetworkAccess;


namespace HamJet.SystemAccess.AVX3
{

    public class SDULogFileSummary
    {
        public string Name;
        public long Size;
        public DateTime LastModifiedTimeStamp;
    }

    public class ProgressStreamContent : HttpContent
    {
        private const int DefaultBufferSize = 4096;
        private readonly Stream _content;
        private readonly int _bufferSize;
        private readonly Action<long, long> _progressCallback;

        public ProgressStreamContent( Stream content, Action<long, long> progressCallback )
            : this( content, DefaultBufferSize, progressCallback )
        {
        }

        public ProgressStreamContent( Stream content, int bufferSize, Action<long, long> progressCallback )
        {
            _content = content ?? throw new ArgumentNullException( nameof( content ) );
            _bufferSize = bufferSize;
            _progressCallback = progressCallback ?? throw new ArgumentNullException( nameof( progressCallback ) );
        }

        protected override async Task SerializeToStreamAsync( Stream stream, System.Net.TransportContext context )
        {
            var buffer = new byte[_bufferSize];
            long uploaded = 0;
            long total = _content.Length; // Assumes _content is seekable to get length

            int bytesRead;
            while ( ( bytesRead = await _content.ReadAsync( buffer, 0, buffer.Length ) ) > 0 )
            {
                stream.Write( buffer, 0, bytesRead );
                uploaded += bytesRead;
                _progressCallback?.Invoke( uploaded, total );
            }
        }

        protected override bool TryComputeLength( out long length )
        {
            length = _content.Length;
            return true;
        }

        protected override void Dispose( bool disposing )
        {
            if ( disposing )
            {
                _content.Dispose();
            }
            base.Dispose( disposing );
        }
    }

    public static class SDUClientService
    {
        private const string _RecordCategory = "SDUClientService";
        private const string _RecordSystemAccessCategory = "SystemAccess";

        public const string SDUIPAddress = "10.11.12.1";
        private static readonly Uri _sduHTTPBaseAddress = new Uri( $"http://{SDUIPAddress}" );

        private const string _EnableCANCGI = "/cgi-bin/canforward.cgi?enable";
        private const string _DisableCANCGI = "/cgi-bin/canforward.cgi?disable";
        private const string _SetTimeCGI = "/cgi-bin/settime.cgi";
        private const string _ListLogsCGI = "/cgi-bin/listlogs.cgi";
        private const string _GetLogCGI = "/cgi-bin/getlog.cgi";
        private const string _DeliverPackageCGI = "/cgi-bin/upgrade-post.cgi";
        private const string _SystemUpdateCGI = "/cgi-bin/systemupdate.cgi";

        private static readonly HttpClient _httpClient = new HttpClient
        {
            BaseAddress = _sduHTTPBaseAddress,
            Timeout = TimeSpan.FromMinutes( 30 )
        };

        private static CancellationTokenSource _cancelLogFileCapture;
        public static event EventHandler<ProgressUpdateArgs> SDUProgressUpdateHandler;

        private static int _lastProgressReported = -1;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public static bool SDULogFileCaptureIsEnabled { get; set; } = true;


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public static async Task<IEnumerable<SDULogFileSummary>> RetrieveSDULogFileSummaryList()
        {
            // There are two SDUs out in the wild.
            // Those using ls -e (for the time it was supported, pre 2020 Tool Sharpening)
            // And those using ls --full-time (post 2020 Tool Sharpening)
            // The Log File Summary is different for each
            const int LegacySDUFileListColumnCount = 11;
            const string LegacySDUDateTimeFormat = "yyyy MMM dd HH:mm:ss";
            const int SDUFileListColumnCount = 9;
            // Note that there is a timezone specifier in the new SDU output,
            // however all SDUs should be in GMT so ignore it.
            const string SDUDateTimeFormat = "yyyy-MM-dd HH:mm:ss";

            int taskId = Record.TaskStart( "Retrieving list of SDU logs", _RecordCategory );

            try
            {
                using ( HttpResponseMessage response = await _httpClient.GetAsync( _ListLogsCGI ) )
                {
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );

                    Record.Detail( $"List Logs response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory );

                    string logFileList = htmlContent.Between( "<pre>", "</pre>" )
                                                   ?.After( "The parsed cmd is" )
                                                   ?.Between( "\n", "Done. Result" );

                    if ( ( response.StatusCode == HttpStatusCode.OK ) &&
                         ( logFileList != null ) )
                    {
                        char[] lineSeparators = { '\n' };
                        string[] logFileRecords = logFileList.Split( lineSeparators, StringSplitOptions.RemoveEmptyEntries );

                        List<SDULogFileSummary> sduLogs = new List<SDULogFileSummary>();

                        foreach ( string logFileRecord in logFileRecords )
                        {
                            char[] recordSeparators = { ' ' };
                            string[] logFileRecordItems = logFileRecord.Split( recordSeparators, StringSplitOptions.RemoveEmptyEntries );

                            // No matter the format these are always in the same place
                            string fileName = logFileRecordItems[logFileRecordItems.Length - 1].Trim();
                            uint fileSize = Convert.ToUInt32( logFileRecordItems[4].Trim() );

                            if ( logFileRecordItems.Length == LegacySDUFileListColumnCount )
                            {
                                string year = logFileRecordItems[9];
                                string month = logFileRecordItems[6];
                                uint day = Convert.ToUInt32( logFileRecordItems[7] );
                                string time = logFileRecordItems[8];

                                string timeStampString = $"{year} {month} {day:D2} {time}";

                                try
                                {
                                    DateTime lastModifiedDateTime = DateTime.SpecifyKind( DateTime.ParseExact( timeStampString, LegacySDUDateTimeFormat, CultureInfo.InvariantCulture ),
                                                                                          DateTimeKind.Utc );
                                    sduLogs.Add( new SDULogFileSummary()
                                                 {
                                                     Name = fileName,
                                                     Size = fileSize,
                                                     LastModifiedTimeStamp = lastModifiedDateTime
                                                 } );
                                }
                                catch ( FormatException exception )
                                {
                                    Record.Error( $"Couldn't parse DateTime from {timeStampString}", "SDUCommand" );
                                    Record.Exception( exception );
                                }
                            }
                            else if ( logFileRecordItems.Length == SDUFileListColumnCount )
                            {
                                string timeStampString = $"{logFileRecordItems[5].Trim()} {logFileRecordItems[6].Trim()}";
                                try
                                {
                                    DateTime lastModifiedDateTime = DateTime.SpecifyKind( DateTime.ParseExact( timeStampString, SDUDateTimeFormat, CultureInfo.InvariantCulture ),
                                                                                          DateTimeKind.Utc );
                                    sduLogs.Add( new SDULogFileSummary()
                                                 {
                                                     Name = fileName,
                                                     Size = fileSize,
                                                     LastModifiedTimeStamp = lastModifiedDateTime
                                                 } );
                                }
                                catch ( FormatException exception )
                                {
                                    Record.Error( $"Couldn't parse DateTime from {timeStampString}", "SDUCommand" );
                                    Record.Exception( exception );
                                }
                            }
                            else
                            {
                                Record.Error( $"Unrecognised Log File Summary format (column count:{logFileRecordItems.Length})", "SDUCommand" );
                            }
                        }

                        Record.TaskEnd( taskId, TaskResult.Success );

                        return sduLogs;
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }
            Record.TaskEnd( taskId, TaskResult.Failure );

            return Enumerable.Empty<SDULogFileSummary>();
        }

        public static async Task<bool> SetTime()
        {
            DateTime now = DateTime.UtcNow;

            int taskId = Record.TaskStart( $"Setting time on {WifiConnectService.ConnectedAccessPointIdentifier} to {now:yyyy.MM.dd-HH:mm:ss}",
                                           "SDUCommand" );

            string cgiURL = $"{_SetTimeCGI}?{now:yyyy.MM.dd-HH:mm:ss}";

            try
            {
                using ( HttpResponseMessage response = await _httpClient.GetAsync( cgiURL ) )
                {
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                    Record.Detail( $"CAN Forwarding response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory );
                    if ( response.StatusCode == HttpStatusCode.OK )
                    {
                        Record.TaskEnd( taskId, TaskResult.Success );
                        return true;
                    }
                    else
                    {
                        Record.Detail( $"HTTP response code {response.StatusCode}", "SDUCommand" );
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }
            Record.TaskEnd( taskId, TaskResult.Failure );
            return false;
        }

        public static async Task<string> GetTime()
        {
            int taskId = Record.TaskStart( $"Getting time on {WifiConnectService.ConnectedAccessPointIdentifier}", "SDUCommand" );

            try
            {
                // GetTime uses the SetTime CGI URL without a parameter
                using ( HttpResponseMessage response = await _httpClient.GetAsync( _SetTimeCGI ) )
                {
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                    Record.Detail( $"CAN Forwarding response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory );
                    if ( response.StatusCode == HttpStatusCode.OK )
                    {
                        string currentTime = $"{DateTime.UtcNow:yyyy.MM.dd-hh:mm:ss}";

                        string result = htmlContent.Between( "<pre>", "</pre>" )
                                                  ?.Between( "date", "\n" )
                                                  ?.Trim()
                                                  ?? string.Empty;

                        Record.Detail( logContent, "SDUCommand" );
                        Record.Detail( $"Current time is {currentTime}", "SDUCommand" );
                        Record.Detail( $"Time on {WifiConnectService.ConnectedAccessPointIdentifier} is {result}", "SDUCommand" );

                        Record.TaskEnd( taskId, TaskResult.Success );
                        return result;
                    }
                    else
                    {
                        Record.Detail( $"HTTP response code {response.StatusCode}", "SDUCommand" );
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }

            Record.TaskEnd( taskId, TaskResult.Failure );
            return string.Empty;
        }

        public static async Task<bool> CaptureSDULogFile( string systemLogArchivePath, string sduLogFileName, string repoLogFileName )
        {
            string repoLogFilePath = Path.Combine( systemLogArchivePath, repoLogFileName );
            if ( SDULogFileCaptureIsEnabled )
            {
                int taskId = Record.TaskStart( $"Retrieving {ConvertLogFileName( sduLogFileName )}", "LogRetrieval" );
                try
                {
                    string cgiURL = $"{_GetLogCGI}?{Uri.EscapeDataString( sduLogFileName )}";
                    using ( _cancelLogFileCapture = new CancellationTokenSource() )
                    using ( HttpResponseMessage response = await _httpClient.GetAsync( cgiURL, HttpCompletionOption.ResponseHeadersRead, _cancelLogFileCapture.Token ) )
                    {
                        HttpContentHeaders headers = response.Content.Headers;
                        long contentLength = headers.ContentLength.Value;
                        UpdateProgress();

                        bool isBZipped = ( headers.ContentType.MediaType == "application/octet-stream" ) &&
                                         headers.ContentEncoding.Contains( "bzip2" );
                        Stream incommingStream = isBZipped ? new BZip2InputStream( await response.Content.ReadAsStreamAsync() )
                                                           : await response.Content.ReadAsStreamAsync();

                        using ( var outgoingStream = File.OpenWrite( repoLogFilePath ) )
                        {
                            Record.Detail( $"CaptureSDULogFile response={(int)response.StatusCode}-{response.StatusCode}", _RecordCategory );
                            if ( response.StatusCode == HttpStatusCode.OK )
                            {
                                var buffer = new byte[4096];
                                int bytesRead;
                                long totalRead = 0;
                                while ( ( bytesRead = await incommingStream.ReadAsync( buffer, 0, buffer.Length, _cancelLogFileCapture.Token ) ) > 0 )
                                {
                                    await outgoingStream.WriteAsync( buffer, 0, bytesRead, _cancelLogFileCapture.Token );
                                    _cancelLogFileCapture.Token.ThrowIfCancellationRequested();
                                    totalRead += bytesRead;
                                    UpdateProgress( totalRead, contentLength );
                                }

                                Record.TaskEnd( taskId, TaskResult.Success );
                                _cancelLogFileCapture = null;
                                return true;
                            }
                        }

                        _cancelLogFileCapture = null;
                    }
                }
                catch ( IOException ex )
                {
                    Record.Detail( $"Failed to open {repoLogFilePath}", _RecordCategory );
                    Record.Exception( ex, outputToDebug: true );
                }
                catch ( Exception ex )
                {
                    Record.Exception( ex, outputToDebug: true );
                }

                Record.TaskEnd( taskId, TaskResult.Failure );
            }
            return false;
        }

        public static void CancelSDULogFileCapture()
        {
            _cancelLogFileCapture?.Cancel();
        }


        public static async Task<bool> DeliverPackage( string softwarePath, string softwareVersion, string packageName )
        {
            int taskId = Record.TaskStart( $"Deliver package {packageName} ({softwareVersion})", _RecordCategory );
            string sourcePathAndFileName = Path.Combine( softwarePath, softwareVersion, packageName );

            try
            {
                using ( var fileStream = File.OpenRead( sourcePathAndFileName ) )
                using ( var content = new ProgressStreamContent( fileStream, UpdateProgress ) )
                // Set content type and filename for the multipart form data
                using ( var multipartContent = new MultipartFormDataContent
                                               {
                                                   { content, "file", packageName }
                                               } )
                {
                    content.Headers.ContentType = new MediaTypeHeaderValue( "application/octet-stream" );
                    using ( HttpResponseMessage response = await _httpClient.PostAsync( _DeliverPackageCGI, multipartContent ) )
                    {
                        string htmlContent = await response.Content.ReadAsStringAsync();
                        string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                        Record.Detail( $"Deliver Package response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory );
                        if ( response.StatusCode == HttpStatusCode.OK )
                        {
                            Record.TaskEnd( taskId, TaskResult.Success );
                            return true;
                        }
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }

            Record.TaskEnd( taskId, TaskResult.Failure );
            return false;
        }

        public static async Task<bool> StartSystemUpdate()
        {
            int taskId = Record.TaskStart( "Start System Update", _RecordCategory );

            try
            {
                using ( HttpResponseMessage response = await _httpClient.GetAsync( _SystemUpdateCGI ) )
                {
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                    Record.Detail( $"CAN Forwarding response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory );
                    if ( response.StatusCode == HttpStatusCode.OK )
                    {
                        Record.TaskEnd( taskId, TaskResult.Success );
                        return true;
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }

            Record.TaskEnd( taskId, TaskResult.Failure );
            return false;
        }

        ////////////////////////////////////////////////////////////////////////
        // Internal Routines
        ////////////////////////////////////////////////////////////////////////

        // Warning - should only be called via WifiConnectService
        internal static async Task<bool> EnableCANForwarding()
        {
            bool canForwardingEnabled = false;

            int taskId = Record.TaskStart( "Enabling CAN forwarding" );

            try
            {
                using ( HttpResponseMessage response = await _httpClient.GetAsync( _EnableCANCGI ) )
                {
                    // WARNING: Do not remove the call to Content! The code here looks like it is only required for logging
                    //          purposes, however it is _also_ required to ensure the SDU completes execution of the
                    //          canforward.cgi script. (see http://hamctl/trac/ticket/8741)
                    //          Without this call, the http connection can be closed prematurely which, on SDU's with heavy
                    //          CPU loads, means the .cgi script can be aborted before CAN forwarding is enabled on one,
                    //          or both CAN networks. Under this condition, the HTTP response code is still 200 (OK)!
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                    Record.Detail( $"Enable CAN Forwarding response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory, outputToDebug: true );
                    if ( response.StatusCode == HttpStatusCode.OK )
                    {
                        canForwardingEnabled = true;
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }
            Record.Info( $"Enable CAN Forwarding {(canForwardingEnabled ? "successful" : "failed")}", _RecordSystemAccessCategory, outputToDebug: true );
            Record.TaskEnd( taskId, ( canForwardingEnabled ? TaskResult.Success : TaskResult.Failure ) );
            return canForwardingEnabled;
        }

        // Warning - should only be called via WifiConnectService
        internal static async Task<bool> DisableCANForwarding()
        {
            bool canForwardingDisabled = false;

            int taskId = Record.TaskStart( "Disabling CAN forwarding" );

            try
            {
                using ( HttpResponseMessage response = await _httpClient.GetAsync( _DisableCANCGI ) )
                {
                    string htmlContent = await response.Content.ReadAsStringAsync();
                    string logContent = htmlContent.Replace( "\r", "\\r" ).Replace( "\n", "\\n" );
                    Record.Detail( $"Disable CAN Forwarding response={(int)response.StatusCode}-{response.StatusCode} '{logContent}'", _RecordSystemAccessCategory, outputToDebug: true );
                    if ( response.StatusCode == HttpStatusCode.OK )
                    {
                        canForwardingDisabled = true;
                    }
                }
            }
            catch ( Exception ex )
            {
                Record.Exception( ex, outputToDebug: true );
            }
            Record.Info( $"Disable CAN Forwarding {( canForwardingDisabled ? "successful" : "failed" )}", _RecordSystemAccessCategory, outputToDebug: true );
            Record.TaskEnd( taskId, ( canForwardingDisabled ? TaskResult.Success : TaskResult.Failure ) );
            return canForwardingDisabled;
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        // Call with no parameters to 'start' the progress updates (at 0%)
        private static void UpdateProgress( long processed = 0, long total = 0 )
        {
            if ( total == 0 )
            {
                Record.Info( $"Progress: 0% (Starting)", _RecordCategory, outputToDebug: true );

                Task.Run( () => SDUProgressUpdateHandler?.Invoke( null, new ProgressUpdateArgs( 0 ) ) );
                _lastProgressReported = 0;
            }
            else
            {
                int percentage = (int)( processed * 100 / total );
                // Only report 1% or greater changes - swallow the rest!
                if ( _lastProgressReported != percentage )
                {
                    Record.Info( $"Progress: {percentage:F2}% ({processed}/{total} bytes)", _RecordCategory, outputToDebug: true );

                    Task.Run( () => SDUProgressUpdateHandler?.Invoke( null, new ProgressUpdateArgs( percentage ) ) );
                    _lastProgressReported = percentage;
                }
            }
        }

        private static string ConvertLogFileName( string originalName )
        {
            char[] seperators = { '.' };

            string[] originalNameElements = originalName.Split( seperators );

            string convertedName = ( originalNameElements.Length > 0 ) ? originalNameElements[0]
                                                                       : "LogFile";

            string index =  ( originalNameElements.Length > 1 ) ? originalNameElements[1]
                                                                : "0";

            if ( originalName.Contains( "FullEventLog" ) )
            {
                convertedName = "FullTrace";
            }
            else if ( originalName.Contains( "EventLog" ) )
            {
                convertedName = "TriggeredTrace";
            }
            else if ( originalName.Contains( "alarms" ) )
            {
                convertedName = "Events";
            }

            return $"{convertedName}.{index}";
        }


    }
}
