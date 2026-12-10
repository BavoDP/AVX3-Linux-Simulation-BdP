using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class ControlLampViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ControlLampViewModel( String name,
                                     DoubleLEDLampViewModel ctrl,
                                     TripleLEDLampViewModel locked)
        {
            this.Ctrl = ctrl;
            this.Locked = locked;
            this.Name = name;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DoubleLEDLampViewModel Ctrl { get; private set; }
        public TripleLEDLampViewModel Locked { get; private set; }
        public String Name { get; private set; }
    }
}
