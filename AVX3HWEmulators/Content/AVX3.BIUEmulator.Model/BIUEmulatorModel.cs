using System;
using System.Collections.ObjectModel;
using System.Windows;
using System.Windows.Input;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.BIUEmulator.Model
{
    public class BIUEmulatorModel
    {

        private IPCInputManager _inputManager;


        public BIUEmulatorModel( UInt32 unitInstance, string uiPipeName )
        {
            try
            {
                this.MainMicro = new MicroViewModel( HALFileLocator.GetHALFilePath( "BIUmain" ), unitInstance, 0 );

                this.MainGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainMicro );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Micro Status", this.MainGreenStatusLED, this.MainRedStatusLED ) );
                this.MainMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );


                this.DriveLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP5" ) );
                this.NeutralLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP6" ) );
                this.BackflushLED = new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED_LAMP7" ) );

                this.FeedbackTrackbar = new DualTrackbarViewModel( String.Empty, new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED_LAMP2" ) ) );

                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_1" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_2" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_3" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_4" ) ) );

                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_1" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_2" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_3" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_4" ) ) );

                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_1" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_2" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_3" ) ) );

                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_1" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_2" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_3" ) ) );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.MainAGreenLED, this.MainGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainARedLED, this.MainRedStatusLED );
                _inputManager.Register( AutomationIdentifier.BIUDriveLED, this.DriveLED );
                _inputManager.Register( AutomationIdentifier.BIUNeutralLED, this.NeutralLED );
                _inputManager.Register( AutomationIdentifier.BIUBackflushLED, this.BackflushLED );

            }
            catch ( Exception e )
            {
                this.InitialisationException = e;
            }
        }



        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public IPCInputManager InputManager => _inputManager;

        public MicroViewModel MainMicro { get; private set; }


        public LEDViewModel MainGreenStatusLED { get; private set; }

        public LEDViewModel MainRedStatusLED { get; private set; }


        public MicroAndInterfacesViewModel MainMicroAndInterfaces { get; private set; }



        public PWMLEDViewModel DriveLED { get; private set; }

        public PWMLEDViewModel NeutralLED { get; private set; }

        public PWMLEDViewModel BackflushLED { get; private set; }


        public DualTrackbarViewModel FeedbackTrackbar { get; private set; }


        public Exception InitialisationException { get; private set; }

    }
}
