using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.Protocols.IPCProtocol;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using AVX3.HWEmulators.ViewModel;
using HamJet.IPC.NamedPipes;
using HamJet.IPC;
using HamJet.Types.HJTypes;
using System.Collections.Generic;

namespace AVX3.JCUEmulator.ViewModel
{
    public class JCUEmulatorViewModel : HWEmulatorViewModel
    {
        private PipeClient _jetLoomClient;
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JCUEmulatorViewModel( string uiPipeName, UInt32 unitInstance, int location,
                                     bool steeringFitted, bool reverseFitted,
                                     int jhpu_lvlInitial, int jhpu_tempInitial,
                                     int mon_flex_12vInitial, int mon_sns_5vInitial,
                                     int brng_lvlInitial,
                                     int flex_resInitial, int flex_4to20maInitial,
                                     uint jetShaftFeatureCount )
        {
            string JCUmainHALFilePath = base.GetHALFilePath( "JCUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( JCUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenJetBusStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedJetBusStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Jet Bus A", this.MainAGreenJetBusStatusLED, this.MainARedJetBusStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_12V", this.MainAMicro.ADCChannel( "ADC1", "MON_12V" ), 19.8, 3.3, 4700, 1000 ) );

                this.MainBMicro = new MicroViewModel( JCUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenJetBusStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedJetBusStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Jet Bus B", this.MainBGreenJetBusStatusLED, this.MainBRedJetBusStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_12V", this.MainBMicro.ADCChannel( "ADC1", "MON_12V" ), 19.8, 3.3, 4700, 1000 ) );

                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOE", "MUX_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOE", "MUX_MON" ),
                                                                     this.MainAMicro.IOPin( "GPIOE", "MUX_NOREQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOA", "MICRO_RX" ),
                                                                     this.MainAMicro.IOPin( "GPIOA", "MICRO_TX" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "MUX_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "MUX_MON" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "MUX_NOREQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOA", "MICRO_RX" ),
                                                                     this.MainBMicro.IOPin( "GPIOA", "MICRO_TX" ) );

                // Jet Location Lamp
                this.BlueOuterLocationLED = new DualLEDSinkViewModel( LEDColour.Blue,
                                                                  this.SinkMultiplexer,
                                                                  this.MainAMicro.IOPin( "GPIOC", "OUTLEDBLUE" ),
                                                                  this.MainBMicro.IOPin( "GPIOC", "OUTLEDBLUE" ) );

                this.WhiteOuterLocationLED = new DualLEDSinkViewModel( LEDColour.White,
                                                                   this.SinkMultiplexer,
                                                                   this.MainAMicro.IOPin( "GPIOC", "OUTLEDWHITE" ),
                                                                   this.MainBMicro.IOPin( "GPIOC", "OUTLEDWHITE" ) );

                this.BlueInnerLocationLED = new DualLEDSinkViewModel( LEDColour.Blue,
                                                                   this.SinkMultiplexer,
                                                                   this.MainAMicro.IOPin( "GPIOC", "INLEDBLUE" ),
                                                                   this.MainBMicro.IOPin( "GPIOC", "INLEDBLUE" ) );

                this.WhiteInnerLocationLED = new DualLEDSinkViewModel( LEDColour.White,
                                                                   this.SinkMultiplexer,
                                                                   this.MainAMicro.IOPin( "GPIOC", "INLEDWHITE" ),
                                                                   this.MainBMicro.IOPin( "GPIOC", "INLEDWHITE" ) );

                // Steering Nozzle Axis
                this.SteeringNozzleAxis = new HydraulicAxisViewModel( "Steering Nozzle", steeringFitted,
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.ConstantCurrentChannel( "SOL", "STR_STBD" ),
                                                                       this.MainBMicro.ConstantCurrentChannel( "SOL", "STR_STBD" ),
                                                                       this.MainAMicro.ConstantCurrentChannel( "SOL", "STR_PORT" ),
                                                                       this.MainBMicro.ConstantCurrentChannel( "SOL", "STR_PORT" ),
                                                                       this.MainAMicro.ADCChannel( "ADC3", "STR" ),
                                                                       this.MainBMicro.ADCChannel( "ADC3", "STR" ),
                                                                       this.MainAMicro.ADCChannel( "ADC3", "MON_POS_5V" ),
                                                                       this.MainBMicro.ADCChannel( "ADC3", "MON_POS_5V" ),
                                                                       // These are correct at the time of writing - if we ever need to support
                                                                       // multiple board revisions we should add `AVX3MemoryStructures` to the
                                                                       // Platform and read these directly from the 'JCUmainEnvironmentHardwareTable.xml'
                                                                       10000, 15000 );

                // Reverse Duct Axis
                this.ReverseDuctAxis = new HydraulicAxisViewModel( "Reverse Duct", reverseFitted,
                                                                    this.SinkMultiplexer,
                                                                    this.MainAMicro.ConstantCurrentChannel( "SOL", "REV_UP" ),
                                                                    this.MainBMicro.ConstantCurrentChannel( "SOL", "REV_UP" ),
                                                                    this.MainAMicro.ConstantCurrentChannel( "SOL", "REV_DN" ),
                                                                    this.MainBMicro.ConstantCurrentChannel( "SOL", "REV_DN" ),
                                                                    this.MainAMicro.ADCChannel( "ADC3", "REV" ),
                                                                    this.MainBMicro.ADCChannel( "ADC3", "REV" ),
                                                                    this.MainAMicro.ADCChannel( "ADC3", "MON_POS_5V" ),
                                                                    this.MainBMicro.ADCChannel( "ADC3", "MON_POS_5V" ),
                                                                    // These are correct at the time of writing - if we ever need to support
                                                                    // multiple board revisions we should add `AVX3MemoryStructures` to the
                                                                    // Platform and read these directly from the 'JCUmainEnvironmentHardwareTable.xml'
                                                                    10000, 15000 );

                this.Shaft = new ShaftViewModel( "JetShaftRPM",
                                                 this.MainAMicro.CaptureChannel( "TIM1", "RPM_PRSR" ),
                                                 this.MainBMicro.CaptureChannel( "TIM1", "RPM_PRSR" ),
                                                 jetShaftFeatureCount );

                this.JetSensorInterface = new JetSensorInterfaceViewModel( "HydraulicPressureUnit",
                     this.MainAMicro.ADCChannel( "ADC2", "JHPU_LVL" ), this.MainBMicro.ADCChannel( "ADC2", "JHPU_LVL" ), jhpu_lvlInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "JHPU_TEMP" ), this.MainBMicro.ADCChannel( "ADC2", "JHPU_TEMP" ), jhpu_tempInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "MON_FLEX_12V" ), this.MainBMicro.ADCChannel( "ADC2", "MON_FLEX_12V" ), mon_flex_12vInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "MON_SNS_5V" ), this.MainBMicro.ADCChannel( "ADC2", "MON_SNS_5V" ), mon_sns_5vInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "BRNG_LVL" ), this.MainBMicro.ADCChannel( "ADC2", "BRNG_LVL" ), brng_lvlInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "FLEX_RES" ), this.MainBMicro.ADCChannel( "ADC2", "FLEX_RES" ), flex_resInitial,
                     this.MainAMicro.ADCChannel( "ADC2", "FLEX_4TO20MA" ), this.MainBMicro.ADCChannel( "ADC2", "FLEX_4TO20MA" ), flex_4to20maInitial );

                // Note that the AVX3 HWEmulators are Clients to the PLE HWEmulator's Server.

                if ( !OperatingSystem.IsWindows() )
                {
                    throw new PlatformNotSupportedException( "PipeTransmissionMode is only supported on Windows OS." );
                }

                _jetLoomClient = new PipeClient( $"HJ.Jet.{location}", readMode: System.IO.Pipes.PipeTransmissionMode.Message );

                var jetLoomWires = new List<LoomWire>();
                if ( steeringFitted )
                {
                    // Steering/Bearing/Shaft Speed
                    // PENDING: Hook up Bearing Sensors and remove from View
                    jetLoomWires.AddRange( new List<LoomWire>
                    {
                        new VoltageSinkWire( WireIdentifier.SteeringFeedbackA,
                                             ( value ) => this.SteeringNozzleAxis.Axis.SensorA.InputVoltage = value ),
                        new VoltageSinkWire( WireIdentifier.SteeringFeedbackB,
                                             ( value ) => this.SteeringNozzleAxis.Axis.SensorB.InputVoltage = value ),

                        new CurrentSourceWire( WireIdentifier.SteeringPortSolenoid, this.SteeringNozzleAxis.SolenoidMinus,
                                               () => this.SteeringNozzleAxis.SolenoidMinus.Current ),
                        new CurrentSourceWire( WireIdentifier.SteeringStbdSolenoid, this.SteeringNozzleAxis.SolenoidPlus,
                                               () => this.SteeringNozzleAxis.SolenoidPlus.Current ),

                        new PulseSinkWire( WireIdentifier.JetShaftRPM,
                                           (value) => this.Shaft.Frequency = value ),
                    } );
                }

                if ( reverseFitted )
                {
                    // Reverse/Hydraulic
                    // PENDING: Hook up Hydraulic Sensors and remove from View
                    jetLoomWires.AddRange( new List<LoomWire>
                    {

                        new VoltageSinkWire( WireIdentifier.ReverseFeedbackA,
                                             ( value ) => this.ReverseDuctAxis.Axis.SensorA.InputVoltage = value ),
                        new VoltageSinkWire( WireIdentifier.ReverseFeedbackB,
                                             ( value ) => this.ReverseDuctAxis.Axis.SensorB.InputVoltage = value ),

                        new CurrentSourceWire( WireIdentifier.ReverseDownSolenoid, this.ReverseDuctAxis.SolenoidMinus,
                                               () => this.ReverseDuctAxis.SolenoidMinus.Current ),
                        new CurrentSourceWire( WireIdentifier.ReverseUpSolenoid, this.ReverseDuctAxis.SolenoidPlus,
                                               () => this.ReverseDuctAxis.SolenoidPlus.Current )
                    } );
                }

                this.JetLoom = new LoomViewModel( _jetLoomClient, jetLoomWires );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_JHPU_LVL, this.JetSensorInterface.JHPU_LVL );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_JHPU_TEMP, this.JetSensorInterface.JHPU_TEMP );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_MON_FLEX_12V, this.JetSensorInterface.MON_FLEX_12V);
                _inputManager.Register( AutomationIdentifier.AnalogueInput_MON_SNS_5V, this.JetSensorInterface.MON_SNS_5V );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_BRNG_LVL, this.JetSensorInterface.BRNG_LVL );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_FLEX_RES, this.JetSensorInterface.FLEX_RES );
                _inputManager.Register( AutomationIdentifier.AnalogueInput_FLEX_4TO20MA, this.JetSensorInterface.FLEX_4TO20MA );
            }
            catch ( Exception e )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }


        public LEDViewModel MainAGreenJetBusStatusLED { get; private set; }

        public LEDViewModel MainARedJetBusStatusLED { get; private set; }


        public LEDViewModel MainBGreenJetBusStatusLED { get; private set; }

        public LEDViewModel MainBRedJetBusStatusLED { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }


        public DualLEDSinkViewModel BlueOuterLocationLED { get; private set; }

        public DualLEDSinkViewModel WhiteOuterLocationLED { get; private set; }

        public DualLEDSinkViewModel BlueInnerLocationLED { get; private set; }

        public DualLEDSinkViewModel WhiteInnerLocationLED { get; private set; }


        public HydraulicAxisViewModel SteeringNozzleAxis { get; private set; }

        public HydraulicAxisViewModel ReverseDuctAxis { get; private set; }


        public ShaftViewModel Shaft { get; private set; }

        public JetSensorInterfaceViewModel JetSensorInterface { get; private set; }

        public SinkMultiplexerViewModel SinkMultiplexer { get; private set; }

        public LoomViewModel JetLoom { get; private set; }
    }
}
