using System;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class SystemLogFileSummaryTests
{
    [TestMethod()]
    public void SystemLogFileSummaryCoversStatusAndNameBranches()
    {
        DateTime modified = new DateTime( 2026, 6, 15, 1, 2, 3, DateTimeKind.Utc );
        var unavailable = ModelCoverageTestHelpers.CreateLog( "Events-20260615010203.1", 0, 0 );
        var pending = ModelCoverageTestHelpers.CreateLog( "FullCANTrace-20260615010203.2", 10, 0 );
        var triggered = ModelCoverageTestHelpers.CreateLog( "CANTrace-20260615010203.gz.3", 10, 0 );
        var temporary = ModelCoverageTestHelpers.CreateLog( "CANTrace-20260615010203.gz", 10, 0 );
        var other = ModelCoverageTestHelpers.CreateLog( "SDUDisplay-20260615010203.4", 10, 10 );
        var fromRepo = new SystemLogFileSummary( "repo", "SDU", "", 10, "Other-20260615010203-bz2-5-20260615020304.txt", 10, modified );

        Assert.AreEqual( CaptureStatus.Unavailable, unavailable.Status );
        Assert.AreEqual( SystemLogFileType.FullTrace, pending.LogType );
        Assert.IsTrue( pending.IsCANTrace );
        Assert.AreEqual( SystemLogFileType.TriggeredTrace, triggered.LogType );
        Assert.IsTrue( triggered.IsCompressed );
        Assert.IsFalse( triggered.IsTemporary );
        Assert.IsTrue( temporary.IsTemporary );
        Assert.AreEqual( "SDUDisplay_4", other.Key );
        Assert.AreEqual( "Other_5", fromRepo.Key );
        Assert.AreEqual( new DateTime( 2026, 6, 15, 2, 3, 4 ), fromRepo.SavedInRepoTimestamp );

        pending.IsQueued = true;
        Assert.AreEqual( CaptureStatus.CapturePending, pending.Status );
        pending.IsQueued = false;

        pending.OnSDUProgressUpdate( this, new ProgressUpdateArgs( 50 ) );
        Assert.AreEqual( CaptureStatus.BeingCaptured, pending.Status );
        pending.OnSDUProgressUpdate( this, new ProgressUpdateArgs( 100 ) );
        Assert.AreEqual( CaptureStatus.NeedsCapture, pending.Status );
        pending.CapturedSize = 4;
        Assert.AreEqual( CaptureStatus.PartiallyCaptured, pending.Status );
        pending.CapturedSize = 10;
        pending.IsBeingSplit = true;
        Assert.AreEqual( CaptureStatus.BeingSplit, pending.Status );
        pending.IsBeingSplit = false;
        Assert.AreEqual( CaptureStatus.IsCaptured, pending.Status );
        pending.IsMissing = true;
        Assert.AreEqual( CaptureStatus.Unavailable, pending.Status );

        int cancelled = 0;
        pending.CaptureCancelledHandler += ( sender, args ) => cancelled++;
        pending.CancelCapture();
        Assert.AreEqual( 1, cancelled );

        var compressedUpdate = ModelCoverageTestHelpers.CreateLog( "FullCANTrace-20260615010203.bz2.2", 10, 10 );
        pending.UpdateFrom( compressedUpdate );
        Assert.IsTrue( pending.IsCompressed );
        Assert.AreEqual( compressedUpdate.RepoFileName, pending.RepoFileName );
    }

    [TestMethod()]
    public void SystemLogFileSummaryCoversRepoNameAndSessionEdgeBranches()
    {
        var generatedRepoName = new SystemLogFileSummary( "repo", "SDU", "Events-20260615010203.7", 10, "", 0, DateTime.UtcNow );
        Assert.IsFalse( string.IsNullOrEmpty( generatedRepoName.RepoFileName ) );
        Assert.IsTrue( new SystemLogFileSummary( "repo", "SDU", "Events-20260615010203.bz2", 10, "", 0, DateTime.UtcNow ).IsTemporary );

        var fromSimpleRepo = new SystemLogFileSummary( "repo", "SDU", "", 10, "Events-20260615010203-8-20260615020304.bin", 10, DateTime.UtcNow );
        var fromGzRepo = new SystemLogFileSummary( "repo", "SDU", "", 10, "Events-20260615010203-gz-8-20260615020304.bin", 10, DateTime.UtcNow );
        Assert.AreEqual( "Events_8", fromSimpleRepo.Key );
        Assert.AreEqual( "Events_8", fromGzRepo.Key );
        Assert.IsFalse( fromSimpleRepo.IsCANTrace );
        Assert.IsTrue( ModelCoverageTestHelpers.CreateLog( "CANTrace-20260615010203.9", 10, 10 ).IsCANTrace );
        Assert.AreEqual( CaptureStatus.IsCaptured, fromSimpleRepo.Status );

        fromSimpleRepo.CancelCapture();
        fromSimpleRepo.UpdateFrom( ModelCoverageTestHelpers.CreateLog( "Events-20260615010203.8", 10, 10 ) );
        var compressedOriginal = ModelCoverageTestHelpers.CreateLog( "Events-20260615010203.gz.8", 10, 10 );
        compressedOriginal.UpdateFrom( ModelCoverageTestHelpers.CreateLog( "Events-20260615010203.gz.8", 10, 10 ) );
    }

    [TestMethod()]
    public void CollectionAddsUniqueLogFilesAndRaisesEvent()
    {
        var log = ModelCoverageTestHelpers.CreateLog( "FullCANTrace-20260615010203.2", 10, 0 );
        var collection = new CollectionOfSystemLogFileSummary();
        int added = 0;

        collection.SystemLogFileSummaryAddedHandler += ( sender, args ) => added++;
        collection.AddLogFile( log );
        collection.AddLogFile( log );

        Assert.AreEqual( 1, added );
        Assert.AreEqual( 1, collection.Count );
    }
}
