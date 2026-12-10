using System;
using System.Collections.Generic;
using System.Linq;
using HamJet.IPC;
using HamJet.IPC.NamedPipes;
using HamJet.Protocols.IPCProtocol;
using HamJet.Types.HJTypes;
using HamJet.Data.Utilities;
using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel.HelperClasses
{
    public enum AutomationIdentifier : short
    {
        // LED
        MainAGreenLED,
        MainARedLED,
        MainBGreenLED,
        MainBRedLED,
        BackupGreenLED,
        BackupRedLED,
        GateKeeperGreenLED,
        GateKeeperRedLED,
        ControlLockedLED1,
        ControlLockedLED2,
        ControlLockedLED3,
        InControlLED1,
        InControlLED2,
        // BIU LEDS
        BIUBackupOnOffAvailabilityLED,
        BIUIncrementRPMAvailabilityLED,
        BIUDecrementRPMAvailabilityLED,
        BIUIncrementSteeringAvailabilityLED,
        BIUDecrementSteeringAvailabilityLED,
        BIUIncrementReverseAvailabilityLED,
        BIUDecrementReverseAvailabilityLED,
        BIUGearboxAvailabilityLED,
        BIUBackupActiveLamp,
        BIUFaultLamp,
        BIUInLocalLamp,
        BIUDriveLED,
        BIUNeutralLED,
        BIUBackflushLED,

        // Voltages
        MainAMon5V,
        MainBMon5V,
        MainAMon12V,
        MainBMon12V,
        BackupMon5V,

        // Axes

        //Buttons
        TakeControlButton,
        VirtualAnchorButton,
        StationKeepingButton,
        GainPlusButton,
        GainMinusButton,
        BIUBackupOnOffButton,
        BIUIncrementRPMButton,
        BIUDecrementRPMButton,
        BIUIncrementSteeringButton,
        BIUDecrementSteeringButton,
        BIUIncrementReverseButton,
        BIUDecrementReverseButton,
        BIUGearboxButton,

        //SDU
        SDUSoftButton1Button,
        SDUSoftButton2Button,
        SDUSoftButton3Button,
        SDUSoftButton4Button,
        SDUSoftButton5Button,
        SDUNavUpButton,
        SDUNavSelectButton,
        SDUNavDownButton,
        SDUAlarmButton,

        LCULocalOnOffButton,
        LCUNavUpButton,
        LCUNavDownButton,
        LCUNavEscButton,
        LCUNavEnterButton,

        JETfighterActivateButton,
        JETfighterIdleThrottleButton,

        //GPIU/PCXU/DPIU
        DigitalInputOutput1,
        DigitalInputOutput2,
        DigitalInputOutput3,
        DigitalInputOutput4,
        DigitalInputOutput5,
        DigitalInputOutput6,
        DigitalInputOutput7,
        DigitalInputOutput8,
        DigitalInputOutput9,
        DigitalInputOutput10,
        Relay1,
        Relay2,
        AnalogueInput1,
        AnalogueInput2,
        AnalogueInput3,
        AnalogueInput4,
        AnalogueOutput1,
        AnalogueOutput2,

        //JetSensors
        AnalogueInput_JHPU_LVL,
        AnalogueInput_JHPU_TEMP,
        AnalogueInput_MON_FLEX_12V,
        AnalogueInput_MON_SNS_5V,
        AnalogueInput_BRNG_LVL,
        AnalogueInput_FLEX_RES,
        AnalogueInput_FLEX_4TO20MA,

        // Autopilot
        Autopilot_RUDDER_IN,
        Autopilot_RUDDER_OUT,

        LCUIncrementRPMButton,
        LCUDecrementRPMButton,
        LCUStarboardSteeringButton,
        LCUPortSteeringButton,
        LCUIncrementReverseButton,
        LCUDecrementReverseButton,
        LCUGearboxButton,
        LCUAlarmAcknowledgeButton,
    }


    /// <summary>
    /// Allows inputs such as axes and buttons to be controlled by IPC
    /// messages.
    /// The name is a bit weak but I didn't want to call it anything
    /// with "External Control" in the name to avoid confusion with the XCIU.
    /// </summary>

    public class IPCInputManager
    {
        private FormattedMessageDecoder _decoder;
        private PipeServer _inputPipe;

        private Dictionary<AutomationIdentifier, PWMLEDViewModel> _pwmLEDs;
        private Dictionary<AutomationIdentifier, LEDViewModel> _leds;
        private Dictionary<AutomationIdentifier, VoltageInputViewModel> _voltages;

        private Dictionary<AutomationIdentifier, BaseButtonViewModel> _buttons;
        private Dictionary<AutomationIdentifier, DigitalIOViewModel> _digitalIOs;
        private Dictionary<AutomationIdentifier, RelayOutputViewModel> _relays;
        private Dictionary<AutomationIdentifier, AnalogueInputViewModel> _analogueInputs;
        private Dictionary<AutomationIdentifier, DualAnalogueSinkViewModel> _analogueOutputs;

        //PENDING: Use AutomationIdentifier
        private Dictionary<byte, BaseAxisViewModel> _axes;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public IPCInputManager( string pipeNameBase )
        {
            _decoder = new FormattedMessageDecoder();
            _decoder.AxisInputEvent += this.OnAxisInputMessageReceived;
            _decoder.ButtonPressEvent += this.OnButtonPressMessageReceived;
            _decoder.LEDStatusEvent += this.OnLEDStatusMessageReceived;
            _decoder.VoltageLevelEvent += this.OnVoltageLevelMessageReceived;
            _decoder.DigitalInputEvent += this.OnDigitalInputMessageReceived;
            _decoder.DigitalOutputEvent += this.OnDigitalOutputMessageReceived;
            _decoder.AnalogueInputEvent += this.OnAnalogueInputMessageReceived;
            _decoder.AnalogueOutputEvent += this.OnAnalogueOutputMessageReceived;
            _decoder.RelayStateEvent += this.OnRelayStateMessageReceived;

            _inputPipe = new PipeServer( $"HJ.{pipeNameBase}.UI" );
            _inputPipe.MessageReceivedEvent += _decoder.OnMessageReceived;
            _inputPipe.Start();

            _leds = new Dictionary<AutomationIdentifier, LEDViewModel>();
            _pwmLEDs = new Dictionary<AutomationIdentifier, PWMLEDViewModel>();
            _voltages = new Dictionary<AutomationIdentifier, VoltageInputViewModel>();

            _buttons = new Dictionary<AutomationIdentifier, BaseButtonViewModel>();
            _digitalIOs = new Dictionary<AutomationIdentifier, DigitalIOViewModel>();
            _relays = new Dictionary<AutomationIdentifier, RelayOutputViewModel>();
            _analogueInputs = new Dictionary<AutomationIdentifier, AnalogueInputViewModel>();
            _analogueOutputs = new Dictionary<AutomationIdentifier, DualAnalogueSinkViewModel>();
            _axes = new Dictionary<byte, BaseAxisViewModel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void Register( AutomationIdentifier id, LEDViewModel led )
        {
            if ( !_leds.ContainsKey( id ) )
            {
                _leds.Add( id, led );
            }
        }

        public void Register( AutomationIdentifier id, PWMLEDViewModel pwmLED )
        {
            if ( !_pwmLEDs.ContainsKey( id ) )
            {
                _pwmLEDs.Add( id, pwmLED );
            }
        }

        public void Register( AutomationIdentifier id, VoltageInputViewModel voltageInput )
        {
            if ( !_voltages.ContainsKey( id ) )
            {
                _voltages.Add( id, voltageInput );
            }
        }

        public void Register( AutomationIdentifier id, BaseButtonViewModel button )
        {
            if ( !_buttons.ContainsKey( id ) )
            {
                _buttons.Add( id, button );
            }
        }

        public void Register( AutomationIdentifier id, DigitalIOViewModel digitalIO )
        {
            if ( !_digitalIOs.ContainsKey( id ) )
            {
                _digitalIOs.Add( id, digitalIO );
            }
        }

        public void Register( AutomationIdentifier id, RelayOutputViewModel relay )
        {
            if ( !_relays.ContainsKey( id ) )
            {
                _relays.Add( id, relay );
            }
        }

        public void Register( AutomationIdentifier id, AnalogueInputViewModel analogueInput )
        {
            if ( !_analogueInputs.ContainsKey( id ) )
            {
                _analogueInputs.Add( id, analogueInput );
            }
        }

        public void Register( AutomationIdentifier id, DualAnalogueSinkViewModel analogueOutput )
        {
            if ( !_analogueOutputs.ContainsKey( id ) )
            {
                _analogueOutputs.Add( id, analogueOutput );
            }
        }

        // Register an axis for control via IPC
        // Note that the order of registration defines the "identifier" that
        // the axis will be referred to by, e.g. the first axis to be registered
        // will be id 0
        public void Register( BaseAxisViewModel axis )
        {
            _axes.Add( (byte)_axes.Count, axis );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void OnButtonPressMessageReceived( object sender, MessageReceivedArgs<ButtonPressMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _buttons.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                _buttons[(AutomationIdentifier)message.Identifier].Press( message.PressTime );
            }
        }

        private void OnAxisInputMessageReceived( object sender, MessageReceivedArgs<AxisInputMessage> e )
        {
            var message = e.FormattedMessage;
            if ( message.Identifier < _axes.Count )
            {
                var input = new PercentageBipolar();
                input.BaseValue = message.Input;
                if ( input.IsInRange() )
                {
                    _axes[(byte)message.Identifier].Input = input.Value;
                }
            }
        }

        private void OnLEDStatusMessageReceived( object sender, MessageReceivedArgs<LEDStatusMessage> e )
        {
            var message = e.FormattedMessage;

            if ( _leds.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                _inputPipe.TryWrite( new LEDStatusMessage
                {
                    Identifier = (ushort)message.Identifier,
                    LedState = (byte)_leds[(AutomationIdentifier)message.Identifier].State
                }.ToBytes() );
            }

            if ( _pwmLEDs.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                _inputPipe.TryWrite( new LEDStatusMessage
                {
                    Identifier = (ushort)message.Identifier,
                    LedState = (byte)_pwmLEDs[(AutomationIdentifier)message.Identifier].State
                }.ToBytes() );
            }
        }

        private void OnVoltageLevelMessageReceived( object sender, MessageReceivedArgs<VoltageLevelMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _voltages.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                _inputPipe.TryWrite( new VoltageLevelMessage
                {
                    Identifier = (ushort)message.Identifier,

                    // Automation don't need to be accurate. Casting to ushort should be fine.
                    MilliVolts = (ushort)_voltages[(AutomationIdentifier)message.Identifier].Voltage
                }.ToBytes() );
            }
        }

        private void OnDigitalInputMessageReceived( object sender, MessageReceivedArgs<DigitalInputMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _digitalIOs.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                var digitalIO = _digitalIOs[(AutomationIdentifier)message.Identifier];

                if ( ( digitalIO.InputDisableState == GPIOPinState.Inactive ) &&
                     ( digitalIO.OutputState == GPIOPinState.Inactive ) )
                {
                    // PENDING: Take consideration of Sense ( e.g Inverted )
                    if ( Enum.IsDefined( typeof( HamJet.HWEmulation.Model.GPIOPinState ),(int)message.InputIsActive ) )
                    {
                        digitalIO.InputState = (GPIOPinState)message.InputIsActive;
                    }
                }
            }
        }

        private void OnDigitalOutputMessageReceived( object sender, MessageReceivedArgs<DigitalOutputMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _digitalIOs.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                //Check that this is an Output, else ignore the message.
                var digitalIO = _digitalIOs[(AutomationIdentifier)message.Identifier];
                var isOutput = digitalIO.InputDisableState == GPIOPinState.Active;

                if ( isOutput )
                {
                    // the GPIO is an Output, so we can set the state.
                    _inputPipe.TryWrite( new DigitalOutputMessage
                    {
                        Identifier = message.Identifier,
                        DigitalOutput = (UInt16)digitalIO.OutputState
                    }.ToBytes() );
                }
            }
        }

        private void OnRelayStateMessageReceived( object sender, MessageReceivedArgs<RelayStateMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _relays.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                var relay = _relays[(AutomationIdentifier)message.Identifier];
                _inputPipe.TryWrite( new RelayStateMessage
                {
                    Identifier = message.Identifier,
                    State = (UInt16)relay.State.State,
                }.ToBytes() );
            }
        }

        private void OnAnalogueInputMessageReceived( object sender, MessageReceivedArgs<AnalogueInputMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _analogueInputs.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                _analogueInputs[(AutomationIdentifier)message.Identifier].Input = message.AnalogInput;
            }
        }

        private void OnAnalogueOutputMessageReceived( object sender, MessageReceivedArgs<AnalogueOutputMessage> e )
        {
            var message = e.FormattedMessage;
            if ( _analogueOutputs.ContainsKey( (AutomationIdentifier)message.Identifier ) )
            {
                // Requesting the state of output.
                _inputPipe.TryWrite( new AnalogueOutputMessage
                {
                    Identifier = message.Identifier,

                    //PENDING: Not 100% sure about this. Should always return DAC1Value?
                    AnalogOutput = _analogueOutputs[(AutomationIdentifier)message.Identifier].DAC1Value
                }.ToBytes() );
            }
        }
    }
}
