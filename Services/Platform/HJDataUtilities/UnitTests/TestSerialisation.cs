using System;

using HamJet.Data.Utilities;
using Microsoft.VisualStudio.TestTools.UnitTesting;


namespace HamJet.Data.Utilities.UnitTest
{
    [TestClass]
    public class TestSerialisation
    {
        [TestMethod]
        public void TestPackBool()
        {
            uint width = 1;
            byte[] buffer = new byte[( width + 7 ) / 8];
            bool input = true;
            input.PackInto( width, new Packer( buffer ) );
            Assert.AreEqual( 0x01, buffer[0] );

            bool output = new bool();
            output.UnpackFrom( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackBoolBigEndian()
        {
            uint width = 1;
            byte[] buffer = new byte[( width + 7 ) / 8];
            bool input = true;
            input.PackIntoBigEndian( width, new Packer( buffer ) );
            Assert.AreEqual( 0x01, buffer[0] );

            bool output = new bool();
            output.UnpackFromBigEndian( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackUInt()
        {
            uint width = 32;
            byte[] buffer = new byte[( width + 7 ) / 8];
            uint input = 0x12345678;
            input.PackInto( width, new Packer( buffer ) );
            Assert.AreEqual( 0x78, buffer[0] );
            Assert.AreEqual( 0x56, buffer[1] );
            Assert.AreEqual( 0x34, buffer[2] );
            Assert.AreEqual( 0x12, buffer[3] );

            uint output = new uint();
            output.UnpackFrom( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackUIntBigEndian()
        {
            uint width = 32;
            byte[] buffer = new byte[( width + 7 ) / 8];
            uint input = 0x12345678;
            input.PackIntoBigEndian( width, new Packer( buffer ) );
            Assert.AreEqual( 0x12, buffer[0] );
            Assert.AreEqual( 0x34, buffer[1] );
            Assert.AreEqual( 0x56, buffer[2] );
            Assert.AreEqual( 0x78, buffer[3] );

            uint output = new uint();
            output.UnpackFromBigEndian( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackUInt14()
        {
            uint width = 14;
            byte[] buffer = new byte[( width + 7 ) / 8];
            uint input = 0x1CF0;
            input.PackInto( width, new Packer( buffer ) );
            Assert.AreEqual( 0xF0, buffer[0] );
            Assert.AreEqual( 0x1C, buffer[1] );

            uint output = new uint();
            output.UnpackFrom( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackUInt14BigEndian()
        {
            uint width = 14;
            byte[] buffer = new byte[( width + 7 ) / 8];
            uint input = 0x1CF0;
            input.PackIntoBigEndian( width, new Packer( buffer ) );
            // Note: 1C 3C as the F0 has been shifted 2 bits by the fact it is not the full 16 bit width.
            // All the information is there, it has not been truncated. The Unpacker will start at the right
            // place.
            Assert.AreEqual( 0x1C, buffer[0] );
            Assert.AreEqual( 0x3C, buffer[1] );

            uint output = new uint();
            output.UnpackFromBigEndian( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackULong53()
        {
            uint width = 53;
            byte[] buffer = new byte[( width + 7 ) / 8];
            ulong input = 0x1B_CDEF_1234_5678;
            input.PackInto( width, new Packer( buffer ) );
            Assert.AreEqual( 0x78, buffer[0] );
            Assert.AreEqual( 0x56, buffer[1] );
            Assert.AreEqual( 0x34, buffer[2] );
            Assert.AreEqual( 0x12, buffer[3] );
            Assert.AreEqual( 0xEF, buffer[4] );
            Assert.AreEqual( 0xCD, buffer[5] );
            Assert.AreEqual( 0x1B, buffer[6] );

            ulong output = new ulong();
            output.UnpackFrom( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }

        [TestMethod]
        public void TestPackULong53BigEndian()
        {
            uint width = 53;
            byte[] buffer = new byte[( width + 7 ) / 8];
            ulong input = 0x1B_CDEF_1234_5678;
            input.PackIntoBigEndian( width, new Packer( buffer ) );
            // Note: Values have been effectively shifted by the fact it is not the full 64 bit width.
            // All the information is there, it has not been truncated. The Unpacker will start at the right
            // place.
            Assert.AreEqual( 0xBB, buffer[0] );
            Assert.AreEqual( 0xF9, buffer[1] );
            Assert.AreEqual( 0x5D, buffer[2] );
            Assert.AreEqual( 0x82, buffer[3] );
            Assert.AreEqual( 0xC6, buffer[4] );
            Assert.AreEqual( 0x0A, buffer[5] );
            Assert.AreEqual( 0x0F, buffer[6] );

            ulong output = new ulong();
            output.UnpackFromBigEndian( width, new Unpacker( buffer ) );
            Assert.AreEqual( input, output );
        }


        [TestMethod]
        public void TestPackULong14WithBitOffset()
        {
            int fillWidth = 2;
            uint width = 14;
            byte[] buffer = new byte[( (width + fillWidth) + 7 ) / 8];
            uint input = 0x1CF0;
            Packer packer = new( buffer );

            // Simulate layout with 2-bit fill then 14-bit 'input'.
            packer.Add( 0xFFFFFFFFu, fillWidth );
            input.PackIntoBigEndian( width, packer );
            // Expect fill bits 0-1 + top 6 bits of input lsh by 2.
            Assert.AreEqual( 0x73, buffer[0] );
            Assert.AreEqual( 0xF0, buffer[1] );

            uint output = new uint();
            Unpacker unpacker = new( buffer );
            unpacker.Skip( fillWidth );
            output.UnpackFromBigEndian( width, unpacker );
            Assert.AreEqual( input, output );
        }
    }
}
