using System;
using System.Windows.Input;
using AVX3.HWEmulators.ViewModel;
using AVX3.SDUEmulator.Model;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using HamJet.MVVM.ViewModel;

namespace AVX3.SDUEmulator.ViewModel
{
    public class SDUEmulatorViewModel : HWEmulatorViewModel
    {

        private readonly SDUEmulatorModel _model;
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDUEmulatorViewModel( UInt32 unitInstance, string uiPipeName,
                                     string guiDir, string nvStorePath,
                                     bool apOnDefault )
        {
            try
            {
                _model = new SDUEmulatorModel( unitInstance, uiPipeName, guiDir, nvStorePath, apOnDefault );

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

                this.AlarmSounder = new SounderViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOD", "BEEP_EN" ),
                    this.MainAMicro.IOPin( "GPIOD", "BEEP_PWR_EN" ), this.MainAMicro.PWMChannel( "TIM4", "BEEP_VOL" ) );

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

                _model.InputManager.Register( AutomationIdentifier.SDUSoftButton1Button, SoftButton1BTN );
                _model.InputManager.Register( AutomationIdentifier.SDUSoftButton2Button, SoftButton2BTN );
                _model.InputManager.Register( AutomationIdentifier.SDUSoftButton3Button, SoftButton3BTN );
                _model.InputManager.Register( AutomationIdentifier.SDUSoftButton4Button, SoftButton4BTN );
                _model.InputManager.Register( AutomationIdentifier.SDUSoftButton5Button, SoftButton5BTN );
                _model.InputManager.Register( AutomationIdentifier.SDUNavUpButton, NavUpButtonBTN );
                _model.InputManager.Register( AutomationIdentifier.SDUNavSelectButton, NavSelectButtonBTN );
                _model.InputManager.Register( AutomationIdentifier.SDUNavDownButton, NavDownButtonBTN );
                _model.InputManager.Register( AutomationIdentifier.SDUAlarmButton, AlarmButtonBTN );

                _model.InputManager.Register( AutomationIdentifier.Autopilot_RUDDER_IN, this.AutopilotInterface.RUDDER_IN );
                _model.InputManager.Register( AutomationIdentifier.Autopilot_RUDDER_OUT, this.AutopilotInterface.RUDDER_OUT );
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
        public MicroViewModel MainAMicro => _model.MainAMicro;

        public MicroViewModel MainBMicro => _model.MainBMicro;

        public MicroViewModel APIMicro => _model.APIMicro;

        public MicroViewModel COMMicro => _model.COMMicro;


        public SinkMultiplexerViewModel SinkMultiplexer => _model.SinkMultiplexer;


        public LEDViewModel MainAGreenStatusLED => _model.MainAGreenStatusLED;

        public LEDViewModel MainARedStatusLED => _model.MainARedStatusLED;

        public LEDViewModel MainBGreenStatusLED => _model.MainBGreenStatusLED;

        public LEDViewModel MainBRedStatusLED => _model.MainBRedStatusLED;

        public LEDViewModel APIGreenStatusLED => _model.APIGreenStatusLED;

        public LEDViewModel APIRedStatusLED => _model.APIRedStatusLED;


        public USARTLinkViewModel MainAMainBUSARTLink => _model.MainAMainBUSARTLink;

        public USARTLinkViewModel APIMainAUSARTLink => _model.APIMainAUSARTLink;

        public USARTLinkViewModel APIMainBUSARTLink => _model.APIMainBUSARTLink;

        public USARTLinkViewModel COMMainAUSARTLink => _model.COMMainAUSARTLink;

        public USARTLinkViewModel COMMainBUSARTLink => _model.COMMainBUSARTLink;


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces => _model.MainAMicroAndInterfaces;

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces => _model.MainBMicroAndInterfaces;

        public MicroAndInterfacesViewModel APIMicroAndInterfaces => _model.APIMicroAndInterfaces;

        public MicroAndInterfacesViewModel COMMicroAndInterfaces => _model.COMMicroAndInterfaces;


        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton1 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton2 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton3 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton4 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel SoftButton5 { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavUpButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavSelectButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel NavDownButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel AlarmButton { get; private set; }


        public PWMLEDViewModel AlarmLED => _model.AlarmLED;

        public SounderViewModel AlarmSounder { get; private set; }


        public AutopilotInterfaceViewModel AutopilotInterface { get; private set; }

        public GUIHostViewModel GUI { get; private set; }
    }
}
