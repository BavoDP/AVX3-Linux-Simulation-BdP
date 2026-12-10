using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.MVVM.ViewModel;

namespace HamJet.HWEmulation.ViewModel
{
    public class TripleLEDLampViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public TripleLEDLampViewModel( String name,
                                       PWMLEDViewModel led1, 
                                       PWMLEDViewModel led2,
                                       PWMLEDViewModel led3)
        {
            this.LED1 = led1;
            this.LED2 = led2;
            this.LED3 = led3;
            this.Name = name;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public PWMLEDViewModel LED1 { get; private set; }
        public PWMLEDViewModel LED2 { get; private set; }
        public PWMLEDViewModel LED3 { get; private set; }
        public String Name { get; private set; }
    }
}