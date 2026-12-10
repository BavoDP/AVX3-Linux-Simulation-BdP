
using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class EngineInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EngineInterfaceViewModel( DualGPIOSinkViewModel throttleSelectControl,
                                         ThrottleInterfaceViewModel primaryThrottle,
                                         ThrottleInterfaceViewModel secondaryThrottle,
                                         DualGPIOSinkViewModel incThrottle,
                                         DualGPIOSinkViewModel decThrottle,
                                         DualGPIOSinkViewModel engineStartInterlock,
                                         SharedGPIOInputViewModel engineInLocal,
                                         SharedGPIOInputViewModel engineRunning,
                                         ShaftViewModel engine,
                                         SharedGPIOInputViewModel engineShiftInhibitOrDisengage,
                                         DualBiasPotentiometerViewModel biasPotentiometers,
                                         DualGPIOSinkViewModel primaryEnableAlternate,
                                         DualGPIOSinkViewModel secondaryEnableAlternate)
        {
            // Throttle Sinks
            this.ThrottleSelectControl = throttleSelectControl;

            this.ThrottleSelect = new DualGPIOSwitchSinkViewModel( "Throttle Select",
                                                                   this.ThrottleSelectControl,
                                                                   GPIOPinLevel.Lo );

            this.PrimaryThrottle = primaryThrottle;
            this.SecondaryThrottle = secondaryThrottle;
            this.IncThrottle = incThrottle;
            this.DecThrottle = decThrottle;

            // Interlock Sinks
            this.EngineStartInterlock = engineStartInterlock;

            // Sources
            this.EngineInLocal = engineInLocal;
            this.EngineRunning = engineRunning;
            this.Engine = engine;
            this.EngineShiftInhibitOrDisengage = engineShiftInhibitOrDisengage;
            this.BiasPotentiometers = biasPotentiometers;

            // Enable Alternate (Internal Throttle Switching)
            this.PrimaryEnableAlternate = primaryEnableAlternate;
            this.SecondaryEnableAlternate = secondaryEnableAlternate;

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSinkViewModel ThrottleSelectControl { get; private set; }
        public DualGPIOSwitchSinkViewModel ThrottleSelect { get; private set; }
        public ThrottleInterfaceViewModel PrimaryThrottle { get; private set; }
        public ThrottleInterfaceViewModel SecondaryThrottle { get; private set; }
        public DualGPIOSinkViewModel IncThrottle { get; private set; }
        public DualGPIOSinkViewModel DecThrottle { get; private set; }

        public DualGPIOSinkViewModel EngineStartInterlock { get; private set; }

        public SharedGPIOInputViewModel EngineInLocal { get; private set; }
        public SharedGPIOInputViewModel EngineRunning { get; private set; }

        public ShaftViewModel Engine { get; private set; }
        public SharedGPIOInputViewModel EngineShiftInhibitOrDisengage { get; private set; }

        public DualBiasPotentiometerViewModel BiasPotentiometers { get; private set; }

        public DualGPIOSinkViewModel PrimaryEnableAlternate { get; private set; }
        public DualGPIOSinkViewModel SecondaryEnableAlternate { get; private set; }


    }
}
