using System;
using System.IO;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Runtime.Serialization;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.CANTunnelerAdmin
{
    public class CANTunnelCounters
    {
        public const UInt32 HistogramSlotCount = 20;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CANTunnelCounters()
        {
            this.FramesSentToTunnelCount = 0;
            this.FrameSendFailuresCount = 0;
            this.FramesReceivedFromTunnelCount = 0;
            this.FrameReceiveFailuresCount = 0;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public int CANTunnelInstance { get; set; }

        public int MessagesReceivedFromToolsCount { get; set; }

        public int MessageReceiveFailuresCount { get; set; }

        public int FramesSentToTunnelCount { get; set; }
        
        public int FrameSendFailuresCount { get; set; }

        public int MessagesSentToToolsCount { get; set; }

        public int MessageSendFailuresCount { get; set; }

        public int FramesReceivedFromTunnelCount { get; set; }

        public int FrameReceiveFailuresCount { get; set; }

        public int[] NILFramesPerNILBuffer { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static CANTunnelCounters Deserialise( string serialisedData )
        {
            CANTunnelCounters counters = new CANTunnelCounters();

            try
            {
                XmlSerializer serializer = new XmlSerializer( typeof( CANTunnelCounters ) );

                counters = (CANTunnelCounters)serializer.Deserialize( new StringReader( serialisedData ) );
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );

                counters.CANTunnelInstance = -1;
                counters.MessagesReceivedFromToolsCount = -1;
                counters.MessageReceiveFailuresCount = -1;
                counters.FramesSentToTunnelCount = -1;
                counters.FrameSendFailuresCount = -1;
                counters.MessagesSentToToolsCount = -1;
                counters.MessageSendFailuresCount = -1;
                counters.FramesReceivedFromTunnelCount = -1;
                counters.FrameReceiveFailuresCount = -1;
                counters.NILFramesPerNILBuffer = new int[HistogramSlotCount];
            }

            return counters;
        }
    }
}

