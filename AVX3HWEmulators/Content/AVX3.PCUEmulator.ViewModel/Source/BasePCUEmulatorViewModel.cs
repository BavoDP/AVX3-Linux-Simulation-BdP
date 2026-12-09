using System;

using HamJet.HWEmulation.ViewModel;
using HamJet.IPC.NamedPipes;
using AVX3.HWEmulators.ViewModel;
using System.Collections.Generic;

namespace AVX3.PCUEmulator.ViewModel
{
    public class BasePCUEmulatorViewModel : HWEmulatorViewModel
    {
        private PipeClient _engineGearboxLoomClient;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BasePCUEmulatorViewModel()
        { }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainAMicro { get; protected set; }
        public MicroViewModel MainBMicro { get; protected set; }
        public MicroViewModel BackupMicro { get; protected set; }

        public LEDViewModel MainAGreenStatusLED { get; protected set; }
        public LEDViewModel MainARedStatusLED { get; protected set; }

        public LEDViewModel MainBGreenStatusLED { get; protected set; }
        public LEDViewModel MainBRedStatusLED { get; protected set; }

        public LEDViewModel BackupGreenStatusLED { get; protected set; }
        public LEDViewModel BackupRedStatusLED { get; protected set; }

        public USARTLinkViewModel MainAMainBUSARTLink { get; protected set; }
        public USARTLinkViewModel BackupMainAUSARTLink { get; protected set; }
        public USARTLinkViewModel BackupMainBUSARTLink { get; protected set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; protected set; }
        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; protected set; }
        public MicroAndInterfacesViewModel BackupMicroAndInterfaces { get; protected set; }

        public EngineInterfaceViewModel EngineInterface { get; protected set; }

        public GearboxInterfaceViewModel GearboxInterface { get; protected set; }

        public EmergencyDisengageInterfaceViewModel EmergencyDisengageInterface { get; protected set; }

        public KeySwitchInterfaceViewModel KeySwitchInterface { get; protected set; }

        public SharedGPIOInputViewModel InterlocksOverride { get; protected set; }

        public LCULocalControlViewModel LCULocalControl { get; protected set; }

        public PowerSupplyViewModel PowerSupply { get; protected set; }

        public SinkMultiplexerViewModel SinkMultiplexer { get; protected set; }

        public BaseGearboxActuatorViewModel GearboxActuator { get; protected set; }

        public LoomViewModel EngineGearboxLoom { get; private set; }

        protected void InitialisePCUmainMicros( string PCUUmainHALFilePath, UInt32 unitInstance )
        {
            this.MainAMicro = new MicroViewModel( PCUUmainHALFilePath, unitInstance, 0 );
            this.MainBMicro = new MicroViewModel( PCUUmainHALFilePath, unitInstance, 1 );
        }

        protected void InitialisePCUbackupMicro( string PCUbackupHALFilePath, UInt32 unitInstance )
        {
            this.BackupMicro = new MicroViewModel( PCUbackupHALFilePath, unitInstance, 0 );
        }

        protected void InitialiseLCULocalControl( string LCUmainHALFilePath, UInt32 unitInstance, string mainMicroUSART,
                                                  HWEmulatorViewModel parentViewModel, string guiDir = null, string uiPipename = null)
        {
            this.LCULocalControl = new LCULocalControlViewModel( unitInstance,
                                                                 LCUmainHALFilePath,
                                                                 this.MainAMicro.USART( mainMicroUSART ),
                                                                 this.MainBMicro.USART( mainMicroUSART ),
                                                                 guiDir,
                                                                 parentViewModel,
                                                                 uiPipename);
        }

        protected void ConnectEngineGearboxLoom( int location, List<LoomWire> unitSpecificLoomWires = null )
        {
            // Note that the AVX3 HWEmulators are Clients to the PLE HWEmulator's Server.
            if ( !OperatingSystem.IsWindows() )
            {
                throw new PlatformNotSupportedException( "PipeTransmissionMode is only supported on Windows OS." );
            }

            _engineGearboxLoomClient = new PipeClient( $"HJ.ENGB.{location}", readMode: System.IO.Pipes.PipeTransmissionMode.Message );

            this.EngineGearboxLoom = new LoomViewModel( _engineGearboxLoomClient, this.BuildLoomWires( unitSpecificLoomWires ) );

        }

        private List<LoomWire> BuildLoomWires( List<LoomWire> unitSpecificLoomWires = null )
        {
            var engineRunningWire = new LevelSinkWire( WireIdentifier.EngineRunning,
                                                       ( value ) => this.EngineInterface.EngineRunning.Set( value ) );

            var engineRPMWire = new PulseSinkWire( WireIdentifier.EngineRPM,
                                                   ( value ) => this.EngineInterface.Engine.Frequency = value );

            var gearboxDriveFeedbackWire = new LevelSinkWire( WireIdentifier.GearboxDriveFeedback,
                                                              ( value ) => this.GearboxInterface.DriveFeedback.Set( value ) );

            var gearboxNeutralFeedbackWire = new LevelSinkWire( WireIdentifier.GearboxNeutralFeedback,
                                                                ( value ) => this.GearboxInterface.NeutralFeedback.Set( value ) );

            var gearboxBackflushFeedbackWire = new LevelSinkWire( WireIdentifier.GearboxBackflushFeedback,
                                                                  ( value ) => this.GearboxInterface.BackflushFeedback.Set( value ) );

            var shiftInhibit1Wire = new LevelSinkWire( WireIdentifier.ShiftInhibit1,
                                                      ( value ) => this.GearboxInterface.ShiftInhibit1.Set( value ) );

            var shiftInhibit2Wire = new LevelSinkWire( WireIdentifier.ShiftInhibit2,
                                                      ( value ) => this.GearboxInterface.ShiftInhibit2.Set( value ) );

            var voltageThrottleWire = new VoltageSourceWire( WireIdentifier.VoltageThrottle, this.EngineInterface.PrimaryThrottle.Throttle,
                                                            () => this.EngineInterface.PrimaryThrottle.Throttle.AnalogueVoltageOutput );

            var currentThrottleWire = new CurrentSourceWire( WireIdentifier.CurrentThrottle, this.EngineInterface.PrimaryThrottle.Throttle,
                                                            () => this.EngineInterface.PrimaryThrottle.Throttle.AnalogueCurrentOutput );

            var gearboxDriveSolenoidWire = new LevelSourceWire( WireIdentifier.GearboxDriveSolenoid, this.GearboxActuator,
                                                                () => this.GearboxActuator.DriveSolenoid );

            var gearboxNeutralSolenoidWire = new LevelSourceWire( WireIdentifier.GearboxNeutralSolenoid, this.GearboxActuator,
                                                                  () => this.GearboxActuator.NeutralSolenoid );

            var gearboxBackflushSolenoidWire = new LevelSourceWire( WireIdentifier.GearboxBackflushSolenoid, this.GearboxActuator,
                                                                    () => this.GearboxActuator.BackflushSolenoid );

            var LoomWireList = new List<LoomWire>
            {
                engineRunningWire,
                engineRPMWire,
                gearboxDriveFeedbackWire,
                gearboxNeutralFeedbackWire,
                gearboxBackflushFeedbackWire,
                shiftInhibit1Wire,
                shiftInhibit2Wire,
                voltageThrottleWire,
                currentThrottleWire,
                gearboxDriveSolenoidWire,
                gearboxNeutralSolenoidWire,
                gearboxBackflushSolenoidWire
            };

            if ( unitSpecificLoomWires != null )
            {
                LoomWireList.AddRange( unitSpecificLoomWires );
            }

            return LoomWireList;
        }
    }
}
