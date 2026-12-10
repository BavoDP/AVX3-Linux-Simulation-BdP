using System;
using System.Runtime.InteropServices;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.DLUEmulator.ViewModel
{
    public class DLUEmulatorViewModel : CenterableHWEmulatorViewModel
    {
        private const double _AxisDefault = 0.0;

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private bool _leversAreJoined = false;

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DLUEmulatorViewModel( UInt32 unitInstance, string uiPipeName,
                                        string axis1Name, double axis1MaxAngleFromCentre,
                                        string axis2Name, double axis2MaxAngleFromCentre,
                                        double axis1Default = _AxisDefault, double axis2Default = _AxisDefault )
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

                this.Axis1 = new SharedRotationalAxisViewModel( axis1Name,
                                                                axis1MaxAngleFromCentre, axis1Default,
                                                                this.MainAMicro.ADCChannel( "Mag1", "Rotation1" ),
                                                                this.MainBMicro.ADCChannel( "Mag2", "Rotation2" ) );

                this.Axis2 = new SharedRotationalAxisViewModel( axis2Name,
                                                                axis2MaxAngleFromCentre, axis2Default,
                                                                this.MainAMicro.ADCChannel( "Mag2", "Rotation2" ),
                                                                this.MainBMicro.ADCChannel( "Mag1", "Rotation1" ) );

                this.JoinedAxes = new JoinedDualSharedRotationalAxisViewModel( "Joined", this.Axis1, this.Axis2 );

                this.AutoCentre = false;

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( this.Axis1 );
                _inputManager.Register( this.Axis2 );

                _inputManager.Register( AutomationIdentifier.MainAGreenLED, this.MainAGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainARedLED, this.MainARedStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBGreenLED, this.MainBGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainBRedLED, this.MainBRedStatusLED );

                _inputManager.Register( AutomationIdentifier.MainAMon5V, mainAMon5V );
                _inputManager.Register( AutomationIdentifier.MainBMon5V, mainBMon5V );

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
            this.JoinedAxes.JumpToZero();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public bool LeversAreJoined
        {
            get => _leversAreJoined;

            set
            {
                _leversAreJoined = value;
                if ( _leversAreJoined )
                {
                    this.Axis1.Input = this.JoinedAxes.ControllingAxis.Input;
                    this.Axis2.Input = this.JoinedAxes.ControllingAxis.Input;
                    this.JoinedAxes.Input = this.JoinedAxes.ControllingAxis.Input;
                }
                this.SignalPropertyChanged();
            }
        }


        public override bool AutoCentre
        {
            get => _autoCentre;
            set
            {
                _autoCentre = value;
                this.Axis1.AutoCentre = _autoCentre;
                this.Axis2.AutoCentre = _autoCentre;
                this.JoinedAxes.AutoCentre = _autoCentre;
                this.SignalPropertyChanged();
            }
        }

        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }


        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }


        public USARTLinkViewModel BackupMainUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }


        public SharedRotationalAxisViewModel Axis1 { get; private set; }

        public SharedRotationalAxisViewModel Axis2 { get; private set; }

        public JoinedDualSharedRotationalAxisViewModel JoinedAxes { get; private set; }

    }
}
