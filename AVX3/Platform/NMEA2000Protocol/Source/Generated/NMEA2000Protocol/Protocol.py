""" Packable struct declaration for NMEA2000 Protocol.
    Protocol Version = 2.101

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/NMEA2000Protocol/Protocol.py -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.NMEA2000Protocol.PGN import PGNumber
from HamJet.NMEA2000Types import Types as NMEA2000Types


""" ///////////////////////////////////////////////////////////////////////////
The Request / Command / Acknowledge Group type of function is defined by first field.  The message will be a Request, Command, or Acknowledge Group Function.  These are defined as follows:
            Request Group Function ( 0 ): This message requests the transmission of a specific set of data in a Parameter Group by setting variable parameters within the Parameter Group specified by the field number.
            Field number and parameter value may appear in any order in this message.  When multiple fields and parameters are specified the request is treated as an "AND" function.
            This PGN may be used to set the transmission interval and the delay before the first transmission.
            It is recommended that only a System Tool alters the values of transmission time and that they be maintained after power cycling.
            All parameter value fields of this request must be padded if necessary to ensure byte boundaries are adhered to.
            Command Group Function ( 1 ): This Command message is directed to a specific address, the Global Address (255) shall not be used.
            This command sets the value of one, some or all parameters in a Parameter Group.
            The number of parameters to set is in field 5, then follows the field number and the new value repeated for each of them.
            A Parameter Group may contain one group of parameters out of multiple instances where the instance number of the group is given in one field.
            A command to set any parameter of such a group must contain the field number and value of the group instance number.
            Example is setting the name of a Tracked Target in PGN 128520, where the Target ID must be specified with the new Name.
            The field number and value of the group instance is included in the number of parameters to set (field 5) and is listed together with them.
            Field number and parameter value may appear in any order in this message, also all parameter value fields will be padded if necessary to ensure byte boundaries are adhered to.
            Acknowledge Group Function ( 2 ):  The Acknowledgement Reply is transmitted in response to a Request or Command Group Function message.
            In response to the Request Command, the Acknowledge is only required for a request that cannot be complied with.  All fields applicable to the requested message are transmitted,
            fields where the error does not exist are set to 0x0 (No Error/Acknowledge).
            Read Fields Group Function ( 3 ):  This Read Fields Group Function provides a means to read specific fields in a PGN.
            The receiver of this message is expected to transmit to the sender a Read Fields Reply Group Function.
            Read Fields Reply Group Function ( 4 ):  This Read Fields Reply Group Function is a reply to the Read Fields Group Function.
            Write Fields Group Function ( 5 ): This Write Fields Group Function provides a means to write specific fields in a PGN.
            The receiver of this message is expected to transmit to the sender a Write Fields Reply Group Function.
            Write Fields Reply Group Function ( 6 ):  This Write Fields Reply Group Function is a reply to the Write Fields Group Function.: 0x1ed00
