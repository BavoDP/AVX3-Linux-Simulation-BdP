using System;
using HamJet.MVVM.ViewModel;


namespace HamJet.HWEmulation.ViewModel
{
    public abstract class BaseAxisViewModel : BaseViewModel
    {
        // Default range is -100% to +100% Nominal, with  +/-10% on either side.
        protected const double _DefaultAbsoluteMaximum = 110.0;

        protected readonly double _MaximumPosition = _DefaultAbsoluteMaximum;
        protected readonly double _MinimumPosition = _DefaultAbsoluteMaximum * -1.0;

        private double _position;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BaseAxisViewModel( String label ) :
            base( label )
        {
        }

        public BaseAxisViewModel( String label, double absoluteMaximum ) :
            base( label )
        {
            _MaximumPosition = absoluteMaximum;
            _MinimumPosition = absoluteMaximum * -1;
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double Input
        {
            get => this.Position;
            set => this.Position = value;
        }

        public double MinimumInput => _MinimumPosition;
        public double MaximumInput => _MaximumPosition;

        // Axis Position. Corresponds to AVX3 SignalPercent.
        // Default range is -100% to +100% Nominal, with  +/-10% on either side.
        // ADC of 0 corresponds to `_MinimumPosition` (-110%) and MaxADCValue to `_MaximumPosition` (+110%)
        public double Position
        {
            get => _position;
            set
            {
                _position = value;

                // Convert between the position (range Min (-110) to Max (+110)) and ratio (range 0 to 1)
                //
                double range = ( _MaximumPosition - _MinimumPosition );

                double adjustedPosition = ( _position - _MinimumPosition );

                double ratio = ( adjustedPosition / range );

                // Update the axis position sensors with the ratio
                this.UpdateSensors( ratio );

                base.SignalPropertyChanged();
                base.SignalPropertyChanged( nameof( this.Input ) );
            }
        }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected abstract void UpdateSensors( double ratio );

    }

}
