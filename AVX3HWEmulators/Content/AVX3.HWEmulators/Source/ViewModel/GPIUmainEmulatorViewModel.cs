using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;


namespace AVX3.HWEmulators.ViewModel
{
    public class GPIUmainEmulatorViewModel : HWEmulatorViewModel
    {
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GPIUmainEmulatorViewModel( string uiPipeName, UInt32 unitInstance, string[] dioLabels, string[] ainLabels, string[] aoutLabels,
                                          UInt16? ain1Initial = null, UInt16? ain2Initial = null,
                                          UInt16? ain3Initial = null, UInt16? ain4Initial = null )
        {
            string GPIUmainHALFilePath = base.GetHALFilePath( "GPIUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( GPIUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Cross Bus A", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                this.MainBMicro = new MicroViewModel( GPIUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Cross Bus B", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOD", "MUX_MON" ),
                                                                     this.MainAMicro.IOPin( "GPIOD", "MUX_IS_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOC", "MICRO_RX" ),
                                                                     this.MainAMicro.IOPin( "GPIOC", "MICRO_TX" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_MON" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_IS_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOC", "MICRO_RX" ),
                                                                     this.MainBMicro.IOPin( "GPIOC", "MICRO_TX" ), false );

                // Indication Lamps
                // In the schematic these are simply named "LED_C" and "LED_D" (controlled by 'LED_3' and 'LED_4' signals - go figure...)
                // Actual meaning depends on the particular flavour of GPIU being used...
                // "Upper" means closest to the edge of the Quad-Box - "Lower" means closest to the middle.
                // I.e. as if the Quad-Box is viewed with the connector side at the bottom.
                this.UpperGreenLEDD = new DualLEDSinkViewModel( LEDColour.Green,
                                                                this.SinkMultiplexer,
                                                                this.MainAMicro.IOPin( "GPIOD", "LED_4_GRN" ),
                                                                this.MainBMicro.IOPin( "GPIOD", "LED_4_GRN" ) );
                this.UpperRedLEDD = new DualLEDSinkViewModel( LEDColour.Red,
                                                              this.SinkMultiplexer,
                                                              this.MainAMicro.IOPin( "GPIOD", "LED_4_RED" ),
                                                              this.MainBMicro.IOPin( "GPIOD", "LED_4_RED" ) );

                this.LowerGreenLEDC = new DualLEDSinkViewModel( LEDColour.Green,
                                                                this.SinkMultiplexer,
                                                                this.MainAMicro.IOPin( "GPIOD", "LED_3_GRN" ),
                                                                this.MainBMicro.IOPin( "GPIOD", "LED_3_GRN" ) );
                this.LowerRedLEDC = new DualLEDSinkViewModel( LEDColour.Red,
                                                              this.SinkMultiplexer,
                                                              this.MainAMicro.IOPin( "GPIOD", "LED_3_RED" ),
                                                              this.MainBMicro.IOPin( "GPIOD", "LED_3_RED" ) );

                // Digital I/O
                this.DigitalIO1 = new DigitalIOViewModel( dioLabels[0] ?? "DIO 1", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_A" ), this.MainBMicro.IOPin( "D2", "DIO_IN_A" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_A" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_A" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_A" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_A" ) );
                this.DigitalIO2 = new DigitalIOViewModel( dioLabels[1] ?? "DIO 2", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_B" ), this.MainBMicro.IOPin( "D2", "DIO_IN_B" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_B" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_B" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_B" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_B" ) );
                this.DigitalIO3 = new DigitalIOViewModel( dioLabels[2] ?? "DIO 3", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_C" ), this.MainBMicro.IOPin( "D2", "DIO_IN_C" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_C" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_C" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_C" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_C" ) );
                this.DigitalIO4 = new DigitalIOViewModel( dioLabels[3] ?? "DIO 4", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_D" ), this.MainBMicro.IOPin( "D2", "DIO_IN_D" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_D" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_D" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_D" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_D" ) );
                this.DigitalIO5 = new DigitalIOViewModel( dioLabels[4] ?? "DIO 5", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_E" ), this.MainBMicro.IOPin( "D2", "DIO_IN_E" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_E" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_E" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_E" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_E" ) );
                this.DigitalIO6 = new DigitalIOViewModel( dioLabels[5] ?? "DIO 6", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_F" ), this.MainBMicro.IOPin( "D2", "DIO_IN_F" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_F" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_F" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_F" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_F" ) );
                this.DigitalIO7 = new DigitalIOViewModel( dioLabels[6] ?? "DIO 7", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_G" ), this.MainBMicro.IOPin( "D2", "DIO_IN_G" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_G" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_G" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_G" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_G" ) );
                this.DigitalIO8 = new DigitalIOViewModel( dioLabels[7] ?? "DIO 8", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_H" ), this.MainBMicro.IOPin( "D2", "DIO_IN_H" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_DIR_H" ), this.MainBMicro.IOPin( "D1", "DIO_DIR_H" ),
                                                          this.MainAMicro.IOPin( "D1", "DIO_OUT_H" ), this.MainBMicro.IOPin( "D1", "DIO_OUT_H" ) );
                this.DigitalIO9 = new DigitalIOViewModel( dioLabels[8] ?? "DIO 9", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_I" ), this.MainBMicro.IOPin( "D2", "DIO_IN_I" ),
                                                          this.MainAMicro.IOPin( "D2", "DIO_DIR_I" ), this.MainBMicro.IOPin( "D2", "DIO_DIR_I" ),
                                                          this.MainAMicro.IOPin( "D2", "DIO_OUT_I" ), this.MainBMicro.IOPin( "D2", "DIO_OUT_I" ) );
                this.DigitalIO10 = new DigitalIOViewModel( dioLabels[9] ?? "DIO 10", this.SinkMultiplexer,
                                                          this.MainAMicro.IOPin( "D2", "DIO_IN_J" ), this.MainBMicro.IOPin( "D2", "DIO_IN_J" ),
                                                          this.MainAMicro.IOPin( "D2", "DIO_DIR_J" ), this.MainBMicro.IOPin( "D2", "DIO_DIR_J" ),
                                                          this.MainAMicro.IOPin( "D2", "DIO_OUT_J" ), this.MainBMicro.IOPin( "D2", "DIO_OUT_J" ) );

                this.Relay1 = new RelayOutputViewModel( this.SinkMultiplexer,
                                                        this.MainAMicro.IOPin( "GPIOB", "IPWR_EN_A" ), this.MainBMicro.IOPin( "GPIOB", "IPWR_EN_A" ),
                                                        this.MainAMicro.IOPin( "GPIOA", "IPWR_ISON_A" ), this.MainBMicro.IOPin( "GPIOA", "IPWR_ISON_A" ) );
                this.Relay2 = new RelayOutputViewModel( this.SinkMultiplexer,
                                                        this.MainAMicro.IOPin( "GPIOC", "IPWR_EN_B" ), this.MainBMicro.IOPin( "GPIOC", "IPWR_EN_B" ),
                                                        this.MainAMicro.IOPin( "GPIOA", "IPWR_ISON_B" ), this.MainBMicro.IOPin( "GPIOA", "IPWR_ISON_B" ) );

                // Analogue Inputs
                {
                    var adcA = this.MainAMicro.ADCChannel( "AIO_A", "AIO_A_MON_IN1" );
                    var adcB = this.MainBMicro.ADCChannel( "AIO_A", "AIO_A_MON_IN1" );
                    // For *SIGNED* ADCs with less than 16-bit resolution (e.g. AD7327), we use FSD / 2.
                    this.AnalogueIn1 = new AnalogueInputViewModel( ainLabels[0] ?? "AIN 1", ain1Initial ?? adcA.DefaultValue, 0, ADC.BipolarFSD, adcA, adcB );
                }
                {
                    var adcA = this.MainAMicro.ADCChannel( "AIO_A", "AIO_A_MON_IN2" );
                    var adcB = this.MainBMicro.ADCChannel( "AIO_A", "AIO_A_MON_IN2" );
                    this.AnalogueIn2 = new AnalogueInputViewModel( ainLabels[1] ?? "AIN 2", ain2Initial ?? adcA.DefaultValue, 0, ADC.BipolarFSD, adcA, adcB );
                }
                {
                    var adcA = this.MainAMicro.ADCChannel( "AIO_B", "AIO_B_MON_IN1" );
                    var adcB = this.MainBMicro.ADCChannel( "AIO_B", "AIO_B_MON_IN1" );
                    this.AnalogueIn3 = new AnalogueInputViewModel( ainLabels[2] ?? "AIN 3", ain3Initial ?? adcA.DefaultValue, 0, ADC.BipolarFSD, adcA, adcB );
                }
                {
                    var adcA = this.MainAMicro.ADCChannel( "AIO_B", "AIO_B_MON_IN2" );
                    var adcB = this.MainBMicro.ADCChannel( "AIO_B", "AIO_B_MON_IN2" );
                    this.AnalogueIn4 = new AnalogueInputViewModel( ainLabels[3] ?? "AIN 4", ain4Initial ?? adcA.DefaultValue, 0, ADC.BipolarFSD, adcA, adcB );
                }

                // Analogue Outputs
                this.AnalogueOut1 = new MonitoredDualAnalogueSinkViewModel( aoutLabels[0] ?? "AOUT 1", this.SinkMultiplexer,
                                                                 this.MainAMicro.DACChannel( "AIO_A", "AIO_A_DAC1" ), this.MainBMicro.DACChannel( "AIO_A", "AIO_A_DAC1" ),
                                                                 this.MainAMicro.DACChannel( "AIO_A", "AIO_A_DAC2" ), this.MainBMicro.DACChannel( "AIO_A", "AIO_A_DAC2" ),
                                                                 this.MainAMicro.AACChannel( "AIO_A", "AIO_A_xOUT_DRIVE" ), this.MainBMicro.AACChannel( "AIO_A", "AIO_A_xOUT_DRIVE" ),
                                                                 this.MainAMicro.PWMChannel( "TIM1", "AIO_A_DAC_SW" ), this.MainBMicro.PWMChannel( "TIM1", "AIO_A_DAC_SW" ),
                                                                 // No Open-Drain option...
                                                                 null, null,
                                                                 this.MainAMicro.IOPin( "GPIOE", "AIO_A_OUT_EN" ), this.MainBMicro.IOPin( "GPIOE", "AIO_A_OUT_EN" ),
                                                                 this.MainAMicro.IOPin( "GPIOE", "AIO_A_PWR_EN" ), this.MainBMicro.IOPin( "GPIOE", "AIO_A_PWR_EN" ),
                                                                 this.MainAMicro.ADCChannel( "AIO_A", "AIO_A_MON_OUT_L" ), this.MainBMicro.ADCChannel( "AIO_A", "AIO_A_MON_OUT_L" ),
                                                                 this.MainAMicro.ADCChannel( "AIO_A", "AIO_A_MON_OUT_H" ), this.MainBMicro.ADCChannel( "AIO_A", "AIO_A_MON_OUT_H" ),
                                                                 // No Pulse-In option...
                                                                 null, null,
                                                                 MonitorType.PCUv2AD7327 );

                this.AnalogueOut2 = new MonitoredDualAnalogueSinkViewModel( aoutLabels[1] ?? "AOUT 2", this.SinkMultiplexer,
                                                                 this.MainAMicro.DACChannel( "AIO_B", "AIO_B_DAC1" ), this.MainBMicro.DACChannel( "AIO_B", "AIO_B_DAC1" ),
                                                                 this.MainAMicro.DACChannel( "AIO_B", "AIO_B_DAC2" ), this.MainBMicro.DACChannel( "AIO_B", "AIO_B_DAC2" ),
                                                                 this.MainAMicro.AACChannel( "AIO_B", "AIO_B_xOUT_DRIVE" ), this.MainBMicro.AACChannel( "AIO_B", "AIO_B_xOUT_DRIVE" ),
                                                                 this.MainAMicro.PWMChannel( "TIM9", "AIO_B_DAC_SW" ), this.MainBMicro.PWMChannel( "TIM9", "AIO_B_DAC_SW" ),
                                                                 // No Open-Drain option...
                                                                 null, null,
                                                                 this.MainAMicro.IOPin( "GPIOE", "AIO_B_OUT_EN" ), this.MainBMicro.IOPin( "GPIOE", "AIO_B_OUT_EN" ),
                                                                 this.MainAMicro.IOPin( "GPIOE", "AIO_B_PWR_EN" ), this.MainBMicro.IOPin( "GPIOE", "AIO_B_PWR_EN" ),
                                                                 this.MainAMicro.ADCChannel( "AIO_B", "AIO_B_MON_OUT_L" ), this.MainBMicro.ADCChannel( "AIO_B", "AIO_B_MON_OUT_L" ),
                                                                 this.MainAMicro.ADCChannel( "AIO_B", "AIO_B_MON_OUT_H" ), this.MainBMicro.ADCChannel( "AIO_B", "AIO_B_MON_OUT_H" ),
                                                                 // No Pulse-In option...
                                                                 null, null,
                                                                 MonitorType.PCUv2AD7327 );


                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput1, this.DigitalIO1 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput2, this.DigitalIO2 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput3, this.DigitalIO3 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput4, this.DigitalIO4 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput5, this.DigitalIO5 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput6, this.DigitalIO6 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput7, this.DigitalIO7 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput8, this.DigitalIO8 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput9, this.DigitalIO9 );
                _inputManager.Register( AutomationIdentifier.DigitalInputOutput10, this.DigitalIO10 );
                _inputManager.Register( AutomationIdentifier.Relay1, this.Relay1 );
                _inputManager.Register( AutomationIdentifier.Relay2, this.Relay2 );
                _inputManager.Register( AutomationIdentifier.AnalogueInput1, this.AnalogueIn1 );
                _inputManager.Register( AutomationIdentifier.AnalogueInput2, this.AnalogueIn2 );
                _inputManager.Register( AutomationIdentifier.AnalogueInput3, this.AnalogueIn3 );
                _inputManager.Register( AutomationIdentifier.AnalogueInput4, this.AnalogueIn4 );
                _inputManager.Register( AutomationIdentifier.AnalogueOutput1, this.AnalogueOut1 );
                _inputManager.Register( AutomationIdentifier.AnalogueOutput2, this.AnalogueOut2 );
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

        public LEDViewModel MainAGreenStatusLED { get; private set; }
        public LEDViewModel MainARedStatusLED { get; private set; }
        public LEDViewModel MainBGreenStatusLED { get; private set; }
        public LEDViewModel MainBRedStatusLED { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }
        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public SinkMultiplexerViewModel SinkMultiplexer { get; private set; }

        public DualLEDSinkViewModel UpperGreenLEDD { get; private set; }
        public DualLEDSinkViewModel UpperRedLEDD { get; private set; }
        public DualLEDSinkViewModel LowerGreenLEDC { get; private set; }
        public DualLEDSinkViewModel LowerRedLEDC { get; private set; }

        public DigitalIOViewModel DigitalIO1 { get; private set; }
        public DigitalIOViewModel DigitalIO2 { get; private set; }
        public DigitalIOViewModel DigitalIO3 { get; private set; }
        public DigitalIOViewModel DigitalIO4 { get; private set; }
        public DigitalIOViewModel DigitalIO5 { get; private set; }
        public DigitalIOViewModel DigitalIO6 { get; private set; }
        public DigitalIOViewModel DigitalIO7 { get; private set; }
        public DigitalIOViewModel DigitalIO8 { get; private set; }
        public DigitalIOViewModel DigitalIO9 { get; private set; }
        public DigitalIOViewModel DigitalIO10 { get; private set; }

        public RelayOutputViewModel Relay1 { get; private set; }
        public RelayOutputViewModel Relay2 { get; private set; }

        public AnalogueInputViewModel AnalogueIn1 { get; private set; }
        public AnalogueInputViewModel AnalogueIn2 { get; private set; }
        public AnalogueInputViewModel AnalogueIn3 { get; private set; }
        public AnalogueInputViewModel AnalogueIn4 { get; private set; }

        public MonitoredDualAnalogueSinkViewModel AnalogueOut1 { get; private set; }
        public MonitoredDualAnalogueSinkViewModel AnalogueOut2 { get; private set; }

    }
}
