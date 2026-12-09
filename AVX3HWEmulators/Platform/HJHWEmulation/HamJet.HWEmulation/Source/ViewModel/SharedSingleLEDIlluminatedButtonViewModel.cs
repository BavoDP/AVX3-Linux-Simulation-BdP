using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedSingleLEDIlluminatedButtonViewModel
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedSingleLEDIlluminatedButtonViewModel(BaseButtonViewModel btn, PWMLEDViewModel led )
        {
            this.BTN = btn;
            this.LED = led;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public PWMLEDViewModel LED { get; private set; }
        public BaseButtonViewModel BTN { get; private set; }
    }
}
