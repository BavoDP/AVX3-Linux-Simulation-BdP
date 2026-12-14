using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.PCUEmulator.Model;

namespace AVX3.PCUEmulator.ViewModel
{
    public class RelayAndSwitchViewModel : HWEmulatorViewModel
    {
        private readonly RelayAndSwitchModel _model;


        public RelayAndSwitchViewModel( SinkMultiplexerViewModel sinkMultiplexer,
                                     GPIOChannel auxRelay1A, GPIOChannel auxRelay1B,
                                     GPIOChannel auxRelay2A, GPIOChannel auxRelay2B,
                                     GPIOChannel idleSwitch1A, GPIOChannel idleSwitch1B,
                                     GPIOChannel idleSwitch2A, GPIOChannel idleSwitch2B )
        {
            _model = new RelayAndSwitchModel( sinkMultiplexer,
                                             auxRelay1A, auxRelay1B,
                                             auxRelay2A, auxRelay2B,
                                             idleSwitch1A, idleSwitch1B,
                                             idleSwitch2A, idleSwitch2B );

            if ( _model.InitialisationException != null )
            {
                this.Exception.PopulateWith( _model.InitialisationException );
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public DualGPIOSinkViewModel AuxiliaryRelay1Control => _model.AuxiliaryRelay1Control;
        public DualGPIOSwitchSinkViewModel AuxiliaryRelay1 => _model.AuxiliaryRelay1;
        public DualGPIOSinkViewModel AuxiliaryRelay2Control => _model.AuxiliaryRelay2Control;
        public DualGPIOSwitchSinkViewModel AuxiliaryRelay2 => _model.AuxiliaryRelay2;
        public DualGPIOSinkViewModel IdleSwitch1Control => _model.IdleSwitch1Control;
        public DualGPIOSwitchSinkViewModel IdleSwitch1NO => _model.IdleSwitch1NO;
        public DualGPIOSinkViewModel IdleSwitch2Control => _model.IdleSwitch2Control;
        public DualGPIOSwitchSinkViewModel IdleSwitch2NO => _model.IdleSwitch2NO;
    }
}
