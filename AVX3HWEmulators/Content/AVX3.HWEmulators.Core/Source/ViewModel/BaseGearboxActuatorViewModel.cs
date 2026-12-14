using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

using HamJet.Types.HJTypes;


namespace AVX3.HWEmulators.ViewModel
{
    public abstract class BaseGearboxActuatorViewModel : ObservableViewModelBase
    {
        public GearboxState GearboxActuationState
        {
            get { return _currentState; }
            protected set
            {
                _currentState = value;
                this.SignalPropertyChanged( nameof( this.DriveSolenoid ) );
                this.SignalPropertyChanged( nameof( this.NeutralSolenoid ) );
                this.SignalPropertyChanged( nameof( this.BackflushSolenoid ) );
                base.SignalPropertyChanged();
            }
        }

        public bool DriveSolenoid => this.GearboxActuationState == GearboxState.Drive;

        public bool NeutralSolenoid => this.GearboxActuationState == GearboxState.Neutral;

        public bool BackflushSolenoid => this.GearboxActuationState == GearboxState.Backflush;


        ///////////////////////////////////////////////////////////////////////
        // Private data
        ///////////////////////////////////////////////////////////////////////
        private GearboxState _currentState = GearboxState.Unknown;
    }

}
