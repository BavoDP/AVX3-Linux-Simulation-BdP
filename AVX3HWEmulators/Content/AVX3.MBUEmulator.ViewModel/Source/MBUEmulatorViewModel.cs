using System;
using System.Runtime.InteropServices;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.MBUEmulator.ViewModel
{
    public class MBUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public MBUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, string axis1Name, double axis1MaxAngleFromCentre,
            string axis2Name, double axis2MaxAngleFromCentre, string axis3Name, double axis3MaxAngleFromCentre )
        {
            string MBUmainHALFilePath = base.GetHALFilePath( "MBUmain" );

            try
            {
                this.MainAMicro = new MicroViewModel( MBUmainHALFilePath, unitInstance, 0 );
                this.MainBMicro = new MicroViewModel( MBUmainHALFilePath, unitInstance, 1 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MB", this.MainAMicro.ADCChannel( "ADC2", "MON_5V_MB" ), 5.75, 3.3, 1000, 1500 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MH", this.MainAMicro.ADCChannel( "ADC2", "MON_5V_MH" ), 5.75, 3.3, 1000, 1500 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MS", this.MainAMicro.ADCChannel( "ADC2", "MON_5V_MS" ), 5.75, 3.3, 1000, 1500 ) );

                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MB", this.MainBMicro.ADCChannel( "ADC2", "MON_5V_MB" ), 5.75, 3.3, 1000, 1500 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MH", this.MainBMicro.ADCChannel( "ADC2", "MON_5V_MH" ), 5.75, 3.3, 1000, 1500 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_MS", this.MainBMicro.ADCChannel( "ADC2", "MON_5V_MS" ), 5.75, 3.3, 1000, 1500 ) );

                this.Axis1 = new SharedRotationalAxisViewModel( axis1Name,
                                                                axis1MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "MAG_Y" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "MAG_Y" ) );

                this.Axis2 = new SharedRotationalAxisViewModel( axis2Name,
                                                                axis2MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "MAG_X" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "MAG_X" ) );

                this.Axis3 = new SharedRotationalAxisViewModel( axis3Name,
                                                                axis3MaxAngleFromCentre, _AxisDefault,
                                                                this.MainAMicro.ADCChannel( "ADC2", "MAG_R" ),
                                                                this.MainBMicro.ADCChannel( "ADC2", "MAG_R" ) );

                // Control Lamps
                this.LockedLamp = new TripleLEDLampViewModel( "Locked", new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_BAS", "LED_LOCK1" ) ),
                                                                            new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_BAS", "LED_LOCK2" ) ),
                                                                            new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_BAS", "LED_LOCK3" ) ) );
                this.InControlLamp = new DoubleLEDLampViewModel( "In-Control", new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_CTRL1" ) ),
                                                                                   new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_CTRL2" ) ) );
                this.ControlLamp = new ControlLampViewModel( "Control", this.InControlLamp, this.LockedLamp );

                // Take Control Button
                this.TakeControlButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                    this.MainBMicro.ADCChannel( "ADC2", "BTN_TC" ),
                                                                   HMISymbolDatabase.HelmSymbol );
                this.TakeControlAvailablityLamp = new DoubleLEDLampViewModel( "Take Control Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_TC1" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_TC2" ) ) );
                this.IlluminatedTakeControlButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.TakeControlButton, this.TakeControlAvailablityLamp );

                // Virtual Anchor Button
                this.VirtualAnchorButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                   this.MainBMicro.ADCChannel( "ADC2", "BTN_VA" ),
                                                   HMISymbolDatabase.AnchorSymbol );
                this.VirtualAnchorAvailablityLamp = new DoubleLEDLampViewModel( "Virtual Anchor Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_VA1" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_VA2" ) ) );
                this.IlluminatedVirtualAnchorButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.VirtualAnchorButton, this.VirtualAnchorAvailablityLamp );

                // Station Keeping Button
                this.StationKeepingButton = new SharedButtonViewModel( this.MainAMicro.ADCChannel( "ADC2", "BTN_SK" ),
                                                   this.MainBMicro.ADCChannel( "ADC2", "BTN_SK" ),
                                                   HMISymbolDatabase.StationKeepingSymbol );
                this.StationKeepingAvailablityLamp = new DoubleLEDLampViewModel( "Station Keeping Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_SK1" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_BAS", "LED_BTN_SK2" ) ) );
                this.IlluminatedStationKeepingButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.StationKeepingButton, this.StationKeepingAvailablityLamp );

                // Hold Button
                this.HoldButton = new SharedGPIOButtonViewModel( this.MainAMicro.IOPin( "LED_HDL", "SW_HOLD" ),
                                                   this.MainBMicro.IOPin( "LED_HDL", "SW_HOLD" ),
                                                   HMISymbolDatabase.HoldSymbol );
                this.HoldButtonStatusLamp = new DoubleLEDLampViewModel( "Hold Button Status",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_HOLD" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_HOLD" ) ) );
                this.IlluminatedHoldButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.HoldButton, this.HoldButtonStatusLamp );

                // Gain Minus Button
                this.GainMinusButton = new SharedGPIOButtonViewModel( this.MainAMicro.IOPin( "LED_HDL", "SW_MINUS" ),
                                                   this.MainBMicro.IOPin( "LED_HDL", "SW_MINUS" ),
                                                   HMISymbolDatabase.MinusSymbol );
                this.GainMinusAvailablityLamp = new DoubleLEDLampViewModel( "Gain Minus Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_MINUS" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_MINUS" ) ) );
                this.IlluminatedGainMinusButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.GainMinusButton, this.GainMinusAvailablityLamp );

                // Gain Plus Button
                this.GainPlusButton = new SharedGPIOButtonViewModel( this.MainAMicro.IOPin( "LED_HDL", "SW_PLUS" ),
                                                   this.MainBMicro.IOPin( "LED_HDL", "SW_PLUS" ),
                                                   HMISymbolDatabase.PlusSymbol );
                this.GainPlusAvailablityLamp = new DoubleLEDLampViewModel( "Gain Plus Availability",
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_PLUS" ) ),
                                                                             new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_STATUS_PLUS" ) ) );
                this.IlluminatedGainPlusButton = new SharedDoubleLEDIlluminatedButtonViewModel( this.GainPlusButton, this.GainPlusAvailablityLamp );

                // Indicators
                this.VirtualAnchorLamp = new DoubleLEDLampViewModel( "Virtual Anchor",
                                                              new PWMLEDViewModel( LEDColour.Blue, this.MainAMicro.PWMChannel( "LED_HDL", "LED_ANCHOR1" ) ),
                                                              new PWMLEDViewModel( LEDColour.Blue, this.MainAMicro.PWMChannel( "LED_HDL", "LED_ANCHOR2" ) ) );

                this.StationKeepingLamp = new DoubleLEDLampViewModel( "Station Keeping",
                                              new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_ARROW" ) ),
                                              new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_DIMARROW" ) ) );

                this.VesselLamp = new PWMLEDViewModel( LEDColour.White, this.MainAMicro.PWMChannel( "LED_HDL", "LED_BOAT" ) );

                this.FaultNotificationLamp = new TripleLEDLampViewModel( "Notification Lamp",
                                                                          new PWMLEDViewModel( LEDColour.Red, this.MainAMicro.PWMChannel( "LED_HDL", "LED_SKIM_FAULT_RED" ) ),
                                                                          new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_SKIM_FAULT_YELLOW" ) ),
                                                                          new PWMLEDViewModel( LEDColour.Green, this.MainAMicro.PWMChannel( "LED_HDL", "LED_SKIM_FAULT_GREEN" ) ) );

                this.TextLeftLamp = new DoubleLEDLampViewModel( "Text Left",
                              new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_WARNING_1" ) ),
                              new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_WARNING_2" ) ) );

                this.TextRightLamp = new DoubleLEDLampViewModel( "Text Right",
                            new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_WARNING_3" ) ),
                            new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_WARNING_4" ) ) );

                this.ManualLamp = new PWMLEDViewModel( LEDColour.Orange, this.MainAMicro.PWMChannel( "LED_HDL", "LED_WARNING_MANUAL" ) );

                this.Gamepad = new GamepadViewModel( "xbox" );
                this.Gamepad.BindLSx( this.Axis2 );
                this.Gamepad.BindLSy( this.Axis1 );
                this.Gamepad.BindRSx( this.Axis3 );
                this.Gamepad.BindBtnA( this.TakeControlButton );
                this.Gamepad.BindBtnB( this.StationKeepingButton );
                this.Gamepad.BindBtnX( this.VirtualAnchorButton );
                this.Gamepad.BindBtnLB( this.GainMinusButton );
                this.Gamepad.BindBtnRB( this.GainPlusButton );
                this.Gamepad.BindBtnRT( this.HoldButton, 0.5 );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( this.Axis1 );
                _inputManager.Register( this.Axis2 );
                _inputManager.Register( this.Axis3 );

                _inputManager.Register( AutomationIdentifier.TakeControlButton, this.TakeControlButton );
                _inputManager.Register( AutomationIdentifier.VirtualAnchorButton, this.VirtualAnchorButton );
                _inputManager.Register( AutomationIdentifier.StationKeepingButton, this.StationKeepingButton );
                _inputManager.Register( AutomationIdentifier.GainPlusButton, this.GainPlusButton );
                _inputManager.Register( AutomationIdentifier.GainMinusButton, this.GainMinusButton );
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


        public USARTLinkViewModel BackupMainUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }


        public SharedRotationalAxisViewModel Axis1 { get; private set; }

        public SharedRotationalAxisViewModel Axis2 { get; private set; }

        public SharedRotationalAxisViewModel Axis3 { get; private set; }


        public ControlLampViewModel ControlLamp { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedTakeControlButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedVirtualAnchorButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedStationKeepingButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedGainMinusButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedHoldButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel IlluminatedGainPlusButton { get; private set; }


        public DoubleLEDLampViewModel VirtualAnchorLamp { get; private set; }

        public DoubleLEDLampViewModel StationKeepingLamp { get; private set; }

        public PWMLEDViewModel VesselLamp { get; private set; }

        public TripleLEDLampViewModel FaultNotificationLamp { get; private set; }

        public DoubleLEDLampViewModel TextLeftLamp { get; private set; }

        public DoubleLEDLampViewModel TextRightLamp { get; private set; }

        public PWMLEDViewModel ManualLamp { get; private set; }


        public GamepadViewModel Gamepad { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Private Data
        ////////////////////////////////////////////////////////////////////////
        private DoubleLEDLampViewModel InControlLamp { get; set; }

        private TripleLEDLampViewModel LockedLamp { get; set; }

        private SharedButtonViewModel TakeControlButton { get; set; }

        private DoubleLEDLampViewModel TakeControlAvailablityLamp { get; set; }


        private SharedButtonViewModel VirtualAnchorButton { get; set; }

        private DoubleLEDLampViewModel VirtualAnchorAvailablityLamp { get; set; }


        private SharedButtonViewModel StationKeepingButton { get; set; }

        private DoubleLEDLampViewModel StationKeepingAvailablityLamp { get; set; }


        private SharedGPIOButtonViewModel HoldButton { get; set; }

        private DoubleLEDLampViewModel HoldButtonStatusLamp { get; set; }


        private SharedGPIOButtonViewModel GainMinusButton { get; set; }

        private DoubleLEDLampViewModel GainMinusAvailablityLamp { get; set; }

        private SharedGPIOButtonViewModel GainPlusButton { get; set; }

        private DoubleLEDLampViewModel GainPlusAvailablityLamp { get; set; }

    }
}
