using HamJet.HWEmulation;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.SDUEmulator.Model
{
    public class SDUEmulatorModel
    {
        private IPCInputManager _inputManager;

        public SDUEmulatorModel( UInt32 unitInstance, string uiPipeName,
                                     string guiDir, string nvStorePath,
                                     bool apOnDefault )
        {
            string SDUmainHALFilePath = HALFileLocator.GetHALFilePath( "SDUmain" );
            string SDUapiHALFilePath = HALFileLocator.GetHALFilePath( "SDUapi" );
            string SDUcomHALFilePath = HALFileLocator.GetHALFilePath( "SDUcom" );

            try
            {
                // SDUmain micro A
                this.MainAMicro = new MicroViewModel( SDUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // SDUmain micro B
                this.MainBMicro = new MicroViewModel( SDUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // SDUmain doesn't wire up these pins to anything
                this.DummyANoReq = new GPIOChannel();
                this.DummyBNoReq = new GPIOChannel();
                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOE", "LED_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOE", "LED_CTRL" ),
                                                                     this.DummyANoReq,
                                                                     this.MainBMicro.IOPin( "GPIOE", "LED_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "LED_CTRL" ),
                                                                     this.DummyBNoReq );


                // Link between SDUmain A and SDUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART3" ), this.MainBMicro.USART( "USART3" ) );

                // SDUapi micro
                this.APIMicro = new MicroViewModel( SDUapiHALFilePath, unitInstance, 0 );

                this.APIGreenStatusLED = new LEDViewModel( LEDColour.Green, this.APIMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.APIRedStatusLED = new LEDViewModel( LEDColour.Red, this.APIMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.APIMicroAndInterfaces = new MicroAndInterfacesViewModel( this.APIMicro );
                this.APIMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.APIGreenStatusLED, this.APIRedStatusLED ) );
                this.APIMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5VC", this.APIMicro.ADCChannel( "ADC1", "MON_5VC" ), 6.6, 3.3, 1000, 1000 ) );

                this.APIMainAUSARTLink = new USARTLinkViewModel( this.APIMicro.USART( "USART3" ), this.MainAMicro.USART( "UART4" ) );
                this.APIMainBUSARTLink = new USARTLinkViewModel( this.APIMicro.USART( "UART4" ), this.MainBMicro.USART( "UART4" ) );

                // SDUcom micro

                this.COMMicro = new MicroViewModel( SDUcomHALFilePath, unitInstance, 0 );

                this.COMMicroAndInterfaces = new MicroAndInterfacesViewModel( this.COMMicro );

                this.COMMainAUSARTLink = new USARTLinkViewModel( this.COMMicro.USART( "CANA" ), this.MainAMicro.USART( "USART6" ) );
                this.COMMainBUSARTLink = new USARTLinkViewModel( this.COMMicro.USART( "CANB" ), this.MainBMicro.USART( "USART6" ) );


                _inputManager = new IPCInputManager( uiPipeName );

            }
            catch ( Exception e )
            {
                this.InitialisationException = e;
            }
        }

        public IPCInputManager InputManager => _inputManager;

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }

        public MicroViewModel APIMicro { get; private set; }

        public MicroViewModel COMMicro { get; private set; }


        private GPIOChannel DummyANoReq { get; set; }

        private GPIOChannel DummyBNoReq { get; set; }


        public SinkMultiplexerViewModel SinkMultiplexer { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }

        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public LEDViewModel APIGreenStatusLED { get; private set; }

        public LEDViewModel APIRedStatusLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public USARTLinkViewModel APIMainAUSARTLink { get; private set; }

        public USARTLinkViewModel APIMainBUSARTLink { get; private set; }

        public USARTLinkViewModel COMMainAUSARTLink { get; private set; }

        public USARTLinkViewModel COMMainBUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel APIMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel COMMicroAndInterfaces { get; private set; }


        public PWMLEDViewModel AlarmLED { get; private set; }

        public Exception InitialisationException { get; private set; }


    }
}
