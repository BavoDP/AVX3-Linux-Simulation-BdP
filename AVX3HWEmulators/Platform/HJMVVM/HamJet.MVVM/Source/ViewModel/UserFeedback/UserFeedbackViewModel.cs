using System;
using System.Threading;
using System.Collections.Concurrent;
using System.Linq;
using System.Diagnostics;
using System.Windows;

using HamJet.Diagnostics.App;
using HamJet.Data.Utilities;

namespace HamJet.MVVM.ViewModel
{
    public class UserFeedbackViewModel : BaseViewModel
    {
        private const string _LogCategory = "UserFeedback";

        private readonly BlockingCollection<int> _activePrimaryTasks;
        private readonly BlockingCollection<int> _activeSubTasks;

        private readonly AutoResetEvent _testCasesComplete;

        private readonly Timer _autoCloseTimer;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler TaskStartedEventHandler;
        public event EventHandler TaskEndedEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UserFeedbackViewModel()
            : base()
        {
            Notify.NotificationHandler += OnApplicationNotification;

            this.IsOpen = false;
            this.SummaryIsOpen = false;
            this.HistoryIsOpen = false;

            _activePrimaryTasks = new BlockingCollection<int>();
            _activeSubTasks = new BlockingCollection<int>();

            Record.Detail( "Creating new FeedbackSet", _LogCategory );

            this.CurrentFeedbackSet = new FeedbackSetViewModel();

            this.FeedbackHistory = new FeedbackHistoryViewModel( 30 );

            this.FeedbackHistory.Add( this.CurrentFeedbackSet );

            this.GoBackCommand = new CommandViewModel( "", new RelayCommand( param => this.GoBack() ) );
            this.GoBackCommand.IsEnabled = false;

            this.GoForwardCommand = new CommandViewModel( "", new RelayCommand( param => this.GoForward() ) );
            this.GoForwardCommand.IsEnabled = this.FeedbackHistory.ForwardIsAvailable;

            this.CloseSummaryCommand = new CommandViewModel( "", new RelayCommand( param => this.HandleCloseSummaryCommand() ) );
            this.CloseSummaryCommand.IsEnabled = true;

            this.ToggleIsOpenCommand = new CommandViewModel( "", new RelayCommand( param => this.ToggleIsOpen() ) );
            this.ToggleIsOpenCommand.IsEnabled = true;

            this.ToggleIsPinnedCommand = new ToggleCommandViewModel( "Pin", new RelayCommand( param => this.ToggleIsPinned() ), FolderHelpers.IconPath( "Pin" ) );
            this.ToggleIsPinnedCommand.IsVisible = false;
            // Disable pinning by default - can be turned on as required by apps that use auto-close
            this.DiasblePinning();

            _testCasesComplete = new AutoResetEvent( false );

            _autoCloseTimer = new Timer( ( object state ) =>
                {
                    Application.Current?.Dispatcher.Invoke( () =>
                    {
                        if ( !this.IsPinned )
                        {
                            Debug.WriteLine( "Auto closing the alert" );
                            this.Close();
                        }
                    } );
                },
                null,
                Timeout.Infinite,
                Timeout.Infinite );
        }

        ////////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ////////////////////////////////////////////////////////////////////////

        public CommandViewModel CloseSummaryCommand { get; private set; }

        private void HandleCloseSummaryCommand()
        {
            this.Close();
        }

        public CommandViewModel GoBackCommand { get; private set; }

        private void GoBack()
        {
            this.FeedbackHistory.GoBack();
            this.GoBackCommand.IsEnabled = this.FeedbackHistory.BackIsAvailable;
            this.GoForwardCommand.IsEnabled = this.FeedbackHistory.ForwardIsAvailable;
        }

        public CommandViewModel GoForwardCommand { get; private set; }

        private void GoForward()
        {
            this.FeedbackHistory.GoForward();
            this.GoBackCommand.IsEnabled = this.FeedbackHistory.BackIsAvailable;
            this.GoForwardCommand.IsEnabled = this.FeedbackHistory.ForwardIsAvailable;
        }

