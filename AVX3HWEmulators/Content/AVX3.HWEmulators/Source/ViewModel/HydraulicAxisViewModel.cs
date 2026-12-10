using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;


namespace AVX3.HWEmulators.ViewModel
{
    public class HydraulicAxisViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HydraulicAxisViewModel( string name, bool isFitted,
                                       SinkMultiplexerViewModel sinkMultiplexer,
                                       ConstantCurrentChannel solenoidPlusChannelA,
                                       ConstantCurrentChannel solenoidPlusChannelB,
                                       ConstantCurrentChannel solenoidMinusChannelA,
                                       ConstantCurrentChannel solenoidMinusChannelB,
                                       ADCChannel sensorVoltageChannelA,
                                       ADCChannel sensorVoltageChannelB,
                                       ADCChannel referenceChannelA,
                                       ADCChannel referenceChannelB,
                                       UInt32 sensorVoltageDividerHigh, UInt32 sensorVoltageDividerLow )
            : base( name )
        {
            this.SolenoidPlus = new DualConstantCurrentSinkViewModel( "Plus Solenoid",
                                                                      sinkMultiplexer,
                                                                      solenoidPlusChannelA,
                                                                      solenoidPlusChannelB );

            this.SolenoidMinus = new DualConstantCurrentSinkViewModel( "Minus Solenoid",
                                                                       sinkMultiplexer,
                                                                       solenoidMinusChannelA,
                                                                       solenoidMinusChannelB );

            this.Axis = new SharedJetAxisViewModel( "Axis",
                                                    sensorVoltageChannelA, referenceChannelA,
                                                    sensorVoltageChannelB, referenceChannelB,
                                                    sensorVoltageDividerHigh, sensorVoltageDividerLow );

            // 'A' is the 'Pos' Channel - it is pulled to 0V (Open Circuit) when not fitted
            this.Axis.SensorA.IsOpenCircuit = !isFitted;
            // 'B' is the 'Ind' Channel - it is pulled to 5V (Short Circuit) when not fitted
            this.Axis.SensorB.IsShortCircuit = !isFitted;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DualConstantCurrentSinkViewModel SolenoidPlus { get; private set; }

        public DualConstantCurrentSinkViewModel SolenoidMinus { get; private set; }

        public SharedJetAxisViewModel Axis { get; private set; }
    }
}
