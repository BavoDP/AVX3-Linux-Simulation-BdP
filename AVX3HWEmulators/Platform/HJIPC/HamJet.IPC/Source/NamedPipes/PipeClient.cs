
using System;
using System.IO.Pipes;
using System.Runtime.InteropServices;
using System.Threading;

using HamJet.Data.Utilities;

namespace HamJet.IPC.NamedPipes
{
    /// <summary>Console logging for pipe connection status; only writes when Verbose is true (set by the -verbose command line argument).</summary>
    public static class PipeLog
    {
        public static bool Verbose { get; set; }

        /// <summary>Set by -verbose-messages; logs every message sent/received on the pipes.</summary>
        public static bool VerboseMessages { get; set; }

        public static void Write( string message )
        {
            if ( Verbose )
            {
                Console.WriteLine( message );
            }
        }

        private const int _MaxBytesLogged = 256;

        /// <summary>Logs the bytes of a message sent (TX) or received (RX) on a pipe, as hex.</summary>
        public static void Message( string direction, string pipeName, byte[] bytes, int length )
        {
            if ( !VerboseMessages || ( bytes == null ) )
            {
                return;
            }

            int shown = Math.Min( Math.Min( length, bytes.Length ), _MaxBytesLogged );
            string hex = BitConverter.ToString( bytes, 0, shown ).Replace( '-', ' ' );
            string more = ( length > shown ) ? " ..." : string.Empty;
            Console.WriteLine( $"{DateTime.Now:HH:mm:ss.fff} {direction} '{pipeName}' {length} bytes: {hex}{more}" );
        }
    }

    public class PipeClient : Pipe
    {
        private CancellationTokenSource _awaitingConnection;
        private string _pipeName;
        private PipeTransmissionMode _readMode;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        // NOTE: The default for ReadMode is now Message, which is the same as is used by the C# PipeServerStream, as
        // well as the C++ pipe clients and server.
        // Previously, the default was Byte, but this was seen to cause issues in AVX3HWEmulators as most consuming
        // code assumed data was received as messages. See: http://hamctl/trac/ticket/9732
        // According to https://learn.microsoft.com/en-us/windows/win32/ipc/named-pipe-type-read-and-wait-modes, when in Byte mode:
        // "A read operation is completed successfully when all available bytes in the pipe are read or when the specified number of bytes is read.

        // Validate platform compatibility - the exception will catch it
#pragma warning disable CA1416
        public PipeClient( string pipeName, uint receiveBufferSize = 255, PipeTransmissionMode readMode = PipeTransmissionMode.Message ) :
        // Validate platform compatibility - the exception will catch it
#pragma warning restore CA1416
            base( receiveBufferSize )
        {
            _pipeName = pipeName;
            this.LogName = pipeName;
            _readMode = readMode;
            this.DisconnectedEvent += this.PipeClientDisconnectedEvent;
            this.AwaitConnection();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        private new NamedPipeClientStream Stream => base.Stream as NamedPipeClientStream;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void Stop()
        {
            _awaitingConnection?.Cancel();
            this.DisposeOfStream();
        }

        private async void AwaitConnection()
        {
            PipeLog.Write( $"Awaiting connection to pipe '{_pipeName}'..." );
            base.Stream = new NamedPipeClientStream( ".", _pipeName, PipeDirection.InOut, PipeOptions.Asynchronous );
            _awaitingConnection = new CancellationTokenSource();

            try
            {
                await this.Stream.ConnectAsync( _awaitingConnection.Token );
                // Can only set the ReadMode once the pipe is connected.
                // Message mode is Windows-only; elsewhere messages are length-prefixed (see PipeFraming).
                if ( !PipeFraming.UseLengthPrefix )
                {
                    this.Stream.ReadMode = _readMode;
                }
            }
            catch ( OperationCanceledException )
            {
                // Ignore, we've probably been Stopped.
                // Whatever Stopped us is in charge of getting us to wait again.
            }
            finally
            {
                // And once we're connected, whenever that is...
                _awaitingConnection.Dispose();
                _awaitingConnection = null;

                if ( this.IsConnected )
                {
                    PipeLog.Write( $"Connected to pipe '{_pipeName}'" );
                    this.BeginRead();
                }
            }
        }

        private void PipeClientDisconnectedEvent( object sender, ServerStreamEventArgs e )
        {
            PipeLog.Write( $"Disconnected from pipe '{_pipeName}'" );
            this.Stop();
            // We can't Disconnect a NamedPipeClientStream, so we have to get rid of the old one and make a new one from scratch...
            this.AwaitConnection();
        }
    }
}
