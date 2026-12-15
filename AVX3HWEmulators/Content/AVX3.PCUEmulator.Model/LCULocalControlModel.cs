using System;
using System.Collections.Generic;
using System.Text;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using HamJet.Types.PLETypes;

namespace AVX3.PCUEmulator.Model
{
    public class LCULocalControlModel
    {

        private IPCInputManager _inputManager;

        public LCULocalControlModel( UInt32 unitInstance, string lcumainHALFilePath,
                                 USART usartA, USART usartB, string guiDir, string uiPipename )
        {
            try
            {
                _inputManager = new IPCInputManager( uiPipename );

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

            }
            catch ( Exception e )
            {
                this.InitialisationException = e;
            }
        }

        public IPCInputManager InputManager { get; private set; }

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

        public Exception InitialisationException { get; private set; }

    }
}
