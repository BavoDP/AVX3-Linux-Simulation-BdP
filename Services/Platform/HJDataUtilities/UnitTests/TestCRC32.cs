using System;
using System.Collections.Generic;
using HamJet.Data.Utilities;

using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Data.Utilities.UnitTest
{
    // ========== NOTE: Ported directly from the C++!!! ==========

    [TestClass]
    public class TestCRC32
    {
        [TestMethod]
        public void TestBasic()
        {
            CRC32 crc = new CRC32();
            byte[] c = { 1 };

            Assert.AreEqual( CRC32.Seed, crc.Hash() );

            crc.ComputeHash( c, (uint)c.Length );
            Assert.AreNotEqual( CRC32.Seed, crc.Hash() );

            var last = crc.Hash();
            crc.ComputeHash( c, (uint)c.Length );
            Assert.AreNotEqual( CRC32.Seed, crc.Hash() );
            Assert.AreNotEqual( crc.Hash(), last );
        }

        [TestMethod]
        public void TestGood()
        {
            CRC32 crc = new CRC32();

            byte[] data = new byte[]
            {
                0x01, 0xC0, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x01, 0xFE, 0x60, 0xAC,
                0x00, 0x00, 0x00, 0x08,
                0x00, 0x00, 0x00, 0x04,
                0x00, 0x00, 0x00, 0x09,
                0x25, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00
            };

            crc.ComputeHash( data, (uint)data.Length );
            Assert.AreEqual( 0x37685E99uL, crc.Hash() );
        }

        [TestMethod]
        public void TestViaConstructor()
        {
            byte[] data = { 1, 2, 3, 4, 5, 6 };

            CRC32 crc = new CRC32( data, (uint)data.Length );
            CRC32 crc2 = new CRC32();

            crc2.ComputeHash( data, (uint)data.Length );
            Assert.AreEqual( crc2.Hash(), crc.Hash() );
        }

        [TestMethod]
        public void TestClear()
        {
            byte[] data = { 0xF0, 0xF1 };

            CRC32 crc = new CRC32( data, (uint)data.Length );

            Assert.AreNotEqual( CRC32.Seed, crc.Hash() );
            crc.Clear();
            Assert.AreEqual( CRC32.Seed, crc.Hash() );
        }

        [TestMethod]
        public void TestAgainstReference()
        {
            CRC32 crc = new CRC32();

            byte[] data1 = { 0x01, 0x23, 0x45, 0x67 };
            byte[] data2 = { 0x80, 0x00, 0x00, 0x01 };
            byte[] data3 = { 0, 0, 0, 0 };

            crc.ComputeHash( data1, (uint)data1.Length );
            Assert.AreEqual( 0x02D4F084uL, crc.Hash() );

            crc.Clear();
            crc.ComputeHash( data2, (uint)data2.Length );
            Assert.AreEqual( 0x44E5A64EuL, crc.Hash() );

            crc.Clear();
            crc.ComputeHash( data3, (uint)data3.Length );
            Assert.AreEqual( 0xDEBB20E3uL, crc.Hash() );
        }

        [TestMethod]
        public void TestAdd32()
        {
            byte[] data = { 69, 0, 0, 0 };
            UInt32 value = BitConverter.ToUInt32( data, 0 );

            CRC32 crc = new CRC32();
            CRC32 crc2 = new CRC32();

            crc.Add( value );
            crc2.ComputeHash( data, 1 );
            Assert.AreNotEqual( crc.Hash(), crc2.Hash() );

            crc2.ComputeHash( data, 4, 1 );
            Assert.AreEqual( crc.Hash(), crc2.Hash() );
            Assert.AreEqual( 0x727188ECuL, crc.Hash() );
        }

        [TestMethod]
        public void TestAdd64()
        {
            byte[] data = { 69, 42, 7, 7, 0, 0, 0, 0 };
            UInt64 value = BitConverter.ToUInt64( data, 0 );

            CRC32 crc = new CRC32();
            CRC32 crc2 = new CRC32();

            crc.Add( value );

            crc2.ComputeHash( data, 4 );
            Assert.AreNotEqual( crc.Hash(), crc2.Hash() );

            crc2.ComputeHash( data, 8, 4 );
            Assert.AreEqual( crc.Hash(), crc2.Hash() );
            Assert.AreEqual( 0x3F486665uL, crc.Hash() );
        }

    }
}
