using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{

    public enum MonitorType
    {
        PCUv1AD7327,
        PCUv2AD7327
    }

    public class MonitoredDualAnalogueSinkViewModel : DualAnalogueSinkViewModel
    {
        private MonitorType _type;
        private ADCChannel[] _outputFeedbackADCChannels;
        private ADCChannel[] _referenceFeedbackADCChannels;
        private PulseInChannel[] _pulseInMonChannels;
        private bool _shortCircuitMonitoring = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public MonitoredDualAnalogueSinkViewModel( string name,
                                                   SinkMultiplexerViewModel sinkMultiplexer,
                                                   DACChannel dac1AChannel,
                                                   DACChannel dac1BChannel,
                                                   DACChannel dac2AChannel,
                                                   DACChannel dac2BChannel,
                                                   AACChannel aacAChannel,
                                                   AACChannel aacBChannel,
                                                   PWMChannel dacSwitchAChannel,
                                                   PWMChannel dacSwitchBChannel,
                                                   PWMChannel openDrainAChannel,
                                                   PWMChannel openDrainBChannel,
                                                   GPIOChannel outputEnableAChannel,
                                                   GPIOChannel outputEnableBChannel,
                                                   GPIOChannel powerEnableAChannel,
                                                   GPIOChannel powerEnableBChannel,
                                                   ADCChannel outputFeedbackADCAChannel,
                                                   ADCChannel outputFeedbackADCBChannel,
                                                   ADCChannel referenceFeedbackADCAChannel,
                                                   ADCChannel referenceFeedbackADCBChannel,
                                                   PulseInChannel pulseInMonAChannel,
                                                   PulseInChannel pulseInMonBChannel,
                                                   MonitorType type ) :
            base( name,
                  sinkMultiplexer,
                  dac1AChannel,
                  dac1BChannel,
                  dac2AChannel,
                  dac2BChannel,
                  aacAChannel,
                  aacBChannel,
                  dacSwitchAChannel,
                  dacSwitchBChannel,
                  openDrainAChannel,
                  openDrainBChannel,
                  outputEnableAChannel,
                  outputEnableBChannel,
                  powerEnableAChannel,
                  powerEnableBChannel )
        {
            _outputFeedbackADCChannels = new ADCChannel[2];
            _outputFeedbackADCChannels[0] = outputFeedbackADCAChannel;
            _outputFeedbackADCChannels[1] = outputFeedbackADCBChannel;

            _referenceFeedbackADCChannels = new ADCChannel[2];
            _referenceFeedbackADCChannels[0] = referenceFeedbackADCAChannel;
            _referenceFeedbackADCChannels[1] = referenceFeedbackADCBChannel;

            _type = type;

            if ( ( pulseInMonAChannel != null ) || ( pulseInMonBChannel != null ) )
            {
                _pulseInMonChannels = new PulseInChannel[2];
                _pulseInMonChannels[0] = pulseInMonAChannel;
                _pulseInMonChannels[1] = pulseInMonBChannel;

                base.PWMDutyCycleOutputChangedHandler += this.OnPWMDutyCycleOutputChanged;
                base.PWMFrequencyOutputChangedHandler += this.OnPWMFrequencyOutputChanged;
            }

            base.AnalogueOutputChangedHandler += this.OnVoltageOutputChanged;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool ShortCircuitMonitorToGround
        {
            get => _shortCircuitMonitoring;
            set
            {
                _shortCircuitMonitoring = value;
                UpdateVoltageFeedback();
                if ( _pulseInMonChannels != null )
                {
                    UpdateDutyCycleFeedback();
                    UpdateFrequencyFeedback();
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnVoltageOutputChanged( object sender, EventArgs e )
        {
            UpdateVoltageFeedback();
        }

        private void OnPWMDutyCycleOutputChanged( object sender, EventArgs e )
        {
            UpdateDutyCycleFeedback();
        }

        private void OnPWMFrequencyOutputChanged( object sender, EventArgs e )
        {
            UpdateFrequencyFeedback();
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void UpdateVoltageFeedback()
        {
            // Output feedback
            uint outputReading = 0;
            if ( !this.ShortCircuitMonitorToGround )
            {
                switch ( _type )
                {
                    case MonitorType.PCUv1AD7327:
                        outputReading = this.ConvertVoltageToPCUv1AD7327ADCValue( base.VoltageOutput );
                        break;
                    case MonitorType.PCUv2AD7327:
                        outputReading = this.ConvertVoltageToPCUv2AD7327ADCValue( base.VoltageOutput );
                        break;
                    default:
                        throw new NotImplementedException();
                }
            }

            foreach ( ADCChannel adc in _outputFeedbackADCChannels )
            {
                adc.Value = outputReading;
            }

            // Reference feedback
            double referenceReading = 0.0;
            if ( !this.ShortCircuitMonitorToGround )
            {
                // Cheat: calculate what the output current should be and we can work out
                //        the reference voltage from there...
                switch ( this.AACMode )
                {
                    case AACMode.Output0to20mA:
                        referenceReading = ( this.DAC1Value * 20.0 / 0xFFFF ) / 1000.0;
                        break;
                    case AACMode.Output0to24mA:
                        referenceReading = ( this.DAC1Value * 24.0 / 0xFFFF ) / 1000.0;
                        break;
                    case AACMode.Output4to20mA:
                        referenceReading = ( this.DAC1Value * 16.0 / 0xFFFF ) / 1000.0 + 0.004;
                        break;
                    default:
                        break;
                }
            }

            // 110 Ohms is the total resistance between output feedback and reference feedback reading points.
            referenceReading = referenceReading * 110 + referenceReading;

            foreach ( ADCChannel adc in _referenceFeedbackADCChannels )
            {
                if ( adc != null )
                {
                    adc.Value = this.ConvertVoltageToPCUv2AD7327ADCValue( referenceReading );
                }
            }

        }

        private void UpdateDutyCycleFeedback()
        {
            uint dutyCycleReading = 0;
            if ( !this.ShortCircuitMonitorToGround )
            {
                dutyCycleReading = base.DACSwitchPWMDuty;
            }

            // Connect the virtual feedback to output
            foreach ( PulseInChannel pulseIn in _pulseInMonChannels )
            {
                pulseIn.DutyCycle = (ushort)dutyCycleReading;
            }
        }

        private void UpdateFrequencyFeedback()
        {
            uint frequencyReading = 0;
            if ( !this.ShortCircuitMonitorToGround )
            {
                frequencyReading = base.DACSwitchFrequency;
            }

            // Connect the virtual feedback to output
            foreach ( PulseInChannel pulseIn in _pulseInMonChannels )
            {
                pulseIn.Frequency = (ushort)frequencyReading;
            }
        }
        private uint ConvertVoltageToPCUv1AD7327ADCValue( double voltage )
        {
            // This implementation is specific to:
            //  - PCU v1 with a 15k/10k Voltage Divider
            //  - The AD7327 ADC with +/-10V configuration
            const double VoltageDividerGain = 15.0 / ( 10.0 + 15.0 );
            const double FullScaleVoltage = 10.0;
            // These ADCs operate in a BIPOLAR mode - so the range is 0x8000 (-100%) to 0x7FFF (+100%)
            const uint FullScaleFSD = 0x7FFF;

            return Convert.ToUInt32( ( voltage * VoltageDividerGain / FullScaleVoltage ) * FullScaleFSD ); ;
        }

        private uint ConvertVoltageToPCUv2AD7327ADCValue( double voltage )
        {
            // This implementation is specific to:
            //  - PCU v2 AND GPIU with NO Voltage Divider
            //  - The AD7327 ADC with +/-10V configuration
            const double VoltageDividerGain = 1.0;
            const double FullScaleVoltage = 10.0;
            // These ADCs operate in a BIPOLAR mode - so the range is 0x8000 (-100%) to 0x7FFF (+100%)
            const uint FullScaleFSD = 0x7FFF;

            return Convert.ToUInt32( ( voltage * VoltageDividerGain / FullScaleVoltage ) * FullScaleFSD );
        }
    }
}
