using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

using HamJet.MVVM.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class ThrottleInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ThrottleInterfaceViewModel( string name,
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
                                           GPIOChannel idleSwitchAChannel,
                                           GPIOChannel idleSwitchBChannel,
                                           GPIOChannel powerEnableAChannel,
                                           GPIOChannel powerEnableBChannel,
                                           ADCChannel outputFeedbackADCAChannel,
                                           ADCChannel outputFeedbackADCBChannel,
                                           ADCChannel referenceFeedbackADCAChannel,
                                           ADCChannel referenceFeedbackADCBChannel,
                                           PulseInChannel pulseInMonAChannel,
                                           PulseInChannel pulseInMonBChannel,
                                           MonitorType type )
        {
            this.DisplayName = name;

            this.Throttle = new MonitoredDualAnalogueSinkViewModel( "Throttle",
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
                                                                    powerEnableBChannel,
                                                                    outputFeedbackADCAChannel,
                                                                    outputFeedbackADCBChannel,
                                                                    referenceFeedbackADCAChannel,
                                                                    referenceFeedbackADCBChannel,
                                                                    pulseInMonAChannel,
                                                                    pulseInMonBChannel,
                                                                    type );

            this.IdleSwitchControl = new DualGPIOSinkViewModel( "Idle Switch Control",
                                                                sinkMultiplexer,
                                                                idleSwitchAChannel,
                                                                idleSwitchBChannel );

            this.IdleSwitchNC = new DualGPIOSwitchSinkViewModel( "Idle Switch N.C.",
                                                                 this.IdleSwitchControl,
                                                                 new[] { GPIOPinLevel.Hi, GPIOPinLevel.Floating } );

            this.IdleSwitchNO = new DualGPIOSwitchSinkViewModel( "Idle Switch N.O.",
                                                                 this.IdleSwitchControl,
                                                                 GPIOPinLevel.Lo );

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MonitoredDualAnalogueSinkViewModel Throttle { get; private set; }
        public DualGPIOSinkViewModel IdleSwitchControl { get; private set; }
        public DualGPIOSwitchSinkViewModel IdleSwitchNC { get; private set; }
        public DualGPIOSwitchSinkViewModel IdleSwitchNO { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
