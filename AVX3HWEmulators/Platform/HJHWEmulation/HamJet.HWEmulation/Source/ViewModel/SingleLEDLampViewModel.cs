using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.MVVM.ViewModel;

namespace HamJet.HWEmulation.ViewModel
{
    public class SingleLEDLampViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SingleLEDLampViewModel( String name,
                                       PWMLEDViewModel led1 )
        {
            this.LED1 = led1;
            this.Name = name;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public PWMLEDViewModel LED1 { get; private set; }
        public String Name { get; private set; }
    }
}
