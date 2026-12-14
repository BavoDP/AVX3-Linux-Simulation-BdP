using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using System.Collections.Generic;
using AVX3.PCUEmulator.Model;

namespace AVX3.PCUEmulator.ViewModel
{
    public class PCUv2EmulatorViewModel : BasePCUEmulatorViewModel
    {
        private readonly PCUv2EmulatorModel _model;
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUv2EmulatorViewModel( UInt32 unitInstance, string uiPipeName, int location, string guiDir )
        {
            try
            {
                _model = new PCUv2EmulatorModel( unitInstance, uiPipeName, location, guiDir );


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
        public SharedGPIOInputViewModel LocalPowerOverride => _model.LocalPowerOverride;

        public BatteryInputViewModel BatteryInput => _model.BatteryInput;

        public SharedGPIOInputViewModel BatteryInterruptA => _model.BatteryInterruptA;

        public SharedGPIOInputViewModel BatteryInterruptB => _model.BatteryInterruptB;

        public RelayAndSwitchModel RelayAndSwitchInterface => _model.RelayAndSwitchInterface;
    }
}
