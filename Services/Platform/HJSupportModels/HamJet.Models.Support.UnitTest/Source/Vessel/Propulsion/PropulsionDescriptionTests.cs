using System;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class PropulsionDescriptionTests
{
    [TestMethod()]
    public void PropulsionDescriptionCoversAdjustmentBranches()
    {
        foreach ( PropulsionLineConfiguration configuration in Enum.GetValues( typeof( PropulsionLineConfiguration ) ) )
        {
            _ = PropulsionDescription.GetLocations( configuration );
        }

        _ = PropulsionDescription.GetLocations( (PropulsionLineConfiguration)6 );

        var source = new PropulsionLineDescription();
        source.EngineDescription.Make.Value = "Make";
        source.GearboxDescription.Make.Value = "Gearbox";
        source.JetDescription.DistanceBelowWaterline.Value = 2.5;

        var emptyPropulsion = new PropulsionDescription();
        emptyPropulsion.PropulsionLineConfiguration.Value = (PropulsionLineConfiguration)2;
        emptyPropulsion.Adjust();
        Assert.AreEqual( 2, emptyPropulsion.PropulsionLineDescriptions.Count );

        var propulsion = new PropulsionDescription();
        propulsion.PropulsionLineConfiguration.Value = (PropulsionLineConfiguration)3;
        propulsion.OnPropulsionLineConfigurationUpdated( source );
        Assert.AreEqual( 3, propulsion.PropulsionLineDescriptions.Count );

        propulsion.PropulsionLineConfiguration.Value = (PropulsionLineConfiguration)6;
        propulsion.Adjust();
        Assert.AreEqual( 6, propulsion.PropulsionLineDescriptions.Count );

        propulsion.PropulsionLineConfiguration.Value = (PropulsionLineConfiguration)2;
        propulsion.Adjust();
        Assert.AreEqual( 2, propulsion.PropulsionLineDescriptions.Count );

        propulsion.SetOwnership( true );

        var copy = new PropulsionDescription( propulsion, false );
        Assert.AreEqual( propulsion.PropulsionLineDescriptions.Count, copy.PropulsionLineDescriptions.Count );
    }
}
