using System;
using System.Text;
using System.Diagnostics;

using HamJet.IPC.NamedPipes;
using HamJet.Data.Utilities;

namespace HamJet.IPC.ProgramControl
{
    public class IndirectProgramRunner : ProgramRunner
    {
        private readonly string _programIdentifier;
        private readonly string _environment;

        private readonly PipeServer _pipeServer;
        private bool _allowRestart;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public IndirectProgramRunner( string programName, string fullProgramName, string commandLine, string environment )
            : base( commandLine )
        {
            _programIdentifier = this.RemoveWhitespace(fullProgramName);

            _environment = this.TokeniseEnvironmentVariables( environment );

            _allowRestart = true;

            // Set up info for the Runner process
            _info = new ProcessStartInfo
            {
                FileName = "Runner.exe",
                Arguments = $"-p=\\\\.\\pipe\\HJ.{_programIdentifier} -windowtitle=\"{fullProgramName}\"",
                UseShellExecute = false,
                CreateNoWindow = false,
                WindowStyle = ProcessWindowStyle.Hidden
            };

            if ( this.StartProcess() )
            {
                // Set up a pipe server for the remote runner program to connect to
                _pipeServer = new PipeServer( $"HJ.{_programIdentifier}" );

                _pipeServer.ClientConnectedEvent += this.OnClientPipeConnected;
                _pipeServer.ClientDisconnectedEvent += this.OnClientPipeDisconnected;
                _pipeServer.MessageReceivedEvent += this.OnMessageReceived;

                _pipeServer.Start();
            }
            else
            {
                this.ProgramState = ProgramState.FailedToRun;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Note: recordStartResult exists for Interface satisfaction - is not currently implemented
        public override bool Run( bool recordStartResult = false )
        {
            if ( recordStartResult )
            {
                throw new NotImplementedException( $"recordStartResult is not yet implemented in {this.GetType().Name}.{StringHelpers.MethodName()}" );
            }

            byte[] msg = Encoding.ASCII.GetBytes( $"run {this.CommandLine}" );

            _pipeServer.Write( msg );

            return true;
        }

        public override bool Halt()
        {
            _allowRestart = false;

            byte[] msg = Encoding.ASCII.GetBytes( "stop" );

            _pipeServer.Write( msg );

            return true;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private string RemoveWhitespace( string original )
        {
            return original.Replace( ' ', '_' );
        }

        private string TokeniseEnvironmentVariables( string original )
        {
            string result = String.Empty;

            string[] originalElements = original.Split( ' ' );

            for ( uint i = 0; i < originalElements.Length; i++ )
            {
                if ( originalElements[i] != String.Empty )
                {
                    result = $"{result}|{originalElements[i]}";
                }
            }

            if ( result != String.Empty )
            {
                result = result.Substring(1, result.Length-1 );
            }

            return result;
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnClientPipeConnected( object sender, EventArgs eventArgs )
        {
            base.ProgramState = ProgramState.NotRunning;

            // Set the environment to run
            byte[] msg = Encoding.ASCII.GetBytes( $"set {_environment}" );

            _pipeServer.Write( msg );
        }

        private void OnClientPipeDisconnected( object sender, EventArgs eventArgs )
        {
            this.ProgramState = ProgramState.Stopped;

            if ( _process == null )
            {
                if ( _allowRestart )
                {
                    // Attempt to restart the Runner process
                    if ( this.StartProcess() )
                    {
                        // Restart the pipe server
                        _pipeServer.Start();
                    }
                    else
                    {
                        this.ProgramState = ProgramState.FailedToRun;
                    }
                }
            }
        }

        private void OnMessageReceived( object sender, MessageReceivedEventArgs eventArgs )
        {
            string message = Encoding.UTF8.GetString(eventArgs.Bytes, 0, eventArgs.Bytes.Length).TrimEnd('\0');

            if ( message == "died 0" )
            {
                this.ProgramState = ProgramState.NotRunning;
            }
            else if ( message == "run 0" )
            {
                this.ProgramState = ProgramState.Running;
            }
            else if ( message == "died 1" )
            {
                this.ProgramState = ProgramState.Crashed;
            }
        }
    }
}
