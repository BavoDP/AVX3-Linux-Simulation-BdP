""" Packable struct declaration for ISO11783 Protocol.
    Protocol Version = 0.0

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/ISO11783Protocol/Protocol.py -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.ISO11783Protocol.PGN import PGNumber
from HamJet.ISO11783Types import Types as ISO11783Types


""" ///////////////////////////////////////////////////////////////////////////
Notifies the other nodes which NAME has claimed an address.
            Used for self-configuring nodes.: 0xee00
/////////////////////////////////////////////////////////////////////////// """
class AddressClaimed:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, manufacturercode=ISO11783Types.ManufacturerCode(283), identitynumber=ISO11783Types.IdentityNumber(0), ecuinstance=ISO11783Types.ECUInstance(0), functioninstance=ISO11783Types.FunctionInstance(0), function=ISO11783Types.Function(130), reserved=False, deviceclass=ISO11783Types.DeviceClass(0), deviceclassinstance=ISO11783Types.DeviceClassInstance(0), industrygroup=ISO11783Types.IndustryGroup(0), arbitraryaddresscapable=False):

        self.ManufacturerCode = manufacturercode
        self.IdentityNumber = identitynumber
        self.ECUInstance = ecuinstance
        self.FunctionInstance = functioninstance
        self.Function = function
        self.Reserved = reserved
        self.DeviceClass = deviceclass
        self.DeviceClassInstance = deviceclassinstance
        self.IndustryGroup = industrygroup
        self.ArbitraryAddressCapable = arbitraryaddresscapable

        self.PGN = PGNumber.PGNAddressClaimed
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ManufacturerCode=" + str(self.ManufacturerCode)
                 + " " +
                "IdentityNumber=" + str(self.IdentityNumber)
                 + " " +
                "ECUInstance=" + str(self.ECUInstance)
                 + " " +
                "FunctionInstance=" + str(self.FunctionInstance)
                 + " " +
                "Function=" + str(self.Function)
                 + " " +
                "Reserved=" + str(self.Reserved)
                 + " " +
                "DeviceClass=" + str(self.DeviceClass)
                 + " " +
                "DeviceClassInstance=" + str(self.DeviceClassInstance)
                 + " " +
                "IndustryGroup=" + str(self.IndustryGroup)
                 + " " +
                "ArbitraryAddressCapable=" + str(self.ArbitraryAddressCapable)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ManufacturerCode), 11)
        

        packer.add(staticCast32(self.IdentityNumber.Value), 21)
        

        packer.add(staticCast32(self.ECUInstance.Value), 3)
        

        packer.add(staticCast32(self.FunctionInstance.Value), 5)
        

        packer.add(staticCast32(self.Function), 8)
        

        packer.add(staticCast32(self.Reserved), 1)
        

        packer.add(staticCast32(self.DeviceClass), 7)
        

        packer.add(staticCast32(self.DeviceClassInstance.Value), 4)
        

        packer.add(staticCast32(self.IndustryGroup), 3)
        

        packer.add(staticCast32(self.ArbitraryAddressCapable), 1)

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

        
        ManufacturerCodeRawValue = (unpacker.get(11))
        try:
            self.ManufacturerCode = ISO11783Types.ManufacturerCode(ManufacturerCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ManufacturerCode and reinterpret it to the correct enum if required.
            self.ManufacturerCode = ManufacturerCodeRawValue
        
        self.IdentityNumber.Value = (unpacker.get(21))
        
        self.ECUInstance.Value = (unpacker.get(3))
        
        self.FunctionInstance.Value = (unpacker.get(5))
        
        FunctionRawValue = (unpacker.get(8))
        try:
            self.Function = ISO11783Types.Function(FunctionRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Function and reinterpret it to the correct enum if required.
            self.Function = FunctionRawValue
        
        self.Reserved = (unpacker.get(1))
        
        DeviceClassRawValue = (unpacker.get(7))
        try:
            self.DeviceClass = ISO11783Types.DeviceClass(DeviceClassRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of DeviceClass and reinterpret it to the correct enum if required.
            self.DeviceClass = DeviceClassRawValue
        
        self.DeviceClassInstance.Value = (unpacker.get(4))
        
        IndustryGroupRawValue = (unpacker.get(3))
        try:
            self.IndustryGroup = ISO11783Types.IndustryGroup(IndustryGroupRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of IndustryGroup and reinterpret it to the correct enum if required.
            self.IndustryGroup = IndustryGroupRawValue
        
        self.ArbitraryAddressCapable = (unpacker.get(1))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent to a node to request a Parameter Group from that node.: 0xea00
/////////////////////////////////////////////////////////////////////////// """
class Request:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, requestedpgn=0):

        self.RequestedPGN = requestedpgn

        self.PGN = PGNumber.PGNRequest
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "RequestedPGN=" + str(self.RequestedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 3

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.RequestedPGN), 24)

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

        
        self.RequestedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to provide a handshaking mechanism between transmitting
            and receiving devices.: 0xe800
/////////////////////////////////////////////////////////////////////////// """
class AcknowledgementMessage:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, controlbyte=ISO11783Types.AcknowledgementType(0), groupfunctionvalue=0, addressacknowledged=0, requestedpgn=0):

        self.ControlByte = controlbyte
        self.GroupFunctionValue = groupfunctionvalue
        self.AddressAcknowledged = addressacknowledged
        self.RequestedPGN = requestedpgn

        self.PGN = PGNumber.PGNAcknowledgementMessage
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlByte=" + str(self.ControlByte)
                 + " " +
                "GroupFunctionValue=" + str(self.GroupFunctionValue)
                 + " " +
                "AddressAcknowledged=" + str(self.AddressAcknowledged)
                 + " " +
                "RequestedPGN=" + str(self.RequestedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ControlByte), 8)
        

        packer.add(staticCast32(self.GroupFunctionValue), 8)
        
        # 16 bit fill
        packer.add( (1 << 16) - 1, 16 )
        

        packer.add(staticCast32(self.AddressAcknowledged), 8)
        

        packer.add(staticCast32(self.RequestedPGN), 24)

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

        
        ControlByteRawValue = (unpacker.get(8))
        try:
            self.ControlByte = ISO11783Types.AcknowledgementType(ControlByteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlByte and reinterpret it to the correct enum if required.
            self.ControlByte = ControlByteRawValue
        
        self.GroupFunctionValue = (unpacker.get(8))
        
        # 16 bit fill
        unpacker.skip(16);
        
        self.AddressAcknowledged = (unpacker.get(8))
        
        self.RequestedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
The "Transport Protocol - Connection Management" group function is used for the transfer
            of Parameter Groups that have 9 or more bytes of data. The specific function is defined
            by the value of the first field.
            0x10 (TP.CM_RTS): Connection Mode Request to Send
            0x11 (TP.CM_CTS): Connection Mode Clear to Send
            0x13 (TP.CM_EndOfMsgACK): End of Message Acknowledgement
            0xFF (TP.Conn_Abort): Connection Abort
            0x20 (TP.CM_BAM): Broadcast Announce Message (Not currently implemented): 0xec00
/////////////////////////////////////////////////////////////////////////// """
class ConnectionModeRequestToSend:
    
    ControlByte = ISO11783Types.GroupFunction.ConnectionModeRequestToSend
    RESERVED = 0xFF

    """ Create a new parameter group filled with the given values. """
    def __init__(self, totalmessagesize=0, totalnumberofpackets=0, packetedpgn=0):

        self.TotalMessageSize = totalmessagesize
        self.TotalNumberOfPackets = totalnumberofpackets
        self.PacketedPGN = packetedpgn

        self.PGN = PGNumber.PGNConnectionModeRequestToSend
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlByte=" + str(self.ControlByte)
                 + " " +
                "TotalMessageSize=" + str(self.TotalMessageSize)
                 + " " +
                "TotalNumberOfPackets=" + str(self.TotalNumberOfPackets)
                 + " " +
                "RESERVED=" + str(self.RESERVED)
                 + " " +
                "PacketedPGN=" + str(self.PacketedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ControlByte), 8)
        

        packer.add(staticCast32(self.TotalMessageSize), 16)
        

        packer.add(staticCast32(self.TotalNumberOfPackets), 8)
        

        packer.add(staticCast32(self.RESERVED), 8)
        

        packer.add(staticCast32(self.PacketedPGN), 24)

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

        
        ControlByteRawValue = (unpacker.get(8))
        try:
            self.ControlByte = ISO11783Types.GroupFunction(ControlByteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlByte and reinterpret it to the correct enum if required.
            self.ControlByte = ControlByteRawValue
        
        self.TotalMessageSize = (unpacker.get(16))
        
        self.TotalNumberOfPackets = (unpacker.get(8))
        
        self.RESERVED = (unpacker.get(8))
        
        self.PacketedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
@see ConnectionModeRequestToSend: 0xec00
/////////////////////////////////////////////////////////////////////////// """
class ConnectionModeClearToSend:
    
    ControlByte = ISO11783Types.GroupFunction.ConnectionModeClearToSend
    RESERVED = [0xFF] * 2

    """ Create a new parameter group filled with the given values. """
    def __init__(self, numberofpackets=0, nextpacket=0, packetedpgn=0):

        self.NumberOfPackets = numberofpackets
        self.NextPacket = nextpacket
        self.PacketedPGN = packetedpgn

        self.PGN = PGNumber.PGNConnectionModeClearToSend
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlByte=" + str(self.ControlByte)
                 + " " +
                "NumberOfPackets=" + str(self.NumberOfPackets)
                 + " " +
                "NextPacket=" + str(self.NextPacket)
                 + " " +
                "RESERVED=" + str(self.RESERVED)
                 + " " +
                "PacketedPGN=" + str(self.PacketedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ControlByte), 8)
        

        packer.add(staticCast32(self.NumberOfPackets), 8)
        

        packer.add(staticCast32(self.NextPacket), 8)
        

        for i in range(2):
            if i < len(self.RESERVED):
                packer.add(staticCast32(self.RESERVED[i]), 8)
            else:
                packer.add(0x00, 8)
        

        packer.add(staticCast32(self.PacketedPGN), 24)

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

        
        ControlByteRawValue = (unpacker.get(8))
        try:
            self.ControlByte = ISO11783Types.GroupFunction(ControlByteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlByte and reinterpret it to the correct enum if required.
            self.ControlByte = ControlByteRawValue
        
        self.NumberOfPackets = (unpacker.get(8))
        
        self.NextPacket = (unpacker.get(8))
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(8)))
        self.RESERVED = temp
        
        self.PacketedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
