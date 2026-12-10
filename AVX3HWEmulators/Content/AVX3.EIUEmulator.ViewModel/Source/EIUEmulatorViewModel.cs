using System;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.IPC.NamedPipes;
using HamJet.IPC;
using HamJet.Protocols.IPCProtocol;
using HamJet.Types.HJTypes;

namespace AVX3.EIUEmulator.ViewModel
{
    public class EIUEmulatorViewModel : HWEmulatorViewModel
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EIUEmulatorViewModel( UInt32 unitInstance )
        {

            string EIUmainHALFilePath = base.GetHALFilePath( "EIUmain" );
            string EIUethHALFilePath = base.GetHALFilePath( "EIUeth" );

            try
            {
                // EIUmain micro A
                this.MainAMicro = new MicroViewModel( EIUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroAStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // EIUmain micro B
                this.MainBMicro = new MicroViewModel( EIUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroBStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // Link between EIUmain A and EIUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART2" ), this.MainBMicro.USART( "USART2" ) );

                // EIUeth micro
                this.EthMicro = new MicroViewModel( EIUethHALFilePath, unitInstance, 0 );
                this.EthGreenStatusLED = new LEDViewModel( LEDColour.Green, this.EthMicro.IOPin( "GPIOG", "LED_GRN" ) );
                this.EthRedStatusLED = new LEDViewModel( LEDColour.Red, this.EthMicro.IOPin( "GPIOG", "LED_RED" ) );

                this.EthMicroAndInterfaces = new MicroAndInterfacesViewModel( this.EthMicro );
                this.EthMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroEthtatus", this.EthGreenStatusLED, this.EthRedStatusLED ) );


                this.EthMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_E", this.EthMicro.ADCChannel( "ADC1", "MON_5V_E" ), 6.6, 3.3, 1500, 1500 ) );

                // Links between EIUeth -> EIUMain A, and EIUeth -> EIUMain B
                this.EthMainAUSARTLink = new USARTLinkViewModel( this.EthMicro.USART( "USART2" ), this.MainAMicro.USART( "USART3" ) );
                this.EthMainBUSARTLink = new USARTLinkViewModel( this.EthMicro.USART( "USART6" ), this.MainBMicro.USART( "USART3" ) );

                // PENDING Ethernet / TCP hardware - IF that is needed here at all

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

        public MicroViewModel EthMicro { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }

        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public LEDViewModel EthGreenStatusLED { get; private set; }

        public LEDViewModel EthRedStatusLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public USARTLinkViewModel EthMainAUSARTLink { get; private set; }

        public USARTLinkViewModel EthMainBUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel EthMicroAndInterfaces { get; private set; }

    }
}
