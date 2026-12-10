using System;
using System.IO.Pipes;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewModel;
using System.Runtime.Versioning;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestPipeNameSelectorViewModel
    {
        private string _signaledSelectedPipeName;

        private NamedPipeServerStream _pipeServer1;
        private NamedPipeServerStream _pipeServer2;
        private NamedPipeServerStream _pipeServer3;
        private NamedPipeServerStream _pipeServer4;

        [TestCleanup]
        public void Teardown()
        {
            this.ClosePipeServer( _pipeServer1 );
            this.ClosePipeServer( _pipeServer2 );
            this.ClosePipeServer( _pipeServer3 );
            this.ClosePipeServer( _pipeServer4 );
        }

        [TestMethod]
        public void TestCreate()
        {
            var pipeNameSelector = new PipeNameSelectorViewModel( null );

            Assert.IsNotNull( pipeNameSelector.ChannelNames );
            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.IsNotEmpty(pipeNameSelector.ChannelNames);
            Assert.AreEqual( pipeNameSelector.Label, string.Empty );
            Assert.AreEqual( pipeNameSelector.SelectedChannelName, string.Empty );
        }

        [TestMethod]
        public void TestCreateWithLabel()
        {
            const string Label = "TestLabel";
            var pipeNameSelector = new PipeNameSelectorViewModel( null, label: Label );

            Assert.IsNotNull( pipeNameSelector.ChannelNames );
            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.IsNotEmpty(pipeNameSelector.ChannelNames);
            Assert.AreEqual(Label, pipeNameSelector.Label);
            Assert.AreEqual( pipeNameSelector.SelectedChannelName, string.Empty );
        }

        [TestMethod]
        [SupportedOSPlatform("windows")]
        public void TestCreateWithMatchablePreferredChannel()
        {
            const string Label = "TestLabel";
            const string PreferredCAN = "PipeTest2";

            // Create this pipe first so it will get selected at construction time
            _pipeServer2 = this.OpenPipeServer( "HJ.CAN" + PreferredCAN );

            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected, label: Label, preferredChannelName: PreferredCAN );

            Assert.IsNotNull( pipeNameSelector.ChannelNames );
            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.AreEqual( Label, pipeNameSelector.Label );

            Assert.AreEqual( "PipeTest2 (pipe)", pipeNameSelector.SelectedChannelName );
        }

        [TestMethod]
        [SupportedOSPlatform("windows")]
        public void TestCreateWithMatchablePreferredChannelExtraCANPrefix()
        {
            const string Label = "TestLabel";
            const string PreferredCAN = "PipeTest2";

            // Create this pipe first so it will get selected at construction time
            _pipeServer2 = this.OpenPipeServer( "HJ.CAN" + PreferredCAN );

            // Preferring "CANPipeTest2" still works...
            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected, label: Label, preferredChannelName: "CAN" + PreferredCAN );

            Assert.IsNotNull( pipeNameSelector.ChannelNames );
            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.AreEqual( Label, pipeNameSelector.Label );
            Assert.AreEqual( "PipeTest2 (pipe)", pipeNameSelector.SelectedChannelName );
        }

        [TestMethod]
        [SupportedOSPlatform( "windows" )]
        public void TestCreateWithMatchablePreferredPipeVerbatim()
        {
            const string Label = "TestLabel";
            const string PreferredCAN = "PipeTest2";

            // Create this pipe first so it will get selected at construction time
            _pipeServer2 = this.OpenPipeServer( "HJ.CAN" + PreferredCAN );

            // Preferring "PipeTest2 (pipe)" still works...
            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected, label: Label, preferredChannelName: PreferredCAN + " (pipe)" );

            Assert.IsNotNull( pipeNameSelector.ChannelNames );
            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.AreEqual( Label, pipeNameSelector.Label );

            Assert.AreEqual( "PipeTest2 (pipe)", pipeNameSelector.SelectedChannelName );
        }

        //
        //
        // PENDING: Test UDP Channels!!!
        // Including matching with Preferred Names...
        //
        //

        [TestMethod]
        public void TestSelectedPipeNameSet()
        {
            var pipeNameSelector = new PipeNameSelectorViewModel( null );

            pipeNameSelector.SelectedChannelName = "TestPipeName1234";

            Assert.IsNotNull( pipeNameSelector.SelectedChannelName );
            Assert.AreEqual("TestPipeName1234", pipeNameSelector.SelectedChannelName);
        }

        [TestMethod]
        public void TestPipeNameSelectedHandler()
        {
            _signaledSelectedPipeName = string.Empty;

            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected );

            pipeNameSelector.SelectedChannelName = "TestPipeName1234";

            Assert.AreEqual("TestPipeName1234", _signaledSelectedPipeName);
        }

        [TestMethod]
        public void TestUpdatePipeNamesWithNoNewPipes()
        {
            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected, label: "TestPipe" );

            int initialPipeNameCount = pipeNameSelector.ChannelNames.Count;

            pipeNameSelector.UpdateChannelNames();

            Assert.AreEqual( pipeNameSelector.ChannelNames.Count, initialPipeNameCount );
        }

        [TestMethod]
        [SupportedOSPlatform("windows")]
        public void TestUpdatePipeNamesWithNewPipes()
        {
            var pipeNameSelector = new PipeNameSelectorViewModel( OnPipeNameSelected, label: "TestPipe" );

            int initialPipeNameCount = pipeNameSelector.ChannelNames.Count;

            _pipeServer1 = this.OpenPipeServer( "HJ.CANPipeTest1" );
            _pipeServer2 = this.OpenPipeServer( "HJ.CANPipeTest2" );
            _pipeServer3 = this.OpenPipeServer( "HJ.CANPipeTest3" );
            _pipeServer4 = this.OpenPipeServer( "HJ.CANPipeTest4" );

            pipeNameSelector.UpdateChannelNames();

            Assert.AreEqual( pipeNameSelector.ChannelNames.Count, initialPipeNameCount + 4 );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        [SupportedOSPlatform("windows")]
        private NamedPipeServerStream OpenPipeServer( string pipeName )
        {
             return new NamedPipeServerStream( pipeName, PipeDirection.InOut, 1,
                                               PipeTransmissionMode.Message,
                                               PipeOptions.Asynchronous );
        }

        private void ClosePipeServer( NamedPipeServerStream pipeServer )
        {
            if ( pipeServer != null )
            {
                pipeServer.Close();
                pipeServer.Dispose();
            }
        }

        private void OnPipeNameSelected( object sender, ChannelNameSelectedArgs args )
        {
            _signaledSelectedPipeName = args.ChannelName;
        }
    }
}
