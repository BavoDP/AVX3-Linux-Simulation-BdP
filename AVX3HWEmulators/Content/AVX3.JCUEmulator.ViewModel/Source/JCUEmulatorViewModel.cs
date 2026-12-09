using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.Protocols.IPCProtocol;
using HamJet.HWEmulation.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using AVX3.HWEmulators.ViewModel;
using AVX3.JCUEmulator.Model;
using HamJet.IPC.NamedPipes;
using HamJet.IPC;
using HamJet.Types.HJTypes;
using System.Collections.Generic;

namespace AVX3.JCUEmulator.ViewModel
{
    public class JCUEmulatorViewModel : HWEmulatorViewModel
    {
        private readonly JCUEmulatorModel _model;

        public JCUEmulatorViewModel( string uiPipeName, UInt32 unitInstance, int location,
                             bool steeringFitted, bool reverseFitted,
                             int jhpu_lvlInitial, int jhpu_tempInitial,
                             int mon_flex_12vInitial, int mon_sns_5vInitial,
                             int brng_lvlInitial,
                             int flex_resInitial, int flex_4to20maInitial,
                             uint jetShaftFeatureCount )
        {
            _model = new JCUEmulatorModel( uiPipeName, unitInstance, location,
                                                        steeringFitted, reverseFitted,
                                                        jhpu_lvlInitial, jhpu_tempInitial, mon_flex_12vInitial, mon_sns_5vInitial,
                                                        brng_lvlInitial, flex_resInitial, flex_4to20maInitial,
                                                        jetShaftFeatureCount );

            if ( _model.InitialisationException != null )
            {
                this.Exception.PopulateWith( _model.InitialisationException );
            }
        }

        public MicroViewModel MainAMicro => _model.MainAMicro;
        public MicroViewModel MainBMicro => _model.MainBMicro;

        public LEDViewModel MainAGreenJetBusStatusLED => _model.MainAGreenJetBusStatusLED;
        public LEDViewModel MainARedJetBusStatusLED => _model.MainARedJetBusStatusLED;
        public LEDViewModel MainBGreenJetBusStatusLED => _model.MainBGreenJetBusStatusLED;
        public LEDViewModel MainBRedJetBusStatusLED => _model.MainBRedJetBusStatusLED;

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces => _model.MainAMicroAndInterfaces;
        public MicroAndInterfacesViewModel MainBMicroAndInterfaces => _model.MainBMicroAndInterfaces;

        public DualLEDSinkViewModel BlueOuterLocationLED => _model.BlueOuterLocationLED;
        public DualLEDSinkViewModel WhiteOuterLocationLED => _model.WhiteOuterLocationLED;
        public DualLEDSinkViewModel BlueInnerLocationLED => _model.BlueInnerLocationLED;
        public DualLEDSinkViewModel WhiteInnerLocationLED => _model.WhiteInnerLocationLED;

        public HydraulicAxisViewModel SteeringNozzleAxis => _model.SteeringNozzleAxis;
        public HydraulicAxisViewModel ReverseDuctAxis => _model.ReverseDuctAxis;

        public ShaftViewModel Shaft => _model.Shaft;
        public JetSensorInterfaceViewModel JetSensorInterface => _model.JetSensorInterface;
        public SinkMultiplexerViewModel SinkMultiplexer => _model.SinkMultiplexer;
        public LoomViewModel JetLoom => _model.JetLoom;

    }
}
