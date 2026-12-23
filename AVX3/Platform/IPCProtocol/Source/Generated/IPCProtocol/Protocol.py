""" Packable struct declaration for IPC Protocol.
    Protocol Version = 0.0

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/IPCProtocol/Protocol.py -d ../../Platform/IPCTypes/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.IPCTypes import Types as IPCTypes



""" ///////////////////////////////////////////////////////////////////////////
A generic message with data. Used by type-agnostic layers
/////////////////////////////////////////////////////////////////////////// """
class GenericPipeMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, datalength=0, data=[0] * 128):
        super(GenericPipeMessage, self).__init__( 137, MessageFormat.Invalid)

        self.DataLength = datalength
        self.Data = data

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "DataLength=" + str(self.DataLength)
                 + " " +
                "Data=" + str(self.Data)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 137

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.DataLength), 8)
        

        for i in range(128):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.DataLength = (unpacker.get(8))
        

        temp = []
        for i in range(128):
            temp.append((unpacker.get(8)))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A single CAN frame
/////////////////////////////////////////////////////////////////////////// """
class CANMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, arbitrator=0, dlc=0, data=[0] * 8, timestamp=0):
        super(CANMessage, self).__init__( 28, MessageFormat.CAN)

        self.Arbitrator = arbitrator
        self.DLC = dlc
        self.Data = data
        self.TimeStamp = timestamp

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Arbitrator=" + str(self.Arbitrator)
                 + " " +
                "DLC=" + str(self.DLC)
                 + " " +
                "Data=" + str(self.Data)
                 + " " +
                "TimeStamp=" + str(self.TimeStamp)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 28

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Arbitrator), 32)
        

        packer.add(staticCast32(self.DLC), 32)
        

        for i in range(8):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)
        

        packer.add(staticCast32(self.TimeStamp), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Arbitrator = (unpacker.get(32))
        
        self.DLC = (unpacker.get(32))
        

        temp = []
        for i in range(8):
            temp.append((unpacker.get(8)))
        self.Data = temp
        
        self.TimeStamp = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A reading on a single ADC channel on a single ADC port
/////////////////////////////////////////////////////////////////////////// """
class ADCMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, value=0):
        super(ADCMessage, self).__init__( 14, MessageFormat.ADC)

        self.Port = port
        self.Channel = channel
        self.Value = value

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Value=" + str(self.Value)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Value), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A reading on a single GPIO pin on a single GPIO port
/////////////////////////////////////////////////////////////////////////// """
class IOPinMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, isset=False):
        super(IOPinMessage, self).__init__( 13, MessageFormat.IOPin)

        self.Port = port
        self.Channel = channel
        self.IsSet = isset

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "IsSet=" + str(self.IsSet)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 13

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.IsSet), 1)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.IsSet = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
A PWM demand on a single PWM channel
/////////////////////////////////////////////////////////////////////////// """
class PWMMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, enabled=False, frequency=0, duty=0):
        super(PWMMessage, self).__init__( 17, MessageFormat.PWM)

        self.Port = port
        self.Channel = channel
        self.Enabled = enabled
        self.Frequency = frequency
        self.Duty = duty

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Enabled=" + str(self.Enabled)
                 + " " +
                "Frequency=" + str(self.Frequency)
                 + " " +
                "Duty=" + str(self.Duty)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 17

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Enabled), 1)
        

        packer.add(staticCast32(self.Frequency), 16)
        

        packer.add(staticCast32(self.Duty), 16)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Enabled = (unpacker.get(1))
        
        self.Frequency = (unpacker.get(16))
        
        self.Duty = (unpacker.get(16))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