@see ConnectionModeRequestToSend: 0xec00
/////////////////////////////////////////////////////////////////////////// """
class EndOfMessageAcknowledgement:
    
    ControlByte = ISO11783Types.GroupFunction.EndOfMessageAcknowledgement
    RESERVED = 0xFF

    """ Create a new parameter group filled with the given values. """
    def __init__(self, totalmessagesize=0, totalnumberofpackets=0, packetedpgn=0):

        self.TotalMessageSize = totalmessagesize
        self.TotalNumberOfPackets = totalnumberofpackets
        self.PacketedPGN = packetedpgn

        self.PGN = PGNumber.PGNEndOfMessageAcknowledgement
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlByte=" + str(self.ControlByte)
                 + " " +
                "TotalMessageSize=" + str(self.TotalMessageSize)
                 + " " +
                "TotalNumberOfPackets=" + str(self.TotalNumberOfPackets)
                 + " " +
                "RESERVED=" + str(self.RESERVED)
                 + " " +
                "PacketedPGN=" + str(self.PacketedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ControlByte), 8)
        

        packer.add(staticCast32(self.TotalMessageSize), 16)
        

        packer.add(staticCast32(self.TotalNumberOfPackets), 8)
        

        packer.add(staticCast32(self.RESERVED), 8)
        

        packer.add(staticCast32(self.PacketedPGN), 24)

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

        
        ControlByteRawValue = (unpacker.get(8))
        try:
            self.ControlByte = ISO11783Types.GroupFunction(ControlByteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlByte and reinterpret it to the correct enum if required.
            self.ControlByte = ControlByteRawValue
        
        self.TotalMessageSize = (unpacker.get(16))
        
        self.TotalNumberOfPackets = (unpacker.get(8))
        
        self.RESERVED = (unpacker.get(8))
        
        self.PacketedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
@see ConnectionModeRequestToSend: 0xec00
/////////////////////////////////////////////////////////////////////////// """
class ConnectionAbort:
    
    ControlByte = ISO11783Types.GroupFunction.ConnectionAbort
    RESERVED = [0xFF] * 4

    """ Create a new parameter group filled with the given values. """
    def __init__(self, packetedpgn=0):

        self.PacketedPGN = packetedpgn

        self.PGN = PGNumber.PGNConnectionAbort
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlByte=" + str(self.ControlByte)
                 + " " +
                "RESERVED=" + str(self.RESERVED)
                 + " " +
                "PacketedPGN=" + str(self.PacketedPGN)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ControlByte), 8)
        

        for i in range(4):
            if i < len(self.RESERVED):
                packer.add(staticCast32(self.RESERVED[i]), 8)
            else:
                packer.add(0x00, 8)
        

        packer.add(staticCast32(self.PacketedPGN), 24)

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

        
        ControlByteRawValue = (unpacker.get(8))
        try:
            self.ControlByte = ISO11783Types.GroupFunction(ControlByteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlByte and reinterpret it to the correct enum if required.
            self.ControlByte = ControlByteRawValue
        

        temp = []
        for i in range(4):
            temp.append((unpacker.get(8)))
        self.RESERVED = temp
        
        self.PacketedPGN = (unpacker.get(24))
        return True


""" ///////////////////////////////////////////////////////////////////////////
An individual packet of a multi-packet message transfer.: 0xeb00
/////////////////////////////////////////////////////////////////////////// """
class TransportProtocolDataTransfer:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequencenumber=0, packetiseddata=[0] * 7):

        self.SequenceNumber = sequencenumber
        self.PacketisedData = packetiseddata

        self.PGN = PGNumber.PGNTransportProtocolDataTransfer
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceNumber=" + str(self.SequenceNumber)
                 + " " +
                "PacketisedData=" + str(self.PacketisedData)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.SequenceNumber), 8)
        

        for i in range(7):
            if i < len(self.PacketisedData):
                packer.add(staticCast32(self.PacketisedData[i]), 8)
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

        
        self.SequenceNumber = (unpacker.get(8))
        

        temp = []
        for i in range(7):
            temp.append((unpacker.get(8)))
        self.PacketisedData = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Provides Coordinated Universal Time (UTC) and local-offset information for clock synchronisation.
            Default transmission mode is “on-request”.: 0xfee6
