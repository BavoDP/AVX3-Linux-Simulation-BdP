using System;
using System.Runtime.InteropServices;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.FFCUEmulator.ViewModel
{
    public class FFCUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private IPCInputManager _inputManager;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FFCUEmulatorViewModel( string uiPipeName, UInt32 unitInstance )
        {
            string xJUmainHALFilePath = base.GetHALFilePath( "xJUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( xJUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( xJUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus",
                                                          this.MainAGreenStatusLED,
                                                          this.MainARedStatusLED ) );

                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                              this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                              6.6, 3.3, 1000, 1000 ) );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus",
                                                                                    this.MainBGreenStatusLED,
                                                                                    this.MainBRedStatusLED ) );

                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                              this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                              6.6, 3.3, 1000, 1000 ) );

                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.MainBMicro.USART( "USART1" ) );

                this.ThrottleDial = new OrthogonalRotationalAxisViewModel( "Throttle",
                                                                           this.MainAMicro.ADCChannel( "MAG", "MAG_0" ), this.MainAMicro.ADCChannel( "MAG", "MAG_1" ),
                                                                           this.MainBMicro.ADCChannel( "MAG", "MAG_0" ), this.MainBMicro.ADCChannel( "MAG", "MAG_1" ) );

                this.ThrottleDialRateOfChangeInput = new RateOfChangeAxisViewModel( "Throttle Rate Of Change", this.ThrottleDial );

                var activateButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                // This is a 'Lozenge' character - if it gets used anywhere else also then it should
                                                                // get added to HamJet.HWEmulation.ViewModel.HMISymbolDatabase...
                                                                "\u25CA" );
                var activateAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_TC" ) );
                this.IlluminatedActivateButton = new SharedSingleLEDIlluminatedButtonViewModel( activateButton, activateAvailablityLamp );

                var idleThrottleButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                                    this.MainBMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                                    // This is a different 'Down Arrow' character - if it gets used anywhere else also then it should
                                                                    // get added to HamJet.HWEmulation.ViewModel.HMISymbolDatabase...
                                                                    "\u2193" );
                var idleThrottleAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_VA" ) );
                this.IlluminatedIdleThrottleButton = new SharedSingleLEDIlluminatedButtonViewModel( idleThrottleButton, idleThrottleAvailablityLamp );

                // 'Locked' LEDs used to indicate 'Pump Station Mode'
                var pumpStationLED1 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK1" ) );
                var pumpStationLED2 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK2" ) );
                var pumpStationLamp = new DoubleLEDLampViewModel( "Pump Stn", pumpStationLED1, pumpStationLED2 );

                // 'In-Control' LED used to indicate 'JETfighter Mode'
                var jetFighterLED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_IN_CTRL" ) );
                var jetFighterLamp = new SingleLEDLampViewModel( "JETfighter", jetFighterLED );

                this.ControlLamp = new SingleControlLampViewModel( "Control", jetFighterLamp, pumpStationLamp );

                this.FaultNotificationLamp = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_AL" ) );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( this.ThrottleDial );
                _inputManager.Register( AutomationIdentifier.JETfighterActivateButton, activateButton );
            }
            catch ( Exception e )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( e );
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public override void DoCentre()
        {
            this.ThrottleDial.JumpToZero();
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override bool AutoCentre
        {
            // The Throttle Dial does not support spring-loaded Auto-Centre - only the convenience "snap to Centre" operation
            get { return false; }
            set { throw new NotSupportedException( "The Throttle Dial does not support spring-loaded Auto-Centre - only the convenience 'snap to Centre' operation" );  }
        }

        public MicroViewModel MainAMicro { get; private set; }
        public MicroViewModel MainBMicro { get; private set; }

        public LEDViewModel MainAGreenStatusLED { get; private set; }
        public LEDViewModel MainARedStatusLED { get; private set; }
        public LEDViewModel MainBGreenStatusLED { get; private set; }
        public LEDViewModel MainBRedStatusLED { get; private set; }

        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }
        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }
        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public SingleControlLampViewModel ControlLamp { get; private set; }

        public PWMLEDViewModel FaultNotificationLamp { get; private set; }

        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedActivateButton { get; private set; }
        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedIdleThrottleButton { get; private set; }

        public OrthogonalRotationalAxisViewModel ThrottleDial { get; private set; }
        public RateOfChangeAxisViewModel ThrottleDialRateOfChangeInput { get; private set; }

    }

}
