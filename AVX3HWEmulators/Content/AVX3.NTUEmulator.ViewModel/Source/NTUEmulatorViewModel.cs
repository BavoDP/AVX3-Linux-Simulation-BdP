using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.NTUEmulator.ViewModel
{
    public class NTUEmulatorViewModel : HWEmulatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NTUEmulatorViewModel( UInt32 unitInstance )
        {
            try
            {
                this.NTUmain = new MicroViewModel( base.GetHALFilePath( "NTUmain" ), unitInstance, 0 );

                this.GreenNetworkStatusLED = new LEDViewModel( LEDColour.Green, this.NTUmain.IOPin( "GPIOC", "LED_GREEN" ) );
                this.RedNetworkStatusLED = new LEDViewModel( LEDColour.Red, this.NTUmain.IOPin( "GPIOC", "LED_RED" ) );
                this.GreenExtensionStatusLED = new LEDViewModel( LEDColour.Green, this.NTUmain.IOPin( "GPIOE", "LED_XGREEN" ) );
                this.RedExtensionStatusLED = new LEDViewModel( LEDColour.Red, this.NTUmain.IOPin( "GPIOE", "LED_XRED" ) );

                this.MainMicroAndInterfaces = new MicroAndInterfacesViewModel( this.NTUmain );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "NetworkStatus", this.GreenNetworkStatusLED, this.RedNetworkStatusLED ) );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "ExtensionsStatus", this.GreenExtensionStatusLED, this.RedExtensionStatusLED ) );
                this.MainMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.NTUmain.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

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
        public MicroViewModel NTUmain { get; private set; }


        public LEDViewModel GreenNetworkStatusLED { get; private set; }

        public LEDViewModel RedNetworkStatusLED { get; private set; }

        public LEDViewModel GreenExtensionStatusLED { get; private set; }

        public LEDViewModel RedExtensionStatusLED { get; private set; }


        public MicroAndInterfacesViewModel MainMicroAndInterfaces { get; private set; }
    }
}