A block of UART data
/////////////////////////////////////////////////////////////////////////// """
class UARTMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, frame=IPCTypes.FrameType(0), datalength=0, data=[0] * 128):
        super(UARTMessage, self).__init__( 142, MessageFormat.UART)

        self.Port = port
        self.Frame = frame
        self.DataLength = datalength
        self.Data = data

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Frame=" + str(self.Frame)
                 + " " +
                "DataLength=" + str(self.DataLength)
                 + " " +
                "Data=" + str(self.Data)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 142

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 32)
        

        packer.add(staticCast32(self.Frame), 8)
        

        packer.add(staticCast32(self.DataLength), 8)
        

        for i in range(128):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(32))
        
        FrameRawValue = (unpacker.get(8))
        try:
            self.Frame = IPCTypes.FrameType(FrameRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Frame and reinterpret it to the correct enum if required.
            self.Frame = FrameRawValue
        
        self.DataLength = (unpacker.get(8))
        

        temp = []
        for i in range(128):
            temp.append((unpacker.get(8)))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A block of SPI data
/////////////////////////////////////////////////////////////////////////// """
class SPIMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, datalength=0, data=[0] * 128):
        super(SPIMessage, self).__init__( 140, MessageFormat.SPI)

        self.Port = port
        self.DataLength = datalength
        self.Data = data

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "DataLength=" + str(self.DataLength)
                 + " " +
                "Data=" + str(self.Data)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 140

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.DataLength), 16)
        

        for i in range(128):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.DataLength = (unpacker.get(16))
        

        temp = []
        for i in range(128):
            temp.append((unpacker.get(8)))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A frame of I2C data
/////////////////////////////////////////////////////////////////////////// """
class I2CMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, slaveaddress=0, datalength=0, data=[0] * 16):
        super(I2CMessage, self).__init__( 29, MessageFormat.I2C)

        self.Port = port
        self.SlaveAddress = slaveaddress
        self.DataLength = datalength
        self.Data = data

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "SlaveAddress=" + str(self.SlaveAddress)
                 + " " +
                "DataLength=" + str(self.DataLength)
                 + " " +
                "Data=" + str(self.Data)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 29

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.SlaveAddress), 16)
        

        packer.add(staticCast32(self.DataLength), 8)
        

        for i in range(16):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.SlaveAddress = (unpacker.get(16))
        
        self.DataLength = (unpacker.get(8))
        

        temp = []
        for i in range(16):
            temp.append((unpacker.get(8)))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A frame of ConstantCurrent data
/////////////////////////////////////////////////////////////////////////// """
class ConstantCurrentMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, currentmilliamps=0):
        super(ConstantCurrentMessage, self).__init__( 14, MessageFormat.ConstantCurrent)

        self.Port = port
        self.Channel = channel
        self.CurrentMilliamps = currentmilliamps

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "CurrentMilliamps=" + str(self.CurrentMilliamps)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.CurrentMilliamps), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.CurrentMilliamps = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A DAC demand on a single DAC channel
/////////////////////////////////////////////////////////////////////////// """
class DACMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, value=0):
        super(DACMessage, self).__init__( 14, MessageFormat.DAC)

        self.Port = port
        self.Channel = channel
        self.Value = value

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Value=" + str(self.Value)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Value), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A set of Capture events on a single Capture channel
/////////////////////////////////////////////////////////////////////////// """
class CaptureMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, numberofcounts=0, counts=[0] * 8):
        super(CaptureMessage, self).__init__( 30, MessageFormat.Capture)

        self.Port = port
        self.Channel = channel
        self.NumberOfCounts = numberofcounts
        self.Counts = counts

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "NumberOfCounts=" + str(self.NumberOfCounts)
                 + " " +
                "Counts=" + str(self.Counts)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 30

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.NumberOfCounts), 16)
        

        for i in range(8):
            if i < len(self.Counts):
                packer.add(staticCast32(self.Counts[i]), 16)
            else:
                packer.add(0x00, 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.NumberOfCounts = (unpacker.get(16))
        

        temp = []
        for i in range(8):
            temp.append((unpacker.get(16)))
        self.Counts = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A AAC configuration on a single AAC channel
/////////////////////////////////////////////////////////////////////////// """
class AACMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, mode=0, enable=False):
        super(AACMessage, self).__init__( 15, MessageFormat.AAC)

        self.Port = port
        self.Channel = channel
        self.Mode = mode
        self.Enable = enable

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Mode=" + str(self.Mode)
                 + " " +
                "Enable=" + str(self.Enable)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 15

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Mode), 16)
        

        packer.add(staticCast32(self.Enable), 1)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Mode = (unpacker.get(16))
        
        self.Enable = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
