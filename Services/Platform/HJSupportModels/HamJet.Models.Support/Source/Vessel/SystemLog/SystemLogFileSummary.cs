using System;
using System.IO;
using System.Globalization;
using System.Linq;

using HamJet.Data.Utilities;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class SystemLogFileSummary : FileSummary, IUpdatable
    {
        private long _recordedSize;
        private long _capturedSize;
        private DateTime _lastModifiedTimestamp;
        private double _captureProgress;
        private bool _isMissing;
        private bool _isQueued;
        private bool _isBeingSplit;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler CaptureCancelledHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public SystemLogFileSummary( string repositoryPath,
                                     string sduIdentifier,
                                     string sduLogFileName,
                                     long sizeInSystem,
                                     string repoLogFileName,
                                     long capturedSize,
                                     DateTime lastModifiedTimestamp )
            : base( repositoryPath,
                    string.IsNullOrEmpty( sduLogFileName ) ? ConvertToSDULogFileName( repoLogFileName ) : sduLogFileName )
        {
            this.SDUIdentifier = sduIdentifier;

            _recordedSize = sizeInSystem;
            _capturedSize = capturedSize;
            _lastModifiedTimestamp = lastModifiedTimestamp;

            if ( string.IsNullOrEmpty( repoLogFileName ) )
            {
                this.RepoFileName = this.ConvertToRepoFileName( sduLogFileName );
            }
            else
            {
                // If it is a surrogate (prefix is CANMeta and extension is .txt), load it as a
                // real log (replace CANMeta with CANTrace and .txt with .bin)

                this.RepoFileName = repoLogFileName.Replace( "CANMeta", "CANTrace" )
                                                   .Replace( ".txt", ".bin" );
            }

            // Note: In this context FileName is SDULogFileName
            string sduLogFileNameWithoutExtension = Path.GetFileNameWithoutExtension( this.FileName );

            this.LogType = SystemLogFileSummary.ExtractLogType( sduLogFileNameWithoutExtension );

            this.Index = SystemLogFileSummary.ExtractLogFileIndex( this.FileName );

            this.CreatedTimestamp = SystemLogFileSummary.ExtractCreatedTimestamp( sduLogFileNameWithoutExtension );

            this.SavedInRepoTimestamp = SystemLogFileSummary.ExtractSaveDateAndTimeFromRepoFileName( this.RepoFileName );

            this.IsCompressed = sduLogFileName.Contains( "bz2" ) || sduLogFileName.Contains( "gz" ) ||
                                this.RepoFileName.Contains( "bz2" ) || this.RepoFileName.Contains( "gz" );

            this.IsTemporary = sduLogFileName.EndsWith( ".bz2" ) || sduLogFileName.EndsWith( ".gz" );

            _captureProgress = 0.0;
            _isMissing = false;
            _isBeingSplit = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SDUIdentifier { get; }

        public string RepoFileName { get; private set; }

        public SystemLogFileType LogType { get; }

        public bool IsCANTrace => ( this.LogType == SystemLogFileType.TriggeredTrace ) ||
                                  ( this.LogType == SystemLogFileType.FullTrace );

        public int Index { get; }

        public long CapturedSize
        {
            get => _capturedSize;

            set
            {
                _capturedSize = value;

                base.SignalPropertyChanged( "CapturedSize" );
                base.SignalPropertyChanged( "Status" );
            }
        }

        public long RecordedSize
        {
            get => _recordedSize;

            set
            {
                _recordedSize = value;

                base.SignalPropertyChanged( "RecordedSize" );
                base.SignalPropertyChanged( "Status" );
            }
        }

        public DateTime CreatedTimestamp { get; }

        public string FormattedCreatedTimestamp => this.CreatedTimestamp.ToString( DataHelpers.DateTimeFormat5 );

        public DateTime LastModifiedTimestamp
        {
            get => _lastModifiedTimestamp;

            set
            {
                _lastModifiedTimestamp = value;

                base.SignalPropertyChanged( "LastModifiedTimestamp" );
                base.SignalPropertyChanged( "FormattedLastModifiedTimestamp" );
            }
        }

        public string FormattedLastModifiedTimestamp => _lastModifiedTimestamp.ToString( DataHelpers.DateTimeFormat5 );

        public DateTime SavedInRepoTimestamp { get; }

        public bool IsCompressed { get; private set; }

        public bool IsTemporary { get; }

        public bool IsAvailableForCapture => ( _recordedSize > 0 );

        public bool IsNotCaptured => ( _capturedSize == 0 );

        public double CaptureProgress => _captureProgress;

        public bool IsMissing
        {
            get => _isMissing;
            set
            {
                if ( _isMissing != value )
                {
                    _isMissing = value;

                    base.SignalPropertyChanged( "Status" );
                }
            }
        }

        public bool IsQueued
        {
            get => _isQueued;
            set
            {
                if ( _isQueued != value )
                {
                    _isQueued = value;

                    base.SignalPropertyChanged( "IsQueued" );
                    base.SignalPropertyChanged( "Status" );
                }
            }
        }

        public bool IsBeingSplit
        {
            get => _isBeingSplit;
            set
            {
                if ( _isBeingSplit != value )
                {
                    _isBeingSplit = value;

                    base.SignalPropertyChanged( "Status" );
                }
            }
        }

        public CaptureStatus Status
        {
            get
            {
                CaptureStatus status;

                if ( this.IsMissing ||
                     ( ( _recordedSize == 0 ) &&
                       ( _capturedSize == 0 ) ) )
                {
                    status = CaptureStatus.Unavailable;
                }
                else if ( this.IsQueued )
                {
                    status = CaptureStatus.CapturePending;
                }
                else
                {
                    if ( ( _captureProgress > 0.0 ) &&
                         ( _captureProgress < 100.0 ) )
                    {
                        status = CaptureStatus.BeingCaptured;
                    }
                    else
                    {
                        if ( _capturedSize == 0 )
                        {
                            status = CaptureStatus.NeedsCapture;
                        }
                        else
                        {
                            if ( ( _capturedSize != _recordedSize ) &&
                                 ( _recordedSize != 0 ) )
                            {
                                status = CaptureStatus.PartiallyCaptured;
                            }
                            else
                            {
                                if ( this.IsBeingSplit )
                                {
                                    status = CaptureStatus.BeingSplit;
                                }
                                else
                                {
                                    status = CaptureStatus.IsCaptured;
                                }
                            }
                        }
                    }
                }

                return status;
            }
        }

        public string Key
        {
            get
            {
                string key = $"{this.LogType}_{this.Index}";

                // "Other" log files can be either SDUDisplay log files or unmatched log files. unmatched and SDUDisplay files
                // may have the same extension index so need to distinguish them when creating the key to make sure it is unique.
                if ( this.LogType == SystemLogFileType.Other )
                {
                    if ( this.FileName.Contains( "SDUDisplay" ) )
                    {
                        key = $"SDUDisplay_{this.Index}";
                    }
                }

                return key;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateFrom( SystemLogFileSummary logFileSummary )
        {
            this.FileName = logFileSummary.FileName;

            if ( !this.IsCompressed && logFileSummary.IsCompressed )
            {
                // An uncompressed file has been compressed so we now need to update
                // the RepoFileName to include the zip format.
                this.RepoFileName = logFileSummary.RepoFileName;
            }

            this.IsCompressed = logFileSummary.IsCompressed;
            this.RecordedSize = logFileSummary.RecordedSize;
            this.LastModifiedTimestamp = logFileSummary.LastModifiedTimestamp;
            this.IsMissing = false;
        }

        public void CancelCapture()
        {
            _captureProgress = 0.0;

            base.SignalPropertyChanged( "CaptureProgress" );
            base.SignalPropertyChanged( "Status" );

            this.CaptureCancelledHandler?.Invoke( this, EventArgs.Empty );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static SystemLogFileType ExtractLogType( string logFileName )
        {
            SystemLogFileType logFileType = SystemLogFileType.Other;

            if ( logFileName.Contains( "Events" ) )
            {
                logFileType = SystemLogFileType.Events;
            }
            else if ( logFileName.Contains( "FullCANTrace" ) ||
                      logFileName.Contains( "FullCANMeta" ) )
            {
                logFileType = SystemLogFileType.FullTrace;
            }
            else if ( logFileName.Contains( "CANTrace" ) ||
                      logFileName.Contains( "CANMeta" ) )
            {
                logFileType = SystemLogFileType.TriggeredTrace;
            }
            else
            {
                logFileType = SystemLogFileType.Other;
            }

            return logFileType;
        }

        private static int ExtractLogFileIndex( string sduLogFileName )
        {
            int logFileIndex = -1;

            string extension = Path.GetExtension( sduLogFileName );

            char[] padding = { '.' };

            bool indexIsOk = int.TryParse( extension.TrimStart( padding ), out int index );

            if ( indexIsOk )
            {
                logFileIndex = index;
            }

            return logFileIndex;
        }

        private static DateTime ExtractCreatedTimestamp( string sduLogFileNameWithoutExtension )
        {
            DateTime createdTimeStamp = DateTime.MinValue;

            string[] fileNameElements = Path.GetFileNameWithoutExtension( sduLogFileNameWithoutExtension ).Split( '-' );

            if ( fileNameElements.Length > 1 )
            {
                bool timeStampOk = DateTime.TryParseExact( fileNameElements[1], DataHelpers.DateTimeFormat6,
                                                           CultureInfo.InvariantCulture, DateTimeStyles.None,
                                                           out DateTime timeStamp );

                if ( timeStampOk )
                {
                    createdTimeStamp = timeStamp;
                }
            }

            return createdTimeStamp;
        }

        private static DateTime ExtractSaveDateAndTimeFromRepoFileName( string repoLogFileName )
        {
            var saveDateAndTime = DateTime.MinValue;

            string[] repoLogFileNameElements = Path.GetFileNameWithoutExtension( repoLogFileName ).Split( '-' );

            if ( repoLogFileNameElements.Length > 2 )
            {
                int dateAndTimeIndex = 3;

                if ( ( repoLogFileNameElements[2] == "gz" ) ||
                     ( repoLogFileNameElements[2] == "bz2" ) )
                {
                    dateAndTimeIndex = 4;
                }

                if ( repoLogFileNameElements.Length > dateAndTimeIndex )
                {
                    bool dateAndTimeOk = DateTime.TryParseExact( repoLogFileNameElements[dateAndTimeIndex],
                                                                 DataHelpers.DateTimeFormat6,
                                                                 CultureInfo.InvariantCulture,
                                                                 DateTimeStyles.None,
                                                                 out DateTime dateAndTime );

                    if ( dateAndTimeOk )
                    {
                        saveDateAndTime = dateAndTime;
                    }
                }
            }

            return saveDateAndTime;
        }

        /// <summary>
        /// Converts an SDU Log FileName to a Repo Log FileName
        ///
        ///    log_type-creation_date_and_time[-compression_type].index
        /// to log_type-creation_date_and_time[-compression_type]-index-capture_date_and_time.bin
        ///
        /// </summary>
        /// <param name="sduFileName">The name of the log file in the SDU filesystem</param>
        /// <returns>The name of the log file in the repository filesystem</returns>
        private string ConvertToRepoFileName( string sduLogFileName )
        {
            return $"{sduLogFileName.Replace( '.', '-' )}-{DataHelpers.RoundToSeconds( DateTime.UtcNow ).ToString( DataHelpers.DateTimeFormat6 )}.bin";
        }

        /// <summary>
        /// Converts a Repo Log FileName to an SDU Log FileName
        ///
        ///    log_type-creation_date_and_time[-compression_type]-index-capture_date_and_time.bin
        /// to log_type-creation_date_and_time[-compression_type].index
        ///
        /// </summary>
        /// <param name="repoLogFileName">The name of the log file in the repository filesystem</param>
        /// <returns>The name of the log file in the SDU filesystem</returns>
        private static string ConvertToSDULogFileName( string repoLogFileName )
        {
            string sduLogFileName = repoLogFileName;

            string repoLogFileNameWithoutExtension = Path.GetFileNameWithoutExtension( repoLogFileName );

            string[] repoLogFileNameElements = repoLogFileNameWithoutExtension.Split( '-' );

            bool isCompressed = false;
            int indexIndex = 2;

            if ( repoLogFileNameElements.Length > 2 )
            {
                if ( ( repoLogFileNameElements[2] == "gz" ) ||
                     ( repoLogFileNameElements[2] == "bz2" ) )
                {
                    isCompressed = true;
                    indexIndex = 3;
                }

                if ( repoLogFileNameElements.Length > indexIndex )
                {
                    bool indexOk = int.TryParse( repoLogFileNameElements[indexIndex], out int index );

                    if ( isCompressed )
                    {
                        sduLogFileName = $"{repoLogFileNameElements[0]}-{repoLogFileNameElements[1]}-{repoLogFileNameElements[2]}.{index}";
                    }
                    else
                    {
                        sduLogFileName = $"{repoLogFileNameElements[0]}-{repoLogFileNameElements[1]}.{index}";
                    }
                }
            }

            return sduLogFileName;
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public void OnSDUProgressUpdate( object sender, ProgressUpdateArgs eventArgs )
        {
            _captureProgress = eventArgs.PercentageComplete;

            base.SignalPropertyChanged( "CaptureProgress" );

            if ( ( _captureProgress >= 100.0 ) || ( _captureProgress < 0.0 ) )
            {
                Record.Info( "ProgressUpdate: CAPTURE DONE", "LogCapture" );
            }

            base.SignalPropertyChanged( "Status" );
        }
    }
}
