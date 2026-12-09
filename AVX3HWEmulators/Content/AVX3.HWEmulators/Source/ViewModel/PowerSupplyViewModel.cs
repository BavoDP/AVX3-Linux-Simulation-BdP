using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class PowerSupplyViewModel : BaseViewModel
    {

        public PowerSupplyViewModel( SinkMultiplexerViewModel sinkMultiplexer,
                                     GPIOChannel powerEnableA, GPIOChannel powerEnableB,
                                     GPIOChannel sysPowerOnA, GPIOChannel sysPowerOnB )
        {
            this.PowerEnable = new DualGPIOSinkViewModel( "Power Enable",
                                                            sinkMultiplexer,
                                                            powerEnableA,
                                                            powerEnableB );

            this.SysPowerOn = new DualGPIOSinkViewModel( "Sys Power On",
                                                         sinkMultiplexer,
                                                         sysPowerOnA,
                                                         sysPowerOnB );
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public DualGPIOSinkViewModel PowerEnable { get; private set; }

        public DualGPIOSinkViewModel SysPowerOn { get; private set; }
    }
}
