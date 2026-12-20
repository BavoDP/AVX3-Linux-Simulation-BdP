using HamJet.HWEmulation;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.DLUEmulator.Model
{
    public class DLUEmulatorModel
    {
        private const double _AxisDefault = 0.0;
        private IPCInputManager _inputManager;

        public DLUEmulatorModel( UInt32 unitInstance, string uiPipeName,
                                string axis1Name, double axis1MaxAngleFromCentre,
                                string axis2Name, double axis2MaxAngleFromCentre,
                                double axis1Default = _AxisDefault, double axis2Default = _AxisDefault )
        {
            string CIUmainHALFilePath = HALFileLocator.GetHALFilePath( "CIUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( CIUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( CIUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                var mainAMon5V = new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( mainAMon5V );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                var mainBMon5V = new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( mainBMon5V );

                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART2" ), this.MainBMicro.USART( "USART2" ) );


                _inputManager = new IPCInputManager( uiPipeName );

                _inputManager.Register( AutomationIdentifier.MainAGreenLED, this.MainAGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainARedLED, this.MainARedStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBGreenLED, this.MainBGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBRedLED, this.MainBRedStatusLED );

                _inputManager.Register( AutomationIdentifier.MainAMon5V, mainAMon5V );
                _inputManager.Register( AutomationIdentifier.MainBMon5V, mainBMon5V );

            }
            catch ( Exception e )
            {
                this.InitialisationException = e;
            }

        }

        public IPCInputManager InputManager => _inputManager;

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }


        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }


        public USARTLinkViewModel BackupMainUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public Exception InitialisationException { get; private set; }


    }
}