/////////////////////////////////////////////////////////////////////////// """
class RequestGroupFunction:
    
    ComplexRequestGroupFunctionCode = NMEA2000Types.GroupFunction.RequestMessage

    """ Create a new parameter group filled with the given values. """
    def __init__(self, requestedpgn=0, transmissioninterval=0, transmissionintervaloffset=0, numberofpairsofrequestparameters=0, parameters=None):

        self.RequestedPGN = requestedpgn
        self.TransmissionInterval = transmissioninterval
        self.TransmissionIntervalOffset = transmissionintervaloffset
        self.NumberOfPairsOfRequestParameters = numberofpairsofrequestparameters
        self.Parameters = parameters

        self.PGN = PGNumber.PGNRequestGroupFunction
        self.Priority = 3
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ComplexRequestGroupFunctionCode=" + str(self.ComplexRequestGroupFunctionCode)
                 + " " +
                "RequestedPGN=" + str(self.RequestedPGN)
                 + " " +
                "TransmissionInterval=" + str(self.TransmissionInterval)
                 + " " +
                "TransmissionIntervalOffset=" + str(self.TransmissionIntervalOffset)
                 + " " +
                "NumberOfPairsOfRequestParameters=" + str(self.NumberOfPairsOfRequestParameters)
                 + " " +
                "Parameters=" + str(self.Parameters)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 11 + (0 if self.Parameters is None else len(self.Parameters))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.ComplexRequestGroupFunctionCode), 8)
        

        packer.add(staticCast32(self.RequestedPGN), 24)
        

        packer.add(staticCast32(self.TransmissionInterval), 32)
        

        packer.add(staticCast32(self.TransmissionIntervalOffset), 16)
        

        packer.add(staticCast32(self.NumberOfPairsOfRequestParameters), 8)
        
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                packer.add(self.Parameters[i], 8)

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

        
        ComplexRequestGroupFunctionCodeRawValue = (unpacker.get(8))
        try:
            self.ComplexRequestGroupFunctionCode = NMEA2000Types.GroupFunction(ComplexRequestGroupFunctionCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ComplexRequestGroupFunctionCode and reinterpret it to the correct enum if required.
            self.ComplexRequestGroupFunctionCode = ComplexRequestGroupFunctionCodeRawValue
        
        self.RequestedPGN = (unpacker.get(24))
        
        self.TransmissionInterval = (unpacker.get(32))
        
        self.TransmissionIntervalOffset = (unpacker.get(16))
        
        self.NumberOfPairsOfRequestParameters = (unpacker.get(8))
        
        temp = []
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                temp.append(unpacker.get(8))
        self.Parameters = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
See Request Group Function for description.: 0x1ed00
/////////////////////////////////////////////////////////////////////////// """
class AcknowledgeGroupFunction:
    
    AcknowledgmentGroupFunctionCode = NMEA2000Types.GroupFunction.AcknowledgeMessage

    """ Create a new parameter group filled with the given values. """
    def __init__(self, commandedpgn=0, pgnerrorcode=NMEA2000Types.ErrorCodesAcknowledgement(0), transmissioninterval_priorityerrorcode=NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement(0), numberofrequestedorcommandedparameters=0, parameters=None):

        self.CommandedPGN = commandedpgn
        self.PGNErrorCode = pgnerrorcode
        self.TransmissionInterval_PriorityErrorCode = transmissioninterval_priorityerrorcode
        self.NumberOfRequestedOrCommandedParameters = numberofrequestedorcommandedparameters
        self.Parameters = parameters

        self.PGN = PGNumber.PGNAcknowledgeGroupFunction
        self.Priority = 3
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "AcknowledgmentGroupFunctionCode=" + str(self.AcknowledgmentGroupFunctionCode)
                 + " " +
                "CommandedPGN=" + str(self.CommandedPGN)
                 + " " +
                "PGNErrorCode=" + str(self.PGNErrorCode)
                 + " " +
                "TransmissionInterval_PriorityErrorCode=" + str(self.TransmissionInterval_PriorityErrorCode)
                 + " " +
                "NumberOfRequestedOrCommandedParameters=" + str(self.NumberOfRequestedOrCommandedParameters)
                 + " " +
                "Parameters=" + str(self.Parameters)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 6 + (0 if self.Parameters is None else len(self.Parameters))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.AcknowledgmentGroupFunctionCode), 8)
        

        packer.add(staticCast32(self.CommandedPGN), 24)
        

        packer.add(staticCast32(self.PGNErrorCode), 4)
        

        packer.add(staticCast32(self.TransmissionInterval_PriorityErrorCode), 4)
        

        packer.add(staticCast32(self.NumberOfRequestedOrCommandedParameters), 8)
        
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                packer.add(self.Parameters[i], 8)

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

        
        AcknowledgmentGroupFunctionCodeRawValue = (unpacker.get(8))
        try:
            self.AcknowledgmentGroupFunctionCode = NMEA2000Types.GroupFunction(AcknowledgmentGroupFunctionCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of AcknowledgmentGroupFunctionCode and reinterpret it to the correct enum if required.
            self.AcknowledgmentGroupFunctionCode = AcknowledgmentGroupFunctionCodeRawValue
        
        self.CommandedPGN = (unpacker.get(24))
        
        PGNErrorCodeRawValue = (unpacker.get(4))
        try:
            self.PGNErrorCode = NMEA2000Types.ErrorCodesAcknowledgement(PGNErrorCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PGNErrorCode and reinterpret it to the correct enum if required.
            self.PGNErrorCode = PGNErrorCodeRawValue
        
        TransmissionInterval_PriorityErrorCodeRawValue = (unpacker.get(4))
        try:
            self.TransmissionInterval_PriorityErrorCode = NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement(TransmissionInterval_PriorityErrorCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of TransmissionInterval_PriorityErrorCode and reinterpret it to the correct enum if required.
            self.TransmissionInterval_PriorityErrorCode = TransmissionInterval_PriorityErrorCodeRawValue
        
        self.NumberOfRequestedOrCommandedParameters = (unpacker.get(8))
        
        temp = []
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                temp.append(unpacker.get(8))
        self.Parameters = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
See Request Group Function for description.: 0x1ed00
/////////////////////////////////////////////////////////////////////////// """
class CommandGroupFunction:
    
    CommandGroupFunctionCode = NMEA2000Types.GroupFunction.CommandMessage

    """ Create a new parameter group filled with the given values. """
    def __init__(self, commandedpgn=0, prioritysetting=NMEA2000Types.PrioritySet(8), numberofpairsofcommandedparameters=0, parameters=None):

        self.CommandedPGN = commandedpgn
        self.PrioritySetting = prioritysetting
        self.NumberOfPairsOfCommandedParameters = numberofpairsofcommandedparameters
        self.Parameters = parameters

        self.PGN = PGNumber.PGNCommandGroupFunction
        self.Priority = 3
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CommandGroupFunctionCode=" + str(self.CommandGroupFunctionCode)
                 + " " +
                "CommandedPGN=" + str(self.CommandedPGN)
                 + " " +
                "PrioritySetting=" + str(self.PrioritySetting)
                 + " " +
                "NumberOfPairsOfCommandedParameters=" + str(self.NumberOfPairsOfCommandedParameters)
                 + " " +
                "Parameters=" + str(self.Parameters)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 6 + (0 if self.Parameters is None else len(self.Parameters))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.CommandGroupFunctionCode), 8)
        

        packer.add(staticCast32(self.CommandedPGN), 24)
        

        packer.add(staticCast32(self.PrioritySetting), 4)
        
        # 4 bit fill
        packer.add( (1 << 4) - 1, 4 )
        

        packer.add(staticCast32(self.NumberOfPairsOfCommandedParameters), 8)
        
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                packer.add(self.Parameters[i], 8)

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

        
        CommandGroupFunctionCodeRawValue = (unpacker.get(8))
        try:
            self.CommandGroupFunctionCode = NMEA2000Types.GroupFunction(CommandGroupFunctionCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CommandGroupFunctionCode and reinterpret it to the correct enum if required.
            self.CommandGroupFunctionCode = CommandGroupFunctionCodeRawValue
        
        self.CommandedPGN = (unpacker.get(24))
        
        PrioritySettingRawValue = (unpacker.get(4))
        try:
            self.PrioritySetting = NMEA2000Types.PrioritySet(PrioritySettingRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PrioritySetting and reinterpret it to the correct enum if required.
            self.PrioritySetting = PrioritySettingRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.NumberOfPairsOfCommandedParameters = (unpacker.get(8))
        
        temp = []
        if self.Parameters is not None:
            for i in range(len(self.Parameters)):
                temp.append(unpacker.get(8))
        self.Parameters = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
The list of PGNs transmitted or received by this module.
            On J1939 networks, requesting this PGN will cause a receive list PGN and a separate
            transmit list PGN to be transmitted. See the function code field for the type.: 0x1ee00
/////////////////////////////////////////////////////////////////////////// """
class PGNList:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, groupfunction=NMEA2000Types.TransmittedPGNGroupFunctionCode(0), parametergroupnumbers=None):

        self.GroupFunction = groupfunction
        self.ParameterGroupNumbers = parametergroupnumbers

        self.PGN = PGNumber.PGNPGNList
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "GroupFunction=" + str(self.GroupFunction)
                 + " " +
                "ParameterGroupNumbers=" + str(self.ParameterGroupNumbers)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1 + (0 if self.ParameterGroupNumbers is None else len(self.ParameterGroupNumbers))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.GroupFunction), 8)
        
        if self.ParameterGroupNumbers is not None:
            for i in range(len(self.ParameterGroupNumbers)):
                packer.add(self.ParameterGroupNumbers[i], 8)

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

        
        GroupFunctionRawValue = (unpacker.get(8))
        try:
            self.GroupFunction = NMEA2000Types.TransmittedPGNGroupFunctionCode(GroupFunctionRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of GroupFunction and reinterpret it to the correct enum if required.
            self.GroupFunction = GroupFunctionRawValue
        
        temp = []
        if self.ParameterGroupNumbers is not None:
            for i in range(len(self.ParameterGroupNumbers)):
                temp.append(unpacker.get(8))
        self.ParameterGroupNumbers = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN provides a regular transmission of UTC time and
            date, as well as a synchronising mechanism for measurement data.: 0x1f010
/////////////////////////////////////////////////////////////////////////// """
class SystemTime:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sid=NMEA2000Types.SequenceID(0), source=NMEA2000Types.TimeSource(0), date=NMEA2000Types.GenericDate(0), time=NMEA2000Types.GenericTimeOfDay(0)):

        self.SID = sid
        self.Source = source
        self.Date = date
        self.Time = time

        self.PGN = PGNumber.PGNSystemTime
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SID=" + str(self.SID)
                 + " " +
                "Source=" + str(self.Source)
                 + " " +
                "Date=" + str(self.Date)
                 + " " +
                "Time=" + str(self.Time)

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

        

        packer.add(staticCast32(self.SID.Value), 8)
        

        packer.add(staticCast32(self.Source), 4)
        
        # 4 bit fill
        packer.add( (1 << 4) - 1, 4 )
        

        packer.add(staticCast32(self.Date.Value), 16)
        

        packer.add(staticCast32(self.Time.Value), 32)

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

        
        self.SID.Value = (unpacker.get(8))
        
        SourceRawValue = (unpacker.get(4))
        try:
            self.Source = NMEA2000Types.TimeSource(SourceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Source and reinterpret it to the correct enum if required.
            self.Source = SourceRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.Date.Value = (unpacker.get(16))
        
        self.Time.Value = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN shall be transmitted by all NMEA devices.
            Reception of this PGN confirms that a device is still present on the network.
            Reception of this PGN may also be used to maintain an address to NAME association table within the receiving device.
            The transmission interval may be used by the receiving unit to determine the time-out value for the connection supervision.
            The value contained in Field 1 of this PGN reflects the PGN's current Transmission Interval. Changes to this PGN's Transmission
            Interval shall be reflected in Field 1: 0x1f011
/////////////////////////////////////////////////////////////////////////// """
class Heartbeat:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, updaterate=NMEA2000Types.DataInterval(0), heartbeatsequencecounter=NMEA2000Types.GenericCounterShort(0), class1cancontrollerstate=NMEA2000Types.CANState(0), class2secondcancontrollerstate=NMEA2000Types.CANState(0), equipmentstatus=NMEA2000Types.DeviceStatus(0)):

        self.UpdateRate = updaterate
        self.HeartbeatSequenceCounter = heartbeatsequencecounter
        self.Class1CANControllerState = class1cancontrollerstate
        self.Class2SecondCANControllerState = class2secondcancontrollerstate
        self.EquipmentStatus = equipmentstatus

        self.PGN = PGNumber.PGNHeartbeat
        self.Priority = 7
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "UpdateRate=" + str(self.UpdateRate)
                 + " " +
                "HeartbeatSequenceCounter=" + str(self.HeartbeatSequenceCounter)
                 + " " +
                "Class1CANControllerState=" + str(self.Class1CANControllerState)
                 + " " +
                "Class2SecondCANControllerState=" + str(self.Class2SecondCANControllerState)
                 + " " +
                "EquipmentStatus=" + str(self.EquipmentStatus)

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

        

        packer.add(staticCast32(self.UpdateRate.Value), 16)
        

        packer.add(staticCast32(self.HeartbeatSequenceCounter.Value), 8)
        

        packer.add(staticCast32(self.Class1CANControllerState), 2)
        

        packer.add(staticCast32(self.Class2SecondCANControllerState), 2)
        

        packer.add(staticCast32(self.EquipmentStatus), 2)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )
        
        # 32 bit fill
        packer.add( (1 << 32) - 1, 32 )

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

        
        self.UpdateRate.Value = (unpacker.get(16))
        
        self.HeartbeatSequenceCounter.Value = (unpacker.get(8))
        
        Class1CANControllerStateRawValue = (unpacker.get(2))
        try:
            self.Class1CANControllerState = NMEA2000Types.CANState(Class1CANControllerStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Class1CANControllerState and reinterpret it to the correct enum if required.
            self.Class1CANControllerState = Class1CANControllerStateRawValue
        
        Class2SecondCANControllerStateRawValue = (unpacker.get(2))
        try:
            self.Class2SecondCANControllerState = NMEA2000Types.CANState(Class2SecondCANControllerStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Class2SecondCANControllerState and reinterpret it to the correct enum if required.
            self.Class2SecondCANControllerState = Class2SecondCANControllerStateRawValue
        
        EquipmentStatusRawValue = (unpacker.get(2))
        try:
            self.EquipmentStatus = NMEA2000Types.DeviceStatus(EquipmentStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EquipmentStatus and reinterpret it to the correct enum if required.
            self.EquipmentStatus = EquipmentStatusRawValue
        
        # 2 bit fill
        unpacker.skip(2);
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Provides product information onto the network that could be important for determining quality of data coming from this product. Each
            field must be provided if the data is typically available from such a product. At minimum the NMEA Network Database Version,
            NMEA Manufacturer's Product Code, and NMEA Certification Level must be provided.
            All ISO Request (PGN 059904) requests for the Product Information parameter group shall be destination address specific (as
            opposed to global). Once a node issues an ISO Request for Product Information, the node shall not issue a subsequent ISO
            Request for Product Information until the full response has been received for the first request or the response has timed out in
            accordance with ISO 11783-3, "Controller response time and time out defaults".
            All NMEA Request group function (PGN 126208) requests for the Product Information parameter group without specifying request
            parameters shall be destination address specific (as opposed to global). Once a node issues an NMEA Request for Product
            Information, the node shall not issue a subsequent NMEA Request for Product Information until the full response has been received
            for the first request or the response has timed out in accordance with ISO 11783-3, "Controller response time and time out defaults".
            Note 1: NMEA encourages manufacturers to provide the capability to support multiple NMEA Network Message database versions
            within their product. This provides a means for manufacturers products to retain backwards compatibility with previous versions of
            the database and existing legacy products.
            This parameter group contains static information and therefore should not be requested periodically, but may be requested as
            needed.: 0x1f014
/////////////////////////////////////////////////////////////////////////// """
class ProductInformation:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, nmeanetworkmessagedatabaseversion=NMEA2000Types.GenericNumericIDMedium(0), nmeamanufacturersproductcode=NMEA2000Types.GenericNumericIDMedium(0), manufacturersmodelid=None, manufacturerssoftwareversioncode=None, manufacturersmodelversion=None, manufacturersmodelserialcode=None, nmea2000certificationlevel=NMEA2000Types.NMEACertificationLevel(0), loadequivalency=NMEA2000Types.LoadEquivalencyNumber(0)):

        self.NMEANetworkMessageDatabaseVersion = nmeanetworkmessagedatabaseversion
        self.NMEAManufacturersProductCode = nmeamanufacturersproductcode
        self.ManufacturersModelID = manufacturersmodelid
        self.ManufacturersSoftwareVersionCode = manufacturerssoftwareversioncode
        self.ManufacturersModelVersion = manufacturersmodelversion
        self.ManufacturersModelSerialCode = manufacturersmodelserialcode
        self.NMEA2000CertificationLevel = nmea2000certificationlevel
        self.LoadEquivalency = loadequivalency

        self.PGN = PGNumber.PGNProductInformation
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "NMEANetworkMessageDatabaseVersion=" + str(self.NMEANetworkMessageDatabaseVersion)
                 + " " +
                "NMEAManufacturersProductCode=" + str(self.NMEAManufacturersProductCode)
                 + " " +
                "ManufacturersModelID=" + str(self.ManufacturersModelID)
                 + " " +
                "ManufacturersSoftwareVersionCode=" + str(self.ManufacturersSoftwareVersionCode)
                 + " " +
                "ManufacturersModelVersion=" + str(self.ManufacturersModelVersion)
                 + " " +
                "ManufacturersModelSerialCode=" + str(self.ManufacturersModelSerialCode)
                 + " " +
                "NMEA2000CertificationLevel=" + str(self.NMEA2000CertificationLevel)
                 + " " +
                "LoadEquivalency=" + str(self.LoadEquivalency)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 134 + (0 if self.ManufacturersModelID is None else len(self.ManufacturersModelID))  + (0 if self.ManufacturersSoftwareVersionCode is None else len(self.ManufacturersSoftwareVersionCode))  + (0 if self.ManufacturersModelVersion is None else len(self.ManufacturersModelVersion))  + (0 if self.ManufacturersModelSerialCode is None else len(self.ManufacturersModelSerialCode))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.NMEANetworkMessageDatabaseVersion.Value), 16)
        

        packer.add(staticCast32(self.NMEAManufacturersProductCode.Value), 16)
        
        if self.ManufacturersModelID is not None:
            for i in range(len(self.ManufacturersModelID)):
                packer.add(self.ManufacturersModelID[i], 8)
        
        if self.ManufacturersSoftwareVersionCode is not None:
            for i in range(len(self.ManufacturersSoftwareVersionCode)):
                packer.add(self.ManufacturersSoftwareVersionCode[i], 8)
        
        if self.ManufacturersModelVersion is not None:
            for i in range(len(self.ManufacturersModelVersion)):
                packer.add(self.ManufacturersModelVersion[i], 8)
        
        if self.ManufacturersModelSerialCode is not None:
            for i in range(len(self.ManufacturersModelSerialCode)):
                packer.add(self.ManufacturersModelSerialCode[i], 8)
        

        packer.add(staticCast32(self.NMEA2000CertificationLevel), 8)
        

        packer.add(staticCast32(self.LoadEquivalency.Value), 8)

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

        
        self.NMEANetworkMessageDatabaseVersion.Value = (unpacker.get(16))
        
        self.NMEAManufacturersProductCode.Value = (unpacker.get(16))
        
        temp = []
        if self.ManufacturersModelID is not None:
            for i in range(len(self.ManufacturersModelID)):
                temp.append(unpacker.get(8))
        self.ManufacturersModelID = temp
        
        temp = []
        if self.ManufacturersSoftwareVersionCode is not None:
            for i in range(len(self.ManufacturersSoftwareVersionCode)):
                temp.append(unpacker.get(8))
        self.ManufacturersSoftwareVersionCode = temp
        
        temp = []
        if self.ManufacturersModelVersion is not None:
            for i in range(len(self.ManufacturersModelVersion)):
                temp.append(unpacker.get(8))
        self.ManufacturersModelVersion = temp
        
        temp = []
        if self.ManufacturersModelSerialCode is not None:
            for i in range(len(self.ManufacturersModelSerialCode)):
                temp.append(unpacker.get(8))
        self.ManufacturersModelSerialCode = temp
        
        NMEA2000CertificationLevelRawValue = (unpacker.get(8))
        try:
            self.NMEA2000CertificationLevel = NMEA2000Types.NMEACertificationLevel(NMEA2000CertificationLevelRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of NMEA2000CertificationLevel and reinterpret it to the correct enum if required.
            self.NMEA2000CertificationLevel = NMEA2000CertificationLevelRawValue
        
        self.LoadEquivalency.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Destination Addressable Single Frame Proprietary.
            PENDING: Priority should be the priority of the PGN we are sending. Using
            6 for now as we will probably only send messages with a priority of 6 anyway.: 0xef00
/////////////////////////////////////////////////////////////////////////// """
class DestinationAddressableSingleFrame:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, pgnlsbyte=0, data=None):

        self.PGNLSByte = pgnlsbyte
        self.Data = data

        self.PGN = PGNumber.PGNDestinationAddressableSingleFrame
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "PGNLSByte=" + str(self.PGNLSByte)
                 + " " +
                "Data=" + str(self.Data)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1 + (0 if self.Data is None else len(self.Data))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.PGNLSByte), 8)
        
        if self.Data is not None:
            for i in range(len(self.Data)):
                packer.add(self.Data[i], 8)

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

        
        self.PGNLSByte = (unpacker.get(8))
        
        temp = []
        if self.Data is not None:
            for i in range(len(self.Data)):
                temp.append(unpacker.get(8))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Destination Addressable Fast-Packet Proprietary.
            PENDING: Priority should be the priority of the PGN we are sending. Using
            6 for now as we will probably only send messages with a priority of 6 anyway.: 0x1ef00
