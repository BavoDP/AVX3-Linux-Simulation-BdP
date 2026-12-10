using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class EmergencyDisengageInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EmergencyDisengageInterfaceViewModel(GPIOChannel rolloverSignalA, GPIOChannel engineDisengageSignalA,
                                                    GPIOChannel rolloverSignalB, GPIOChannel engineDisengageSignalB)
        {
            this.RolloverSignal = new SharedGPIOInputViewModel( "Rollover", rolloverSignalA, rolloverSignalB );
            this.EngineDisengageSignal = new SharedGPIOInputViewModel("Rollover", engineDisengageSignalA, engineDisengageSignalB);
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SharedGPIOInputViewModel RolloverSignal { get; private set; }

        public SharedGPIOInputViewModel EngineDisengageSignal { get; private set; }
    }
}
