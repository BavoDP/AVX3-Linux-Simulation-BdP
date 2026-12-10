using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedDoubleLEDIlluminatedButtonViewModel
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedDoubleLEDIlluminatedButtonViewModel(BaseButtonViewModel btn, DoubleLEDLampViewModel led )
        {
            this.BTN = btn;
            this.LED = led;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DoubleLEDLampViewModel LED { get; private set; }
        public BaseButtonViewModel BTN { get; private set; } 

    }
}