/////////////////////////////////////////////////////////////////////////// """
class DestinationAddressableFastPacket:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, pgnlsbyte=0, data=None):

        self.PGNLSByte = pgnlsbyte
        self.Data = data

        self.PGN = PGNumber.PGNDestinationAddressableFastPacket
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "PGNLSByte=" + str(self.PGNLSByte)
                 + " " +
                "Data=" + str(self.Data)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1 + (0 if self.Data is None else len(self.Data))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.PGNLSByte), 8)
        
        if self.Data is not None:
            for i in range(len(self.Data)):
                packer.add(self.Data[i], 8)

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

        
        self.PGNLSByte = (unpacker.get(8))
        
        temp = []
        if self.Data is not None:
            for i in range(len(self.Data)):
                temp.append(unpacker.get(8))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Heading sensor value with a flag for True or Magnetic.  If the sensor value is Magnetic, the deviation field can be used to produce a
            Magnetic heading, and the variation field can be used to correct the Magnetic heading to produce a True heading.
            To obtain Magnetic Heading from the Heading Sensor Reading: Add Deviation to Heading Sensor Reading.
            To obtain True Heading: Add Variation to Magnetic Heading.
            The Heading Sensor Reading may or may not be corrected for Deviation and the Deviation field set to 'DataNotAvailable'. (A
            flux-gate compass may be compensated for Deviation without being able to produce the Deviation corresponding to every Heading)
            If the Heading sensor does not provide Variation by itself, it shall set the value to 'Data Not Available'.
            A source which provides Magnetic Variation only, should use PGN 127258 Magnetic Variation.
            Variation provided in this PGN is the one currently in use by this device. If this device is also a source of variation, it should also
            transmit Magnetic Variation PGN 127258.
            A steering compass must send rapidly, a second backup compass may send at a slower rate, a Variation only source may send this
            at a slow rate.
            A deviation table may be programmed into the compass using the  Command Group Function (PGN 126208) message and sending
            Heading Sensor Reading and Deviation for each entry of the table.: 0x1f112
