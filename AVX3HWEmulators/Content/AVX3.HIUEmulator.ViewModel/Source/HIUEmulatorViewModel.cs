using System;
using System.Runtime.InteropServices;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.HIUEmulator.ViewModel
{
    public class HIUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HIUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, string axis1Name, double axis1MaxAngleFromCentre )
        {
            string CIUmainHALFilePath = base.GetHALFilePath( "CIUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( CIUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( CIUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                var mainAMon5V = new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( mainAMon5V );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                var mainBMon5V = new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( mainBMon5V );

                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART2" ), this.MainBMicro.USART( "USART2" ) );

                var takeControlButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN3" ),
                                                                   this.MainBMicro.ADCChannel( "ADC2", "BTN3" ),
                                                                   HMISymbolDatabase.HelmSymbol );


                var takeControlAvailablityLamp = new DoubleLEDLampViewModel( "Take Control Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN1" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN2" ) ) );
                this.IlluminatedTakeControlButton = new SharedDoubleLEDIlluminatedButtonViewModel( takeControlButton, takeControlAvailablityLamp );

                this.Axis1 = new SharedRotationalAxisViewModel( axis1Name,
                                                                axis1MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "Mag1", "Rotation1" ),
                                                                this.MainBMicro.ADCChannel( "Mag1", "Rotation1" ) );

                var lockedLED1 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK1" ) );
                var lockedLED2 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK2" ) );
                var lockedLED3 = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK3" ) );
                var lockedLamp = new TripleLEDLampViewModel( "Locked", lockedLED1, lockedLED2, lockedLED3 );

                var inControlLED1 = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_CTRL3" ) );
                var inControlLED2 = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_CTRL4" ) );
                var inControlLamp = new DoubleLEDLampViewModel( "In-Control", inControlLED1, inControlLED2 );

                this.ControlLamp = new ControlLampViewModel( "Control", inControlLamp, lockedLamp );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.TakeControlButton, takeControlButton );
                _inputManager.Register( this.Axis1 );

                //Register Leds
                _inputManager.Register( AutomationIdentifier.MainAGreenLED, this.MainAGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainARedLED, this.MainARedStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBGreenLED, this.MainBGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBRedLED, this.MainBRedStatusLED );

                _inputManager.Register( AutomationIdentifier.MainAMon5V, mainAMon5V );
                _inputManager.Register( AutomationIdentifier.MainBMon5V, mainBMon5V );

                _inputManager.Register( AutomationIdentifier.ControlLockedLED1, lockedLED1 );
                _inputManager.Register( AutomationIdentifier.ControlLockedLED2, lockedLED2 );
                _inputManager.Register( AutomationIdentifier.ControlLockedLED3, lockedLED3 );

                _inputManager.Register( AutomationIdentifier.InControlLED1, inControlLED1 );
                _inputManager.Register( AutomationIdentifier.InControlLED2, inControlLED2 );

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
            this.Axis1.JumpToZero();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public override bool AutoCentre
        {
            get => this.Axis1.AutoCentre;
            set => this.Axis1.AutoCentre = value;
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


        public ControlLampViewModel ControlLamp { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedTakeControlButton { get; private set; }

        public SharedRotationalAxisViewModel Axis1 { get; private set; }
    }
}
