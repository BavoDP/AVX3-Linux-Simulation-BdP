using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class StatusLampViewModel : BaseViewModel
    {
        public StatusLampViewModel(String name, LEDViewModel greenLED, LEDViewModel redLED)
        {
            this.GreenLED = greenLED;
            this.RedLED = redLED;
            this.Name = name;
        }

        public LEDViewModel GreenLED { get; private set;}
        public LEDViewModel RedLED { get; private set;}
        public String Name { get; private set; }
    }
}
