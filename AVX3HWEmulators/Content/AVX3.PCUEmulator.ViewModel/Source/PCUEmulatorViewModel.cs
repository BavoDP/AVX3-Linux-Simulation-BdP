using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using AVX3.PCUEmulator.Model;

namespace AVX3.PCUEmulator.ViewModel
{
    public class PCUEmulatorViewModel : BasePCUEmulatorViewModel
    {

        private readonly PCUEmulatorModel _model;
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, int location )
        {
            try
            {
                _model = new PCUEmulatorModel( unitInstance, uiPipeName, location );
                _inputManager = new IPCInputManager( uiPipeName );

            }
            catch ( Exception e )
            {
                base.Exception.PopulateWith( e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // NOTE: BK - THE V1 PCU Emulator does not currently support Power Override
        // public SharedGPIOInputViewModel LocalPowerOverride { get; private set; }
    }
}
