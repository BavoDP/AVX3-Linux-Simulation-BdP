using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class EngineersLogEntryTests
{
    [TestMethod()]
    public void EngineersLogEntryConstructorCoversVisitReasonAndAdjustedTimestamp()
    {
        var engineerEntry = new EngineersLogEntry( "Text", "Engineer", true );

        Assert.IsTrue( engineerEntry.IsVisitReason );
        Assert.AreEqual( "Text", engineerEntry.Text );
        _ = engineerEntry.AdjustedTimeStamp;
    }
}
