using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;

using HamJet.IPC.ProgramControl;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using HamJet.MVVM.HelperClasses;

namespace HamJet.MVVM.ViewModel
{
    public abstract class SupportAppViewModel : BaseViewModel
    {
        public const string InteractProcessName = "AVX3Interact";
        public const string DesignProcessName = "AVXDesign";

        public const string InteractAppName = "HJST-Interact";
        public const string DesignAppName = "HJST-Design";

        public const int DefaultSplashScreenDelayInMilliseconds = 500;

        protected string _packageName;
        protected string _packageVersionText;
        protected string _appName;
        protected string _appVersionText;

        protected string _appLogCachePath;

        protected bool _appNotificationsInitialised;

        protected bool _initialising;
        protected bool _initialiseAppAborted;
        protected bool _initialiseAppFailed;
        protected bool _loadAppContentFailed;
        protected bool _appClosed;

        private bool _splashScreenIsVisible;
        private bool _autoCloseSplashScreen;

        protected int _splashScreenDelayInMilliseconds;
        protected int _appTickPeriodInMilliseconds;

        protected Timer _appTickTimer;


        // Stolen from : https://stackoverflow.com/questions/9099479/restore-a-minimized-window-of-another-application
        private enum ShowWindowFlags
        {
            Hide = 0,
            ShowNormal = 1,
            ShowMinimized = 2,
            ShowMaximized = 3,
            Maximize = 3,
            ShowNormalNoActivate = 4,
            Show = 5,
            Minimize = 6,
            ShowMinNoActivate = 7,
            ShowNoActivate = 8,
            Restore = 9,
            ShowDefault = 10,
            ForceMinimized = 11
        };

        [DllImport( "user32.dll" )]
        protected static extern bool SetForegroundWindow( IntPtr hWnd );

        [DllImport( "user32.dll" )]
        [return: MarshalAs( UnmanagedType.Bool )]
        private static extern bool ShowWindow( IntPtr hWnd, ShowWindowFlags flags );

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public EventHandler<EventArgs> AppInitialisationComplete;

