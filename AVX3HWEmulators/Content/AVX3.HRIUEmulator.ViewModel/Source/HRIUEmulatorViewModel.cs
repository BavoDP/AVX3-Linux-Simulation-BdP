using System;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HRIUEmulator.ViewModel
{
    public class HRIUEmulatorViewModel : HWEmulatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HRIUEmulatorViewModel( UInt32 unitInstance )
        {
            string HRIUmainHALFilePath = base.GetHALFilePath( "HRIUmain" );

            try
            {
                // HRIUmain micro A
                this.MainAMicro = new MicroViewModel( HRIUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // HRIUmain micro B
                this.MainBMicro = new MicroViewModel( HRIUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // Link between HRIUmain A and HRIUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.MainBMicro.USART( "USART1" ) );

                // HRJU "Plugged In" Input
                this.HRJUPluggedInInput = new SharedGPIOInputViewModel( "Plugged In",
                                                                        this.MainAMicro.IOPin( "GPIOA", "P_IN" ),
                                                                        this.MainBMicro.IOPin( "GPIOA", "P_IN" ) );
            }
            catch ( Exception e )
            {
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

        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public SharedGPIOInputViewModel HRJUPluggedInInput { get; set; }
    }
}
