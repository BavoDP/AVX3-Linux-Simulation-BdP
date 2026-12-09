using System;
using System.Collections.Generic;
using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class DualTrackbarViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualTrackbarViewModel(String name, PWMLEDViewModel center)
        {

            this.XPs = new List<PWMLEDViewModel>();
            this.XNs = new List<PWMLEDViewModel>();
            this.YPs = new List<PWMLEDViewModel>();
            this.YNs = new List<PWMLEDViewModel>();

            this.Center = center;
            this.Name = name;
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void AddXPLED( PWMLEDViewModel led )
        {
            this.XPs.Add( led );
        }

        public void AddXNLED( PWMLEDViewModel led )
        {
            this.XNs.Add( led );
        }

        public void AddYPLED( PWMLEDViewModel led )
        {
            this.YPs.Add( led );
        }

        public void AddYNLED( PWMLEDViewModel led )
        {
            this.YNs.Add( led );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public List<PWMLEDViewModel> XPs { get; private set; }
        public List<PWMLEDViewModel> XNs { get; private set; }
        public List<PWMLEDViewModel> YPs { get; private set; }
        public List<PWMLEDViewModel> YNs { get; private set; }

        public PWMLEDViewModel Center { get; private set; }
        public String Name { get; private set; }
    }
}
