using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class ControlSystemDescriptionTests
{
    [TestMethod()]
    public void ControlSystemDescriptionCoversOwnershipAndCopyBranches()
    {
        var controlSystem = new ControlSystemDescription();
        controlSystem.AHReferenceDescriptions.Add( new AHReferenceDescription() );

        controlSystem.SetOwnership( true );

        _ = new ControlSystemDescription( controlSystem, false );
    }
}
