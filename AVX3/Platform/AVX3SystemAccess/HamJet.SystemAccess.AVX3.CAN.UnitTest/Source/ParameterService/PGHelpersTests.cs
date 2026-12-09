using System.IO;
using System.Linq;
using System.Collections.Generic;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Protocols.AVX3Protocol;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

namespace HamJet.SystemAccess.AVX3.UnitTest
{
    [TestClass()]
    public class PGHelperTests
    {
        [TestInitialize]
        public void Initialize()
        {
            //Notify.Initialise( "RepositoryServiceTests", SupportRepositoryTestHelpers.UnitTestLogsFolderPath );
        }

        [TestCleanup]
        public void Cleanup()
        {
            //Notify.Stop();
        }

        [TestMethod()]
        public void TestFieldStringSimple()
        {
            {
                var pg = new ElectricMachineOutput( new PowerUltraHighBipolar( 91 ), new TorqueBipolar( TorqueBipolar.Values.NotFitted ),
                                                    new RPMBipolar( -700.0 ), PropulsionLineLocation.PortInner, ElectricMachineMode.RPM );

                Assert.AreEqual( "91", PGHelpers.FieldString( pg, ElectricMachineOutput.PowerMetadata ) );
                Assert.AreEqual( "NotFitted", PGHelpers.FieldString( pg, ElectricMachineOutput.TorqueMetadata ) );
                Assert.AreEqual( "-700", PGHelpers.FieldString( pg, ElectricMachineOutput.RPMMetadata ) );
                Assert.AreEqual( "PortInner", PGHelpers.FieldString( pg, ElectricMachineOutput.LocationMetadata ) );
                Assert.AreEqual( "RPM", PGHelpers.FieldString( pg, ElectricMachineOutput.ModeMetadata ) );
            }

            {
                var pg = new ControlSync( 12, new AreaIndex( 1 ), new ControlStationIndex( 2 ), new OperatingPositionIndex( 3 ),
                                          new ControlSetIndex( 4 ), true, false, true, true, true, ControlMode.HeadingAndSurgeThrust,
                                          ControlAction.Holding, ControlMethod.DirectSurface, VesselPowerMode.Boost, 0, true, ControlSetType.None,
                                          false, false, 0 );

                Assert.AreEqual( "12", PGHelpers.FieldString( pg, ControlSync.CountMetadata ) );
                Assert.AreEqual( "1", PGHelpers.FieldString( pg, ControlSync.InControlAreaMetadata ) );
                Assert.AreEqual( "True", PGHelpers.FieldString( pg, ControlSync.LockedMetadata ) );
                Assert.AreEqual( "False", PGHelpers.FieldString( pg, ControlSync.AutopilotInControlMetadata ) );
                Assert.AreEqual( "0", PGHelpers.FieldString( pg, ControlSync.PowerModeSequenceMetadata ) );
            }

        }

        [TestMethod()]
        public void TestFieldStringIPAddress()
        {
            var pg = new EthernetInterface();
            pg.IPAddress.Address0 = 192;
            pg.IPAddress.Address1 = 168;
            pg.IPAddress.Address2 = 1;
            pg.IPAddress.Address3 = 0;

            Assert.AreEqual( "192.168.1.0", PGHelpers.FieldString( pg, EthernetInterface.IPAddressMetadata ) );
        }

        [TestMethod()]
        public void TestFieldStringIPAddressArray()
        {
            var pg = new ElectricalControlSystem();
            pg.IPAddress[0].Address0 = 192;
            pg.IPAddress[0].Address1 = 168;
            pg.IPAddress[0].Address2 = 1;
            pg.IPAddress[0].Address3 = 0;

            pg.IPAddress[1].Address0 = 10;
            pg.IPAddress[1].Address1 = 1;
            pg.IPAddress[1].Address2 = 2;
            pg.IPAddress[1].Address3 = 3;

            Assert.AreEqual( "192.168.1.0,10.1.2.3", PGHelpers.FieldString( pg, EthernetInterface.IPAddressMetadata ) );
        }

        [TestMethod()]
        public void TestFieldStringNumericArray()
        {
            var pg = new ControlInput();
            pg.Position[0].Value = 10.005;
            pg.Position[1].Value = -0.105;
            pg.Position[2].SerialisedValue = "NotFitted";

            Assert.AreEqual( "10.005,-0.105,NotFitted", PGHelpers.FieldString( pg, ControlInput.PositionMetadata ) );
        }
    }
}
