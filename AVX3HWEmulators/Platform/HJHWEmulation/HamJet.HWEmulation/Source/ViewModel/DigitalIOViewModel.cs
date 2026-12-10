using System;
using System.ComponentModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

using HamJet.MVVM.ViewModel;


namespace HamJet.HWEmulation.ViewModel
{
    public class DigitalIOViewModel : BaseViewModel
    {
        private SinkMultiplexerViewModel _sinkMultiplexer;
        private GPIOChannel _inputAChannel;
        private GPIOChannel _inputBChannel;
        private GPIOChannel[] _inputDisableChannels;
        private GPIOChannel[] _outputChannels;
        // This is the current "desired" input state set by the User via the CheckBox - it can be overridden by the values of OUT and DIR and we
        // want to reflect that in the GUI...
        private GPIOPinState _input;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DigitalIOViewModel( string name, SinkMultiplexerViewModel sinkMultiplexer,
                                   GPIOChannel inputAChannel, GPIOChannel inputBChannel,
                                   GPIOChannel inputDisableAChannel, GPIOChannel inputDisableBChannel,
                                   GPIOChannel outputAChannel, GPIOChannel outputBChannel ) :
            base( name )
        {
            _sinkMultiplexer = sinkMultiplexer;

            _inputAChannel = inputAChannel;
            _inputBChannel = inputBChannel;

            _inputDisableChannels = new GPIOChannel[2];
            _inputDisableChannels[0] = inputDisableAChannel;
            _inputDisableChannels[1] = inputDisableBChannel;
            if ( inputDisableAChannel != null )
            {
                inputDisableAChannel.PropertyChanged += this.OnInputDisablePropertyChanged;
            }
            if ( inputDisableBChannel != null )
            {
                inputDisableBChannel.PropertyChanged += this.OnInputDisablePropertyChanged;
            }

            _outputChannels = new GPIOChannel[2];
            _outputChannels[0] = outputAChannel;
            _outputChannels[1] = outputBChannel;
            if ( outputAChannel != null )
            {
                outputAChannel.PropertyChanged += this.OnOutputPropertyChanged;
            }
            if ( outputBChannel != null )
            {
                outputBChannel.PropertyChanged += this.OnOutputPropertyChanged;
            }

            // Start off with Input "Inactive" (for PCXU, this is physical DIO pin HI and 'IN#_X' signal LO)
            this.InputState = GPIOPinState.Inactive;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public GPIOPinState InputState
        {
            get
            {
                // If the IN#_X signal is being forced to 'Inactive' by the states of the other signals, show
                // that in the GUI - but we remember what the User last wanted to set it to!
                if ( ( this.InputDisableState == GPIOPinState.Inactive ) &&
                     ( this.OutputState == GPIOPinState.Inactive ) )
                {
                    return _input;
                }
                return GPIOPinState.Inactive;
            }
            set
            {
                // If the IN#_X signal is being forced to 'Inactive' by the states of the other signals, we ignore
                // any attempt at changing it - and the GUI will continue to show 'Inactive'.
                // This way you don't need to "count the clicks" when it's being overridden by OUT and DIR...
                var valueForChannels = value;
                if ( ( this.InputDisableState == GPIOPinState.Inactive ) &&
                     ( this.OutputState == GPIOPinState.Inactive ) )
                {
                    _input = value;
                }
                else
                {
                    valueForChannels = GPIOPinState.Inactive;
                }
                if ( _inputAChannel != null )
                {
                    _inputAChannel.State = valueForChannels;
                }
                if ( _inputBChannel != null )
                {
                    _inputBChannel.State = valueForChannels;
                }
                base.SignalPropertyChanged( nameof( this.InputState ) );
            }
        }

        public GPIOPinState InputDisableState
        {
            get
            {
                return _inputDisableChannels[_sinkMultiplexer.NodeInControl]?.State ?? GPIOPinState.Inactive;
            }
        }

        public GPIOPinState OutputState
        {
            get
            {
                return _outputChannels[_sinkMultiplexer.NodeInControl]?.State ?? GPIOPinState.Inactive;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnInputDisablePropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "State" )
            {
                base.SignalPropertyChanged( nameof( this.InputDisableState ) );
                // Refresh the Input State as this can be overridden by OUT and DIR!
                this.InputState = this.InputState;
            }
        }

        private void OnOutputPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "State" )
            {
                base.SignalPropertyChanged( nameof( this.OutputState ) );
                // Refresh the Input State as this can be overridden by OUT and DIR!
                this.InputState = this.InputState;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
