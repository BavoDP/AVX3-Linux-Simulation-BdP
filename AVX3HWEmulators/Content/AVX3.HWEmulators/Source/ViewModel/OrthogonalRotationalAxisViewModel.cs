using System;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    ////////////////////////////////////////////////////////////////////////
    // This class simulates a Rotation sensor with two orthogonal components (X and Y).
    // An example is the Melexis MLX90333 as described in this datasheet:
    // - https://www1.futureelectronics.com/doc/melexis/mlx90333ego-tu.pdf
    //
    // See also this Wikipedia entry about using ATAN2 to determine an angle in radians
    // from a pair of X and Y Cartesian coordinates:
    // - https://en.wikipedia.org/wiki/Atan2
    //
    // Like most of our H/W Simulators this allows for 2 micros (A and B) to provide
    // dual-redundancy. I haven't put "Shared" in the name to add more brevity.
    //
    ////////////////////////////////////////////////////////////////////////


    ////////////////////////////////////////////////////////////////////////
    // Constructor
    ////////////////////////////////////////////////////////////////////////
    public class OrthogonalRotationalAxisViewModel : BaseAxisViewModel
    {
        // PENDING: FiFi: Later on I would like to simulate something that needs a proper calibration. Just so we can
        // test that out too. Maybe numbers like 0.8 for the Scale Factor and some varying offsets.
        // But for now (until we get it all going correctly) we just pretend that we live in a perfect world...
        private const double _CalibrationScaleFactor = 1.0;
        private const double _CalibrationOffsetAX = 0.0;
        private const double _CalibrationOffsetAY = 0.0;
        private const double _CalibrationOffsetBX = 0.0;
        private const double _CalibrationOffsetBY = 0.0;

        private double _valueInDegrees = 0.0;

        public OrthogonalRotationalAxisViewModel( String label,
                                                  ADCChannel sensorChannelAX, ADCChannel sensorChannelAY,
                                                  ADCChannel sensorChannelBX, ADCChannel sensorChannelBY ) :
            // Input range is +/- 180°
            base( label, 180.0 )
        {
            this.SensorAX = new SensorViewModel( $"{label} SensorAX", sensorChannelAX );
            this.SensorAY = new SensorViewModel( $"{label} SensorAY", sensorChannelAY );
            this.SensorBX = new SensorViewModel( $"{label} SensorBX", sensorChannelBX );
            this.SensorBY = new SensorViewModel( $"{label} SensorBY", sensorChannelBY );

            // Initialise input to default - this is done in the derived class because it needs to be done after sensors have been set up.
            this.Input = 0.0;
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double Value
        {
            get => _valueInDegrees;
            private set
            {
                // 'value' is a ratio from 0 - 1 and Input range is +/- 180°
                _valueInDegrees = value * 360.0 - 180.0;
            }
        }

        public SensorViewModel SensorAX { get; private set; }
        public SensorViewModel SensorAY { get; private set; }
        public SensorViewModel SensorBX { get; private set; }
        public SensorViewModel SensorBY { get; private set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void JumpToZero()
        {
            this.Input = 0.0;
        }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void UpdateSensors( double ratio )
        {
            this.Value = ratio;

            // 'ratio' is 0 - 1 and we need to translate it to an angle +/-180° - i.e. +/-π
            var x = Math.Cos( ( ratio - 0.5 ) * 2 * Math.PI );
            var y = Math.Sin( ( ratio - 0.5 ) * 2 * Math.PI );

            // 'x' and 'y' are -1 to 1 - scale those to our Sensor Voltage (0 - Max)
            // Currently NONE of the Sensors are bipolar...
            if ( this.SensorAX != null )
            {
                this.SensorAX.Voltage = ( ( ( x + 1.0 ) / 2 * _CalibrationScaleFactor ) + _CalibrationOffsetAX ) * this.SensorAX.MaximumVoltage;
            }
            if ( this.SensorAY != null )
            {
                this.SensorAY.Voltage = ( ( ( y + 1.0 ) / 2 * _CalibrationScaleFactor ) + _CalibrationOffsetAY ) * this.SensorAY.MaximumVoltage;
            }

            // 'B' Micro is 180° out-of-phase
            x *= -1;
            y *= -1;
            if ( this.SensorBX != null )
            {
                this.SensorBX.Voltage = ( ( ( x + 1.0 ) / 2 * _CalibrationScaleFactor ) + _CalibrationOffsetBX ) * this.SensorBX.MaximumVoltage;
            }
            if ( this.SensorBY != null )
            {
                this.SensorBY.Voltage = ( ( ( y + 1.0 ) / 2 * _CalibrationScaleFactor ) + _CalibrationOffsetBY ) * this.SensorBY.MaximumVoltage;
            }
        }

    }

}
