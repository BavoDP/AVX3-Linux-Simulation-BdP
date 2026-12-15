using System.Collections.ObjectModel;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class VisitLogEntryTests
{
    [TestMethod()]
    public void VisitLogEntryConstructorCoversOptionalDetailsBranches()
    {
        var details = new Collection<VisitLogDetail>
        {
            new VisitLogDetail( "Name", "Value" )
        };

        var withDetails = new VisitLogEntry( VisitOperation.OpenAccessedVessel, VisitOperationResult.Success, details );
        Assert.AreSame( details, withDetails.Details );

        var withoutDetails = new VisitLogEntry( VisitOperation.OpenAccessedVessel, VisitOperationResult.Failure );
        Assert.AreEqual( 0, withoutDetails.Details.Count );
    }
}
