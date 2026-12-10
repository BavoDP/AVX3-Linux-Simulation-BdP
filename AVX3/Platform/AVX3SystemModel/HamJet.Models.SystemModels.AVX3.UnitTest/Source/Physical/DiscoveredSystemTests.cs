using System.Collections.Generic;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3.UnitTest
{
    [TestClass]
    public class DiscoveredSystemTests
    {
        [TestMethod()]
        public void FirstVisiblePropulsionControllerNodesHandledWhenTwoCCUsShareAPropulsionLineLocation()
        {
            var discoveredSystem = new DiscoveredSystem();

            // A default DiscoveredSystem has no VCUs, so it is treated as a combined control system
            // and FirstVisiblePropulsionControllerNodes is built from the CCU collection.
            Assert.IsTrue( discoveredSystem.UsesCombinedControl );

            discoveredSystem.CCUs.AddUnit( CreateVisibleCCU( 1, PropulsionLineLocation.PortOuter ) );
            discoveredSystem.CCUs.AddUnit( CreateVisibleCCU( 2, PropulsionLineLocation.PortOuter ) );

            Assert.AreEqual( 2, discoveredSystem.CCUs.Count );

            Dictionary<PropulsionLineLocation, DiscoveredNode> nodes = discoveredSystem.FirstVisiblePropulsionControllerNodes;

            Assert.IsNotNull( nodes );
            Assert.AreEqual( 1, nodes.Count );
        }

        [TestMethod()]
        public void FirstVisiblePropulsionControllerNodesReturnsOneEntryPerDistinctPropulsionLineLocation()
        {
            var discoveredSystem = new DiscoveredSystem();

            var portCCU = CreateVisibleCCU( 1, PropulsionLineLocation.PortOuter );
            var starboardCCU = CreateVisibleCCU( 2, PropulsionLineLocation.StarboardOuter );

            discoveredSystem.CCUs.AddUnit( portCCU );
            discoveredSystem.CCUs.AddUnit( starboardCCU );

            var firstVisiblePropulsionControllerNodes = discoveredSystem.FirstVisiblePropulsionControllerNodes;

            Assert.AreEqual( 2, firstVisiblePropulsionControllerNodes.Count );
            Assert.AreSame( portCCU.ControlNodeA, firstVisiblePropulsionControllerNodes[PropulsionLineLocation.PortOuter] );
            Assert.AreSame( starboardCCU.ControlNodeA, firstVisiblePropulsionControllerNodes[PropulsionLineLocation.StarboardOuter] );
        }

        // Nodes that are not visible on either network must not be added, so duplicate
        // locations on invisible CCUs must not throw.
        [TestMethod()]
        public void FirstVisiblePropulsionControllerNodesIgnoresCCUsThatAreNotVisible()
        {
            var discoveredSystem = new DiscoveredSystem();

            discoveredSystem.CCUs.AddUnit( CreateCCU( 1, PropulsionLineLocation.PortOuter, isVisible: false ) );
            discoveredSystem.CCUs.AddUnit( CreateCCU( 2, PropulsionLineLocation.PortOuter, isVisible: false ) );

            var firstVisiblePropulsionControllerNodes = discoveredSystem.FirstVisiblePropulsionControllerNodes;

            Assert.AreEqual( 0, firstVisiblePropulsionControllerNodes.Count );
        }

        // CCUs with an unknown location are skipped, so they cannot collide with each other.
        [TestMethod()]
        public void FirstVisiblePropulsionControllerNodesIgnoresCCUsWithUnknownLocation()
        {
            var discoveredSystem = new DiscoveredSystem();

            discoveredSystem.CCUs.AddUnit( CreateVisibleCCU( 1, PropulsionLineLocation.Unknown ) );
            discoveredSystem.CCUs.AddUnit( CreateVisibleCCU( 2, PropulsionLineLocation.Unknown ) );

            var firstVisiblePropulsionControllerNodes = discoveredSystem.FirstVisiblePropulsionControllerNodes;

            Assert.AreEqual( 0, firstVisiblePropulsionControllerNodes.Count );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static DiscoveredCCU CreateVisibleCCU( uint unitGUID, PropulsionLineLocation propulsionLineLocation )
        {
            return CreateCCU( unitGUID, propulsionLineLocation, isVisible: true );
        }

        private static DiscoveredCCU CreateCCU( uint unitGUID, PropulsionLineLocation propulsionLineLocation, bool isVisible )
        {
            var discoveredCCU = new DiscoveredCCU
            {
                UnitGUID = unitGUID,
                ControlNodeA = new CCUControlNode(),
                ControlNodeB = new CCUControlNode()
            };

            discoveredCCU.ControlNodeA.Unit = discoveredCCU;
            discoveredCCU.ControlNodeB.Unit = discoveredCCU;

            discoveredCCU.ControlNodeA.PropulsionLineLocation.Value = propulsionLineLocation;
            discoveredCCU.ControlNodeB.PropulsionLineLocation.Value = propulsionLineLocation;

            discoveredCCU.ControlNodeA.Network0Interface.IsVisibleOnNetwork.Value = isVisible;
            discoveredCCU.ControlNodeB.Network0Interface.IsVisibleOnNetwork.Value = isVisible;

            return discoveredCCU;
        }
    }
}
