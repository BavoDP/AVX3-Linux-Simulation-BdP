using Microsoft.VisualStudio.TestTools.UnitTesting;
using HamJet.Services.IPC;

namespace HamJet.IPC.UnitTest
{
    [TestClass]
    public class TestIPCDirectory
    {
        // Expected values come from the reference djb2 implementation: 20000 + ( h % 10000 ), h = h * 33 + byte, h0 = 5381.
        [TestMethod]
        [DataRow( "JCU0", (ushort)28759 )]
        [DataRow( "PLE.Jet.0", (ushort)28213 )]
        [DataRow( "", (ushort)25381 )]
        public void ComputeUDPPort_MatchesReferenceDjb2( string channelName, ushort expected )
        {
            Assert.AreEqual( expected, IPCDirectory.ComputeUDPPort( channelName ) );
        }
    }
}
