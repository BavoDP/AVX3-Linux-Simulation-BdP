using System;
using System.Timers;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class SharedRotationalAxisViewModel : BaseAxisViewModel
    {
        // NOTE: These are the Calibration points. These numbers should line up with all default Calibrations for Win32 Simulation Node Apps.
        // I.e. EVERYTHING gets calibrated to +/- 102%
        // See the XML Definition files in: AVX3MemoryStructrures => '<micro>EnvironmentHardwareTable.XML'
        // and also the Generated files in: AVX3MemoryStructrures-Win32 => 'Win32<micro>EnvironmentHardwareTable.cpp'
        protected const double _NominalMaximumPosition = 102.0;
        protected const double _NominalMinimumPosition = -102.0;

        private readonly double _AutoCentreStepSize;

        private double _scaleFactor;
        private double _offset;
        private Timer _autoCentreTimer;
        private bool _autoCentre;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedRotationalAxisViewModel( String label,
                                              double maxAngleFromCentre,
                                              double candidateDefaultValue,
                                              ADCChannel sensorVoltageChannelA,
                                              ADCChannel sensorVoltageChannelB ) :
            base( label )
        {
            _AutoCentreStepSize = ( _MaximumPosition / 10 );

            this.SensorA = new SensorViewModel( $"{label} SensorA", sensorVoltageChannelA );
            this.SensorB = new SensorViewModel( $"{label} SensorB", sensorVoltageChannelB );

            if ( candidateDefaultValue < this.MinimumInput )
            {
                this.Default = this.MinimumInput;
            }
            else if ( candidateDefaultValue > this.MaximumInput )
            {
                this.Default = this.MaximumInput;
            }
            else
            {
                this.Default = candidateDefaultValue;
            }

            double axisRange = ( maxAngleFromCentre * 2.0 );
            // These are the max/min points used for Axis Calibration
            double calibrationRange = _NominalMaximumPosition - _NominalMinimumPosition;
            // These are the max/min points used for our Input Slider
            double outputRange = _MaximumPosition - _MinimumPosition;

            _scaleFactor = ( axisRange * outputRange ) / ( calibrationRange * 360.0 );
            _offset = ( 1.0 - _scaleFactor ) / 2.0;

            // Initialise input to default - this is done in the derived class because it needs to be done after sensors have been set up.
            this.Input = this.Default;

            _autoCentreTimer = new Timer( 20 );
            _autoCentreTimer.Elapsed += this.DoAutoCentre;

            this.SliderStarted = new RelayCommand( param => this.OnSlidingStarted() );
            this.SliderStopped = new RelayCommand( param => this.OnSlidingStopped() );
        }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void JumpToZero()
        {
            this.Input = this.Default;
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public RelayCommand SliderStarted { get; private set; }
        public RelayCommand SliderStopped { get; private set; }

        public SensorViewModel SensorA { get; set; }
        public SensorViewModel SensorB { get; set; }

        public bool AutoCentre
        {
            get => _autoCentre;
            set
            {
                _autoCentre = value;
                _autoCentreTimer.Enabled = _autoCentre;
            }
        }

        public double Default { get; set; }

        public bool SliderActivityIsPresent { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void UpdateSensors( double ratio )
        {
            if ( this.SensorA != null )
            {
                this.SensorA.Voltage = ( ( ratio * _scaleFactor ) + _offset ) * this.SensorA.MaximumVoltage;
            }

            if ( this.SensorB != null )
            {
                this.SensorB.Voltage = ( ( ratio * _scaleFactor ) + _offset ) * this.SensorB.MaximumVoltage;
            }
        }


        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnSlidingStopped()
        {
            this.SliderActivityIsPresent = false;
        }

        private void OnSlidingStarted()
        {
            this.SliderActivityIsPresent = true;
        }

        private void DoAutoCentre( object sender, ElapsedEventArgs e )
        {
            if ( this.AutoCentre && !this.SliderActivityIsPresent )
            {
                if ( this.Input == this.Default )
                {
                    // We are centred - no need to keep trying
                }
                else if ( Math.Abs( this.Input - this.Default ) <= _AutoCentreStepSize )
                {
                    this.Input = this.Default;
                }
                else if ( this.Input < this.Default )
                {
                    this.Input += _AutoCentreStepSize;
                }
                else if ( this.Input > this.Default )
                {
                    this.Input -= _AutoCentreStepSize;
                }
                else
                {
                    // Shouldn't be here. Do nothing.
                }
            }
        }

    }

}