A message describing the Power Train state
/////////////////////////////////////////////////////////////////////////// """
class PowerTrainMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, enginespeed=0, shaftspeed=0, gearboxstate=0):
        super(PowerTrainMessage, self).__init__( 13, MessageFormat.PowerTrain)

        self.EngineSpeed = enginespeed
        self.ShaftSpeed = shaftspeed
        self.GearboxState = gearboxstate

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EngineSpeed=" + str(self.EngineSpeed)
                 + " " +
                "ShaftSpeed=" + str(self.ShaftSpeed)
                 + " " +
                "GearboxState=" + str(self.GearboxState)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 13

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.EngineSpeed), 16)
        

        packer.add(staticCast32(self.ShaftSpeed), 16)
        

        packer.add(staticCast32(self.GearboxState), 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.EngineSpeed = (unpacker.get(16))
        
        self.ShaftSpeed = (unpacker.get(16))
        
        self.GearboxState = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A frame of VRU data
/////////////////////////////////////////////////////////////////////////// """
class VRUMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, accelerationx=0, accelerationy=0, accelerationz=0, orientationroll=0, orientationpitch=0, orientationyaw=0, velocityroll=0, velocitypitch=0, velocityyaw=0):
        super(VRUMessage, self).__init__( 28, MessageFormat.VRU)

        self.Port = port
        self.AccelerationX = accelerationx
        self.AccelerationY = accelerationy
        self.AccelerationZ = accelerationz
        self.OrientationRoll = orientationroll
        self.OrientationPitch = orientationpitch
        self.OrientationYaw = orientationyaw
        self.VelocityRoll = velocityroll
        self.VelocityPitch = velocitypitch
        self.VelocityYaw = velocityyaw

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "AccelerationX=" + str(self.AccelerationX)
                 + " " +
                "AccelerationY=" + str(self.AccelerationY)
                 + " " +
                "AccelerationZ=" + str(self.AccelerationZ)
                 + " " +
                "OrientationRoll=" + str(self.OrientationRoll)
                 + " " +
                "OrientationPitch=" + str(self.OrientationPitch)
                 + " " +
                "OrientationYaw=" + str(self.OrientationYaw)
                 + " " +
                "VelocityRoll=" + str(self.VelocityRoll)
                 + " " +
                "VelocityPitch=" + str(self.VelocityPitch)
                 + " " +
                "VelocityYaw=" + str(self.VelocityYaw)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 28

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.AccelerationX), 16)
        

        packer.add(staticCast32(self.AccelerationY), 16)
        

        packer.add(staticCast32(self.AccelerationZ), 16)
        

        packer.add(staticCast32(self.OrientationRoll), 16)
        

        packer.add(staticCast32(self.OrientationPitch), 16)
        

        packer.add(staticCast32(self.OrientationYaw), 16)
        

        packer.add(staticCast32(self.VelocityRoll), 16)
        

        packer.add(staticCast32(self.VelocityPitch), 16)
        

        packer.add(staticCast32(self.VelocityYaw), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.AccelerationX = signExtend(unpacker.get(16), 16)
        
        self.AccelerationY = signExtend(unpacker.get(16), 16)
        
        self.AccelerationZ = signExtend(unpacker.get(16), 16)
        
        self.OrientationRoll = signExtend(unpacker.get(16), 16)
        
        self.OrientationPitch = signExtend(unpacker.get(16), 16)
        
        self.OrientationYaw = signExtend(unpacker.get(16), 16)
        
        self.VelocityRoll = signExtend(unpacker.get(16), 16)
        
        self.VelocityPitch = signExtend(unpacker.get(16), 16)
        
        self.VelocityYaw = signExtend(unpacker.get(16), 16)
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Potentiometer demand on a single Potentiometer channel
/////////////////////////////////////////////////////////////////////////// """
class PotentiometerMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, value=0):
        super(PotentiometerMessage, self).__init__( 14, MessageFormat.Potentiometer)

        self.Port = port
        self.Channel = channel
        self.Value = value

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Value=" + str(self.Value)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Value), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A transport for PDUs directly over IPC. Sized to match what we currently support
            over CAN (1785 with ISO11783 Connected Mode).
            PENDING: Check this works in all target environments.
            PENDING: If we don't ever need this much, consider reducing or adding variable sized arrays
            to this Protocol to reduce the memory and CPU requirements.