/////////////////////////////////////////////////////////////////////////// """
class TimeDate:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, seconds=ISO11783Types.Seconds(0), minutes=ISO11783Types.Minutes(0), hours=ISO11783Types.Hours(0), month=ISO11783Types.Month(0), day=ISO11783Types.DayOfMonth(0), year=ISO11783Types.Year(0), localminuteoffset=ISO11783Types.LocalMinuteOffset(0), localhouroffset=ISO11783Types.LocalHourOffset(0)):

        self.Seconds = seconds
        self.Minutes = minutes
        self.Hours = hours
        self.Month = month
        self.Day = day
        self.Year = year
        self.LocalMinuteOffset = localminuteoffset
        self.LocalHourOffset = localhouroffset

        self.PGN = PGNumber.PGNTimeDate
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Seconds=" + str(self.Seconds)
                 + " " +
                "Minutes=" + str(self.Minutes)
                 + " " +
                "Hours=" + str(self.Hours)
                 + " " +
                "Month=" + str(self.Month)
                 + " " +
                "Day=" + str(self.Day)
                 + " " +
                "Year=" + str(self.Year)
                 + " " +
                "LocalMinuteOffset=" + str(self.LocalMinuteOffset)
                 + " " +
                "LocalHourOffset=" + str(self.LocalHourOffset)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 8

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Seconds.Value), 8)
        

        packer.add(staticCast32(self.Minutes.Value), 8)
        

        packer.add(staticCast32(self.Hours.Value), 8)
        

        packer.add(staticCast32(self.Month.Value), 8)
        

        packer.add(staticCast32(self.Day.Value), 8)
        

        packer.add(staticCast32(self.Year.Value), 8)
        

        packer.add(staticCast32(self.LocalMinuteOffset.Value), 8)
        

        packer.add(staticCast32(self.LocalHourOffset.Value), 8)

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

        
        self.Seconds.Value = (unpacker.get(8))
        
        self.Minutes.Value = (unpacker.get(8))
        
        self.Hours.Value = (unpacker.get(8))
        
        self.Month.Value = (unpacker.get(8))
        
        self.Day.Value = (unpacker.get(8))
        
        self.Year.Value = (unpacker.get(8))
        
        self.LocalMinuteOffset.Value = (unpacker.get(8))
        
        self.LocalHourOffset.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Identification of the component split into make, model, serial number, and unit number components separated by '`*`'.
            For blueARROW, the format is: `HAMJT*blue ARROW module-type*serial-number**`. An example is `HAMJT*blue ARROW JIM*B204050030600245-3**`.
            For AVX, the format is: `HAMJT*AVX unit-type*serial-number**`. An example is `HAMJT*AVX JCU*021123000345**`.: 0xfeeb
