using System;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.SDUEmulator.ViewModel
{
    public class AutopilotInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Private data
        ///////////////////////////////////////////////////////////////////////

        // The AD7327 ADC is BIPOLAR (-32768 - 32767) - but we can only do UNSIGNED!!!
        // For now, limit to +ve voltages...
        private const uint _Min = 0;
        // ... but use the correct BIPOLAR mode FSD
        private const uint _Max = ADC.BipolarFSD;

        private AnalogueInputViewModel _rudderOut;
        private AnalogueInputViewModel _rudderIn;

        private bool _linkVoltageOutputToRudderOut;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AutopilotInterfaceViewModel( GPIOChannel autopilotOn,
                                            GPIOChannel autopilotEngaged,
                                            GPIOChannel steerPortInput,
                                            GPIOChannel steerStbdInput,
                                            DACChannel outputValue,
                                            AACChannel outputDriver,
                                            PWMChannel outputSwitch,
                                            PWMChannel openDrainSwitch,
                                            ADCChannel rudderOut,
                                            ADCChannel rudderIn )
        {
            this.AutopilotOn = new GPIOInputViewModel("Autopilot On", autopilotOn);
            this.AutopilotEngagedLED = new LEDViewModel(LEDColour.Red, autopilotEngaged);
            this.SteerPortInput = new GPIOInputViewModel("Steer Port", steerPortInput);
            this.SteerStbdInput = new GPIOInputViewModel("Steer Stbd", steerStbdInput);
            this.Feedback = new AnalogueSinkViewModel("Feedback",
                                                      outputValue,
                                                      outputDriver,
                                                      outputSwitch,
                                                      openDrainSwitch);
            _rudderOut = new AnalogueInputViewModel( rudderOut.Name, rudderOut.DefaultValue, _Min, _Max, rudderOut, null );
            _rudderIn = new AnalogueInputViewModel( rudderIn.Name, rudderIn.DefaultValue, _Min, _Max, rudderIn, null );

            this.LinkVoltageOutputToRudderOut = true;

            this.Feedback.PropertyChanged += this.OnFeedbackPropertyChanged;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public GPIOInputViewModel AutopilotOn { get; }
        public LEDViewModel AutopilotEngagedLED { get; }
        public GPIOInputViewModel SteerPortInput { get; }
        public GPIOInputViewModel SteerStbdInput { get; }
        public AnalogueSinkViewModel Feedback { get; }
        public AnalogueInputViewModel RUDDER_OUT => _rudderOut;
        public AnalogueInputViewModel RUDDER_IN => _rudderIn;

        public bool LinkVoltageOutputToRudderOut
        {
            get => _linkVoltageOutputToRudderOut;
            set
            {
                _linkVoltageOutputToRudderOut = value;
                if ( value )
                {
                    _rudderOut.Input = ConvertVoltageToAD7327ADCValue( this.Feedback.VoltageOutput );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnFeedbackPropertyChanged( object sender, System.ComponentModel.PropertyChangedEventArgs e )
        {
            if ( ( e.PropertyName == nameof( AnalogueSinkViewModel.VoltageOutput ) ) && _linkVoltageOutputToRudderOut )
            {
                _rudderOut.Input = ConvertVoltageToAD7327ADCValue( this.Feedback.VoltageOutput );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private uint ConvertVoltageToAD7327ADCValue( double voltage )
        {
            // This implementation is specific to the AD7327 ADC with +/-10V configuration
            const double VoltageDividerGain = 1.0;  // LATER - make function available globally and pass this in
            const double FullScaleVoltage = 10.0;
            // These ADCs operate in a BIPOLAR mode - so the range is 0x8000 (-100%) to 0x7FFF (+100%)
            const uint FullScaleFSD = 0x7FFF;

            // Doing it this way still doesn't work for -ve numbers, but at least it doesn't crash anymore...
            var asInt32 = Convert.ToInt32( ( voltage * VoltageDividerGain / FullScaleVoltage ) * FullScaleFSD );
            return (uint)asInt32;
        }
    }
}