        public CommandViewModel ToggleIsOpenCommand { get; private set; }

        private void ToggleIsOpen()
        {
            if ( this.IsOpen )
            {
                this.Close();
            }
            else
            {
                this.Open();
            }
        }

        public ToggleCommandViewModel ToggleIsPinnedCommand { get; private set; }

        private void ToggleIsPinned()
        {
            this.IsPinned ^= true;
            this.ToggleIsPinnedCommand.IsSelected = this.IsPinned;
            this.ToggleIsPinnedCommand.ToolTipText = this.IsPinned ? "Pinned" : "Unpinned";
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public bool IsPinned
        {
            get => field;
            set => base.SetProperty( ref field, value );
        }

        public bool IsOpen
        {
            get => field;
            set => base.SetProperty( ref field, value );
        }

        public bool SummaryIsOpen
        {
            get => field;
            set => base.SetProperty( ref field, value );
        }

        public bool HistoryIsOpen
        {
            get => field;
            set => base.SetProperty( ref field, value );
        }

        public FeedbackSetViewModel CurrentFeedbackSet { get; private set; }

        public FeedbackHistoryViewModel FeedbackHistory { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void EnablePinning()
        {
            this.ToggleIsPinnedCommand.IsEnabled = true;
        }

        public void DiasblePinning()
        {
            this.ToggleIsPinnedCommand.IsEnabled = false;
        }

        public void Open()
        {
            if ( !this.IsOpen )
            {
                if ( this.ToggleIsPinnedCommand.IsEnabled )
                {
                    this.ToggleIsPinnedCommand.IsVisible = true;
                }
                this.IsOpen = true;
                this.SummaryIsOpen = true;
            }
        }

        public void Close()
        {
            if ( this.IsOpen )
            {
                this.ToggleIsPinnedCommand.IsVisible = false;
                this.CloseHistory();
                this.SummaryIsOpen = false;
                this.IsOpen = false;
            }
        }

        public void OpenHistory()
        {
            if ( !this.HistoryIsOpen )
            {
                this.FeedbackHistory.Open();
                this.HistoryIsOpen = this.FeedbackHistory.IsOpen;
                this.SummaryIsOpen = !this.FeedbackHistory.IsOpen;
                AlwaysOnTopSupressionService.RequestSupression();

                this.GoBackCommand.IsEnabled = this.FeedbackHistory.BackIsAvailable;
                this.GoForwardCommand.IsEnabled = this.FeedbackHistory.ForwardIsAvailable;
            }
        }

        public void CloseHistory()
        {
            if ( this.HistoryIsOpen )
            {
                this.FeedbackHistory.Close();
                this.HistoryIsOpen = this.FeedbackHistory.IsOpen;
                this.SummaryIsOpen = !this.FeedbackHistory.IsOpen;
                AlwaysOnTopSupressionService.CancelSupressionRequest();
            }
        }

        public void WaitForTestCompletion()
        {
            _testCasesComplete.WaitOne();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        private void SignalTaskStarted()
        {
            this.TaskStartedEventHandler?.Invoke( this, EventArgs.Empty );
        }

        private void SignalTaskEnded()
        {
            this.TaskEndedEventHandler?.Invoke( this, EventArgs.Empty );
        }

        private void HandleTaskStart( ApplicationNotification notification )
        {
            // Make sure the Alert doesn't auto-close if we started a new task while waiting to auto-close
            _autoCloseTimer.Change( Timeout.Infinite, Timeout.Infinite );

            if ( notification.IsPrimary )
            {
                if ( !_activePrimaryTasks.Contains( notification.TaskIdentifier ) )
                {
                    _activePrimaryTasks.Add( notification.TaskIdentifier );
                }
            }
            else
            {
                if ( !_activeSubTasks.Contains( notification.TaskIdentifier ) )
                {
                    _activeSubTasks.Add( notification.TaskIdentifier );
                }
            }

            Record.Detail( $"HANDLE_TASK_START activePrimaryTasks={_activePrimaryTasks.Count}", _LogCategory );

            if ( _activePrimaryTasks.Count == 1 )
            {
                this.SignalTaskStarted();
            }
        }

        private void HandleTaskEnd( ApplicationNotification notification )
        {
            if ( notification.IsPrimary )
            {
                // Set the alert to auto close if required
                if ( notification.AutoCloseTimeOut > -1 )
                {
                    _autoCloseTimer.Change( notification.AutoCloseTimeOut, Timeout.Infinite );
                }

                if ( _activePrimaryTasks.Contains( notification.TaskIdentifier ) )
                {
                    int identifier;

                    foreach ( int taskIdentifier in _activePrimaryTasks )
                    {
                        _activePrimaryTasks.TryTake( out identifier );

                        if ( identifier != notification.TaskIdentifier )
                        {
                            _activePrimaryTasks.Add( identifier );
                        }
                    }
                }
            }
            else
            {
                if ( _activeSubTasks.Contains( notification.TaskIdentifier ) )
                {
                    int identifier;

                    foreach ( int taskIdentifier in _activePrimaryTasks )
                    {
                        _activeSubTasks.TryTake( out identifier );

                        if ( identifier != notification.TaskIdentifier )
                        {
                            _activeSubTasks.Add( identifier );
                        }
                    }
                }
            }

            Record.Detail( $"HANDLE_TASK_END activePrimaryTasks={_activePrimaryTasks.Count}", _LogCategory );

            if ( _activePrimaryTasks.Count == 0 )
            {
                this.SignalTaskEnded();
            }
        }



        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnApplicationNotification( object sender, ApplicationNotificationArgs arguments )
        {
            Record.Detail( $"OnApplicationNotification: {arguments.Notification.Purpose} {arguments.Notification.ApplicationEvent} {arguments.Notification.Column}",
                           _LogCategory );

            if ( arguments.Notification.ApplicationEvent == ApplicationEvent.None )
            {
                _testCasesComplete.Set();
            }
            else
            {
                var taskEnding = ( arguments.Notification.ApplicationEvent == ApplicationEvent.TaskSuccess ) ||
                                 ( arguments.Notification.ApplicationEvent == ApplicationEvent.TaskEnd ) ||
                                 ( arguments.Notification.ApplicationEvent == ApplicationEvent.TaskFailure ) ||
                                 ( arguments.Notification.ApplicationEvent == ApplicationEvent.TaskAbort );

                if ( arguments.Notification.ApplicationEvent == ApplicationEvent.TaskStart )
                {
                    this.HandleTaskStart( arguments.Notification );
                }
                else if ( taskEnding )
                {
                    this.HandleTaskEnd( arguments.Notification );
                }
                else
                {
                    if ( arguments.Notification.IsPrimary )
                    {
                        // Set the alert to auto close if required
                        if ( arguments.Notification.AutoCloseTimeOut > -1 )
                        {
                            _autoCloseTimer.Change( arguments.Notification.AutoCloseTimeOut, Timeout.Infinite );
                        }
                    }
                }

                // If we're starting a new task or event, but the current one is complete,
                // create a new set
                // This should stop the Alert screen going to a new blank screen when tasks end
                if ( !taskEnding && this.CurrentFeedbackSet?.IsComplete == true )
                {
                    // Create new CurrentTaskFeedbackSet
                    Record.Detail( "Creating new FeedbackSet", _LogCategory );

                    this.CurrentFeedbackSet = new FeedbackSetViewModel();

                    this.FeedbackHistory.Add( this.CurrentFeedbackSet );
                }

                if ( ( arguments.Notification.Purpose == NotificationPurpose.UserAlert ) &&
                     ( !this.IsOpen ) )
                {
                    this.Open();
                }

                this.CurrentFeedbackSet.ProcessNotification( arguments.Notification );

                base.SignalPropertyChanged( nameof( this.CurrentFeedbackSet ) );
            }
        }
    }
}