/////////////////////////////////////////////////////////////////////////// """
class PDUMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, pgn=0, destinationaddress=0, sourceaddress=0, datalength=0, data=[0] * 1785):
        super(PDUMessage, self).__init__( 1801, MessageFormat.PDU)

        self.PGN = pgn
        self.DestinationAddress = destinationaddress
        self.SourceAddress = sourceaddress
        self.DataLength = datalength
        self.Data = data

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "PGN=" + str(self.PGN)
                 + " " +
                "DestinationAddress=" + str(self.DestinationAddress)
                 + " " +
                "SourceAddress=" + str(self.SourceAddress)
                 + " " +
                "DataLength=" + str(self.DataLength)
                 + " " +
                "Data=" + str(self.Data)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1801

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.PGN), 32)
        

        packer.add(staticCast32(self.DestinationAddress), 8)
        

        packer.add(staticCast32(self.SourceAddress), 8)
        

        packer.add(staticCast32(self.DataLength), 16)
        

        for i in range(1785):
            if i < len(self.Data):
                packer.add(staticCast32(self.Data[i]), 8)
            else:
                packer.add(0x00, 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.PGN = (unpacker.get(32))
        
        self.DestinationAddress = (unpacker.get(8))
        
        self.SourceAddress = (unpacker.get(8))
        
        self.DataLength = (unpacker.get(16))
        

        temp = []
        for i in range(1785):
            temp.append((unpacker.get(8)))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to command an input axis to a given value, e.g. in a HW Emulator
/////////////////////////////////////////////////////////////////////////// """
class AxisInputMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, input=0):
        super(AxisInputMessage, self).__init__( 11, MessageFormat.AxisInput)

        self.Identifier = identifier
        self.Input = input

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "Input=" + str(self.Input)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 11

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 8)
        

        packer.add(staticCast32(self.Input), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(8))
        
        self.Input = signExtend(unpacker.get(16), 16)
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to trigger a button push for a given time (in ms). Setting
            PressTime to zero will cancel any existing push.
/////////////////////////////////////////////////////////////////////////// """
class ButtonPressMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, presstime=0):
        super(ButtonPressMessage, self).__init__( 11, MessageFormat.ButtonPress)

        self.Identifier = identifier
        self.PressTime = presstime

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "PressTime=" + str(self.PressTime)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 11

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 8)
        

        packer.add(staticCast32(self.PressTime), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(8))
        
        self.PressTime = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Pulse In input on a single Pulse In channel
