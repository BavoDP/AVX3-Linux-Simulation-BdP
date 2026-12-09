using System;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.VCUEmulator.ViewModel
{
    public class VCUEmulatorViewModel : HWEmulatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VCUEmulatorViewModel( UInt32 unitInstance )
        {
            string VCUUmainHALFilePath = base.GetHALFilePath( "VCUmain" );
            string VCUgateHALFilePath = base.GetHALFilePath( "VCUgate" );

            try
            {
                // Main Micro
                this.MainMicro = new MicroViewModel( VCUUmainHALFilePath, unitInstance, 0 );

                this.MainGreenLocalNetworkStatusLED = new LEDViewModel( LEDColour.Green, this.MainMicro.IOPin( "GPIOE", "LED_GRN_SM" ) );
                this.MainRedLocalNetworkStatusLED = new LEDViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOE", "LED_RED_SM" ) );

                this.MainGreenExtensionStatusLED = new LEDViewModel( LEDColour.Green, this.MainMicro.IOPin( "GPIOC", "LED_GRN_EXT" ) );
                this.MainRedExtensionStatusLED = new LEDViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOC", "LED_RED_EXT" ) );

                this.MainMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainMicro );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "LocalNetworkStatus", this.MainGreenLocalNetworkStatusLED, this.MainRedLocalNetworkStatusLED ) );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "ExtensionStatus", this.MainGreenExtensionStatusLED, this.MainRedExtensionStatusLED ) );
                this.MainMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                // Gatekeeper Micro
                this.GateKeeperMicro = new MicroViewModel( VCUgateHALFilePath, unitInstance, 0 );

                this.GateKeeperGreenRemoteNetworkStatusLED = new LEDViewModel( LEDColour.Green, this.GateKeeperMicro.IOPin( "GPIOC", "LED_GRN_SG" ) );
                this.GateKeeperRedRemoteNetworkStatusLED = new LEDViewModel( LEDColour.Red, this.GateKeeperMicro.IOPin( "GPIOC", "LED_RED_SG" ) );

                this.GateKeeperMicroAndInterfaces = new MicroAndInterfacesViewModel( this.GateKeeperMicro );
                this.GateKeeperMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "RemoteNetworkStatus", this.GateKeeperGreenRemoteNetworkStatusLED, this.GateKeeperRedRemoteNetworkStatusLED ) );
                this.GateKeeperMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.GateKeeperMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

                this.MainGateKeeperUSARTLink = new USARTLinkViewModel( this.MainMicro.USART( "USART2" ), this.GateKeeperMicro.USART( "USART2" ) );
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
        public MicroViewModel MainMicro { get; private set; }

        public MicroViewModel GateKeeperMicro { get; private set; }

        public LEDViewModel MainGreenLocalNetworkStatusLED { get; private set; }

        public LEDViewModel MainRedLocalNetworkStatusLED { get; private set; }

        public LEDViewModel MainGreenExtensionStatusLED { get; private set; }

        public LEDViewModel MainRedExtensionStatusLED { get; private set; }

        public LEDViewModel GateKeeperGreenRemoteNetworkStatusLED { get; private set; }

        public LEDViewModel GateKeeperRedRemoteNetworkStatusLED { get; private set; }

        public USARTLinkViewModel MainGateKeeperUSARTLink { get; private set; }

        public MicroAndInterfacesViewModel MainMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel GateKeeperMicroAndInterfaces { get; private set; }
    }
}
