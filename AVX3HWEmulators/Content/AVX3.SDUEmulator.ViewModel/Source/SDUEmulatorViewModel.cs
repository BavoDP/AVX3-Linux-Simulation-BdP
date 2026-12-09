using System;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.SDUEmulator.ViewModel
{
    public class SDUEmulatorViewModel : HWEmulatorViewModel
    {
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDUEmulatorViewModel( UInt32 unitInstance, string uiPipeName,
                                     string guiDir, string nvStorePath,
                                     bool apOnDefault )
        {
            string SDUmainHALFilePath = base.GetHALFilePath( "SDUmain" );
            string SDUapiHALFilePath = base.GetHALFilePath( "SDUapi" );
            string SDUcomHALFilePath = base.GetHALFilePath( "SDUcom" );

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

                // Buttons and indicators
                var SoftButton1BTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN1" ),
                                            this.MainBMicro.ADCChannel( "ADC2", "BTN1" ),
                                            HMISymbolDatabase.SoftButton );
                var SoftButton1LED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN1" ) );
                this.SoftButton1 = new SharedDoubleLEDIlluminatedButtonViewModel( SoftButton1BTN, new DoubleLEDLampViewModel( String.Empty, SoftButton1LED, null ) );

                var SoftButton2BTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN2" ),
                                             this.MainBMicro.ADCChannel( "ADC2", "BTN2" ),
                                             HMISymbolDatabase.SoftButton );
                var SoftButton2LED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN2" ) );
                this.SoftButton2 = new SharedDoubleLEDIlluminatedButtonViewModel( SoftButton2BTN, new DoubleLEDLampViewModel( String.Empty, SoftButton2LED, null ) );

                var SoftButton3BTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN3" ),
                                             this.MainBMicro.ADCChannel( "ADC2", "BTN3" ),
                                             HMISymbolDatabase.SoftButton );
                var SoftButton3LED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN3" ) );
                this.SoftButton3 = new SharedDoubleLEDIlluminatedButtonViewModel( SoftButton3BTN, new DoubleLEDLampViewModel( String.Empty, SoftButton3LED, null ) );

                var SoftButton4BTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN4" ),
                                             this.MainBMicro.ADCChannel( "ADC2", "BTN4" ),
                                             HMISymbolDatabase.SoftButton );
                var SoftButton4LED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN4" ) );
                this.SoftButton4 = new SharedDoubleLEDIlluminatedButtonViewModel( SoftButton4BTN, new DoubleLEDLampViewModel( String.Empty, SoftButton4LED, null ) );


                var SoftButton5BTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN5" ),
                                             this.MainBMicro.ADCChannel( "ADC2", "BTN5" ),
                                             HMISymbolDatabase.SoftButton );
                var SoftButton5LED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN5" ) );
                this.SoftButton5 = new SharedDoubleLEDIlluminatedButtonViewModel( SoftButton5BTN, new DoubleLEDLampViewModel( String.Empty, SoftButton5LED, null ) );

                var NavUpButtonBTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN9" ),
                                            this.MainBMicro.ADCChannel( "ADC2", "BTN9" ),
                                            HMISymbolDatabase.UpArrow );
                var NavUpButtonLED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN9" ) );
                this.NavUpButton = new SharedDoubleLEDIlluminatedButtonViewModel( NavUpButtonBTN, new DoubleLEDLampViewModel( String.Empty, NavUpButtonLED, null ) );

                var NavSelectButtonBTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN8" ),
                                            this.MainBMicro.ADCChannel( "ADC2", "BTN8" ),
                                            HMISymbolDatabase.EnterButton );
                var NavSelectButtonLED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN8" ) );
                this.NavSelectButton = new SharedDoubleLEDIlluminatedButtonViewModel( NavSelectButtonBTN, new DoubleLEDLampViewModel( String.Empty, NavSelectButtonLED, null ) );

                var NavDownButtonBTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN7" ),
                                            this.MainBMicro.ADCChannel( "ADC2", "BTN7" ),
                                            HMISymbolDatabase.DownArrow );
                var NavDownButtonLED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN7" ) );
                this.NavDownButton = new SharedDoubleLEDIlluminatedButtonViewModel( NavDownButtonBTN, new DoubleLEDLampViewModel( String.Empty, NavDownButtonLED, null ) );

                var AlarmButtonBTN = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN6" ),
                                            this.MainBMicro.ADCChannel( "ADC2", "BTN6" ),
                                            HMISymbolDatabase.AlarmSymbol );
                var AlarmButtonLED = new PWMLEDViewModel( LEDColour.Red, this.MainAMicro.PWMChannel( "LED", "LED_BTN6" ) );
                this.AlarmButton = new SharedDoubleLEDIlluminatedButtonViewModel( AlarmButtonBTN, new DoubleLEDLampViewModel( String.Empty, AlarmButtonLED, null ) );

                this.AlarmLED = new PWMLEDViewModel( LEDColour.Red, this.MainAMicro.PWMChannel( "LED", "LED_BTN10" ) );

                this.AlarmSounder = new SounderViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOD", "BEEP_EN" ),
                    this.MainAMicro.IOPin( "GPIOD", "BEEP_PWR_EN" ), this.MainAMicro.PWMChannel( "TIM4", "BEEP_VOL" ) );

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

                // Autopilot Interface
                this.AutopilotInterface = new AutopilotInterfaceViewModel( this.APIMicro.IOPin( "GPIOD", "AP_ON" ),
                                                                           this.APIMicro.IOPin( "GPIOD", "AP_STEER_ACTIVE" ),
                                                                           this.APIMicro.IOPin( "GPIOD", "AP_STEER_PORT" ),
                                                                           this.APIMicro.IOPin( "GPIOD", "AP_STEER_STBD" ),
                                                                           this.APIMicro.DACChannel( "API", "API_DAC1" ),
                                                                           this.APIMicro.AACChannel( "API", "API_OUT" ),
                                                                           this.APIMicro.PWMChannel( "TIM9", "API_DAC_SW" ),
                                                                           this.APIMicro.PWMChannel( "TIM1", "API_OPEN_D" ),
                                                                           this.APIMicro.ADCChannel( "API_ADC", "RUDDER_OUT" ),
                                                                           this.APIMicro.ADCChannel( "API_ADC", "RUDDER_IN" ) );

                this.AutopilotInterface.AutopilotOn.PinLevel = apOnDefault ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;

                // Only create the GUI Host if the executable exists
                if ( GUIHostViewModel.ExecutableExists( guiDir ) )
                {
                    this.GUI = new GUIHostViewModel( unitInstance, guiDir, nvStorePath );
                }

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.SDUSoftButton1Button, SoftButton1BTN );
                _inputManager.Register( AutomationIdentifier.SDUSoftButton2Button, SoftButton2BTN );
                _inputManager.Register( AutomationIdentifier.SDUSoftButton3Button, SoftButton3BTN );
                _inputManager.Register( AutomationIdentifier.SDUSoftButton4Button, SoftButton4BTN );
                _inputManager.Register( AutomationIdentifier.SDUSoftButton5Button, SoftButton5BTN );
                _inputManager.Register( AutomationIdentifier.SDUNavUpButton, NavUpButtonBTN );
                _inputManager.Register( AutomationIdentifier.SDUNavSelectButton, NavSelectButtonBTN );
                _inputManager.Register( AutomationIdentifier.SDUNavDownButton, NavDownButtonBTN );
                _inputManager.Register( AutomationIdentifier.SDUAlarmButton, AlarmButtonBTN );

                _inputManager.Register( AutomationIdentifier.Autopilot_RUDDER_IN, this.AutopilotInterface.RUDDER_IN );
                _inputManager.Register( AutomationIdentifier.Autopilot_RUDDER_OUT, this.AutopilotInterface.RUDDER_OUT );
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


        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton1 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton2 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton3 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton4 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton5 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavUpButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavSelectButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavDownButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel AlarmButton { get; private set; }


        public PWMLEDViewModel AlarmLED { get; private set; }

        public SounderViewModel AlarmSounder { get; private set; }


        public AutopilotInterfaceViewModel AutopilotInterface { get; private set; }

        public GUIHostViewModel GUI { get; private set; }
    }
}
