using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.VesselProjects;
using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class RepositoryLogEntryTests
{
    [TestMethod()]
    public void RepositoryLogEntryConstructorsCoverEventAssignment()
    {
        _ = new VesselIterationLogEntry( VesselIterationEvent.ToDesignAndApproval );
        _ = new VesselProjectProposalLogEntry( VesselProjectProposalEvent.Created );
    }
}