/////////////////////////////////////////////////////////////////////////// """
class VesselHeading:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), headingsensorreading=NMEA2000Types.HeadingSensorReading(0), deviation=NMEA2000Types.MagneticHeadingCorrection(0), variation=NMEA2000Types.MagneticHeadingCorrection(0), headingsensorreference=NMEA2000Types.DirectionReference(0)):

        self.SequenceID = sequenceid
        self.HeadingSensorReading = headingsensorreading
        self.Deviation = deviation
        self.Variation = variation
        self.HeadingSensorReference = headingsensorreference

        self.PGN = PGNumber.PGNVesselHeading
        self.Priority = 2
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "HeadingSensorReading=" + str(self.HeadingSensorReading)
                 + " " +
                "Deviation=" + str(self.Deviation)
                 + " " +
                "Variation=" + str(self.Variation)
                 + " " +
                "HeadingSensorReference=" + str(self.HeadingSensorReference)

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

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.HeadingSensorReading.Value), 16)
        

        packer.add(staticCast32(self.Deviation.Value), 16)
        

        packer.add(staticCast32(self.Variation.Value), 16)
        

        packer.add(staticCast32(self.HeadingSensorReference), 2)
        
        # 6 bit fill
        packer.add( (1 << 6) - 1, 6 )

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        self.HeadingSensorReading.Value = (unpacker.get(16))
        
        self.Deviation.Value = signExtend(unpacker.get(16), 16)
        
        self.Variation.Value = signExtend(unpacker.get(16), 16)
        
        HeadingSensorReferenceRawValue = (unpacker.get(2))
        try:
            self.HeadingSensorReference = NMEA2000Types.DirectionReference(HeadingSensorReferenceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HeadingSensorReference and reinterpret it to the correct enum if required.
            self.HeadingSensorReference = HeadingSensorReferenceRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Rate of Turn is the rate of change of the Heading.
            Heading is defined as the direction of the vertical projection of the fore-and-aft line of the ship onto the horizontal plane: 0x1f113
/////////////////////////////////////////////////////////////////////////// """
class RateOfTurn:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), rot=NMEA2000Types.RateofTurn(0)):

        self.SequenceID = sequenceid
        self.RoT = rot

        self.PGN = PGNumber.PGNRateOfTurn
        self.Priority = 2
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "RoT=" + str(self.RoT)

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

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.RoT.Value), 32)
        
        # 24 bit fill
        packer.add( (1 << 24) - 1, 24 )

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        self.RoT.Value = signExtend(unpacker.get(32), 32)
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Provides data with a high update rate for a specific engine
            in a single frame message. The first field provides information as to
            which engine. This PGN if used with PGN 127489 will provide most Engine
            data.: 0x1f200