        public EventHandler<EventArgs> ShutDownTriggered;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SupportAppViewModel( string packageName,
                                    string packageVersionText,
                                    string appName,
                                    string appVersionText,
                                    int splashScreenDelayInMilliseconds = DefaultSplashScreenDelayInMilliseconds,
                                    bool autoCloseSplashScreen = true,
                                    int appTickPeriod = Timeout.Infinite )
            : base( AppTitle( packageName, packageVersionText, appName, appVersionText ) )
        {
            _packageName = packageName;
            _packageVersionText = packageVersionText;
            _appName = appName;
            _appVersionText = appVersionText;
            _splashScreenDelayInMilliseconds = splashScreenDelayInMilliseconds;
            _autoCloseSplashScreen = autoCloseSplashScreen;
            _appTickPeriodInMilliseconds = appTickPeriod;


            // Needed for initial startup dialog with user
            this.UserConfirmationDialogue = new UserConfirmationDialogueViewModel();
            this.UserQuestionDialogue = new UserQuestionDialogueViewModel();
            this.SignalPropertyChanged( nameof( this.BusyScreen ) );

            // Initially show the app Splash screen
            this.SplashScreenIsVisible = true;

            // Make sure Windows 11 doesn't throttle Field Support apps
            _ = WindowsProcessHelpers.DisablePowerThrottling();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string HJSplashScreenLogoPath => Path.Combine( FolderHelpers.ApplicationFolder, @"Images\HJLogoHorizontal.png" );

        public int UtilitiesWidth => 120;

        // Active Popup Screen
        public PopupViewModel ActivePopupScreen => PopupService.ActivePopup;

        public bool ActivePopupScreenIsOpen => PopupService.ActivePopup != null ? PopupService.ActivePopup.IsOpen : false;

        public UserFeedbackViewModel UserFeedback { get; private set; }

        public UserConfirmationDialogueViewModel UserConfirmationDialogue { get; private set; }

        public UserQuestionDialogueViewModel UserQuestionDialogue { get; private set; }

        public UserInputDialogueViewModel UserInputDialogue { get; private set; }

        public BusyScreenVM BusyScreen => BusyScreenVM.Instance;

        public bool SplashScreenIsVisible
        {
            get => _splashScreenIsVisible;
            set
            {
                _splashScreenIsVisible = value;
                base.SignalPropertyChanged();
            }
        }

        public string Username { get; set; }

        public bool AlreadyRunning
        {
            get
            {
                var currentProcess = Process.GetCurrentProcess();

                var runningProcess = ( from process in Process.GetProcesses()
                                       where ( process.ProcessName.Equals( currentProcess?.ProcessName, StringComparison.Ordinal ) &&
                                               process.Id != currentProcess.Id )
                                       select process ).FirstOrDefault();

                bool isRunning = ( runningProcess != null );

                if ( isRunning )
                {
                    _ = ShowWindow( runningProcess.MainWindowHandle, ShowWindowFlags.Restore );
                    _ = SetForegroundWindow( runningProcess.MainWindowHandle );
                }

                return isRunning;
            }
        }

        public bool Initialising => _initialising;

        public bool InitialiseAppFailed => _initialiseAppFailed;

        public bool Closed => _appClosed;

        public string InitialiseAppMessage { get; protected set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void InitialiseAppNotifications()
        {
            this.Username = DataHelpers.GetSanitisedUserName();
            base.SignalPropertyChanged( nameof( this.Username ) );

            string userId = DataHelpers.NormaliseUniquely( this.Username );
            string appLogFolder = $"{DataHelpers.GetSanitisedMachineName()}_{userId}";

            this.InitialiseNotificationService( this.Username, appLogFolder );

            _appNotificationsInitialised = true;
        }

        public void InitialiseApp()
        {
            _initialising = true;
            _initialiseAppAborted = false;
            _initialiseAppFailed = false;
            _appClosed = false;

            var initialiseAppTask = new Task( (Action)this.DoInitialiseApp );

            initialiseAppTask.GetAwaiter().OnCompleted( (Action)this.OnInitialiseAppCompleted );
            initialiseAppTask.Start();
        }

        public void AbortInitialisation()
        {
            _initialiseAppAborted = true;
            _initialising = false;
        }

        public virtual void Close()
        {
            Record.Info( "Application shut down successfully", "Shutdown" );
            Record.Info( "----------------------------------", "Shutdown" );

            Notify.Stop();

            // Need to publish app logs after the Notify service has stopped and the log file is closed.
            this.PublishAppLogs();

            _appClosed = true;

            this.ShutDownTriggered?.Invoke( this, EventArgs.Empty );
        }

        public void HaltForRunningProcesses( string[] processNames )
        {
            var runningProcesses = this.IsRunning( processNames ).ToArray();

            if ( runningProcesses.Any() )
            {
                var message = this.GenerateCloseMessage( runningProcesses );

                this.UserQuestionDialogue.SetResponseDisplayNames( "OK", "Exit" );
                UserResponse<UserAnswer> response = QuestionDialogue.Ask( message, -1 );
                this.UserQuestionDialogue.ResetResponseDisplayNames();

                if ( response.Value == UserAnswer.Yes )
                {
                    // Wait for 0.5 sec to allow the dialogue to close and
                    // re-open smoothly.
                    Thread.Sleep( 500 );

                    this.HaltForRunningProcesses( processNames );
                }
                else
                {
                    this.ShutDownTriggered?.Invoke( this, EventArgs.Empty );
                }
            }
        }

        public IEnumerable<string> IsRunning( string[] processNames )
        {

            return Process.GetProcesses()
                          .Where( proc => processNames.Contains( proc.ProcessName ) )
                          .Select( runningProc => runningProc.ProcessName );
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private Routines
        ///////////////////////////////////////////////////////////////////////

        private string GenerateCloseMessage( string[] runningProcesses )
        {
            var message = "Please close ";

            for ( int i = 0; i < runningProcesses.Length; i++ )
            {
                if ( ( runningProcesses.Length > 1 ) && ( i == runningProcesses.Length - 1 ) )
                {
                    message += " and ";
                }

                message += runningProcesses[i].Replace( "AVX3", "AVX" );
            }

            message += " before continuing";

            return message;
        }

        protected virtual void DoInitialiseApp()
        {
            try
            {
                if ( this.InitialiseAppServices() )
                {
                    this.BuildAppViewModels();

                    if ( _initialising )
                    {
                        _loadAppContentFailed = !this.LoadAppContent();
                    }

                    _appTickTimer = new Timer( this.OnApplicationTick, null, _appTickPeriodInMilliseconds, _appTickPeriodInMilliseconds );
                }
                else
                {
                    _initialiseAppFailed = true;
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );

                _initialiseAppFailed = true;
            }
        }

        protected virtual bool InitialiseAppServices()
        {
            if ( !_appNotificationsInitialised )
            {
                this.InitialiseAppNotifications();
            }

            // Set global tooltip delay to be 60 seconds
            ToolTipService.ShowDurationProperty.OverrideMetadata( typeof( DependencyObject ), new FrameworkPropertyMetadata( 60000 ) );

            // Set change handler for Popup service
            PopupService.ActivePopupChangedHandler += this.OnActivePopupChanged;

            return this.InitialiseCustomAppServices();
        }

        protected void InitialiseNotificationService( string appUsername, string appLogFolder )
        {
            _appLogCachePath = Path.Combine( Environment.GetFolderPath( Environment.SpecialFolder.LocalApplicationData ),
                                             "Temp", "AppLogCache", appLogFolder );

            // Ensure all AppLog files in the AppLogCache have been published to the AppLogRepository. This
            // handles the case where an AppLog file was not copied on the previous app shutdown.
            // Note: Want to do this copy operation before the Notification Services are started so that the new log for
            // this app session is not copied.
            this.PublishAppLogs();

            // Initialise User Notification Services
            Notify.Initialise( _appName, _appLogCachePath, DataHelpers.NormaliseUniquely( appUsername ), false );

            Record.Info( "----------------------------------", "Startup" );
            if ( !string.IsNullOrEmpty( _packageName ) &&
                 !string.IsNullOrEmpty( _packageVersionText ) )
            {
                Record.Info( $"{_packageName} {_packageVersionText}", "Startup" );
            }
            else
            {
                Record.Info( "Not Packaged", "Startup" );
            }
            Record.Info( $"{_appName} {_appVersionText}", "Startup" );

            SystemInfoLogger.LogInfo();
        }

        protected virtual bool InitialiseCustomAppServices()
        {
            return true;
        }

        protected virtual void BuildAppViewModels()
        {
            this.UserFeedback = new UserFeedbackViewModel();
            this.UserInputDialogue = new UserInputDialogueViewModel();

            this.SignalPropertyChanged( nameof( this.UserFeedback ) );
            this.SignalPropertyChanged( nameof( this.UserQuestionDialogue ) );
            this.SignalPropertyChanged( nameof( this.UserInputDialogue ) );
            this.SignalPropertyChanged( nameof( this.BusyScreen ) );
        }

        protected virtual bool LoadAppContent()
        {
            return true;
        }

        protected virtual void PublishAppLogs( string appUsername, string appLogFolder )
        {
        }

        protected virtual void PublishAppLogs()
        {
        }

        protected virtual void ActivateApp()
        {

        }

        protected virtual void OnApplicationTick( object state )
        {
        }

        private static string AppTitle( string packageName, string packageVersionText, string appName, string appVersionText )
        {
            if ( !string.IsNullOrEmpty( packageName ) &&
                 !string.IsNullOrEmpty( packageVersionText ) )
            {
                return $"{packageName} v{packageVersionText}";
            }
            else
            {
                if ( !string.IsNullOrEmpty( appName ) )
                {
                    return $"{appName} {( string.IsNullOrEmpty( appVersionText ) ? "(Unknown version)" : appVersionText )}";
                }
                else
                {
                    return $"Unlabelled App";
                }
            }
        }

        public static string ExecutableToAppName( string executableName )
        {
            if ( executableName.Contains( InteractProcessName, StringComparison.InvariantCultureIgnoreCase ) )
            {
                return InteractAppName;
            }

            if ( executableName.Contains( DesignProcessName, StringComparison.InvariantCultureIgnoreCase ) )
            {
                return DesignAppName;
            }

            Record.Error( $"Unsupported Executable: {executableName}", StringHelpers.MethodName() );
            return string.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        protected void OnActivePopupChanged( object sender, EventArgs eventArgs )
        {
            this.SignalPropertyChanged( nameof( this.ActivePopupScreen ) );
            this.SignalPropertyChanged( nameof( this.ActivePopupScreenIsOpen ) );
        }

        protected virtual void OnInitialiseAppCompleted()
        {
            _initialising = false;

            if ( _initialiseAppFailed )
            {
                Record.Error( "App Initialisation Failed", "Startup" );

                // Bug out!
                System.Windows.Application.Current.Shutdown();
            }
            else
            {
                // PENDING: Measure what this time should be and refine it as necessary.
                // Give time for the user to see the Splash Screen before hiding it.
                Thread.Sleep( _splashScreenDelayInMilliseconds );

                // Activate the app functionality
                this.ActivateApp();

                if ( _autoCloseSplashScreen )
                {
                    // Close Splash Screen
                    this.SplashScreenIsVisible = false;
                }

                Record.Info( $"App Initialisation COMPLETE", "Startup" );
            }
        }

            }
}