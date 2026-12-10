using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;


namespace HamJet.HWEmulation.ViewModel
{
    public class RelayOutputViewModel : BaseViewModel
    {
        private GPIOChannel _feedbackA;
        private GPIOChannel _feedbackB;
//        private DualGPIOSwitchSinkViewModel _stateDetermination;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public RelayOutputViewModel( SinkMultiplexerViewModel sinkMultiplexer,
                                     GPIOChannel relayOnA, GPIOChannel relayOnB,
                                     GPIOChannel relayIsOnA, GPIOChannel relayIsOnB )
        {

            this.Control = new DualGPIOSinkViewModel( "Control", sinkMultiplexer,
                                                      relayOnA, relayOnB );
            this.State = new DualGPIOSwitchSinkViewModel( "State", this.Control,
                                                          relayOnA.Sense == GPIOPinSense.Inverted ? GPIOPinLevel.Lo : GPIOPinLevel.Hi );
            _feedbackA = relayIsOnA;
            _feedbackB = relayIsOnB;

            this.Control.PropertyChanged += this.OnControlPropertyChanged;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSinkViewModel Control { get; private set; }
        public DualGPIOSwitchSinkViewModel State { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnControlPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "State" )
            {
                _feedbackA.State = this.Control.State;
                _feedbackB.State = this.Control.State;
            }
        }
    }
}
