using System;
using System.ComponentModel;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class JoinedDualSharedRotationalAxisViewModel : BaseViewModel
    {
        private SharedRotationalAxisViewModel _axis1;
        private SharedRotationalAxisViewModel _axis2;
        private SharedRotationalAxisViewModel _controllingAxis;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public JoinedDualSharedRotationalAxisViewModel( String label,
                                                        SharedRotationalAxisViewModel axis1,
                                                        SharedRotationalAxisViewModel axis2 ) : base( label )
        {
            _axis1 = axis1;
            _axis2 = axis2;
            _controllingAxis = axis2;
            this.ControllingAxis.PropertyChanged += this.OnControllingAxisPropertyChanged;
            this.SliderStarted = new RelayCommand( param => this.OnSlidingStarted() );
            this.SliderStopped = new RelayCommand( param => this.OnSlidingStopped() );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public routines
        ////////////////////////////////////////////////////////////////////////

        public void JumpToZero()
        {
            this.Input = this.ControllingAxis.Default;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public RelayCommand SliderStarted { get; private set; }

        public RelayCommand SliderStopped { get; private set; }

        public SharedRotationalAxisViewModel ControllingAxis => _controllingAxis;

        public double Input
        {
            get => this.ControllingAxis.Input;

            set
            {
                _axis1.Input = value;
                _axis2.Input = value;
            }
        }

        public bool AutoCentre
        {
            get => this.ControllingAxis.AutoCentre;
            set
            {
                _axis1.AutoCentre = value;
                _axis2.AutoCentre = value;
            }
        }


        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////

        private void OnSlidingStopped()
        {
            _axis1.SliderActivityIsPresent = false;
            _axis2.SliderActivityIsPresent = false;
        }

        private void OnSlidingStarted()
        {
            _axis1.SliderActivityIsPresent = true;
            _axis2.SliderActivityIsPresent = true;
        }


        private void OnControllingAxisPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( BaseAxisViewModel.Input ) )
            {
                this.SignalPropertyChanged( nameof( this.Input ) );
            }
            else if ( e.PropertyName == nameof( SharedRotationalAxisViewModel.AutoCentre ) )
            {
                this.SignalPropertyChanged( nameof( this.AutoCentre ) );
            }
            else
            {
                // Unimportant Property name
            }
        }
    }
}
