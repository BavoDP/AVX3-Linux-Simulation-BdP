
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class KeySwitchInterfaceViewModel : ObservableViewModelBase
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public KeySwitchInterfaceViewModel( GPIOChannel keySwitchOnA,
                                            GPIOChannel keySwitchOnB )
        {
            this.KeySwitchOn = new SharedGPIOInputViewModel( "Key Switch", keySwitchOnA, keySwitchOnB );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SharedGPIOInputViewModel KeySwitchOn { get; private set; }
    }
}
