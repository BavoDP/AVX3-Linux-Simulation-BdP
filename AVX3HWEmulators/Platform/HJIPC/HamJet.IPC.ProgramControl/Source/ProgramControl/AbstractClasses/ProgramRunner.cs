using System;
using System.IO;
using System.Linq;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.ComponentModel;

using HamJet.Diagnostics.App;

namespace HamJet.IPC.ProgramControl
{
    public class ProgramOutputEventArgs : EventArgs
    {
        public ProgramOutputEventArgs( string outputLine )
        {
            this.OutputLine = outputLine;
        }

        public string OutputLine { get; private set; }
    }

    public abstract class ProgramRunner
    {
        protected Process _process;
        protected ProcessStartInfo _info;

        protected bool _handleOutput;
        protected const int SW_HIDE = 0;
        protected const int SW_SHOWNORMAL = 1;
        protected const int SW_MINIMISE = 2;
        protected const int SW_MAXIMISE = 3;
        protected const int SW_SHOW = 5;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        [DllImport( "user32.dll" )]
        protected static extern bool SetForegroundWindow( IntPtr hWnd );


        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////

        /// Raised when ProgramState changes
        ///
        public event EventHandler ProgramStateChanged;

        /// Raised when there is output available
        ///
        public event EventHandler<ProgramOutputEventArgs> OutputAvailable;


        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ProgramRunner( string commandLine, bool handleOutput = false )
        {
            this.CommandLine = commandLine;
            _handleOutput = handleOutput;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ProgramState ProgramState
        {
            get;
            set
            {
                if ( field != value )
                {
                    field = value;
                    this.ProgramStateChanged?.Invoke( this, EventArgs.Empty );
                }
            }
        }

        public bool IsRunning => ( this.ProgramState == ProgramState.Running );

        public bool IsHidden { get; private set; }

        public int ProcessExitCode { get; private set; }

        public string CommandLine { get; set; }

        public string LastRunArguments => _info.Arguments;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// "Kill" all running processes in the system that match a specific name.
        /// NOTE that this bypasses the usual `ProgramRunner.Halt()` method and Kills the Windows system Process directly.
        /// See:  https://learn.microsoft.com/en-us/dotnet/api/system.diagnostics.process.kill?view=net-8.0.
        ///
        /// Thus it may not properly clean-up after itself - but it might if the `OnProcessExited` event gets triggered...
        /// </summary>
        public static void HaltAllRunningProcesses( string processName )
        {
            var processes = from process in Process.GetProcesses()
                            where process.ProcessName.Equals( processName, StringComparison.Ordinal )
                            select process;

            foreach ( var process in processes )
            {
                Record.Info( $"Attempting to Kill {process.ProcessName}", "ProgramControl" );
                try
                {
                    // Exceptions can occur when attempting to kill the process. Need
                    // to catch them so it doesn't stop us killing the other processes
                    // in the list.

                    process.Kill();
                    process.Close();
                    process.Dispose();
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                }
            }
        }

        public virtual bool Run( bool recordStartResult = true )
        {
            bool processStarted = this.StartProcess( recordStartResult );
            this.ProgramState = processStarted ? ProgramState.Running : ProgramState.FailedToRun;
            return processStarted;
        }

        public virtual bool Halt()
        {
            return this.StopProcess();
        }

        public void Show()
        {
            // Window management is only available on Windows
            if ( ( _process != null ) && OperatingSystem.IsWindows() )
            {
                ShowWindowAsync( _process.MainWindowHandle, SW_SHOWNORMAL );
                SetForegroundWindow( _process.MainWindowHandle );

                this.IsHidden = false;
            }
        }

        public void Hide()
        {
            if ( ( _process != null ) && OperatingSystem.IsWindows() )
            {
                ShowWindowAsync( _process.MainWindowHandle, SW_HIDE );

                this.IsHidden = true;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected bool StartProcess( bool recordStartResult = true )
        {
            bool startOK = false;

            if ( ( _process == null ) && ( _info != null ) )
            {
                if ( File.Exists( _info.FileName ) )
                {
                    if ( _handleOutput )
                    {
                        _info.RedirectStandardOutput = true;
                        _info.RedirectStandardError = true;
                    }

                    _process = new Process();
                    _process.StartInfo = _info;
                    _process.EnableRaisingEvents = true;
                    _process.Exited += ( _, _ ) => this.OnProcessExited( recordStartResult );

                    if ( _handleOutput )
                    {
                        _process.OutputDataReceived += this.OnOutputDataReceived;
                        _process.ErrorDataReceived += this.OnOutputDataReceived;
                    }

                    try
                    {
                        startOK = _process.Start();
                        if ( recordStartResult )
                        {
                            Record.Info( $"Process {_info.FileName} has {( startOK ? "" : "NOT " )}started OK", "ProgramRunner" );
                        }

                        if ( _handleOutput )
                        {
                            _process.BeginOutputReadLine();
                            _process.BeginErrorReadLine();
                        }
                        _ = WindowsProcessHelpers.DisablePowerThrottling( _process.Handle );
                    }
                    catch ( Win32Exception exception )
                    {
                        Record.Exception( exception );

                        startOK = false;
                    }
                }
                else if ( recordStartResult )
                {
                    Record.Error( $"Executable {_info.FileName} does not exist", "None" );
                }
                // Else nothing else to do
            }

            return startOK;
        }

        protected bool StopProcess()
        {
            bool stopOk = true;
            bool processExited = _process?.HasExited ?? true;

            if ( !processExited )
            {
                try
                {
                    if ( _handleOutput )
                    {
                        _process?.CancelErrorRead();
                        _process?.CancelOutputRead();
                    }

                    // If we have no window to close - we HAVE to Kill it! This is used in AVX3FieldSupport for supporting Apps such as
                    // SystecCANAdapter and HJProgrammer.
                    // https://learn.microsoft.com/en-us/dotnet/api/system.diagnostics.process.kill?view=net-8.0
                    //
                    // Otherwise, try to close the process by sending a close message to its main window.
                    // This is preferable as it allows the process to exit gracefully - shutting down child windows and spawned processes, and
                    // saving the last screen position (if applicable).
                    // https://learn.microsoft.com/en-us/dotnet/api/system.diagnostics.process.closemainwindow?view=net-8.0
                    //
                    // "Data edited by the process or resources allocated to the process can be lost if you call `Kill`. `Kill` causes an abnormal
                    // process termination, and should be used only when necessary. `CloseMainWindow` enables an orderly termination of the
                    // process and closes all windows, so it is preferable for applications with an interface."
                    //
                    bool windowClosed = _process?.CloseMainWindow() ?? true;
                    if ( _info.CreateNoWindow || !windowClosed )
                    {
                        // It just won't die!!! KILL IT!!!
                        _process?.Kill();

                        // Don't do any clean-up here - that is ALL done in the `OnProcessExited()` Event Handler - ALWAYS!
                    }
                }
                catch ( InvalidOperationException exception )
                {
                    stopOk = false;
                    Record.Exception( exception );
                    Record.Detail( $"Thrown by Process {_info.FileName}", "ProgramRunner" );
                }
            }
            return stopOk;
        }


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnProcessExited( bool recordExitResult )
        {
            try
            {
                // Try to do some clean-up...
                if ( recordExitResult )
                {
                    Record.Info( $"Process {_info.FileName} has exited with code {_process.ExitCode}", "ProgramRunner" );
                }
                this.ProcessExitCode = _process.ExitCode;
                _process.Close();
            }
            catch ( InvalidOperationException exception )
            {
                // Just set to something...
                this.ProcessExitCode = -1;
                if ( recordExitResult )
                {
                    // PENDING:(WLF:) Should we record this? I think this is probably what happens naturally when we call HaltAllRunningProcesses()...
                    Record.Exception( exception );
                    Record.Detail( $"Thrown by Process {_info.FileName}", "ProgramRunner" );
                }
            }
            finally
            {
                // Complete the clean-up under ALL circumstances...
                _process?.Dispose();
                _process = null;

                if ( ( this.ProcessExitCode == 0 ) ||
                     ( this.ProcessExitCode == -1073741510 ) )
                {
                    // Exit Code -1073741510 (0xC000013A) means that the application terminated as a result of a CTRL+C or
                    // closing command prompt window.
                    // We count this as 'success' for Console Apps...
                    this.ProgramState = ProgramState.Stopped;
                }
                else if ( this.ProcessExitCode == -1 )
                {
                    this.ProgramState = ProgramState.ForciblyKilled;
                }
                else
                {
                    this.ProgramState = ProgramState.Crashed;
                }
            }
        }

        private void OnOutputDataReceived( object sender, DataReceivedEventArgs e )
        {
            if ( !string.IsNullOrEmpty( e.Data ) )
            {
                this.OutputAvailable?.Invoke( this, new ProgramOutputEventArgs( e.Data ) );
            }
        }
        private void OnErrorDataReceived( object sender, DataReceivedEventArgs e )
        {
            if ( !string.IsNullOrEmpty( e.Data ) )
            {
                Record.Error( e.Data, "ProgramRunner" );

                this.OutputAvailable?.Invoke( this, new ProgramOutputEventArgs( e.Data ) );
            }
        }
    }
}
