using System;
using System.Runtime.InteropServices;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using AVX3.DLUEmulator.Model;

namespace AVX3.DLUEmulator.ViewModel
{
    public class DLUEmulatorViewModel : CenterableHWEmulatorViewModel
    {

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        private bool _leversAreJoined = false;

        private readonly DLUEmulatorModel _model;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DLUEmulatorViewModel( UInt32 unitInstance, string uiPipeName,
                                        string axis1Name, double axis1MaxAngleFromCentre,
                                        string axis2Name, double axis2MaxAngleFromCentre,
                                        double axis1Default, double axis2Default)
        {
            string CIUmainHALFilePath = base.GetHALFilePath( "CIUmain" );

            try
            {

                _model = new DLUEmulatorModel( unitInstance, uiPipeName, axis1Name, axis1MaxAngleFromCentre, axis2Name, axis2MaxAngleFromCentre, axis1Default, axis2Default );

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

                _model.InputManager.Register( this.Axis1 );
                _model.InputManager.Register( this.Axis2 );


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

        public MicroViewModel MainAMicro => _model.MainAMicro;

        public MicroViewModel MainBMicro => _model.MainBMicro;


        public LEDViewModel MainAGreenStatusLED => _model.MainAGreenStatusLED;

        public LEDViewModel MainARedStatusLED => _model.MainARedStatusLED;

        public LEDViewModel MainBGreenStatusLED => _model.MainBGreenStatusLED;  

        public LEDViewModel MainBRedStatusLED => _model.MainBRedStatusLED;


        public USARTLinkViewModel MainAMainBUSARTLink => _model.MainAMainBUSARTLink;


        public USARTLinkViewModel BackupMainUSARTLink => _model.BackupMainUSARTLink;


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces => _model.MainAMicroAndInterfaces;

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces => _model.MainBMicroAndInterfaces;


        public SharedRotationalAxisViewModel Axis1 { get; private set; }

        public SharedRotationalAxisViewModel Axis2 { get; private set; }

        public JoinedDualSharedRotationalAxisViewModel JoinedAxes { get; private set; }

    }
}
