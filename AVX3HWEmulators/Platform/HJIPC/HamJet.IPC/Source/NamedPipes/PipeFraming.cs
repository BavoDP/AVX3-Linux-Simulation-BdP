using System;
using System.Buffers.Binary;

namespace HamJet.IPC.NamedPipes
{
    /// <summary>
    /// Selects how messages are delimited on a named pipe.
    /// Windows uses native pipe message mode (unchanged behaviour).
    /// Other platforms only support byte-mode pipes, so each message is prefixed with a 4 byte little-endian length.
    /// Both ends of a pipe must use the same framing, which is the case as long as both run on the same OS.
    /// </summary>
    public static class PipeFraming
    {
        public const int HeaderSize = 4;

        // Sanity limit to catch a corrupt stream rather than allocating an enormous buffer
        public const int MaxFrameSize = 1024 * 1024;

        /// <summary>
        /// True to use length-prefixed framing. Defaults to true on non-Windows platforms.
        /// Must be set before any pipes are created (tests may set it to exercise the framing on Windows).
        /// </summary>
        public static bool UseLengthPrefix { get; set; } = !OperatingSystem.IsWindows();

        public static byte[] Frame( byte[] message )
        {
            var frame = new byte[HeaderSize + message.Length];
            BinaryPrimitives.WriteInt32LittleEndian( frame, message.Length );
            Buffer.BlockCopy( message, 0, frame, HeaderSize, message.Length );
            return frame;
        }
    }
}