/////////////////////////////////////////////////////////////////////////// """
class EngineParametersRapidUpdate:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, engineinstance=0, enginespeed=NMEA2000Types.RateOfRotation(0), engineboostpressure=NMEA2000Types.GenericPressure(0), enginetilttrim=NMEA2000Types.GenericPercentOfRange(0)):

        self.EngineInstance = engineinstance
        self.EngineSpeed = enginespeed
        self.EngineBoostPressure = engineboostpressure
        self.EngineTiltTrim = enginetilttrim

        self.PGN = PGNumber.PGNEngineParametersRapidUpdate
        self.Priority = 2
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EngineInstance=" + str(self.EngineInstance)
                 + " " +
                "EngineSpeed=" + str(self.EngineSpeed)
                 + " " +
                "EngineBoostPressure=" + str(self.EngineBoostPressure)
                 + " " +
                "EngineTiltTrim=" + str(self.EngineTiltTrim)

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

        

        packer.add(staticCast32(self.EngineInstance), 8)
        

        packer.add(staticCast32(self.EngineSpeed.Value), 16)
        

        packer.add(staticCast32(self.EngineBoostPressure.Value), 16)
        

        packer.add(staticCast32(self.EngineTiltTrim.Value), 8)
        
        # 16 bit fill
        packer.add( (1 << 16) - 1, 16 )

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

        
        self.EngineInstance = (unpacker.get(8))
        
        self.EngineSpeed.Value = (unpacker.get(16))
        
        self.EngineBoostPressure.Value = (unpacker.get(16))
        
        self.EngineTiltTrim.Value = signExtend(unpacker.get(8), 8)
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used to provide real-time operational data and status relevant to a specific
            engine, indicated by the engine instance field. This message would normally be
            broadcast periodically to provide information for instrumentation or control
            functions.
            The Engine Discrete Status 1 and Engine Discrete Status 2 fields (11 and 12)
            are required and may not be transmitted as unavailable. Reserved bits
            in these two fields shall be set to 0.
            For example, if a sensor is not provided to detect water in the fuel, a 0 shall
            be placed in the corresponding bit position; If a sensor is provided to detect
            water in the fuel and water in the fuel is not indicated a 0 shall be placed in
            the bit position; The only time that a 1 is placed in the bit position is when
            both a sensor is provided to detect water in the fuel, and water in the fuel is
            indicated.: 0x1f201
