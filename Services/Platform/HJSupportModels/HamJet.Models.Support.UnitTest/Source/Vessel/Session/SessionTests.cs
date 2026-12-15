using System;
using System.Reflection;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class SessionTests
{
    [TestMethod()]
    public void SessionLifecycleCoversStateBranches()
    {
        var session = new Session( "Base", TimeSpan.FromMilliseconds( 1000 ) );
        int modified = 0;
        session.SessionModifiedHandler += ( sender, args ) => modified++;

        Assert.IsTrue( session.IsNew );
        Assert.IsFalse( session.IsInProgress );
        Assert.IsTrue( session.RemainingTime.TotalMilliseconds > 0 );

        session.UpdateLastModified();
        session.Complete();
        Assert.AreEqual( 0, modified );

        session.Start();
        Assert.IsFalse( session.IsNew );
        Assert.IsTrue( session.IsInProgress );
        session.Start();

        session.UpdateLastModified();
        Assert.AreEqual( 1, modified );

        session.Complete();
        Assert.IsTrue( session.IsCompleted );
        Assert.AreEqual( 2, modified );
        session.Complete();

        session.Restart();
        Assert.IsTrue( session.IsInProgress );
        session.Restart();

        ModelCoverageTestHelpers.InvokePrivate( session, "Expire" );
        Assert.IsTrue( session.IsExpired );
        Assert.AreEqual( 3, modified );
        ModelCoverageTestHelpers.InvokePrivate( session, "Expire" );

        var noTimerSession = new Session( "NoTimer" );
        noTimerSession.Start();
        noTimerSession.UpdateLastModified();
        noTimerSession.Complete();
    }

    [TestMethod()]
    public void SessionExpiryCoversPrivateTimerBranches()
    {
        var newSession = new Session( "New" );
        ModelCoverageTestHelpers.InvokePrivate( newSession, "Expire" );

        var completedSession = new Session( "Completed" );
        completedSession.Start();
        completedSession.Complete();
        ModelCoverageTestHelpers.InvokePrivate( completedSession, "Expire" );

        var expiringSession = new Session( "Expiring" );
        int expired = 0;
        expiringSession.SessionExpiredHandler += ( sender, args ) => expired++;
        expiringSession.Start();
        expiringSession.GetType()
                       .GetMethod( "OnExpiryTimerElapsed", BindingFlags.Instance | BindingFlags.NonPublic )
                       .Invoke( expiringSession, new object[] { expiringSession, null } );
        Assert.AreEqual( 1, expired );

        var expiringWithoutHandler = new Session( "ExpiringWithoutHandler" );
        expiringWithoutHandler.Start();
        expiringWithoutHandler.GetType()
                              .GetMethod( "OnExpiryTimerElapsed", BindingFlags.Instance | BindingFlags.NonPublic )
                              .Invoke( expiringWithoutHandler, new object[] { expiringWithoutHandler, null } );
    }

    [TestMethod()]
    public void AdvancedControlSessionMeasurementRoutingCoversAllBranches()
    {
        var advanced = new AdvancedControlSetupSession();
        foreach ( ControlAllocationMethod method in Enum.GetValues( typeof( ControlAllocationMethod ) ) )
        {
            _ = advanced.GetSurgeThrustMeasurement( method );
            _ = advanced.GetSwayThrustMeasurement( method );
            _ = advanced.GetYawThrustMeasurement( method );
        }

        _ = advanced.GetGPSSoftwareVersionMeasurement( 0 );
        _ = advanced.GetGPSSoftwareVersionMeasurement( 1 );
        _ = advanced.GetGPSSoftwareVersionMeasurement( 2 );

        foreach ( VesselAxis axis in Enum.GetValues( typeof( VesselAxis ) ) )
        {
            _ = advanced.GetMaximumVelocityMeasurement( axis );
            _ = advanced.GetProportionalGainMeasurement( axis );
            _ = advanced.GetRateProportionalGainMeasurement( axis );
            _ = advanced.GetRateIntegralGainMeasurement( axis );
            _ = advanced.GetRateAntiWindupFactorMeasurement( axis );
        }

        ModelCoverageTestHelpers.InvokeResetMeasurements( advanced );
    }

    [TestMethod()]
    public void PropulsionLineSessionRoutingCoversAllBranches()
    {
        var session = new PropulsionLineSetupSession( PropulsionLineLocation.PortOuter );
        session.ThrottleOutputs.Add( new Measurement() );
        session.ShaftSpeeds.Add( new Measurement() );

        foreach ( JetAxis axis in Enum.GetValues( typeof( JetAxis ) ) )
        {
            _ = session.GetHighEndstopMeasurement( axis );
            _ = session.GetMidpointMeasurement( axis );
            _ = session.GetLinearMidpointMeasurement( axis );
            _ = session.GetLowEndstopMeasurement( axis );
            _ = session.GetPlusIDeadbandMeasurement( axis );
            _ = session.GetMinusIDeadbandMeasurement( axis );
        }

        _ = session.GetHighEndstopMeasurement( (JetAxis)999 );
        _ = session.GetMidpointMeasurement( (JetAxis)999 );
        _ = session.GetLinearMidpointMeasurement( (JetAxis)999 );
        _ = session.GetLowEndstopMeasurement( (JetAxis)999 );
        _ = session.GetPlusIDeadbandMeasurement( (JetAxis)999 );
        _ = session.GetMinusIDeadbandMeasurement( (JetAxis)999 );

        ModelCoverageTestHelpers.InvokeResetMeasurements( session );
    }

    [TestMethod()]
    public void OtherSessionTypesResetMeasurements()
    {
        var highSpeed = new HighSpeedAdvancedControlSetupSession();
        foreach ( VesselAxis axis in Enum.GetValues( typeof( VesselAxis ) ) )
        {
            _ = highSpeed.GetMaximumVelocityMeasurement( axis );
            _ = highSpeed.GetRateFeedforwardTargetBiasGainMeasurement( axis );
            _ = highSpeed.GetRateFeedforwardGainMeasurement( axis );
        }

        ModelCoverageTestHelpers.InvokeResetMeasurements( highSpeed );

        var threeAxis = new ThreeAxisControlSetupSession();
        ModelCoverageTestHelpers.InvokeResetMeasurements( threeAxis );

        var bowThruster = new BowThrusterSetupSession( "Bow", InputTarget.Port );
        ModelCoverageTestHelpers.InvokeResetMeasurements( bowThruster );
    }
}
