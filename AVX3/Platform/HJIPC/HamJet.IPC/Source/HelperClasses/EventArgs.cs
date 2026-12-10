using System;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.IPC
{
    public class MessageReceivedArgs<T> : EventArgs
        where T : FormattedMessage, new()
    {
        public MessageReceivedArgs( T formattedMessage )
        {
            this.FormattedMessage = formattedMessage;
        }

        public T FormattedMessage { get; private set; }
    }

    public class ServerStreamEventArgs : EventArgs
    {
        public string StreamID { get; set; }
    }

    public class MessageReceivedEventArgs : EventArgs
    {
        public byte[] Bytes { get; set; }
    }

    public class ProgramOutputEventArgs : EventArgs
    {
        public ProgramOutputEventArgs( string outputLine )
        {
            this.OutputLine = outputLine;
        }

        public string OutputLine { get; private set; }
    }
}
