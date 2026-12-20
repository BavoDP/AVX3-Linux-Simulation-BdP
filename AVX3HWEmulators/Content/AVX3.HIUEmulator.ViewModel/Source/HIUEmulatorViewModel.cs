using System;
using System.Runtime.InteropServices;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using AVX3.HIUEmulator.Model;

namespace AVX3.HIUEmulator.ViewModel
{
    public class HIUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );


        private readonly HIUEmulatorModel _model;   

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HIUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, string axis1Name, double axis1MaxAngleFromCentre )
        {
            string CIUmainHALFilePath = base.GetHALFilePath( "CIUmain" );

            try
            {
                _model = new HIUEmulatorModel( unitInstance, uiPipeName, axis1Name, axis1MaxAngleFromCentre );

                var takeControlButton = new SharedButtonViewModel( _model.MainAMicro.ADCChannel( "ADC2", "BTN3" ),
                                                                   _model.MainBMicro.ADCChannel( "ADC2", "BTN3" ),
                                                                   HMISymbolDatabase.HelmSymbol );


                var takeControlAvailablityLamp = new DoubleLEDLampViewModel( "Take Control Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, _model.MainAMicro.PWMChannel( "LED", "LED_BTN1" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, _model.MainAMicro.PWMChannel( "LED", "LED_BTN2" ) ) );
                this.IlluminatedTakeControlButton = new SharedDoubleLEDIlluminatedButtonViewModel( takeControlButton, takeControlAvailablityLamp );

                this.Axis1 = new SharedRotationalAxisViewModel( axis1Name,
                                                                axis1MaxAngleFromCentre, _AxisDefault,
                                                                _model.MainAMicro.ADCChannel( "Mag1", "Rotation1" ),
                                                                _model.MainBMicro.ADCChannel( "Mag1", "Rotation1" ) );

                var lockedLED1 = new PWMLEDViewModel( LEDColour.Orange, _model.MainAMicro.PWMChannel( "LED", "LED_LOCK1" ) );
                var lockedLED2 = new PWMLEDViewModel( LEDColour.Orange, _model.MainAMicro.PWMChannel( "LED", "LED_LOCK2" ) );
                var lockedLED3 = new PWMLEDViewModel( LEDColour.Orange, _model.MainAMicro.PWMChannel( "LED", "LED_LOCK3" ) );
                var lockedLamp = new TripleLEDLampViewModel( "Locked", lockedLED1, lockedLED2, lockedLED3 );

                var inControlLED1 = new PWMLEDViewModel( LEDColour.White, _model.MainAMicro.PWMChannel( "LED", "LED_CTRL3" ) );
                var inControlLED2 = new PWMLEDViewModel( LEDColour.White, _model.MainAMicro.PWMChannel( "LED", "LED_CTRL4" ) );
                var inControlLamp = new DoubleLEDLampViewModel( "In-Control", inControlLED1, inControlLED2 );

                this.ControlLamp = new ControlLampViewModel( "Control", inControlLamp, lockedLamp );

                _model.InputManager.Register( AutomationIdentifier.TakeControlButton, takeControlButton );
                _model.InputManager.Register( this.Axis1 );

                //Register Leds
                _model.InputManager.Register( AutomationIdentifier.MainAGreenLED, _model.MainAGreenStatusLED );
                _model.InputManager.Register( AutomationIdentifier.MainARedLED, _model.MainARedStatusLED );
                _model.InputManager.Register( AutomationIdentifier.MainBGreenLED, _model.MainBGreenStatusLED );
                _model.InputManager.Register( AutomationIdentifier.MainBRedLED, _model.MainBRedStatusLED );

                _model.InputManager.Register( AutomationIdentifier.ControlLockedLED1, lockedLED1 );
                _model.InputManager.Register( AutomationIdentifier.ControlLockedLED2, lockedLED2 );
                _model.InputManager.Register( AutomationIdentifier.ControlLockedLED3, lockedLED3 );

                _model.InputManager.Register( AutomationIdentifier.InControlLED1, inControlLED1 );
                _model.InputManager.Register( AutomationIdentifier.InControlLED2, inControlLED2 );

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

        public MicroViewModel MainAMicro => _model.MainAMicro;

        public MicroViewModel MainBMicro => _model.MainBMicro;

        public LEDViewModel MainAGreenStatusLED => _model.MainAGreenStatusLED;

        public LEDViewModel MainARedStatusLED => _model.MainARedStatusLED;


        public LEDViewModel MainBGreenStatusLED => _model.MainBGreenStatusLED;

        public LEDViewModel MainBRedStatusLED => _model.MainBRedStatusLED;


        public USARTLinkViewModel MainAMainBUSARTLink => _model.MainAMainBUSARTLink;


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces => _model.MainAMicroAndInterfaces;

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces => _model.MainBMicroAndInterfaces;




        public ControlLampViewModel ControlLamp { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedTakeControlButton { get; private set; }

        public SharedRotationalAxisViewModel Axis1 { get; private set; }
    }
}
