using System;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.VCUEmulator.Model;

namespace AVX3.VCUEmulator.ViewModel
{
    public class VCUEmulatorViewModel : HWEmulatorViewModel
    {

        private readonly VCUEmulatorModel _model;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VCUEmulatorViewModel( UInt32 unitInstance )
        {
            _model = new VCUEmulatorModel( unitInstance );
            if ( _model.InitialisationException != null )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( _model.InitialisationException );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainMicro => _model.MainMicro;

        public MicroViewModel GateKeeperMicro => _model.GateKeeperMicro;

        public LEDViewModel MainGreenLocalNetworkStatusLED => _model.MainGreenLocalNetworkStatusLED;

        public LEDViewModel MainRedLocalNetworkStatusLED => _model.MainRedLocalNetworkStatusLED;

        public LEDViewModel MainGreenExtensionStatusLED => _model.MainGreenExtensionStatusLED;

        public LEDViewModel MainRedExtensionStatusLED => _model.MainRedExtensionStatusLED;

        public LEDViewModel GateKeeperGreenRemoteNetworkStatusLED => _model.GateKeeperGreenRemoteNetworkStatusLED;

        public LEDViewModel GateKeeperRedRemoteNetworkStatusLED => _model.GateKeeperRedRemoteNetworkStatusLED;

        public USARTLinkViewModel MainGateKeeperUSARTLink => _model.MainGateKeeperUSARTLink;

        public MicroAndInterfacesViewModel MainMicroAndInterfaces => _model.MainMicroAndInterfaces;

        public MicroAndInterfacesViewModel GateKeeperMicroAndInterfaces => _model.GateKeeperMicroAndInterfaces;

    }
}
