using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.GXIUEmulator.ViewModel
{
    public class GXIUEmulatorViewModel : HWEmulatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GXIUEmulatorViewModel( UInt32 unitInstance, string appIdentifier, string aux1NamedPipe, string aux2NamedPipe )
        {
            // GXIU uses the same hardware as ACU. Here uses the same HAL files for ACU micros.
            string GXIUmainHALFilePath = base.GetHALFilePath( "ACUmain" );
            string GXIUxiHALFilePath = base.GetHALFilePath( "ACUac" );

            // GXIxi micro
            this.XIMicro = new MicroViewModel( GXIUxiHALFilePath, unitInstance, 0 );

            try
            {
                // What type of GXIU are we?
                foreach ( char character in appIdentifier )
                {
                    if ( Char.IsLetter( character ) )
                    {
                        this.ExternalUnitType += character;
                    }
                }

                switch ( this.ExternalUnitType )
                {
                    case "VDRIU":
                        this.GXIUInterface = new VDRIUInterfaceViewModel( this.XIMicro.USART( "USART3" ),
                                                                          this.XIMicro.USART( "UART4" ),
                                                                          aux1NamedPipe, aux2NamedPipe );
                        break;
                    default:
                        throw new System.ArgumentException( "Unit Type not supported.", "appidentifier");
                }

                // GXIUmain micro A
                this.MainAMicro = new MicroViewModel( GXIUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroAStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // GXImain micro B
                this.MainBMicro = new MicroViewModel( GXIUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroBStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // Link between GXImain A and GXImain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.MainBMicro.USART( "USART1" ) );

                // RTCM LEDs
                this.XIGreenStatusLED = new LEDViewModel( LEDColour.Green, this.XIMicro.IOPin( "GPIOC", "LED_GRN_C" ) );
                this.XIRedStatusLED = new LEDViewModel( LEDColour.Red, this.XIMicro.IOPin( "GPIOC", "LED_RED_C" ) );
                // GPS LEDs
                this.XIGreenStatusDLED = new LEDViewModel( LEDColour.Green, this.XIMicro.IOPin( "GPIOD", "LED_GRN_D" ) );
                this.XIRedStatusDLED = new LEDViewModel( LEDColour.Red, this.XIMicro.IOPin( "GPIOD", "LED_RED_D" ) );

                // GXIxi micro
                this.XIMicroAndInterfaces = new MicroAndInterfacesViewModel( this.XIMicro );
                this.XIMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroACStatus", this.XIGreenStatusLED, this.XIRedStatusLED ) );
                this.XIMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroACDStatus", this.XIGreenStatusDLED, this.XIRedStatusDLED ) );

                this.XIMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_C", this.XIMicro.ADCChannel( "ADC2", "MON_5V_C" ), 6.6, 3.3, 1500, 1500 ) );

                // Links between GXIUxi -> GXIUMain A, and GXIUxi -> GXIUMain B
                this.XIMainAUSARTLink = new USARTLinkViewModel( this.XIMicro.USART( "USART6" ), this.MainAMicro.USART( "USART6" ) );
                this.XIMainBUSARTLink = new USARTLinkViewModel( this.XIMicro.USART( "USART1" ), this.MainBMicro.USART( "USART6" ) );
            }
            catch ( Exception e )
            {
                base.Exception.PopulateWith( e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public string ExternalUnitType { get; private set; }

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }

        public MicroViewModel XIMicro { get; private set; }

        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }

        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public LEDViewModel XIGreenStatusLED { get; private set; }

        public LEDViewModel XIRedStatusLED { get; private set; }

        public LEDViewModel XIGreenStatusDLED { get; private set; }

        public LEDViewModel XIRedStatusDLED { get; private set; }

        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public USARTLinkViewModel XIMainAUSARTLink { get; private set; }

        public USARTLinkViewModel XIMainBUSARTLink { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel XIMicroAndInterfaces { get; private set; }

        public GXIUInterfaceViewModel GXIUInterface { get; private set; }
    }
}
