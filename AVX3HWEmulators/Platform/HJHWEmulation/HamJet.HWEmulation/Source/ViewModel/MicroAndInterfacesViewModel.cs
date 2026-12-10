using System.Collections.Generic;
using HamJet.MVVM.ViewModel;

namespace HamJet.HWEmulation.ViewModel
{
    public class MicroAndInterfacesViewModel : BaseViewModel
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public MicroAndInterfacesViewModel( MicroViewModel micro )
        {
            this.Micro = micro;
            this.LEDGroups = new List<StatusLampViewModel>();
            this.VoltageInputs = new List<VoltageInputViewModel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void AddLEDGroup( StatusLampViewModel ledGroup )
        {
            this.LEDGroups.Add( ledGroup );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines

        ////////////////////////////////////////////////////////////////////////
        public void AddVoltageInput( VoltageInputViewModel voltageInput )
        {
            this.VoltageInputs.Add( voltageInput );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public MicroViewModel Micro { get; private set; }

        public List<StatusLampViewModel> LEDGroups { get; private set; }

        public List<VoltageInputViewModel> VoltageInputs { get; private set; }

    }
}
