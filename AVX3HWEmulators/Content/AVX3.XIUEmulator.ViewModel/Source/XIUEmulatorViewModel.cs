using System;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.XIUEmulator.ViewModel
{
    public class XIUEmulatorViewModel : HWEmulatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XIUEmulatorViewModel( UInt32 unitInstance )
        {
            string XIUmainHALFilePath = base.GetHALFilePath( "XIUmain" );
            string XIUxiHALFilePath = base.GetHALFilePath( "XIUxi" );

            try
            {
                // XIUmain micro A
                this.MainAMicro = new MicroViewModel( XIUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // XIUmain micro B
                this.MainBMicro = new MicroViewModel( XIUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // Link between XIUmain A and XIUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART2" ), this.MainBMicro.USART( "USART2" ) );

                // XIUxi micro
                this.XIMicro = new MicroViewModel( XIUxiHALFilePath, unitInstance, 0 );

                this.XIGreenStatusLED = new LEDViewModel( LEDColour.Green, this.XIMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.XIRedStatusLED = new LEDViewModel( LEDColour.Red, this.XIMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.XIMicroAndInterfaces = new MicroAndInterfacesViewModel( this.XIMicro );
                this.XIMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.XIGreenStatusLED, this.XIRedStatusLED ) );
                this.XIMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_X_X", this.XIMicro.ADCChannel( "ADC1", "MON_5V_X_X" ), 6.6, 3.3, 1000, 1000 ) );

                this.XIMainAUSARTLink = new USARTLinkViewModel( this.XIMicro.USART( "USART2" ), this.MainAMicro.USART( "USART3" ) );
                this.XIMainBUSARTLink = new USARTLinkViewModel( this.XIMicro.USART( "USART3" ), this.MainBMicro.USART( "USART3" ) );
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

        public MicroViewModel XIMicro { get; private set; }

        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }

        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public LEDViewModel XIGreenStatusLED { get; private set; }

        public LEDViewModel XIRedStatusLED { get; private set; }

        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public USARTLinkViewModel XIMainAUSARTLink { get; private set; }

        public USARTLinkViewModel XIMainBUSARTLink { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel XIMicroAndInterfaces { get; private set; }
    }
}
