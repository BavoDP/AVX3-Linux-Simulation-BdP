using System;
using System.IO;
using System.Linq;
using System.Diagnostics;
using System.Runtime.InteropServices;

using HamJet.Diagnostics.App;

namespace HamJet.IPC.ProgramControl
{
    public class DirectProgramRunner : ProgramRunner
    {
        private static readonly char Quote = '"';

        [DllImport( "user32.dll" )]
        private static extern bool ShowWindow( IntPtr hWnd, int nCmdShow );

        private const int SW_SHOWMAXIMIZED = 3;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////

        /// WARNING: this does not handle spaces in the path to the executable in the commandLine correctly
        ///          it is recommended to use the other constructor (with separate executable and arguments)
        public DirectProgramRunner( string commandLine, bool createNoWindow = false, bool handleOutput = false )
            : base( commandLine, handleOutput )
        {
            string filePath = this.ExtractFilePath( commandLine );

            _info = new ProcessStartInfo()
            {
                WorkingDirectory = Path.GetDirectoryName( filePath ),
                FileName = filePath,
                Arguments = this.ExtractArguments( commandLine ),
                CreateNoWindow = createNoWindow,
                WindowStyle = createNoWindow ? ProcessWindowStyle.Hidden : ProcessWindowStyle.Normal,
                UseShellExecute = false
            };
        }

        public DirectProgramRunner( string executable, string arguments, bool createNoWindow = false, bool handleOutput = false )
            : base( Quote + executable + Quote + " " + arguments, handleOutput )
        {
            _info = new ProcessStartInfo()
            {
                WorkingDirectory = Path.GetDirectoryName( executable ),
                FileName = executable,
                Arguments = arguments,
                CreateNoWindow = createNoWindow,
                WindowStyle = createNoWindow ? ProcessWindowStyle.Hidden : ProcessWindowStyle.Normal,
                UseShellExecute = false
            };
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool AlreadyRunning
        {
            get
            {
                var runningProcess = ( from process in Process.GetProcesses()
                                       where process.ProcessName.Equals( _process?.ProcessName, StringComparison.Ordinal )
                                       select process ).FirstOrDefault();

                return ( runningProcess != null );
            }
        }

        public bool ProcessIsRunning( string processName )
        {
            var runningProcess = ( from process in Process.GetProcesses()
                                   where process.ProcessName.Equals( processName, StringComparison.Ordinal )
                                   select process ).FirstOrDefault();

            return ( runningProcess != null );
        }

        public Process Process => _process;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool Run( string newArguments = null, bool recordStartResult = true, bool killOnParentExit = false )
        {
            if ( newArguments != null )
            {
                base._info.Arguments = newArguments;
            }
            bool started = base.Run( recordStartResult );
            if ( started && killOnParentExit )
            {
                ChildProcessTracker.AddProcess( this.Process );
            }
            if ( recordStartResult )
            {
                Record.Info( $"Starting: {this.CommandLine} {newArguments} : {( started ? "Succeeded" : "Failed" )}",
                             "DirectProgramRunner", outputToDebug: true );
            }
            return started;
        }

        public void ShowRunningProcess( string processName )
        {
            var runningProcess = ( from process in Process.GetProcesses()
                                   where process.ProcessName.Equals( processName, StringComparison.Ordinal )
                                   select process ).FirstOrDefault();

            if ( ( runningProcess != null ) && OperatingSystem.IsWindows() )
            {
                // Bring the other instance to the Foreground
                ShowWindow( runningProcess.MainWindowHandle, SW_SHOWMAXIMIZED );
            }
        }

        public bool ReplaceRunningProcess( string processName )
        {
            bool processReplaced = false;

            Record.Info( $"Replacing {processName}", "None" );

            var runningProcess = ( from process in Process.GetProcesses()
                                   where process.ProcessName.Equals( processName, StringComparison.Ordinal )
                                   select process ).FirstOrDefault();

            if ( runningProcess != null )
            {
                if ( runningProcess.CloseMainWindow() )
                {
                    Record.Info( $"Awaiting replacement", "None" );

                    runningProcess.WaitForExit();

                    if ( this.ProgramState != ProgramState.Running )
                    {
                        if ( this.Run() )
                        {
                            Record.Info( $"Process replaced", "None" );
                        }
                        else
                        {
                            Record.Info( $"Unable to run replacement process", "None" );
                        }
                    }
                }
                else
                {
                    Record.Error( $"Unable to close window of {processName}", "None" );
                }

                processReplaced = ( this.ProgramState == ProgramState.Running );

                Record.Info( $"ProcessReplaces={processReplaced}", "None" );
            }
            else
            {
                Record.Error( $"Unable to find process {processName} to replace", "None" );
            }

            return processReplaced;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private string ExtractFilePath( string commandLine )
        {
            int spaceIndex = commandLine.IndexOf( ' ' );
            string filePath;
            if ( spaceIndex >= 0 )
            {
                filePath = commandLine.Substring( 0, spaceIndex ).Trim();
            }
            else
            {
                // no spaces therefore the commandLine is just the filePath.
                filePath = commandLine;
            }

            return filePath;
        }

        private string ExtractArguments( string commandLine )
        {
            int spaceIndex = commandLine.IndexOf( ' ' );
            string arguments;
            if ( spaceIndex >= 0 )
            {
                arguments = commandLine.Substring( spaceIndex, ( commandLine.Length - spaceIndex ) ).Trim();
            }
            else
            {
                // no spaces therefore no arguments
                arguments = "";
            }
            return arguments;
        }
    }
}
