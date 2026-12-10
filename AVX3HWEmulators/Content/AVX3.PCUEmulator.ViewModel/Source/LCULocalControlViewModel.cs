using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.PCUEmulator.ViewModel
{
    public class LCULocalControlViewModel : BaseViewModel
    {

        private IPCInputManager _inputManager;

        public LCULocalControlViewModel( UInt32 unitInstance, string lcumainHALFilePath,
                                         USART usartA, USART usartB, string guiDir, HWEmulatorViewModel parentViewModel, string uiPipename)
        {
            try
            {
                // LCUmain micro
                this.MainMicro = new MicroViewModel( lcumainHALFilePath, unitInstance, 0 );

                // Link between LCUmain and PCUmain
                this.LCUMainPCUMainAUSARTLink = new USARTLinkViewModel( usartA, MainMicro.USART( "USART1" ) );
                this.LCUMainPCUMainBUSARTLink = new USARTLinkViewModel( usartB, MainMicro.USART( "USART6" ) );

                this.MainGreenStatusLED = new LEDViewModel( LEDColour.Green, MainMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainRedStatusLED = new LEDViewModel( LEDColour.Red, MainMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainMicro );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainGreenStatusLED, this.MainRedStatusLED ) );
                this.MainMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                this.FeedbackTrackbar = new DualTrackbarViewModel( String.Empty, new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED4" ) ) );
                // From right to centre
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED20" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED11" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED12" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED13" ) ) );
                // From left to centre
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED19" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED7" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED6" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED5" ) ) );
                // From top to centre
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED1" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED2" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED3" ) ) );
                // From bottom to centre
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED10" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED9" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED8" ) ) );

                this.LocalActiveLED = new PWMLEDViewModel( LEDColour.Red, this.MainMicro.PWMChannel( "LED", "LED14" ) );

                this.DriveLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED17" ) );
                this.NeutralLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED16" ) );
                this.BackflushLED = new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED15" ) );

                this.AlarmLED = new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED18" ) );
                this.AlarmSounder = new SounderViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOE", "BEEP_EN" ) );

                this.LocalOnOffButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN5" ), null, HMISymbolDatabase.PowerSymbol );

                this.IncrementRPMButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN6" ), null, HMISymbolDatabase.PlusSymbol );
                this.DecrementRPMButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN2" ), null, HMISymbolDatabase.MinusSymbol );

                this.StarboardSteeringButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN9" ), null, HMISymbolDatabase.RightArrow );
                this.PortSteeringButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN11" ), null, HMISymbolDatabase.LeftArrow );

                this.IncrementReverseButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN8" ), null, HMISymbolDatabase.UpArrow );
                this.DecrementReverseButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN13" ), null, HMISymbolDatabase.DownArrow );

                this.ChangeGearboxStateButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN10" ), null, HMISymbolDatabase.GearSymbol );

                this.AlarmAcknowledgeButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN12" ), null, HMISymbolDatabase.AlarmSymbol );

                this.NavUpButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN7" ), null, HMISymbolDatabase.UpArrow );
                this.NavDownButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN1" ), null, HMISymbolDatabase.DownArrow );
                this.NavEscButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN3" ), null, "ESC" );
                this.NavEnterButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN4" ), null, "ENTER" );

                _inputManager = new IPCInputManager( uiPipename );

                _inputManager.Register( AutomationIdentifier.LCULocalOnOffButton, this.LocalOnOffButton );
                _inputManager.Register( AutomationIdentifier.LCUNavUpButton, this.NavUpButton );
                _inputManager.Register( AutomationIdentifier.LCUNavDownButton, this.NavDownButton );
                _inputManager.Register( AutomationIdentifier.LCUNavEscButton, this.NavEscButton );
                _inputManager.Register( AutomationIdentifier.LCUNavEnterButton, this.NavEnterButton );

                _inputManager.Register( AutomationIdentifier.LCUIncrementRPMButton, this.IncrementRPMButton );
                _inputManager.Register( AutomationIdentifier.LCUDecrementRPMButton, this.DecrementRPMButton );
                _inputManager.Register( AutomationIdentifier.LCUStarboardSteeringButton, this.StarboardSteeringButton );
                _inputManager.Register( AutomationIdentifier.LCUPortSteeringButton, this.PortSteeringButton );
                _inputManager.Register( AutomationIdentifier.LCUIncrementReverseButton, this.IncrementReverseButton );
                _inputManager.Register( AutomationIdentifier.LCUDecrementReverseButton, this.DecrementReverseButton );
                _inputManager.Register( AutomationIdentifier.LCUGearboxButton, this.ChangeGearboxStateButton );
                _inputManager.Register( AutomationIdentifier.LCUAlarmAcknowledgeButton, this.AlarmAcknowledgeButton );

                this.LCDBacklight1 = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LCD_K1" ) );
                this.LCDBacklight2 = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LCD_K2" ) );
                // Only create the GUI Host if the executable exists in the specified directory; OR is Installed if no directory is specified...
                if ( BT8XXHostViewModel.ExecutableExists( guiDir ) )
                {
                    this.ScreenEmulatorGUI = new BT8XXHostViewModel( unitInstance, guiDir, this.MainMicro.RootPipeName, this.MainMicro.SPI( "SPI3" ) );
                }
            }
            catch (Exception e)
            {
                parentViewModel.Exception.PopulateWith(e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainMicro { get; private set; }

        public USARTLinkViewModel LCUMainPCUMainAUSARTLink { get; private set; }
        public USARTLinkViewModel LCUMainPCUMainBUSARTLink { get; private set; }

        public MicroAndInterfacesViewModel MainMicroAndInterfaces { get; private set; }

        public LEDViewModel MainGreenStatusLED { get; private set; }
        public LEDViewModel MainRedStatusLED { get; private set; }

        public DualTrackbarViewModel FeedbackTrackbar { get; private set; }
        public PWMLEDViewModel LocalActiveLED { get; private set; }

        public PWMLEDViewModel DriveLED { get; private set; }
        public PWMLEDViewModel NeutralLED { get; private set; }
        public PWMLEDViewModel BackflushLED { get; private set; }

        public PWMLEDViewModel AlarmLED { get; private set; }
        public SounderViewModel AlarmSounder { get; private set; }

        public SharedButtonViewModel LocalOnOffButton { get; private set; }

        public SharedButtonViewModel IncrementRPMButton { get; private set; }
        public SharedButtonViewModel DecrementRPMButton { get; private set; }

        public SharedButtonViewModel StarboardSteeringButton { get; private set; }
        public SharedButtonViewModel PortSteeringButton { get; private set; }

        public SharedButtonViewModel IncrementReverseButton { get; private set; }
        public SharedButtonViewModel DecrementReverseButton { get; private set; }

        public SharedButtonViewModel ChangeGearboxStateButton { get; private set; }

        public SharedButtonViewModel AlarmAcknowledgeButton { get; private set; }

        public SharedButtonViewModel NavUpButton { get; private set; }
        public SharedButtonViewModel NavDownButton { get; private set; }
        public SharedButtonViewModel NavEscButton { get; private set; }
        public SharedButtonViewModel NavEnterButton { get; private set; }

        public PWMLEDViewModel LCDBacklight1 { get; private set; }
        public PWMLEDViewModel LCDBacklight2 { get; private set; }

        public BT8XXHostViewModel ScreenEmulatorGUI { get; private set; }
    }
}
