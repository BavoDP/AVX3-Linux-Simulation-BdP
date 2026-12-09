using System;

using HamJet.MVVM.ViewModel;


namespace AVX3.HWEmulators.ViewModel
{
    public enum SolenoidState
    {
        NotFitted = 0,
        Inactive = 1,
        Active = 2
    }

    public class SolenoidViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SolenoidViewModel()
        {
            this.State = SolenoidState.NotFitted;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SolenoidState State { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Enable()
        {
            if (this.State == SolenoidState.NotFitted)
            {
                this.State = SolenoidState.Inactive;
            }
        }

        public void Disable()
        {
            this.State = SolenoidState.NotFitted;
        }

        public void Activate()
        {
            if (this.State == SolenoidState.Inactive)
            {
                this.State = SolenoidState.Active;
            }
        }

        public void Deactivate()
        {
            if (this.State == SolenoidState.Active)
            {
                this.State = SolenoidState.Inactive;
            }
        }
    }
}