/////////////////////////////////////////////////////////////////////////// """
class EngineParametersDynamic:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, engineinstance=0, engineoilpressure=NMEA2000Types.GenericPressure(0), engineoiltemperature=NMEA2000Types.TemperatureHigh(0), enginetemperature=NMEA2000Types.GenericTemperature(0), alternatorpotential=NMEA2000Types.VoltageDC(0), fuelrate=NMEA2000Types.FlowRateLow(0), totalenginehours=NMEA2000Types.RunTimeEngine(0), enginecoolantpressure=NMEA2000Types.GenericPressure(0), fuelpressure=NMEA2000Types.GenericPressureHigh(0), enginediscretestatus1=NMEA2000Types.EngineDiscreteWarningStatus1FlagID(0), enginediscretestatus2=NMEA2000Types.EngineDiscreteWarningStatus2FlagID(0), percentengineload=NMEA2000Types.GenericPercentOfRange(0), percentenginetorque=NMEA2000Types.GenericPercentOfRange(0)):

        self.EngineInstance = engineinstance
        self.EngineOilPressure = engineoilpressure
        self.EngineOilTemperature = engineoiltemperature
        self.EngineTemperature = enginetemperature
        self.AlternatorPotential = alternatorpotential
        self.FuelRate = fuelrate
        self.TotalEngineHours = totalenginehours
        self.EngineCoolantPressure = enginecoolantpressure
        self.FuelPressure = fuelpressure
        self.EngineDiscreteStatus1 = enginediscretestatus1
        self.EngineDiscreteStatus2 = enginediscretestatus2
        self.PercentEngineLoad = percentengineload
        self.PercentEngineTorque = percentenginetorque

        self.PGN = PGNumber.PGNEngineParametersDynamic
        self.Priority = 2
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EngineInstance=" + str(self.EngineInstance)
                 + " " +
                "EngineOilPressure=" + str(self.EngineOilPressure)
                 + " " +
                "EngineOilTemperature=" + str(self.EngineOilTemperature)
                 + " " +
                "EngineTemperature=" + str(self.EngineTemperature)
                 + " " +
                "AlternatorPotential=" + str(self.AlternatorPotential)
                 + " " +
                "FuelRate=" + str(self.FuelRate)
                 + " " +
                "TotalEngineHours=" + str(self.TotalEngineHours)
                 + " " +
                "EngineCoolantPressure=" + str(self.EngineCoolantPressure)
                 + " " +
                "FuelPressure=" + str(self.FuelPressure)
                 + " " +
                "EngineDiscreteStatus1=" + str(self.EngineDiscreteStatus1)
                 + " " +
                "EngineDiscreteStatus2=" + str(self.EngineDiscreteStatus2)
                 + " " +
                "PercentEngineLoad=" + str(self.PercentEngineLoad)
                 + " " +
                "PercentEngineTorque=" + str(self.PercentEngineTorque)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 26

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.EngineInstance), 8)
        

        packer.add(staticCast32(self.EngineOilPressure.Value), 16)
        

        packer.add(staticCast32(self.EngineOilTemperature.Value), 16)
        

        packer.add(staticCast32(self.EngineTemperature.Value), 16)
        

        packer.add(staticCast32(self.AlternatorPotential.Value), 16)
        

        packer.add(staticCast32(self.FuelRate.Value), 16)
        

        packer.add(staticCast32(self.TotalEngineHours.Value), 32)
        

        packer.add(staticCast32(self.EngineCoolantPressure.Value), 16)
        

        packer.add(staticCast32(self.FuelPressure.Value), 16)
        
        # 8 bit fill
        packer.add( (1 << 8) - 1, 8 )
        

        packer.add(staticCast32(self.EngineDiscreteStatus1), 16)
        

        packer.add(staticCast32(self.EngineDiscreteStatus2), 16)
        

        packer.add(staticCast32(self.PercentEngineLoad.Value), 8)
        

        packer.add(staticCast32(self.PercentEngineTorque.Value), 8)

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

        
        self.EngineInstance = (unpacker.get(8))
        
        self.EngineOilPressure.Value = (unpacker.get(16))
        
        self.EngineOilTemperature.Value = (unpacker.get(16))
        
        self.EngineTemperature.Value = (unpacker.get(16))
        
        self.AlternatorPotential.Value = signExtend(unpacker.get(16), 16)
        
        self.FuelRate.Value = signExtend(unpacker.get(16), 16)
        
        self.TotalEngineHours.Value = (unpacker.get(32))
        
        self.EngineCoolantPressure.Value = (unpacker.get(16))
        
        self.FuelPressure.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        
        EngineDiscreteStatus1RawValue = (unpacker.get(16))
        try:
            self.EngineDiscreteStatus1 = NMEA2000Types.EngineDiscreteWarningStatus1FlagID(EngineDiscreteStatus1RawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EngineDiscreteStatus1 and reinterpret it to the correct enum if required.
            self.EngineDiscreteStatus1 = EngineDiscreteStatus1RawValue
        
        EngineDiscreteStatus2RawValue = (unpacker.get(16))
        try:
            self.EngineDiscreteStatus2 = NMEA2000Types.EngineDiscreteWarningStatus2FlagID(EngineDiscreteStatus2RawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EngineDiscreteStatus2 and reinterpret it to the correct enum if required.
            self.EngineDiscreteStatus2 = EngineDiscreteStatus2RawValue
        
        self.PercentEngineLoad.Value = signExtend(unpacker.get(8), 8)
        
        self.PercentEngineTorque.Value = signExtend(unpacker.get(8), 8)
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN provides latitude and longitude referenced to WGS84.
            Being defined as a single frame message, as opposed to other PGNs that include
            latitude and longitude and are defined as fast or multi-packet, this PGN lends
            itself to being transmitted more frequently without using up excessive bandwidth
            on the bus for the benefit of receiving equipment that may require rapid position
            updates.: 0x1f801
/////////////////////////////////////////////////////////////////////////// """
class PositionRapidUpdate:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, latitude=NMEA2000Types.LatitudeWGS84(0), longitude=NMEA2000Types.LongitudeWGS84(0)):

        self.Latitude = latitude
        self.Longitude = longitude

        self.PGN = PGNumber.PGNPositionRapidUpdate
        self.Priority = 2
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Latitude=" + str(self.Latitude)
                 + " " +
                "Longitude=" + str(self.Longitude)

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

        

        packer.add(staticCast32(self.Latitude.Value), 32)
        

        packer.add(staticCast32(self.Longitude.Value), 32)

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

        
        self.Latitude.Value = signExtend(unpacker.get(32), 32)
        
        self.Longitude.Value = signExtend(unpacker.get(32), 32)
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN is a single frame PGN that provides Course Over Ground (COG) and Speed Over Ground (SOG).
            Being a single frame message, as opposed to other PGNs that include COG and SOG and are defined as multi-packet,
            this PGN lends itself to being transmitted more frequently, without using up excessive bandwidth on the bus.
            This may be of benefit to receiving equipment requiring rapid COG and SOG updates.: 0x1f802
/////////////////////////////////////////////////////////////////////////// """
class COGandSOGRapidUpdate:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), cogreference=NMEA2000Types.DirectionReference(0), courseoverground=NMEA2000Types.CourseOverGround(0), speedoverground=NMEA2000Types.GenericSpeed(0)):

        self.SequenceID = sequenceid
        self.COGReference = cogreference
        self.CourseOverGround = courseoverground
        self.SpeedOverGround = speedoverground

        self.PGN = PGNumber.PGNCOGandSOGRapidUpdate
        self.Priority = 2
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "COGReference=" + str(self.COGReference)
                 + " " +
                "CourseOverGround=" + str(self.CourseOverGround)
                 + " " +
                "SpeedOverGround=" + str(self.SpeedOverGround)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 6

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.COGReference), 2)
        
        # 6 bit fill
        packer.add( (1 << 6) - 1, 6 )
        

        packer.add(staticCast32(self.CourseOverGround.Value), 16)
        

        packer.add(staticCast32(self.SpeedOverGround.Value), 16)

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        COGReferenceRawValue = (unpacker.get(2))
        try:
            self.COGReference = NMEA2000Types.DirectionReference(COGReferenceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of COGReference and reinterpret it to the correct enum if required.
            self.COGReference = COGReferenceRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.CourseOverGround.Value = (unpacker.get(16))
        
        self.SpeedOverGround.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN conveys a comprehensive set of Global Navigation Satellite System (GNSS) parameters,
            including position information. Equipment transmitting this PGN would typically also transmit PGN 129025 (Position, Rapid Update).
            The sequence ID may be used to synchronise the data with data from other PGNs originating from the same source.
            For example, a GPS chart plotter with integrated depth finder might output both PGN 128009 and PGN 129545 (water depth)
            for each position.: 0x1f805
/////////////////////////////////////////////////////////////////////////// """
class GNSSPositionData:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), positiondate=NMEA2000Types.GenericDate(0), positiontime=NMEA2000Types.GenericTimeOfDay(0), latitude=NMEA2000Types.LatitudeExtendedResolution(0), longitude=NMEA2000Types.LongitudeExtendedResolution(0), altitude=NMEA2000Types.AltitudeExtendedResolution(0), typeofsystem=NMEA2000Types.TypeOfSystem(0), methodgnss=NMEA2000Types.QualityGNSS(0), integrity=NMEA2000Types.GNSSIntegrity(0), numberofsvs=NMEA2000Types.GenericCounterShort(0), hdop=NMEA2000Types.DOP(0), pdop=NMEA2000Types.DOP(0), geoidalseparation=NMEA2000Types.GeoidalSeparation(0), numberofreferencestations=NMEA2000Types.GenericCounterShort(0)):

        self.SequenceID = sequenceid
        self.Positiondate = positiondate
        self.PositionTime = positiontime
        self.Latitude = latitude
        self.Longitude = longitude
        self.Altitude = altitude
        self.TypeOfSystem = typeofsystem
        self.MethodGNSS = methodgnss
        self.Integrity = integrity
        self.NumberOfSVs = numberofsvs
        self.HDOP = hdop
        self.PDOP = pdop
        self.GeoidalSeparation = geoidalseparation
        self.NumberOfReferenceStations = numberofreferencestations

        self.PGN = PGNumber.PGNGNSSPositionData
        self.Priority = 3
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "Positiondate=" + str(self.Positiondate)
                 + " " +
                "PositionTime=" + str(self.PositionTime)
                 + " " +
                "Latitude=" + str(self.Latitude)
                 + " " +
                "Longitude=" + str(self.Longitude)
                 + " " +
                "Altitude=" + str(self.Altitude)
                 + " " +
                "TypeOfSystem=" + str(self.TypeOfSystem)
                 + " " +
                "MethodGNSS=" + str(self.MethodGNSS)
                 + " " +
                "Integrity=" + str(self.Integrity)
                 + " " +
                "NumberOfSVs=" + str(self.NumberOfSVs)
                 + " " +
                "HDOP=" + str(self.HDOP)
                 + " " +
                "PDOP=" + str(self.PDOP)
                 + " " +
                "GeoidalSeparation=" + str(self.GeoidalSeparation)
                 + " " +
                "NumberOfReferenceStations=" + str(self.NumberOfReferenceStations)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 43

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.Positiondate.Value), 16)
        

        packer.add(staticCast32(self.PositionTime.Value), 32)
        

        packer.add(staticCast64(self.Latitude.Value), 64)
        

        packer.add(staticCast64(self.Longitude.Value), 64)
        

        packer.add(staticCast64(self.Altitude.Value), 64)
        

        packer.add(staticCast32(self.TypeOfSystem), 4)
        

        packer.add(staticCast32(self.MethodGNSS), 4)
        

        packer.add(staticCast32(self.Integrity), 2)
        
        # 6 bit fill
        packer.add( (1 << 6) - 1, 6 )
        

        packer.add(staticCast32(self.NumberOfSVs.Value), 8)
        

        packer.add(staticCast32(self.HDOP.Value), 16)
        

        packer.add(staticCast32(self.PDOP.Value), 16)
        

        packer.add(staticCast32(self.GeoidalSeparation.Value), 32)
        

        packer.add(staticCast32(self.NumberOfReferenceStations.Value), 8)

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        self.Positiondate.Value = (unpacker.get(16))
        
        self.PositionTime.Value = (unpacker.get(32))
        
        self.Latitude.Value = signExtend(unpacker.get(64), 64)
        
        self.Longitude.Value = signExtend(unpacker.get(64), 64)
        
        self.Altitude.Value = signExtend(unpacker.get(64), 64)
        
        TypeOfSystemRawValue = (unpacker.get(4))
        try:
            self.TypeOfSystem = NMEA2000Types.TypeOfSystem(TypeOfSystemRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of TypeOfSystem and reinterpret it to the correct enum if required.
            self.TypeOfSystem = TypeOfSystemRawValue
        
        MethodGNSSRawValue = (unpacker.get(4))
        try:
            self.MethodGNSS = NMEA2000Types.QualityGNSS(MethodGNSSRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of MethodGNSS and reinterpret it to the correct enum if required.
            self.MethodGNSS = MethodGNSSRawValue
        
        IntegrityRawValue = (unpacker.get(2))
        try:
            self.Integrity = NMEA2000Types.GNSSIntegrity(IntegrityRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Integrity and reinterpret it to the correct enum if required.
            self.Integrity = IntegrityRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.NumberOfSVs.Value = (unpacker.get(8))
        
        self.HDOP.Value = signExtend(unpacker.get(16), 16)
        
        self.PDOP.Value = signExtend(unpacker.get(16), 16)
        
        self.GeoidalSeparation.Value = signExtend(unpacker.get(32), 32)
        
        self.NumberOfReferenceStations.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN provides the magnitude of position error perpendicular to the desired course.
            Definitions of Navigation Terminated Status Pair:
            No: Normal
            Yes: Last PGN when Navigation was terminated
            Error: Navigation Error
            Unavailable: Flag not supported: 0x1f903
/////////////////////////////////////////////////////////////////////////// """
class CrossTrackError:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), xtemode=NMEA2000Types.ModeData(0), navigationterminated=NMEA2000Types.GenericStatusPair(0), xte=NMEA2000Types.XTE(0)):

        self.SequenceID = sequenceid
        self.XTEMode = xtemode
        self.NavigationTerminated = navigationterminated
        self.XTE = xte

        self.PGN = PGNumber.PGNCrossTrackError
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "XTEMode=" + str(self.XTEMode)
                 + " " +
                "NavigationTerminated=" + str(self.NavigationTerminated)
                 + " " +
                "XTE=" + str(self.XTE)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 6

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.XTEMode), 4)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )
        

        packer.add(staticCast32(self.NavigationTerminated), 2)
        

        packer.add(staticCast32(self.XTE.Value), 32)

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        XTEModeRawValue = (unpacker.get(4))
        try:
            self.XTEMode = NMEA2000Types.ModeData(XTEModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of XTEMode and reinterpret it to the correct enum if required.
            self.XTEMode = XTEModeRawValue
        
        # 2 bit fill
        unpacker.skip(2);
        
        NavigationTerminatedRawValue = (unpacker.get(2))
        try:
            self.NavigationTerminated = NMEA2000Types.GenericStatusPair(NavigationTerminatedRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of NavigationTerminated and reinterpret it to the correct enum if required.
            self.NavigationTerminated = NavigationTerminatedRawValue
        
        self.XTE.Value = signExtend(unpacker.get(32), 32)
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN provides essential navigation data for following a route. Transmissions
            will originate from products that can create and manage routes using way-points. This information
            is intended for navigational repeaters.
            Transmission intervals should be aligned to latitude and longitude update rates.: 0x1f904
/////////////////////////////////////////////////////////////////////////// """
class NavigationData:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), distancetodestinationwaypoint=NMEA2000Types.DistanceUnsigned(0), coursebearingreference=NMEA2000Types.DirectionReference(0), perpendicularcrossed=NMEA2000Types.GenericStatusPair(0), arrivalcircleentered=NMEA2000Types.GenericStatusPair(0), calculationtype=NMEA2000Types.CalculationType(0), etatime=NMEA2000Types.GenericTimeOfDay(0), etadate=NMEA2000Types.GenericDate(0), bearingorigintodestinationwaypoint=NMEA2000Types.Bearing(0), bearingpositiontodestinationwaypoint=NMEA2000Types.Bearing(0), originwaypointnumber=NMEA2000Types.GenericNumericIDLarge(0), destinationwaypointnumber=NMEA2000Types.GenericNumericIDLarge(0), destinationwaypointlatitude=NMEA2000Types.LatitudeWGS84(0), destinationwaypointlongitude=NMEA2000Types.LongitudeWGS84(0), waypointclosingvelocity=NMEA2000Types.GenericSpeedSignedLarge(0)):

        self.SequenceID = sequenceid
        self.DistanceToDestinationWaypoint = distancetodestinationwaypoint
        self.CourseBearingReference = coursebearingreference
        self.PerpendicularCrossed = perpendicularcrossed
        self.ArrivalCircleEntered = arrivalcircleentered
        self.CalculationType = calculationtype
        self.ETATime = etatime
        self.ETADate = etadate
        self.BearingOriginToDestinationWaypoint = bearingorigintodestinationwaypoint
        self.BearingPositionToDestinationWaypoint = bearingpositiontodestinationwaypoint
        self.OriginWaypointNumber = originwaypointnumber
        self.DestinationWaypointNumber = destinationwaypointnumber
        self.DestinationWaypointLatitude = destinationwaypointlatitude
        self.DestinationWaypointLongitude = destinationwaypointlongitude
        self.WaypointClosingVelocity = waypointclosingvelocity

        self.PGN = PGNumber.PGNNavigationData
        self.Priority = 3
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "DistanceToDestinationWaypoint=" + str(self.DistanceToDestinationWaypoint)
                 + " " +
                "CourseBearingReference=" + str(self.CourseBearingReference)
                 + " " +
                "PerpendicularCrossed=" + str(self.PerpendicularCrossed)
                 + " " +
                "ArrivalCircleEntered=" + str(self.ArrivalCircleEntered)
                 + " " +
                "CalculationType=" + str(self.CalculationType)
                 + " " +
                "ETATime=" + str(self.ETATime)
                 + " " +
                "ETADate=" + str(self.ETADate)
                 + " " +
                "BearingOriginToDestinationWaypoint=" + str(self.BearingOriginToDestinationWaypoint)
                 + " " +
                "BearingPositionToDestinationWaypoint=" + str(self.BearingPositionToDestinationWaypoint)
                 + " " +
                "OriginWaypointNumber=" + str(self.OriginWaypointNumber)
                 + " " +
                "DestinationWaypointNumber=" + str(self.DestinationWaypointNumber)
                 + " " +
                "DestinationWaypointLatitude=" + str(self.DestinationWaypointLatitude)
                 + " " +
                "DestinationWaypointLongitude=" + str(self.DestinationWaypointLongitude)
                 + " " +
                "WaypointClosingVelocity=" + str(self.WaypointClosingVelocity)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 34

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.DistanceToDestinationWaypoint.Value), 32)
        

        packer.add(staticCast32(self.CourseBearingReference), 2)
        

        packer.add(staticCast32(self.PerpendicularCrossed), 2)
        

        packer.add(staticCast32(self.ArrivalCircleEntered), 2)
        

        packer.add(staticCast32(self.CalculationType), 2)
        

        packer.add(staticCast32(self.ETATime.Value), 32)
        

        packer.add(staticCast32(self.ETADate.Value), 16)
        

        packer.add(staticCast32(self.BearingOriginToDestinationWaypoint.Value), 16)
        

        packer.add(staticCast32(self.BearingPositionToDestinationWaypoint.Value), 16)
        

        packer.add(staticCast32(self.OriginWaypointNumber.Value), 32)
        

        packer.add(staticCast32(self.DestinationWaypointNumber.Value), 32)
        

        packer.add(staticCast32(self.DestinationWaypointLatitude.Value), 32)
        

        packer.add(staticCast32(self.DestinationWaypointLongitude.Value), 32)
        

        packer.add(staticCast32(self.WaypointClosingVelocity.Value), 16)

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        self.DistanceToDestinationWaypoint.Value = (unpacker.get(32))
        
        CourseBearingReferenceRawValue = (unpacker.get(2))
        try:
            self.CourseBearingReference = NMEA2000Types.DirectionReference(CourseBearingReferenceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CourseBearingReference and reinterpret it to the correct enum if required.
            self.CourseBearingReference = CourseBearingReferenceRawValue
        
        PerpendicularCrossedRawValue = (unpacker.get(2))
        try:
            self.PerpendicularCrossed = NMEA2000Types.GenericStatusPair(PerpendicularCrossedRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PerpendicularCrossed and reinterpret it to the correct enum if required.
            self.PerpendicularCrossed = PerpendicularCrossedRawValue
        
        ArrivalCircleEnteredRawValue = (unpacker.get(2))
        try:
            self.ArrivalCircleEntered = NMEA2000Types.GenericStatusPair(ArrivalCircleEnteredRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ArrivalCircleEntered and reinterpret it to the correct enum if required.
            self.ArrivalCircleEntered = ArrivalCircleEnteredRawValue
        
        CalculationTypeRawValue = (unpacker.get(2))
        try:
            self.CalculationType = NMEA2000Types.CalculationType(CalculationTypeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CalculationType and reinterpret it to the correct enum if required.
            self.CalculationType = CalculationTypeRawValue
        
        self.ETATime.Value = (unpacker.get(32))
        
        self.ETADate.Value = (unpacker.get(16))
        
        self.BearingOriginToDestinationWaypoint.Value = (unpacker.get(16))
        
        self.BearingPositionToDestinationWaypoint.Value = (unpacker.get(16))
        
        self.OriginWaypointNumber.Value = (unpacker.get(32))
        
        self.DestinationWaypointNumber.Value = (unpacker.get(32))
        
        self.DestinationWaypointLatitude.Value = signExtend(unpacker.get(32), 32)
        
        self.DestinationWaypointLongitude.Value = signExtend(unpacker.get(32), 32)
        
        self.WaypointClosingVelocity.Value = signExtend(unpacker.get(16), 16)
        return True


""" ///////////////////////////////////////////////////////////////////////////
The Set and Drift effect on the Vessel is the direction and the speed of a current. The Course and Speed (through water) vector
            added to the Set and Drift vector is the COG and SOG vector. The bearings may be True or Magnetic referenced.
            When Set and Drift is calculated from data from a GPS, a compass and a speed log, the Set and Drift estimate will be influenced by
            current, weather and anything that sets the ship off from the intended Course.
            The Sequence ID may be used to tie the data to time, position, sample number: 0x1f90b
/////////////////////////////////////////////////////////////////////////// """
class SetandDriftRapidUpdate:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), setreference=NMEA2000Types.DirectionReference(0), set=NMEA2000Types.CurrentFlowDirection(0), drift=NMEA2000Types.GenericSpeed(0)):

        self.SequenceID = sequenceid
        self.SetReference = setreference
        self.Set = set
        self.Drift = drift

        self.PGN = PGNumber.PGNSetandDriftRapidUpdate
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "SetReference=" + str(self.SetReference)
                 + " " +
                "Set=" + str(self.Set)
                 + " " +
                "Drift=" + str(self.Drift)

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

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.SetReference), 2)
        
        # 6 bit fill
        packer.add( (1 << 6) - 1, 6 )
        

        packer.add(staticCast32(self.Set.Value), 16)
        

        packer.add(staticCast32(self.Drift.Value), 16)
        
        # 16 bit fill
        packer.add( (1 << 16) - 1, 16 )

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        SetReferenceRawValue = (unpacker.get(2))
        try:
            self.SetReference = NMEA2000Types.DirectionReference(SetReferenceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of SetReference and reinterpret it to the correct enum if required.
            self.SetReference = SetReferenceRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.Set.Value = (unpacker.get(16))
        
        self.Drift.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
This PGN provides a single transmission containing GNSS status and dilution of precision components (DOP) that indicate the
            contribution of satellite geometry to the overall positioning error. There are three DOP parameters reported, horizontal (HDOP),
            Vertical (VDOP) and time (TDOP).: 0x1fa03
/////////////////////////////////////////////////////////////////////////// """
class GNSSDOPs:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, sequenceid=NMEA2000Types.SequenceID(0), setmode=NMEA2000Types.ModeGNSS(0), opmode=NMEA2000Types.ModeGNSS(0), hdop=NMEA2000Types.DOP(0), vdop=NMEA2000Types.DOP(0), tdop=NMEA2000Types.DOP(0)):

        self.SequenceID = sequenceid
        self.SetMode = setmode
        self.OpMode = opmode
        self.HDOP = hdop
        self.VDOP = vdop
        self.TDOP = tdop

        self.PGN = PGNumber.PGNGNSSDOPs
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "SequenceID=" + str(self.SequenceID)
                 + " " +
                "SetMode=" + str(self.SetMode)
                 + " " +
                "OpMode=" + str(self.OpMode)
                 + " " +
                "HDOP=" + str(self.HDOP)
                 + " " +
                "VDOP=" + str(self.VDOP)
                 + " " +
                "TDOP=" + str(self.TDOP)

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

        

        packer.add(staticCast32(self.SequenceID.Value), 8)
        

        packer.add(staticCast32(self.SetMode), 3)
        

        packer.add(staticCast32(self.OpMode), 3)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )
        

        packer.add(staticCast32(self.HDOP.Value), 16)
        

        packer.add(staticCast32(self.VDOP.Value), 16)
        

        packer.add(staticCast32(self.TDOP.Value), 16)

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

        
        self.SequenceID.Value = (unpacker.get(8))
        
        SetModeRawValue = (unpacker.get(3))
        try:
            self.SetMode = NMEA2000Types.ModeGNSS(SetModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of SetMode and reinterpret it to the correct enum if required.
            self.SetMode = SetModeRawValue
        
        OpModeRawValue = (unpacker.get(3))
        try:
            self.OpMode = NMEA2000Types.ModeGNSS(OpModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OpMode and reinterpret it to the correct enum if required.
            self.OpMode = OpModeRawValue
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.HDOP.Value = signExtend(unpacker.get(16), 16)
        
        self.VDOP.Value = signExtend(unpacker.get(16), 16)
        
        self.TDOP.Value = signExtend(unpacker.get(16), 16)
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






























