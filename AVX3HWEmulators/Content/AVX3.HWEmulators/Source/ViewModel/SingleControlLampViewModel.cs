using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class SingleControlLampViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SingleControlLampViewModel( String name,
                                     SingleLEDLampViewModel ctrl,
                                     DoubleLEDLampViewModel locked )
        {
            this.Ctrl = ctrl;
            this.Locked = locked;
            this.Name = name;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SingleLEDLampViewModel Ctrl { get; private set; }
        public DoubleLEDLampViewModel Locked { get; private set; }
        public String Name { get; private set; }
    }
}
