using System;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.VesselProjects;
using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class EnumHelperTests
{
    [TestMethod()]
    public void EnumHelpersCoverAllSwitchBranches()
    {
        foreach ( ControlSetConfiguration value in Enum.GetValues( typeof( ControlSetConfiguration ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Description() ) );
            Assert.IsTrue( ControlSetConfigurationHelper.ExpectedStandardControlSetCount( value ) >= 0 );
        }

        foreach ( VesselType value in Enum.GetValues( typeof( VesselType ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Description() ) );
        }

        foreach ( OperatingPositionConfiguration value in Enum.GetValues( typeof( OperatingPositionConfiguration ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Description() ) );
        }

        foreach ( IterationPhase value in Enum.GetValues( typeof( IterationPhase ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Description() ) );
        }

        foreach ( UnitsOfDisplacement value in Enum.GetValues( typeof( UnitsOfDisplacement ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Abreviation() ) );
        }

        foreach ( UnitsOfLength value in Enum.GetValues( typeof( UnitsOfLength ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Abreviation() ) );
        }

        foreach ( UnitsOfPower value in Enum.GetValues( typeof( UnitsOfPower ) ) )
        {
            Assert.IsFalse( string.IsNullOrEmpty( value.Abreviation() ) );
        }

        foreach ( WaterSalinity value in Enum.GetValues( typeof( WaterSalinity ) ) )
        {
            Assert.IsTrue( value.ToWaterDensity() > 0.0 );
        }

        Assert.Throws<NotImplementedException>( () => ( (UnitsOfDisplacement)999 ).Abreviation() );
        Assert.Throws<NotImplementedException>( () => ( (UnitsOfLength)999 ).Abreviation() );
        Assert.Throws<NotImplementedException>( () => ( (UnitsOfPower)999 ).Abreviation() );
        Assert.Throws<NotImplementedException>( () => ( (WaterSalinity)999 ).ToWaterDensity() );
        Assert.Throws<NullReferenceException>( () => ( (ControlSetConfiguration)999 ).Description() );
        Assert.Throws<NullReferenceException>( () => ( (OperatingPositionConfiguration)999 ).Description() );
    }
}
