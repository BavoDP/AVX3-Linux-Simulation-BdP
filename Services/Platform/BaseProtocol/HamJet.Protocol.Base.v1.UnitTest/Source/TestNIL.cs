
using System;

using Microsoft.VisualStudio.TestTools.UnitTesting;


namespace HamJet.Protocols.BaseProtocol.UnitTest
{
    [TestClass]
    public class NILTests
    {

        readonly byte[] data0 = new byte[] { };
        readonly byte[] data1 = new byte[] { 0x11 };
        readonly byte[] data2 = new byte[] { 0x11, 0x22 };
        readonly byte[] data8 = new byte[] { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };


        [TestMethod()]
        public void EncodeDecode()
        {
            byte[] buffer = new byte[1000];
            int bufferIndex = 0;

            var msg1 = new NILMessage()
            {
                SequenceNumber = 1,
                TimeStamp = 0x12345678,
                Arbitrator = 0xabcdef12,
                Data = new Memory<byte>( data1 )
            };
            msg1.Encode( buffer, ref bufferIndex );

            var msg2 = new NILMessage()
            {
                SequenceNumber = 2,
                TimeStamp = 0x34567890,
                Arbitrator = 0xbcdef123,
                Data = new Memory<byte>( data8 )
            };
            msg2.Encode( buffer, ref bufferIndex );

            var msg3 = new NILMessage()
            {
                SequenceNumber = 3,
                TimeStamp = 0x45678901,
                Arbitrator = 0xcdef1234,
                Data = new Memory<byte>( data0 )
            };
            msg3.Encode( buffer, ref bufferIndex );

            var msg4 = new NILMessage()
            {
                SequenceNumber = 4,
                TimeStamp = 0x56789012,
                Arbitrator = 0xdef12345,
                Data = new Memory<byte>( data2 )
            };
            msg4.Encode( buffer, ref bufferIndex );


            bufferIndex = 0;
            var decodedMsg1 = NILMessage.Decode( buffer, ref bufferIndex );
            var decodedMsg2 = NILMessage.Decode( buffer, ref bufferIndex );
            var decodedMsg3 = NILMessage.Decode( buffer, ref bufferIndex );
            var decodedMsg4 = NILMessage.Decode( buffer, ref bufferIndex );

            Assert.AreEqual( msg1.SequenceNumber, decodedMsg1.SequenceNumber );
            Assert.AreEqual( msg1.TimeStamp, decodedMsg1.TimeStamp );
            Assert.AreEqual( msg1.Arbitrator, decodedMsg1.Arbitrator );
            Assert.AreEqual( msg1.Data.Length, decodedMsg1.Data.Length );
            Assert.AreEqual( 1, decodedMsg1.Data.Length );
            Assert.AreEqual( msg1.Data.Span[0], decodedMsg1.Data.Span[0] );

            Assert.AreEqual( msg2.SequenceNumber, decodedMsg2.SequenceNumber );
            Assert.AreEqual( msg2.TimeStamp, decodedMsg2.TimeStamp );
            Assert.AreEqual( msg2.Arbitrator, decodedMsg2.Arbitrator );
            Assert.AreEqual( msg2.Data.Length, decodedMsg2.Data.Length );
            Assert.AreEqual( 8, decodedMsg2.Data.Length );
            Assert.AreEqual( msg2.Data.Span[0], decodedMsg2.Data.Span[0] );
            Assert.AreEqual( msg2.Data.Span[1], decodedMsg2.Data.Span[1] );
            Assert.AreEqual( msg2.Data.Span[2], decodedMsg2.Data.Span[2] );
            Assert.AreEqual( msg2.Data.Span[3], decodedMsg2.Data.Span[3] );
            Assert.AreEqual( msg2.Data.Span[4], decodedMsg2.Data.Span[4] );
            Assert.AreEqual( msg2.Data.Span[5], decodedMsg2.Data.Span[5] );
            Assert.AreEqual( msg2.Data.Span[6], decodedMsg2.Data.Span[6] );
            Assert.AreEqual( msg2.Data.Span[7], decodedMsg2.Data.Span[7] );

            Assert.AreEqual( msg3.SequenceNumber, decodedMsg3.SequenceNumber );
            Assert.AreEqual( msg3.TimeStamp, decodedMsg3.TimeStamp );
            Assert.AreEqual( msg3.Arbitrator, decodedMsg3.Arbitrator );
            Assert.AreEqual( msg3.Data.Length, decodedMsg3.Data.Length );
            Assert.AreEqual( 0, decodedMsg3.Data.Length );

            Assert.AreEqual( msg4.SequenceNumber, decodedMsg4.SequenceNumber );
            Assert.AreEqual( msg4.TimeStamp, decodedMsg4.TimeStamp );
            Assert.AreEqual( msg4.Arbitrator, decodedMsg4.Arbitrator );
            Assert.AreEqual( msg4.Data.Length, decodedMsg4.Data.Length );
            Assert.AreEqual( 2, decodedMsg4.Data.Length );
            Assert.AreEqual( msg4.Data.Span[0], decodedMsg4.Data.Span[0] );
            Assert.AreEqual( msg4.Data.Span[1], decodedMsg4.Data.Span[1] );
        }


    }
}
