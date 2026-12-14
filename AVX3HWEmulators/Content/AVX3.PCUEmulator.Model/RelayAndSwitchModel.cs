using System;
using System.Collections.Generic;
using System.Text;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.PCUEmulator.Model
{
    public class RelayAndSwitchModel
    {
        public RelayAndSwitchModel( SinkMultiplexerViewModel sinkMultiplexer,
                             GPIOChannel auxRelay1A, GPIOChannel auxRelay1B,
                             GPIOChannel auxRelay2A, GPIOChannel auxRelay2B,
                             GPIOChannel idleSwitch1A, GPIOChannel idleSwitch1B,
                             GPIOChannel idleSwitch2A, GPIOChannel idleSwitch2B )
        {

            try
            {
                this.AuxiliaryRelay1Control = new DualGPIOSinkViewModel( "Auxiliary Relay 1 Control",
                                                                         sinkMultiplexer,
                                                                         auxRelay1A,
                                                                         auxRelay1B );
                this.AuxiliaryRelay1 = new DualGPIOSwitchSinkViewModel( "Auxiliary Relay 1",
                                                                        this.AuxiliaryRelay1Control,
                                                                        GPIOPinLevel.Lo );


                this.AuxiliaryRelay2Control = new DualGPIOSinkViewModel( "Auxiliary Relay 2 Control",
                                                                         sinkMultiplexer,
                                                                         auxRelay2A,
                                                                         auxRelay2B );
                this.AuxiliaryRelay2 = new DualGPIOSwitchSinkViewModel( "Auxiliary Relay 2",
                                                                        this.AuxiliaryRelay2Control,
                                                                        GPIOPinLevel.Lo );


                this.IdleSwitch1Control = new DualGPIOSinkViewModel( "Idle Switch 1 Control",
                                                                     sinkMultiplexer,
                                                                     idleSwitch1A,
                                                                     idleSwitch1B );
                this.IdleSwitch1NO = new DualGPIOSwitchSinkViewModel( "Idle Switch 1 NO",
                                                                      this.IdleSwitch1Control,
                                                                      GPIOPinLevel.Lo );

                this.IdleSwitch2Control = new DualGPIOSinkViewModel( "Idle Switch 2 Control",
                                                                     sinkMultiplexer,
                                                                     idleSwitch2A,
                                                                     idleSwitch2B );
                this.IdleSwitch2NO = new DualGPIOSwitchSinkViewModel( "Idle Switch 2 NO",
                                                                      this.IdleSwitch2Control,
                                                                      GPIOPinLevel.Lo );

            }
            catch ( Exception e)
            {
                this.InitialisationException = e;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public DualGPIOSinkViewModel AuxiliaryRelay1Control { get; private set; }
        public DualGPIOSwitchSinkViewModel AuxiliaryRelay1 { get; private set; }
        public DualGPIOSinkViewModel AuxiliaryRelay2Control { get; private set; }
        public DualGPIOSwitchSinkViewModel AuxiliaryRelay2 { get; private set; }
        public DualGPIOSinkViewModel IdleSwitch1Control { get; private set; }
        public DualGPIOSwitchSinkViewModel IdleSwitch1NO { get; private set; }
        public DualGPIOSinkViewModel IdleSwitch2Control { get; private set; }
        public DualGPIOSwitchSinkViewModel IdleSwitch2NO { get; private set; }

        public Exception InitialisationException { get; private set; }
    }
}
