using System;
using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.IPCProtocol;

namespace HamJet.IPC
{
    public class FormattedMessageDecoder
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<MessageReceivedArgs<IOPinMessage>> IOPinEvent;
        public event EventHandler<MessageReceivedArgs<AACMessage>> AACEvent;
        public event EventHandler<MessageReceivedArgs<ADCMessage>> ADCEvent;
        public event EventHandler<MessageReceivedArgs<CaptureMessage>> CaptureEvent;
        public event EventHandler<MessageReceivedArgs<PowerTrainMessage>> PowerTrainEvent;
        public event EventHandler<MessageReceivedArgs<CANMessage>> CANEvent;
        public event EventHandler<MessageReceivedArgs<ConstantCurrentMessage>> ConstantCurrentEvent;
        public event EventHandler<MessageReceivedArgs<DACMessage>> DACEvent;
        public event EventHandler<MessageReceivedArgs<PotentiometerMessage>> PotentiometerEvent;
        public event EventHandler<MessageReceivedArgs<PWMMessage>> PWMEvent;
        public event EventHandler<MessageReceivedArgs<SPIMessage>> SPIEvent;
        public event EventHandler<MessageReceivedArgs<AxisInputMessage>> AxisInputEvent;
        public event EventHandler<MessageReceivedArgs<ButtonPressMessage>> ButtonPressEvent;
        public event EventHandler<MessageReceivedArgs<PulseInMessage>> PulseInEvent;
        public event EventHandler<MessageReceivedArgs<PulseOutMessage>> PulseOutEvent;
        public event EventHandler<MessageReceivedArgs<LevelWireMessage>> LevelWireEvent;
        public event EventHandler<MessageReceivedArgs<VoltageWireMessage>> VoltageWireEvent;
        public event EventHandler<MessageReceivedArgs<CurrentWireMessage>> CurrentWireEvent;
        public event EventHandler<MessageReceivedArgs<PulseWireMessage>> PulseWireEvent;
        public event EventHandler<MessageReceivedArgs<LEDStatusMessage>> LEDStatusEvent;
        public event EventHandler<MessageReceivedArgs<VoltageLevelMessage>> VoltageLevelEvent;
        public event EventHandler<MessageReceivedArgs<ShoreChargingDemandMessage>> ShoreChargingDemandEvent;
        public event EventHandler<MessageReceivedArgs<ShoreChargingFeedbackMessage>> ShoreChargingFeedbackEvent;
        public event EventHandler<MessageReceivedArgs<DigitalInputMessage>> DigitalInputEvent;
        public event EventHandler<MessageReceivedArgs<DigitalOutputMessage>> DigitalOutputEvent;
        public event EventHandler<MessageReceivedArgs<AnalogueInputMessage>> AnalogueInputEvent;
        public event EventHandler<MessageReceivedArgs<AnalogueOutputMessage>> AnalogueOutputEvent;
        public event EventHandler<MessageReceivedArgs<RelayStateMessage>> RelayStateEvent;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FormattedMessageDecoder()
        { }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public void OnMessageReceived( object sender, MessageReceivedEventArgs arguments )
        {
            // PENDING: This duplicates the Protocol but there's currently no nicer way to do this...
            var unpacker = new Unpacker( arguments.Bytes, arguments.Bytes.Length );
            unpacker.Skip( 32 );
            var format = (MessageFormat)unpacker.Get( 32 );
            switch ( format )
            {
                case MessageFormat.IOPin:
                    Handle( this.IOPinEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.AAC:
                    Handle( this.AACEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.ADC:
                    Handle( this.ADCEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.Capture:
                    Handle( this.CaptureEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.PowerTrain:
                    Handle( this.PowerTrainEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.CAN:
                    Handle( this.CANEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.ConstantCurrent:
                    Handle( this.ConstantCurrentEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.DAC:
                    Handle( this.DACEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.Potentiometer:
                    Handle( this.PotentiometerEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.PWM:
                    Handle( this.PWMEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.SPI:
                    Handle( this.SPIEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.AxisInput:
                    Handle( this.AxisInputEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.ButtonPress:
                    Handle( this.ButtonPressEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.PulseIn:
                    Handle( this.PulseInEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.PulseOut:
                    Handle( this.PulseOutEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.LevelWire:
                    Handle( this.LevelWireEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.VoltageWire:
                    Handle( this.VoltageWireEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.CurrentWire:
                    Handle( this.CurrentWireEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.PulseWire:
                    Handle( this.PulseWireEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.LEDStatus:
                    Handle( this.LEDStatusEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.VoltageLevel:
                    Handle( this.VoltageLevelEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.ShoreChargingDemand:
                    Handle( this.ShoreChargingDemandEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.ShoreChargingFeedback:
                    Handle( this.ShoreChargingFeedbackEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.DigitalInput:
                    Handle( this.DigitalInputEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.DigitalOutput:
                    Handle( this.DigitalOutputEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.AnalogueInput:
                    Handle( this.AnalogueInputEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.AnalogueOutput:
                    Handle( this.AnalogueOutputEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.RelayState:
                    Handle( this.RelayStateEvent, sender, arguments.Bytes );
                    break;
                case MessageFormat.Invalid:
                    // Drop
                    break;
                default:
                    // PENDING: Unhandled MessageFormat
                    break;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static void Handle<T>( EventHandler<MessageReceivedArgs<T>> eventHandler, object sender, byte[] bytes )
            where T : FormattedMessage, HamJet.Data.Utilities.IPackable, new()
        {
            // Don't decode the message if there's no handler subscribed
            if ( eventHandler != null )
            {
                var message = new T();
                message.Unpack( new Unpacker( bytes ) );
                eventHandler.Invoke( sender, new MessageReceivedArgs<T>( message ) );
            }
        }
    }
}