/////////////////////////////////////////////////////////////////////////// """
class PulseInMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, channel=0, frequency=0, dutycycle=0):
        super(PulseInMessage, self).__init__( 18, MessageFormat.PulseIn)

        self.Port = port
        self.Channel = channel
        self.Frequency = frequency
        self.DutyCycle = dutycycle

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Channel=" + str(self.Channel)
                 + " " +
                "Frequency=" + str(self.Frequency)
                 + " " +
                "DutyCycle=" + str(self.DutyCycle)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 18

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Channel), 16)
        

        packer.add(staticCast32(self.Frequency), 32)
        

        packer.add(staticCast32(self.DutyCycle), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Channel = (unpacker.get(16))
        
        self.Frequency = (unpacker.get(32))
        
        self.DutyCycle = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Pulse Out pattern on a single Pulse Out Port
/////////////////////////////////////////////////////////////////////////// """
class PulseOutMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, port=0, frequency=0):
        super(PulseOutMessage, self).__init__( 14, MessageFormat.PulseOut)

        self.Port = port
        self.Frequency = frequency

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Port=" + str(self.Port)
                 + " " +
                "Frequency=" + str(self.Frequency)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Port), 16)
        

        packer.add(staticCast32(self.Frequency), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Port = (unpacker.get(16))
        
        self.Frequency = signExtend(unpacker.get(32), 32)
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate a digital level between a Level Source and Level Sink Wire.
/////////////////////////////////////////////////////////////////////////// """
class LevelWireMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, ishigh=False):
        super(LevelWireMessage, self).__init__( 11, MessageFormat.LevelWire)

        self.Identifier = identifier
        self.IsHigh = ishigh

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "IsHigh=" + str(self.IsHigh)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 11

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.IsHigh), 1)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.IsHigh = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate an analog voltage level between a Voltage Source and Voltage Sink Wire.
/////////////////////////////////////////////////////////////////////////// """
class VoltageWireMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, millivolts=0):
        super(VoltageWireMessage, self).__init__( 12, MessageFormat.VoltageWire)

        self.Identifier = identifier
        self.MilliVolts = millivolts

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "MilliVolts=" + str(self.MilliVolts)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 12

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.MilliVolts), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.MilliVolts = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate an analog current level between a Current Source and Current Sink Wire.
/////////////////////////////////////////////////////////////////////////// """
class CurrentWireMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, microamps=0):
        super(CurrentWireMessage, self).__init__( 14, MessageFormat.CurrentWire)

        self.Identifier = identifier
        self.MicroAmps = microamps

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "MicroAmps=" + str(self.MicroAmps)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.MicroAmps), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.MicroAmps = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate a pulse train between a Pulse Source and Pulse Sink Wire.
/////////////////////////////////////////////////////////////////////////// """
class PulseWireMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, millihertz=0):
        super(PulseWireMessage, self).__init__( 14, MessageFormat.PulseWire)

        self.Identifier = identifier
        self.MilliHertz = millihertz

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "MilliHertz=" + str(self.MilliHertz)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.MilliHertz), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.MilliHertz = signExtend(unpacker.get(32), 32)
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate led status message for automation.
/////////////////////////////////////////////////////////////////////////// """
class LEDStatusMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, ledstate=0):
        super(LEDStatusMessage, self).__init__( 11, MessageFormat.LEDStatus)

        self.Identifier = identifier
        self.LedState = ledstate

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "LedState=" + str(self.LedState)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 11

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.LedState), 8)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.LedState = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to communicate an voltage level for automation.
/////////////////////////////////////////////////////////////////////////// """
class VoltageLevelMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, millivolts=0):
        super(VoltageLevelMessage, self).__init__( 12, MessageFormat.VoltageLevel)

        self.Identifier = identifier
        self.MilliVolts = millivolts

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "MilliVolts=" + str(self.MilliVolts)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 12

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.MilliVolts), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.MilliVolts = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used for emulation of Shore Charging systems
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingDemandMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, voltage=0, switchstate=False, current=0):
        super(ShoreChargingDemandMessage, self).__init__( 13, MessageFormat.ShoreChargingDemand)

        self.Voltage = voltage
        self.SwitchState = switchstate
        self.Current = current

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Voltage=" + str(self.Voltage)
                 + " " +
                "SwitchState=" + str(self.SwitchState)
                 + " " +
                "Current=" + str(self.Current)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 13

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Voltage), 16)
        

        packer.add(staticCast32(self.SwitchState), 1)
        

        packer.add(staticCast32(self.Current), 16)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Voltage = (unpacker.get(16))
        
        self.SwitchState = (unpacker.get(1))
        
        self.Current = (unpacker.get(16))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used for emulation of Shore Charging systems
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingFeedbackMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, inletvoltage=0, dclinkvoltage=0, switchstate=False, current=0):
        super(ShoreChargingFeedbackMessage, self).__init__( 15, MessageFormat.ShoreChargingFeedback)

        self.InletVoltage = inletvoltage
        self.DCLinkVoltage = dclinkvoltage
        self.SwitchState = switchstate
        self.Current = current

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "InletVoltage=" + str(self.InletVoltage)
                 + " " +
                "DCLinkVoltage=" + str(self.DCLinkVoltage)
                 + " " +
                "SwitchState=" + str(self.SwitchState)
                 + " " +
                "Current=" + str(self.Current)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 15

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.InletVoltage), 16)
        

        packer.add(staticCast32(self.DCLinkVoltage), 16)
        

        packer.add(staticCast32(self.SwitchState), 1)
        

        packer.add(staticCast32(self.Current), 16)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.InletVoltage = (unpacker.get(16))
        
        self.DCLinkVoltage = (unpacker.get(16))
        
        self.SwitchState = (unpacker.get(1))
        
        self.Current = (unpacker.get(16))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to set input state of a Digital Input
