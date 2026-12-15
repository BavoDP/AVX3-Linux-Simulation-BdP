
namespace HamJet.Protocols.BaseProtocol
{
    // NOTE - This must be kept in sync with corresponding native type in FormattedMessage.h
    //  It has not been moved to code generation yet due to the difficulty of modifying
    //  users of this enum into a scoped enum type.
    // PENDING: autogenerate!
    public enum MessageFormat
    {
        Invalid = 0,
        CAN,
        ADC,
        IOPin,
        PWM,
        SSP,
        UART,
        SPI,
        I2C,
        ConstantCurrent,
        DAC,
        AAC,
        Capture,
        PowerTrain,
        VRU,
        Potentiometer,
        PDU,
        AxisInput,
        ButtonPress,
        PulseIn,
        PulseOut,
        LevelWire,
        VoltageWire,
        CurrentWire,
        PulseWire,
        LEDStatus,
        VoltageLevel,
        ShoreChargingDemand,
        ShoreChargingFeedback,
        DigitalInput,
        DigitalOutput,
        AnalogueInput,
        AnalogueOutput,
        RelayState
    }

    public class FormattedMessage
    {
        public uint Length;
        public MessageFormat Format;

        public FormattedMessage()
        {
            Length = 0;
            Format = MessageFormat.Invalid;
        }

        public FormattedMessage( uint length, MessageFormat messageFormat )
        {
            Length = length;
            Format = messageFormat;
        }
    }
}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class FormattedMessageSerialisationExtensions
    {
        public static void PackInto( this HamJet.Protocols.BaseProtocol.MessageFormat value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 32u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Protocols.BaseProtocol.MessageFormat value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 32u, unpacker );
            value = (HamJet.Protocols.BaseProtocol.MessageFormat)( newValue );
        }
    }
}
