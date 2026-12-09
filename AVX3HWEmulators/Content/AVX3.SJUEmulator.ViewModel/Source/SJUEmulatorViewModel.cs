using System;
using System.Runtime.InteropServices;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.SJUEmulator.ViewModel
{
    public class SJUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SJUEmulatorViewModel( string uiPipeName, UInt32 unitInstance, string axis1Name, double axis1MaxAngleFromCentre )
        {
            string xJUmainHALFilePath = base.GetHALFilePath( "xJUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( xJUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( xJUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus",
                                                          this.MainAGreenStatusLED,
                                                          this.MainARedStatusLED ) );

                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                              this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                              6.6, 3.3, 1000, 1000 ) );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus",
                                                                                    this.MainBGreenStatusLED,
                                                                                    this.MainBRedStatusLED ) );

                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                              this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                              6.6, 3.3, 1000, 1000 ) );

                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.MainBMicro.USART( "USART1" ) );

                this.Axis = new SharedRotationalAxisViewModel( axis1Name,
                                                               axis1MaxAngleFromCentre, _AxisDefault,
                                                               this.MainAMicro.ADCChannel( "MAG", "MAG_0" ),
                                                               this.MainBMicro.ADCChannel( "MAG", "MAG_0" ) );

                var takeControlButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                   this.MainBMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                   HMISymbolDatabase.HelmSymbol );

                var takeControlAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_TC" ) );

                this.IlluminatedTakeControlButton = new SharedSingleLEDIlluminatedButtonViewModel( takeControlButton, takeControlAvailablityLamp );

                var lockedLED1 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK1" ) );
                var lockedLED2 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK2" ) );
                var lockedLamp = new DoubleLEDLampViewModel( "Locked", lockedLED1, lockedLED2);

                var inControlLED = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_IN_CTRL" ) );
                var inControlLamp = new SingleLEDLampViewModel( "In-Control", inControlLED );

                this.ControlLamp = new SingleControlLampViewModel( "Control", inControlLamp, lockedLamp );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( this.Axis );
                _inputManager.Register( AutomationIdentifier.TakeControlButton, takeControlButton );
            }
            catch ( Exception e )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        public override void DoCentre()
        {
            this.Axis.JumpToZero();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public override bool AutoCentre
        {
            get => this.Axis.AutoCentre;
            set => this.Axis.AutoCentre = value;
        }

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }


        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }


        public SingleControlLampViewModel ControlLamp { get; private set; }

        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedTakeControlButton { get; private set; }

        public SharedRotationalAxisViewModel Axis { get; private set; }
    }
}
