using System;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class PGNBasedDataItemTests
{
    [TestMethod()]
    public void PgnBasedDataItemCoversEventBranches()
    {
        var item = new TestPGNBasedDataItem( null, 1234 );

        int succeeded = 0;
        int failed = 0;

        Assert.AreEqual( "1234", item.ToString() );

        item.OnRetrievalComplete( PGNBasedOperationResult.Successful );
        item.OnRetrievalComplete( PGNBasedOperationResult.FailedOther );

        item.RetrievalSucceededHandler += ( sender, args ) => succeeded++;
        item.RetrievalFailedHandler += ( sender, args ) => failed++;

        item.OnRetrievalComplete( PGNBasedOperationResult.Successful );
        item.OnRetrievalComplete( PGNBasedOperationResult.FailedProtocolTimeout );

        Assert.AreEqual( 1, succeeded );
        Assert.AreEqual( 1, failed );
        Assert.AreEqual( 2, item.SuccessCount );
        Assert.AreEqual( 2, item.FailureCount );
        Assert.AreEqual( PGNBasedOperationResult.FailedProtocolTimeout, item.LastFailure );
        Assert.IsFalse( item.AssignFromPG( null ) );
    }

    [TestMethod()]
    public void DefaultPgnBasedDataItemCoversBaseConstructorAndHandlers()
    {
        var pgn = new DefaultPGNBasedDataItem();

        pgn.HandleSuccess();
        pgn.HandleFailure( PGNBasedOperationResult.FailedOther );

        Assert.AreEqual( PGNBasedDataItem.PGNInvalid.ToString(), pgn.ToString() );
    }

    private class TestPGNBasedDataItem : PGNBasedDataItem
    {
        public TestPGNBasedDataItem( INode parent, uint pgn )
            : base( parent, pgn )
        {
        }

        public int SuccessCount { get; private set; }

        public int FailureCount { get; private set; }

        public PGNBasedOperationResult LastFailure { get; private set; }

        public override void HandleSuccess()
        {
            this.SuccessCount++;
        }

        public override void HandleFailure( PGNBasedOperationResult failureReason )
        {
            this.FailureCount++;
            this.LastFailure = failureReason;
        }

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            return false;
        }
    }

    private class DefaultPGNBasedDataItem : PGNBasedDataItem
    {
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            return false;
        }
    }
}