/////////////////////////////////////////////////////////////////////////// """
class ComponentIdentification:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, identification=None):

        self.Identification = identification

        self.PGN = PGNumber.PGNComponentIdentification
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Identification=" + str(self.Identification)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0 + (0 if self.Identification is None else len(self.Identification))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        
        if self.Identification is not None:
            for i in range(len(self.Identification)):
                packer.add(self.Identification[i], 8)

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

        
        temp = []
        if self.Identification is not None:
            for i in range(len(self.Identification)):
                temp.append(unpacker.get(8))
        self.Identification = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Software Identification with formatting as:
            blueARROW - `normal-version*backup-version*boot-block-version*protocol-version*`;
            MECS - `software-version**protocol-version*`;
            AVX - `package-version*application-version*bootloader-version*protocol-version*`.
            The protocol version is optional but required for any gateways.
            An example identification for a blueARROW JIM is `1.1B-5678*1.1C-5700*1.0-1234**`. Note the blank protocol version.
            An example identification for a MECS ACI is `5.4.0*2.0*`. ACI software v5.4.0 with XCP protocol version 2.0.
            An example identification for a AVX XCI is `12.345.1*2.5.12345.0.*5.9.3456.0*1.5*`.: 0xfeda
/////////////////////////////////////////////////////////////////////////// """
class SoftwareIdentification:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, numberoffields=0, identification=None):

        self.NumberOfFields = numberoffields
        self.Identification = identification

        self.PGN = PGNumber.PGNSoftwareIdentification
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "NumberOfFields=" + str(self.NumberOfFields)
                 + " " +
                "Identification=" + str(self.Identification)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1 + (0 if self.Identification is None else len(self.Identification))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.NumberOfFields), 8)
        
        if self.Identification is not None:
            for i in range(len(self.Identification)):
                packer.add(self.Identification[i], 8)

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

        
        self.NumberOfFields = (unpacker.get(8))
        
        temp = []
        if self.Identification is not None:
            for i in range(len(self.Identification)):
                temp.append(unpacker.get(8))
        self.Identification = temp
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






























