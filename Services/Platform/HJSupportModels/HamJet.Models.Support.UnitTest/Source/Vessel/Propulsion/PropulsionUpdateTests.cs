using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class PropulsionUpdateTests
{
    [TestMethod()]
    public void PropulsionUpdateMethodsCoverNestedAssignments()
    {
        var engineSource = new EngineDescription();
        engineSource.Make.Value = "EngineMake";
        engineSource.Model.Value = "EngineModel";
        engineSource.MaximumPower.Power.Value = 100;
        engineSource.MaximumPower.RPM.Value = 2000;
        engineSource.ContinuousPower.Power.Value = 90;
        engineSource.ContinuousPower.RPM.Value = 1800;
        engineSource.IdleRPM.Value = 700;
        engineSource.RatingType.Value = RatingType.NettShaftPower;

        var engineTarget = new EngineDescription();
        engineTarget.UpdateFrom( engineSource );
        engineTarget.SetOwnership( false );
        _ = new EngineDescription( engineTarget, true );

        var gearboxSource = new GearboxDescription();
        gearboxSource.IsFitted.Value = true;
        gearboxSource.Make.Value = "GearMake";
        gearboxSource.Model.Value = "GearModel";
        gearboxSource.Ratio.Value = 2.5;
        gearboxSource.Efficiency.Value = 95;

        var gearboxTarget = new GearboxDescription();
        gearboxTarget.UpdateFrom( gearboxSource );
        gearboxTarget.SetOwnership( true );
        _ = new GearboxDescription( gearboxTarget, false );

        var jetSource = new JetDescription();
        jetSource.DistanceBelowWaterline.Value = 1.25;

        var jetTarget = new JetDescription();
        jetTarget.UpdateFrom( jetSource );
        jetTarget.SetOwnership( true );
        _ = new JetDescription( jetTarget, false );

        var lineSource = new PropulsionLineDescription();
        lineSource.EngineDescription = engineSource;
        lineSource.GearboxDescription = gearboxSource;
        lineSource.JetDescription = jetSource;

        var lineTarget = new PropulsionLineDescription();
        lineTarget.UpdateFrom( lineSource );
        lineTarget.SetOwnership( false );
        _ = new PropulsionLineDescription( lineTarget, true );

        _ = new JetSerialNumber( HamJet.Types.HJTypes.PropulsionLineLocation.StarboardOuter );
    }
}
