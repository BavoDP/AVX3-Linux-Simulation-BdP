using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class SharedJetAxisViewModel : BaseViewModel
    {
        private bool _axisInverted;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedJetAxisViewModel( String label,
                                       ADCChannel sensorVoltageChannelA,
                                       ADCChannel sensorReferenceVoltageChannelA,
                                       ADCChannel sensorVoltageChannelB,
                                       ADCChannel sensorReferenceVoltageChannelB,
                                       UInt32 sensorVoltageDividerHigh, UInt32 sensorVoltageDividerLow )
            : base( label )
        {
            this.SensorA = new RatiometricSensorViewModel( $"{label} SensorA",
                                                           sensorVoltageChannelA,
                                                           sensorReferenceVoltageChannelA,
                                                           sensorVoltageDividerHigh, sensorVoltageDividerLow );

            this.SensorB = new RatiometricSensorViewModel( $"{label} SensorB",
                                                           sensorVoltageChannelB,
                                                           sensorReferenceVoltageChannelB,
                                                           sensorVoltageDividerHigh, sensorVoltageDividerLow );

            this.AxisInverted = false;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public RatiometricSensorViewModel SensorA { get; set; }
        public RatiometricSensorViewModel SensorB { get; set; }

        public bool AxisInverted
        {
            get => _axisInverted;

            set
            {
                _axisInverted = value;
                base.SignalPropertyChanged();
            }
       }
    }
}
