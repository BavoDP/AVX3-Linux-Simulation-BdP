using System;
using System.Runtime.InteropServices;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.HRJUEmulator.ViewModel
{
    public class HRJUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HRJUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, string axis1Name, double axis1MaxAngleFromCentre,
            string axis2Name, double axis2MaxAngleFromCentre, string axis3Name, double axis3MaxAngleFromCentre )
        {
            string HRJUmainHALFilePath = base.GetHALFilePath( "xJUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( HRJUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( HRJUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                                                         this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                                                         6.6, 3.3, 1500, 1500 ) );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V",
                                                                                         this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ),
                                                                                         6.6, 3.3, 1500, 1500 ) );

                this.Axis1 = new SharedRotationalAxisViewModel( axis1Name,
                                                                axis1MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "BUF_X" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "BUF_X" ) );

                this.Axis2 = new SharedRotationalAxisViewModel( axis2Name,
                                                                axis2MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "BUF_Y" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "BUF_Y" ) );

                this.Axis3 = new SharedRotationalAxisViewModel( axis3Name,
                                                                axis3MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "BUF_R" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "BUF_R" ) );

                // Control Lamps
                this.LockedLamp = new DoubleLEDLampViewModel( "Locked", new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK1" ) ),
                                                                        new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_LOCK2" ) ) );

                this.InControlLamp = new SingleLEDLampViewModel( "In-Control",
                                    new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_IN_CTRL" ) ) );

                this.ControlLamp = new SingleControlLampViewModel( "Control", this.InControlLamp, this.LockedLamp );

                // Take Control Button
                this.TakeControlButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                    this.MainBMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                    HMISymbolDatabase.HelmSymbol );

                this.TakeControlAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_TC" ) );

                this.IlluminatedTakeControlButton = new SharedSingleLEDIlluminatedButtonViewModel( this.TakeControlButton, this.TakeControlAvailablityLamp );

                // Virtual Anchor Button
                this.VirtualAnchorButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                                      this.MainBMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                                      HMISymbolDatabase.AnchorSymbol );

                this.VirtualAnchorAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_VA" ) );

                this.IlluminatedVirtualAnchorButton = new SharedSingleLEDIlluminatedButtonViewModel( this.VirtualAnchorButton, this.VirtualAnchorAvailablityLamp );

                // Station Keeping Button
                this.StationKeepingButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_SK" ),
                                                                       this.MainBMicro.ADCChannel( "ADC2", "BTN_SK" ),
                                                                       HMISymbolDatabase.StationKeepingSymbol );

                this.StationKeepingAvailablityLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BTN_SK" ) );

                this.IlluminatedStationKeepingButton = new SharedSingleLEDIlluminatedButtonViewModel( this.StationKeepingButton, this.StationKeepingAvailablityLamp );

                // Indicators
                this.VirtualAnchorLamp = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_VA" ) );

                this.StationKeepingLamp = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_SK" ) );

                this.VesselLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED", "LED_BOAT" ) );

                this.FaultNotificationLamp = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_AL" ) );

                this.TextLamp = new DoubleLEDLampViewModel( "Text",
                                      new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_TEXT1" ) ),
                                      new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED", "LED_TEXT2" ) ) );

                // Deadman Switch
                this.DeadmanSwitch = new SharedADCInputViewModel( "DM", this.MainAMicro.ADCChannel( "ADC2", "DM_SW" ),
                                                                        this.MainBMicro.ADCChannel( "ADC2", "DM_SW" ),
                                                                        true );

                // Sounder
                this.AlarmSounder = new SounderViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOE", "BEEP_EN" ) );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( this.Axis1 );
                _inputManager.Register( this.Axis2 );
                _inputManager.Register( this.Axis3 );
                _inputManager.Register( AutomationIdentifier.TakeControlButton, this.TakeControlButton );
                _inputManager.Register( AutomationIdentifier.VirtualAnchorButton, this.VirtualAnchorButton );
                _inputManager.Register( AutomationIdentifier.StationKeepingButton, this.StationKeepingButton );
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
            this.Axis2.JumpToZero();
            this.Axis3.JumpToZero();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override bool AutoCentre
        {
            get => _autoCentre;
            set
            {
                _autoCentre = value;
                this.Axis1.AutoCentre = _autoCentre;
                this.Axis2.AutoCentre = _autoCentre;
                this.Axis3.AutoCentre = _autoCentre;
            }
        }

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }


        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }


        public SharedRotationalAxisViewModel Axis1 { get; private set; }

        public SharedRotationalAxisViewModel Axis2 { get; private set; }

        public SharedRotationalAxisViewModel Axis3 { get; private set; }


        public SingleControlLampViewModel ControlLamp { get; private set; }


        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedTakeControlButton { get; private set; }

        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedVirtualAnchorButton { get; private set; }

        public SharedSingleLEDIlluminatedButtonViewModel IlluminatedStationKeepingButton { get; private set; }


        public PWMLEDViewModel VirtualAnchorLamp { get; private set; }

        public PWMLEDViewModel StationKeepingLamp { get; private set; }

        public PWMLEDViewModel VesselLamp { get; private set; }

        public PWMLEDViewModel FaultNotificationLamp { get; private set; }

        public DoubleLEDLampViewModel TextLamp { get; private set; }

        public SharedADCInputViewModel DeadmanSwitch { get; private set; }

        public SounderViewModel AlarmSounder { get; private set; }


        ////////////////////////////////////////////////////////////////////////
        // Private Data
        ////////////////////////////////////////////////////////////////////////
        private SingleLEDLampViewModel InControlLamp { get; set; }

        private DoubleLEDLampViewModel LockedLamp { get; set; }

        private SharedButtonViewModel TakeControlButton { get; set; }

        private PWMLEDViewModel TakeControlAvailablityLamp { get; set; }

        private SharedButtonViewModel VirtualAnchorButton { get; set; }

        private PWMLEDViewModel VirtualAnchorAvailablityLamp { get; set; }

        private SharedButtonViewModel StationKeepingButton { get; set; }

        private PWMLEDViewModel StationKeepingAvailablityLamp { get; set; }
    }
}
