using System.Xml.Serialization;
using System.Configuration;

using HamJet.Models.Support;

namespace HamJet.Models.Simulation
{
    public class PathDataValue
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PathDataValue()
            : base()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Value" )]
        public string Value { get; set; }
    }

    public class SimProgramFolder : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SimProgramFolder()
        {
        }

        public SimProgramFolder( string name,
                                 PathDataValue deploymentLocationPath,
                                 PathDataValue workingPath,
                                 bool syncSubFolders = false )
        {
            this.Name = name;
            this.DeploymentLocationPath = deploymentLocationPath;
            this.WorkingPath = workingPath;
            this.SyncSubfolders = new BooleanDataValue( syncSubFolders );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Name" )]
        public string Name { get; set; }

        [XmlElement( "DeploymentLocationPath" )]
        public PathDataValue DeploymentLocationPath { get; set; }

        [XmlElement( "WorkingPath" )]
        public PathDataValue WorkingPath { get; set; }

        [XmlElement( "SyncSubfolders" )]
        public BooleanDataValue SyncSubfolders { get; set; }
    }

    public class VesselSimEnvironment : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselSimEnvironment()
        {
            this.NodeApps = new SimProgramFolder( "NodeApps",
                                                  new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultNodeAppsDeploymentLocationPath"] },
                                                  new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultNodeAppsWorkingPath"] },
                                                  System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncNodeAppsSubfolders"] ) );

            this.HWEmulators = new SimProgramFolder( "HWEmulators",
                                                     new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultHWEmulatorsDeploymentLocationPath"] },
                                                     new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultHWEmulatorsWorkingPath"] },
                                                     System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncHWEmulatorsSubfolders"] ) );

            this.PLE = new SimProgramFolder( "PLE",
                                             new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultPLEDeploymentLocationPath"] },
                                             new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultPLEWorkingPath"] },
                                             System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncPLESubfolders"] ) );

            this.PLEHWEmulator = new SimProgramFolder( "PLEHWEmulator",
                                                       new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultPLEHWEmulatorDeploymentLocationPath"] },
                                                       new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultPLEHWEmulatorWorkingPath"] },
                                                       System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncPLEHWEmulatorSubfolders"] ) );

            this.CANBusEmulator = new SimProgramFolder( "CANBusEmulator",
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultCANBusEmulatorDeploymentLocationPath"] },
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultCANBusEmulatorWorkingPath"] },
                                                        System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncCANBusEmulatorSubfolders"] ) );

            this.ElectricalSystemEmulator = new SimProgramFolder( "ElectricalSystemEmulator",
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultElectricalSystemEmulatorDeploymentLocationPath"] },
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultElectricalSystemEmulatorWorkingPath"] },
                                                        System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultElectricalSystemEmulatorSubfolders"] ) );

            this.SystecCANAdapter = new SimProgramFolder( "SystecCANAdapter",
                                                          new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultSystecCANAdapterDeploymentLocationPath"] },
                                                          new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultSystecCANAdapterWorkingPath"] },
                                                          System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncSystecCANAdapterSubfolders"] ) );

            this.FieldSupport = new SimProgramFolder( "FieldSupport",
                                                      new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultFieldSupportDeploymentLocationPath"] },
                                                      new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultFieldSupportWorkingPath"] },
                                                      System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncFieldSupportSubfolders"] ) );

            this.NetWatcher = new SimProgramFolder( "NetWatcher",
                                                    new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultNetWatcherDeploymentLocationPath"] },
                                                    new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultNetWatcherWorkingPath"] },
                                                    System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncNetWatcherSubfolders"] ) );

            this.CANLogger = new SimProgramFolder( "CANLogger",
                                                   new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultCANLoggerDeploymentLocationPath"] },
                                                   new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultCANLoggerWorkingPath"] },
                                                   System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncCANLoggerSubfolders"] ) );

            this.VesselEmulator = new SimProgramFolder( "VesselEmulator",
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultVesselEmulatorDeploymentLocationPath"] },
                                                        new PathDataValue { Value = ConfigurationManager.AppSettings[$"DefaultVesselEmulatorWorkingPath"] },
                                                        System.Convert.ToBoolean( ConfigurationManager.AppSettings[$"DefaultSyncVesselEmulatorSubfolders"] ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("NodeApps")]
        public SimProgramFolder NodeApps { get; set; }

        [XmlElement( "HWEmulators" )]
        public SimProgramFolder HWEmulators { get; set; }

        [XmlElement( "PLE" )]
        public SimProgramFolder PLE { get; set; }

        [XmlElement( "PLEHWEmulator" )]
        public SimProgramFolder PLEHWEmulator { get; set; }

        [XmlElement( "CANBusEmulator" )]
        public SimProgramFolder CANBusEmulator { get; set; }

        [XmlElement( "ElectricalSystemEmulator" )]
        public SimProgramFolder ElectricalSystemEmulator { get; set; }

        [XmlElement( "SystecCANAdapter" )]
        public SimProgramFolder SystecCANAdapter { get; set; }

        [XmlElement( "FieldSupport" )]
        public SimProgramFolder FieldSupport { get; set; }

        [XmlElement( "NetWatcher" )]
        public SimProgramFolder NetWatcher { get; set; }

        [XmlElement( "CANLogger" )]
        public SimProgramFolder CANLogger { get; set; }

        [XmlElement( "VesselEmulator" )]
        public SimProgramFolder VesselEmulator { get; set; }
    }
}
