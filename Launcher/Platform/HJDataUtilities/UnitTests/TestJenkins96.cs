using System;
using System.Collections.Generic;
using HamJet.Data.Utilities;

using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Data.Utilities.UnitTest
{
    [TestClass]
    public class TestJenkins96
    {
        [TestMethod]
        public void TestKnownValue()
        {
            // NOTE: This Test is mainly here to ensure correlation between the C# and C++ implementations.
            // If you need to change the C# implementation or this Test, be sure to change the corresponding C++ ones in HamRTime Utilities!

            // This is the Vessel Identifier for "Pacific Drifter - Jet Tuning"...
            Guid TestVesselIdentifier = new Guid( "6fc637fc-993c-45d2-b222-7b1b79bf7f4e" );

            var hasher = new DataHelpers.Jenkins96();
            byte[] dataBlock = TestVesselIdentifier.ToByteArray();

            UInt32 hash = hasher.ComputeHash( dataBlock );
            // And this is the Pacific Drifter's Vessel Key...
            Assert.AreEqual( 125139556u, hash );
        }
    }
}