/////////////////////////////////////////////////////////////////////////// """
class DigitalInputMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, inputisactive=0):
        super(DigitalInputMessage, self).__init__( 12, MessageFormat.DigitalInput)

        self.Identifier = identifier
        self.InputIsActive = inputisactive

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "InputIsActive=" + str(self.InputIsActive)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 12

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.InputIsActive), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.InputIsActive = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used for requesting output state of a Digital Output
/////////////////////////////////////////////////////////////////////////// """
class DigitalOutputMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, digitaloutput=0):
        super(DigitalOutputMessage, self).__init__( 12, MessageFormat.DigitalOutput)

        self.Identifier = identifier
        self.DigitalOutput = digitaloutput

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "DigitalOutput=" + str(self.DigitalOutput)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 12

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.DigitalOutput), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.DigitalOutput = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used for setting single analogue Input
/////////////////////////////////////////////////////////////////////////// """
class AnalogueInputMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, analoginput=0):
        super(AnalogueInputMessage, self).__init__( 14, MessageFormat.AnalogueInput)

        self.Identifier = identifier
        self.AnalogInput = analoginput

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "AnalogInput=" + str(self.AnalogInput)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.AnalogInput), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.AnalogInput = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reading of a single analogue Output
/////////////////////////////////////////////////////////////////////////// """
class AnalogueOutputMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, analogoutput=0):
        super(AnalogueOutputMessage, self).__init__( 14, MessageFormat.AnalogueOutput)

        self.Identifier = identifier
        self.AnalogOutput = analogoutput

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "AnalogOutput=" + str(self.AnalogOutput)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 14

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.AnalogOutput), 32)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.AnalogOutput = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reading state of a Relay output
/////////////////////////////////////////////////////////////////////////// """
class RelayStateMessage(FormattedMessage):
    

    """ Create a new formatted message filled with the given values """
    def __init__(self, identifier=0, state=0):
        super(RelayStateMessage, self).__init__( 12, MessageFormat.RelayState)

        self.Identifier = identifier
        self.State = state

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identifier=" + str(self.Identifier)
                 + " " +
                "State=" + str(self.State)

                );

    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 12

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Length), 32)
        

        packer.add(staticCast32(self.Format), 32)
        

        packer.add(staticCast32(self.Identifier), 16)
        

        packer.add(staticCast32(self.State), 16)

        pbuffer.extend(packer.get_bytes());
        # Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
        # This won't add anything if we are already byte-aligned...
        packer.skip_to_boundary();
        return packer.size;

    """ Unpack the fields from the bytes stored in a buffer.

        @param pbuffer  The buffer to unpack the fields from.
    """
    def UnpackFromBytes( self, pbuffer ):
        # Create an unpacker using a copy of the data in pbuffer.
        # Pad '0' to length if pbuffer is shorter than encoded size.
        data = bytearray( pbuffer )
        unpacker = Unpacker( data.ljust(self.EncodedSize(), b'\x00') )

        
        self.Length = (unpacker.get(32))
        
        FormatRawValue = (unpacker.get(32))
        try:
            self.Format = MessageFormat(FormatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Format and reinterpret it to the correct enum if required.
            self.Format = FormatRawValue
        
        self.Identifier = (unpacker.get(16))
        
        self.State = (unpacker.get(16))
        return True


def signExtend(x, n):
    """ From Macros.h:
        Sign-extend a value (python doesn't care about how many bits to).
        @param x    value to be sign extended
        @param n    bit position of sign bit (the width of the serialised data - 1 to n)
    """
    return (x ^ (1 << (n - 1))) - (1 << (n - 1))

def staticCast32(x):
    """ The equivalent of static_cast<uint32_t> (assuming x fits in 32 bits)
    """
    if hasattr( x, "value"):
        x = x.value

    if (x < 0):
        return (2**32) + x
    else:
        return x

def staticCast64(x):
    """ The equivalent of static_cast<uint64_t> (assuming x fits in 64 bits)
    """
    if hasattr( x, "value"):
        x = x.value

    if (x < 0):
        return (2**64) + x
    else:
        return x






























