using System;
using System.Windows.Input;
using AVX3.HWEmulators.ViewModel;
using AVX3.PCUEmulator.Model;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using HamJet.MVVM.ViewModel;

namespace AVX3.PCUEmulator.ViewModel
{
    public class LCULocalControlViewModel : BaseViewModel
    {

        private readonly LCULocalControlModel _model;

        public LCULocalControlViewModel( UInt32 unitInstance, string lcumainHALFilePath,
                                         USART usartA, USART usartB, string guiDir, HWEmulatorViewModel parentViewModel, string uiPipename)
        {
            try
            {
                _model = new LCULocalControlModel( unitInstance, lcumainHALFilePath, usartA, usartB, guiDir, uiPipename );

                _model.InputManager.Register( AutomationIdentifier.LCULocalOnOffButton, this.LocalOnOffButton );
                _model.InputManager.Register( AutomationIdentifier.LCUNavUpButton, this.NavUpButton );
                _model.InputManager.Register( AutomationIdentifier.LCUNavDownButton, this.NavDownButton );
                _model.InputManager.Register( AutomationIdentifier.LCUNavEscButton, this.NavEscButton );
                _model.InputManager.Register( AutomationIdentifier.LCUNavEnterButton, this.NavEnterButton );

                _model.InputManager.Register( AutomationIdentifier.LCUIncrementRPMButton, this.IncrementRPMButton );
                _model.InputManager.Register( AutomationIdentifier.LCUDecrementRPMButton, this.DecrementRPMButton );
                _model.InputManager.Register( AutomationIdentifier.LCUStarboardSteeringButton, this.StarboardSteeringButton );
                _model.InputManager.Register( AutomationIdentifier.LCUPortSteeringButton, this.PortSteeringButton );
                _model.InputManager.Register( AutomationIdentifier.LCUIncrementReverseButton, this.IncrementReverseButton );
                _model.InputManager.Register( AutomationIdentifier.LCUDecrementReverseButton, this.DecrementReverseButton );
                _model.InputManager.Register( AutomationIdentifier.LCUGearboxButton, this.ChangeGearboxStateButton );
                _model.InputManager.Register( AutomationIdentifier.LCUAlarmAcknowledgeButton, this.AlarmAcknowledgeButton );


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

                this.LCDBacklight1 = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LCD_K1" ) );
                this.LCDBacklight2 = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LCD_K2" ) );
                // Only create the GUI Host if the executable exists in the specified directory; OR is Installed if no directory is specified...
                if ( BT8XXHostViewModel.ExecutableExists( guiDir ) )
                {
                    this.ScreenEmulatorGUI = new BT8XXHostViewModel( unitInstance, guiDir, this.MainMicro.RootPipeName, this.MainMicro.SPI( "SPI3" ) );
                }
                this.AlarmSounder = new SounderViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOE", "BEEP_EN" ) );
            }
            catch (Exception e)
            {
                parentViewModel.Exception.PopulateWith(e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainMicro => _model.MainMicro;    

        public USARTLinkViewModel LCUMainPCUMainAUSARTLink => _model.LCUMainPCUMainAUSARTLink;
        public USARTLinkViewModel LCUMainPCUMainBUSARTLink => _model.LCUMainPCUMainBUSARTLink;

        public MicroAndInterfacesViewModel MainMicroAndInterfaces => _model.MainMicroAndInterfaces;

        public LEDViewModel MainGreenStatusLED => _model.MainGreenStatusLED;   
        public LEDViewModel MainRedStatusLED => _model.MainRedStatusLED;

        public DualTrackbarViewModel FeedbackTrackbar => _model.FeedbackTrackbar;
        public PWMLEDViewModel LocalActiveLED => _model.LocalActiveLED;

        public PWMLEDViewModel DriveLED => _model.DriveLED;
        public PWMLEDViewModel NeutralLED => _model.NeutralLED;
        public PWMLEDViewModel BackflushLED => _model.BackflushLED;

        public PWMLEDViewModel AlarmLED => _model.AlarmLED;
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
