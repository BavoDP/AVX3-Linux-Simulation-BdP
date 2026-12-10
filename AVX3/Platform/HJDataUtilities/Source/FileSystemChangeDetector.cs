using System;
using System.IO;
using System.Threading;

namespace HamJet.Data.Utilities
{
    /// <summary>
    /// Debounces multiple events from FileSytemWatcher, and invokes a single event once the delay expires.
    /// Avoids multiple events from FileSystemWatcher - for example, FileSystemWatcher will trigger a 'Created' event for every
    /// file copied to a directory during a copy operation, FileSystemChangeDetector is to be be used when only a single event
    /// is required once the copy operation is complete.
    /// </summary>
    public class FileSystemChangeDetector
    {
        public event EventHandler FileSystemChangeDetected;

        private const NotifyFilters _NotifyFilters = ( NotifyFilters.CreationTime |
                                                       NotifyFilters.DirectoryName |
                                                       NotifyFilters.FileName |
                                                       NotifyFilters.LastWrite |
                                                       NotifyFilters.Size );

        private readonly int _debounceDurationInMs;
        private readonly Timer _notifyWaitTimer;

        private string _watchedPath;
        private FileSystemWatcher _fileSystemWatcher;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public FileSystemChangeDetector( string pathToWatch,
                                         bool watchChanged,
                                         bool watchCreated,
                                         bool watchDeleted,
                                         bool watchRenamed,
                                         bool watchError,
                                         int debounceDurationInMs )
        {
            this.Initalise( pathToWatch, watchChanged, watchCreated, watchDeleted, watchRenamed, watchError );

            _debounceDurationInMs = debounceDurationInMs;
            _notifyWaitTimer = new Timer( this.TriggerFileSystemChanged, null, Timeout.Infinite, Timeout.Infinite );
        }


        ///////////////////////////////////////////////////////////////////////
        // Properties
        ///////////////////////////////////////////////////////////////////////

        public string WatchedPath => _watchedPath;


        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////

        public void Initalise( string pathToWatch,
                               bool watchChanged,
                               bool watchCreated,
                               bool watchDeleted,
                               bool watchRenamed,
                               bool watchError )
        {
            this.ClearWatcher();

            if ( Directory.Exists( pathToWatch ) )
            {
                _watchedPath = pathToWatch;
                _fileSystemWatcher = new FileSystemWatcher( pathToWatch );
                _fileSystemWatcher.NotifyFilter = _NotifyFilters;
                _fileSystemWatcher.IncludeSubdirectories = true;
                _fileSystemWatcher.EnableRaisingEvents = true;

                // Subscribe to expected events
                if ( watchChanged )
                {
                    _fileSystemWatcher.Changed += this.OnChanged;
                }

                if ( watchCreated )
                {
                    _fileSystemWatcher.Created += this.OnCreated;
                }

                if ( watchDeleted )
                {
                    _fileSystemWatcher.Deleted += this.OnDeleted;
                }

                if ( watchRenamed )
                {
                    _fileSystemWatcher.Renamed += this.OnRenamed;
                }

                if ( watchError )
                {
                    _fileSystemWatcher.Error += this.OnError;
                }

            }
            else
            {
                _fileSystemWatcher = null;
                _watchedPath = string.Empty;
            }
        }

        public void Stop()
        {
            _notifyWaitTimer.Change( Timeout.Infinite, Timeout.Infinite );

            this.ClearWatcher();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////

        private void ClearWatcher()
        {
            if ( _fileSystemWatcher != null )
            {
                // Unsub from any events in the old watcher
                _fileSystemWatcher.Changed -= this.OnChanged;
                _fileSystemWatcher.Created -= this.OnCreated;
                _fileSystemWatcher.Deleted -= this.OnDeleted;
                _fileSystemWatcher.Renamed -= this.OnRenamed;
                _fileSystemWatcher.Error -= this.OnError;

                // Get rid of it
                _fileSystemWatcher.Dispose();
                _fileSystemWatcher = null;
            }
        }

        private void TriggerFileSystemChanged( object _ )
        {
            // Trigger the event for subscriber to detect
            this.FileSystemChangeDetected?.Invoke( this, EventArgs.Empty );

            // Turn the timer off - the next event will trigger it to start
            _notifyWaitTimer.Change( Timeout.Infinite, Timeout.Infinite );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        private void OnError( object sender, ErrorEventArgs e )
        {
            // New event received - start the timer again
            _notifyWaitTimer.Change( _debounceDurationInMs, Timeout.Infinite );
        }

        private void OnRenamed( object sender, RenamedEventArgs e )
        {
            // New event received - start the timer again
            _notifyWaitTimer.Change( _debounceDurationInMs, Timeout.Infinite );
        }

        private void OnDeleted( object sender, FileSystemEventArgs e )
        {
            // New event received - start the timer again
            _notifyWaitTimer.Change( _debounceDurationInMs, Timeout.Infinite );
        }

        private void OnCreated( object sender, FileSystemEventArgs e )
        {
            // New event received - start the timer again
            _notifyWaitTimer.Change( _debounceDurationInMs, Timeout.Infinite );
        }

        private void OnChanged( object sender, FileSystemEventArgs e )
        {
            // Note that OnChanged is triggered by Changed, Created, Deleted.
            // We handle Created and Deleted separately so only care about Changed here.
            if ( e.ChangeType != WatcherChangeTypes.Changed )
            {
                return;
            }

            // New event received - start the timer again
            _notifyWaitTimer.Change( _debounceDurationInMs, Timeout.Infinite );
        }
    }
}
