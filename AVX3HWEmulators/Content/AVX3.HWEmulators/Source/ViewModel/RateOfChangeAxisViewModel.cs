using System;
using System.Diagnostics;
using System.Timers;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    ////////////////////////////////////////////////////////////////////////
    // RateOfChangeAxisViewModel provides an Input to control the
    // rate of change of another Axis.
    ////////////////////////////////////////////////////////////////////////


    ////////////////////////////////////////////////////////////////////////
    // Constructor
    ////////////////////////////////////////////////////////////////////////
    public class RateOfChangeAxisViewModel : BaseAxisViewModel
    {
        private double _rateOfChange = 0.0;
        private Timer _timer;
        private Stopwatch _stopwatch;

        // 100 ms period
        private const double _RateOfChangePeriod = 100.0;
        // Timers.Timer is not very accurate (at all). It is difficult to do real-time or close to real-time in C#.
        // If we apply the change every RateOfChangePeriod, we may get glitch in reading if two changes ended up
        // in one period. To improve this, the change is applied every 20ms and each step is calculated from
        // the elapsed time - Stopwatch provides a much more accurate time measure.
        private const double _TimerPeriod = 20.0;

        public RateOfChangeAxisViewModel( String label, BaseAxisViewModel axis ) :
            // Input range is +/- 20% per _RateOfChangePeriod
            base( label, 20.0 )
        {
            this.CentreCommand = new CommandViewModel( "Zero", new RelayCommand( action => this.DoCentre() ) );
            this.Axis = axis;
            _timer = new Timer( _TimerPeriod );
            _timer.AutoReset = true;
            _timer.Elapsed += this.DoChangeAxis;

            _stopwatch = new Stopwatch();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public CommandViewModel CentreCommand { get; private set; }
        public BaseAxisViewModel Axis { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void DoCentre()
        {
            this.Input = 0.0;
        }

        private void DoChangeAxis( object sender, ElapsedEventArgs e )
        {
            var thisStepSize = _stopwatch.ElapsedMilliseconds / _RateOfChangePeriod * _rateOfChange;

            var newInput = this.Axis.Input + ( ( this.Axis.MaximumInput - this.Axis.MinimumInput ) * ( thisStepSize / 100.0 ) );
            // Handle wrap
            if ( newInput < this.Axis.MinimumInput )
            {
                newInput = ( newInput % this.Axis.MinimumInput ) + this.Axis.MaximumInput;
            }
            else if ( newInput > this.Axis.MaximumInput )
            {
                newInput = ( newInput % this.Axis.MaximumInput ) + +this.Axis.MinimumInput;
            }
            else
            {
                // no wrap
            }

            this.Axis.Input = newInput;
            _stopwatch.Restart();
        }

        protected override void UpdateSensors( double ratio )
        {
            // 'ratio' is 0 - 1 and we need to translate it to rate of change -110% to +110%
            _rateOfChange = ( this.MaximumInput - this.MinimumInput ) * ratio + this.MinimumInput;
            _timer.Enabled = ( _rateOfChange != 0.0 );

            if ( !_timer.Enabled )
            {
                // We are not changing the pet Axis. Stop and clear stopwatch.
                _stopwatch.Reset();
            }
            // We are changing the pet Axis. Start the stopwatch if not already running.
            else if ( !_stopwatch.IsRunning )
            {
                _stopwatch.Start();
            }
            else
            {
                // Nothing.
            }
        }

    }

}
