""" Packable struct declaration for HJ Protocol.
    Protocol Version = 0.0

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/HJProtocol/Protocol.py -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.HJProtocol.PGN import PGNumber
from HamJet.HJTypes import Types as HJTypes


""" ///////////////////////////////////////////////////////////////////////////
A simple Diagnostic that only reports the immediate value and it's status.
                NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd0
/////////////////////////////////////////////////////////////////////////// """
class ValueDiagnostic:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, diagnostic=HJTypes.DiagnosticCode(0), reading=0, failure=HJTypes.FailureCode(0), instance=HJTypes.DiagnosticInstance(0)):

        self.Diagnostic = diagnostic
        self.Reading = reading
        self.Failure = failure
        self.Instance = instance

        self.PGN = PGNumber.PGNValueDiagnostic
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Diagnostic=" + str(self.Diagnostic)
                 + " " +
                "Reading=" + str(self.Reading)
                 + " " +
                "Failure=" + str(self.Failure)
                 + " " +
                "Instance=" + str(self.Instance)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 7

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Diagnostic), 16)
        

        packer.add(staticCast32(self.Reading), 32)
        

        packer.add(staticCast32(self.Failure), 4)
        

        packer.add(staticCast32(self.Instance.Value), 4)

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

        
        DiagnosticRawValue = (unpacker.get(16))
        try:
            self.Diagnostic = HJTypes.DiagnosticCode(DiagnosticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Diagnostic and reinterpret it to the correct enum if required.
            self.Diagnostic = DiagnosticRawValue
        
        self.Reading = (unpacker.get(32))
        
        FailureRawValue = (unpacker.get(4))
        try:
            self.Failure = HJTypes.FailureCode(FailureRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Failure and reinterpret it to the correct enum if required.
            self.Failure = FailureRawValue
        
        self.Instance.Value = (unpacker.get(4))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Diagnostic that reports a measured value and it's status.
                NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd1
/////////////////////////////////////////////////////////////////////////// """
class LevelDiagnostic:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, diagnostic=HJTypes.DiagnosticCode(0), reading=0, average=0, failure=HJTypes.FailureCode(0), instance=HJTypes.DiagnosticInstance(0)):

        self.Diagnostic = diagnostic
        self.Reading = reading
        self.Average = average
        self.Failure = failure
        self.Instance = instance

        self.PGN = PGNumber.PGNLevelDiagnostic
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Diagnostic=" + str(self.Diagnostic)
                 + " " +
                "Reading=" + str(self.Reading)
                 + " " +
                "Average=" + str(self.Average)
                 + " " +
                "Failure=" + str(self.Failure)
                 + " " +
                "Instance=" + str(self.Instance)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 7

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Diagnostic), 16)
        

        packer.add(staticCast32(self.Reading), 16)
        

        packer.add(staticCast32(self.Average), 16)
        

        packer.add(staticCast32(self.Failure), 4)
        

        packer.add(staticCast32(self.Instance.Value), 4)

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

        
        DiagnosticRawValue = (unpacker.get(16))
        try:
            self.Diagnostic = HJTypes.DiagnosticCode(DiagnosticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Diagnostic and reinterpret it to the correct enum if required.
            self.Diagnostic = DiagnosticRawValue
        
        self.Reading = (unpacker.get(16))
        
        self.Average = (unpacker.get(16))
        
        FailureRawValue = (unpacker.get(4))
        try:
            self.Failure = HJTypes.FailureCode(FailureRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Failure and reinterpret it to the correct enum if required.
            self.Failure = FailureRawValue
        
        self.Instance.Value = (unpacker.get(4))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Application Software Version information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - so that the same packing could also be
                used in the Bootloader - tho' that would require a change to the Bootloader...
                BUT if I had my time over, I would actually make this the same as the Bootloader.
                I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
                Hence, the addition of 'Application Version Extended'.: 0xfff0
/////////////////////////////////////////////////////////////////////////// """
class ApplicationVersion:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, major=0, minor=0, build=0, stage=HJTypes.VersionStage(0), patchnumber=HJTypes.PatchNumberShort(0)):

        self.Major = major
        self.Minor = minor
        self.Build = build
        self.Stage = stage
        self.PatchNumber = patchnumber

        self.PGN = PGNumber.PGNApplicationVersion
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Major=" + str(self.Major)
                 + " " +
                "Minor=" + str(self.Minor)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)
                 + " " +
                "PatchNumber=" + str(self.PatchNumber)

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

        

        packer.add(staticCast32(self.Major), 4)
        

        packer.add(staticCast32(self.Minor), 12)
        

        packer.add(staticCast32(self.Build), 24)
        

        packer.add(staticCast32(self.Stage), 4)
        

        packer.add(staticCast32(self.PatchNumber.Value), 4)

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

        
        self.Major = (unpacker.get(4))
        
        self.Minor = (unpacker.get(12))
        
        self.Build = (unpacker.get(24))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        
        self.PatchNumber.Value = (unpacker.get(4))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Bootloader Software Version information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - so that the same packing could also be
                used in the Bootloader - tho' that would require a change to the Bootloader...
                BUT if I had my time over, I would actually make this the same as the Bootloader.
                I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
                Hence, the addition of 'Bootloader Version Extended'.: 0xfff1
/////////////////////////////////////////////////////////////////////////// """
class BootloaderVersion:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, major=0, minor=0, build=0, stage=HJTypes.VersionStage(0), patchnumber=HJTypes.PatchNumberShort(0)):

        self.Major = major
        self.Minor = minor
        self.Build = build
        self.Stage = stage
        self.PatchNumber = patchnumber

        self.PGN = PGNumber.PGNBootloaderVersion
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Major=" + str(self.Major)
                 + " " +
                "Minor=" + str(self.Minor)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)
                 + " " +
                "PatchNumber=" + str(self.PatchNumber)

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

        

        packer.add(staticCast32(self.Major), 4)
        

        packer.add(staticCast32(self.Minor), 12)
        

        packer.add(staticCast32(self.Build), 24)
        

        packer.add(staticCast32(self.Stage), 4)
        

        packer.add(staticCast32(self.PatchNumber.Value), 4)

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

        
        self.Major = (unpacker.get(4))
        
        self.Minor = (unpacker.get(12))
        
        self.Build = (unpacker.get(24))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        
        self.PatchNumber.Value = (unpacker.get(4))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Application Software Package information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - so that the same packing could also be used
                in the Bootloader - tho' that would require a change to the Bootloader...
                BUT if I had my time over, I would make this the same as the Bootloader.
                I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
                Hence, the addition of 'Package Version Extended'.: 0xfff2
/////////////////////////////////////////////////////////////////////////// """
class PackageVersion:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, set=0, build=0, stage=HJTypes.VersionStage(0), patchnumber=HJTypes.PatchNumberShort(0)):

        self.Set = set
        self.Build = build
        self.Stage = stage
        self.PatchNumber = patchnumber

        self.PGN = PGNumber.PGNPackageVersion
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Set=" + str(self.Set)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)
                 + " " +
                "PatchNumber=" + str(self.PatchNumber)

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

        

        packer.add(staticCast32(self.Set), 16)
        

        packer.add(staticCast32(self.Build), 24)
        

        packer.add(staticCast32(self.Stage), 4)
        

        packer.add(staticCast32(self.PatchNumber.Value), 4)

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

        
        self.Set = (unpacker.get(16))
        
        self.Build = (unpacker.get(24))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        
        self.PatchNumber.Value = (unpacker.get(4))
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xfff3
/////////////////////////////////////////////////////////////////////////// """
class PoolCounters:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, rxcanframepoolmaxclaimed=0, rxcanframepoolrejectedclaims=0, txcanframepoolmaxclaimed=0, txcanframepoolrejectedclaims=0, pdupoolmaxclaimed=0, pdupoolrejectedclaims=0):

        self.RXCANFramePoolMaxClaimed = rxcanframepoolmaxclaimed
        self.RXCANFramePoolRejectedClaims = rxcanframepoolrejectedclaims
        self.TXCANFramePoolMaxClaimed = txcanframepoolmaxclaimed
        self.TXCANFramePoolRejectedClaims = txcanframepoolrejectedclaims
        self.PDUPoolMaxClaimed = pdupoolmaxclaimed
        self.PDUPoolRejectedClaims = pdupoolrejectedclaims

        self.PGN = PGNumber.PGNPoolCounters
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "RXCANFramePoolMaxClaimed=" + str(self.RXCANFramePoolMaxClaimed)
                 + " " +
                "RXCANFramePoolRejectedClaims=" + str(self.RXCANFramePoolRejectedClaims)
                 + " " +
                "TXCANFramePoolMaxClaimed=" + str(self.TXCANFramePoolMaxClaimed)
                 + " " +
                "TXCANFramePoolRejectedClaims=" + str(self.TXCANFramePoolRejectedClaims)
                 + " " +
                "PDUPoolMaxClaimed=" + str(self.PDUPoolMaxClaimed)
                 + " " +
                "PDUPoolRejectedClaims=" + str(self.PDUPoolRejectedClaims)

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

        

        packer.add(staticCast32(self.RXCANFramePoolMaxClaimed), 5)
        

        packer.add(staticCast32(self.RXCANFramePoolRejectedClaims), 15)
        

        packer.add(staticCast32(self.TXCANFramePoolMaxClaimed), 5)
        

        packer.add(staticCast32(self.TXCANFramePoolRejectedClaims), 15)
        

        packer.add(staticCast32(self.PDUPoolMaxClaimed), 7)
        

        packer.add(staticCast32(self.PDUPoolRejectedClaims), 16)
        
        # 1 bit fill
        packer.add( (1 << 1) - 1, 1 )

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

        
        self.RXCANFramePoolMaxClaimed = (unpacker.get(5))
        
        self.RXCANFramePoolRejectedClaims = (unpacker.get(15))
        
        self.TXCANFramePoolMaxClaimed = (unpacker.get(5))
        
        self.TXCANFramePoolRejectedClaims = (unpacker.get(15))
        
        self.PDUPoolMaxClaimed = (unpacker.get(7))
        
        self.PDUPoolRejectedClaims = (unpacker.get(16))
        
        # 1 bit fill
        unpacker.skip(1);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xfff4
/////////////////////////////////////////////////////////////////////////// """
class PortCounters:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, portid=0, fetched=0, sent=0, unsent=0, unfetched=0):

        self.PortID = portid
        self.Fetched = fetched
        self.Sent = sent
        self.Unsent = unsent
        self.Unfetched = unfetched

        self.PGN = PGNumber.PGNPortCounters
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "PortID=" + str(self.PortID)
                 + " " +
                "Fetched=" + str(self.Fetched)
                 + " " +
                "Sent=" + str(self.Sent)
                 + " " +
                "Unsent=" + str(self.Unsent)
                 + " " +
                "Unfetched=" + str(self.Unfetched)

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

        

        packer.add(staticCast32(self.PortID), 4)
        

        packer.add(staticCast32(self.Fetched), 20)
        

        packer.add(staticCast32(self.Sent), 20)
        

        packer.add(staticCast32(self.Unsent), 10)
        

        packer.add(staticCast32(self.Unfetched), 10)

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

        
        self.PortID = (unpacker.get(4))
        
        self.Fetched = (unpacker.get(20))
        
        self.Sent = (unpacker.get(20))
        
        self.Unsent = (unpacker.get(10))
        
        self.Unfetched = (unpacker.get(10))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Application Software Version information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
                Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
                This is intended to replace 'Application Version' (which will be deprecated) and provide an extended 'Patch' range as well as
                limits that line up with the Bootloader's Software Version message limits.: 0xfff5
/////////////////////////////////////////////////////////////////////////// """
class ApplicationVersionExtended:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, major=0, minor=0, patch=HJTypes.PatchNumber(0), build=0, stage=HJTypes.VersionStage(0)):

        self.Major = major
        self.Minor = minor
        self.Patch = patch
        self.Build = build
        self.Stage = stage

        self.PGN = PGNumber.PGNApplicationVersionExtended
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Major=" + str(self.Major)
                 + " " +
                "Minor=" + str(self.Minor)
                 + " " +
                "Patch=" + str(self.Patch)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)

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

        

        packer.add(staticCast32(self.Major), 6)
        

        packer.add(staticCast32(self.Minor), 10)
        

        packer.add(staticCast32(self.Patch.Value), 8)
        

        packer.add(staticCast32(self.Build), 20)
        

        packer.add(staticCast32(self.Stage), 4)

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

        
        self.Major = (unpacker.get(6))
        
        self.Minor = (unpacker.get(10))
        
        self.Patch.Value = (unpacker.get(8))
        
        self.Build = (unpacker.get(20))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        return True


""" ///////////////////////////////////////////////////////////////////////////
Bootloader Software Version information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
                Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
                This is intended to replace 'Bootloader Version' (which will be deprecated) and provide an extended 'Patch' range as well as
                limits that line up with the Bootloader's Software Version message limits.: 0xfff6
/////////////////////////////////////////////////////////////////////////// """
class BootloaderVersionExtended:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, major=0, minor=0, patch=HJTypes.PatchNumber(0), build=0, stage=HJTypes.VersionStage(0)):

        self.Major = major
        self.Minor = minor
        self.Patch = patch
        self.Build = build
        self.Stage = stage

        self.PGN = PGNumber.PGNBootloaderVersionExtended
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Major=" + str(self.Major)
                 + " " +
                "Minor=" + str(self.Minor)
                 + " " +
                "Patch=" + str(self.Patch)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)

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

        

        packer.add(staticCast32(self.Major), 6)
        

        packer.add(staticCast32(self.Minor), 10)
        

        packer.add(staticCast32(self.Patch.Value), 8)
        

        packer.add(staticCast32(self.Build), 20)
        

        packer.add(staticCast32(self.Stage), 4)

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

        
        self.Major = (unpacker.get(6))
        
        self.Minor = (unpacker.get(10))
        
        self.Patch.Value = (unpacker.get(8))
        
        self.Build = (unpacker.get(20))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        return True


""" ///////////////////////////////////////////////////////////////////////////
Application Software Package information. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).
                This is actually packed into 6 bytes - and exactly the same as the Bootloader.
                I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
                This is intended to replace 'Package Version' (which will be deprecated) and provide an extended 'Patch' range as well as
                limits that line up with the Bootloader Package Version message limits.: 0xfff7
/////////////////////////////////////////////////////////////////////////// """
class PackageVersionExtended:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, set=0, build=0, stage=HJTypes.VersionStage(0), patch=HJTypes.PatchNumber(0)):

        self.Set = set
        self.Build = build
        self.Stage = stage
        self.Patch = patch

        self.PGN = PGNumber.PGNPackageVersionExtended
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Set=" + str(self.Set)
                 + " " +
                "Build=" + str(self.Build)
                 + " " +
                "Stage=" + str(self.Stage)
                 + " " +
                "Patch=" + str(self.Patch)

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

        

        packer.add(staticCast32(self.Set), 16)
        

        packer.add(staticCast32(self.Build), 20)
        

        packer.add(staticCast32(self.Stage), 4)
        

        packer.add(staticCast32(self.Patch.Value), 8)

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

        
        self.Set = (unpacker.get(16))
        
        self.Build = (unpacker.get(20))
        
        StageRawValue = (unpacker.get(4))
        try:
            self.Stage = HJTypes.VersionStage(StageRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Stage and reinterpret it to the correct enum if required.
            self.Stage = StageRawValue
        
        self.Patch.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Message used to set or query CAN Termination state. This must be restricted to 7 bytes
                as it may need to be sent to a specific address (which uses up a byte).: 0xfff8
/////////////////////////////////////////////////////////////////////////// """
class CANTermination:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, key=0, setstate=False, state=HJTypes.Discrete(0)):

        self.Key = key
        self.SetState = setstate
        self.State = state

        self.PGN = PGNumber.PGNCANTermination
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Key=" + str(self.Key)
                 + " " +
                "SetState=" + str(self.SetState)
                 + " " +
                "State=" + str(self.State)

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

        

        packer.add(staticCast32(self.Key), 16)
        

        packer.add(staticCast32(self.SetState), 1)
        

        packer.add(staticCast32(self.State), 2)
        
        # 5 bit fill
        packer.add( (1 << 5) - 1, 5 )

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

        
        self.Key = (unpacker.get(16))
        
        self.SetState = (unpacker.get(1))
        
        StateRawValue = (unpacker.get(2))
        try:
            self.State = HJTypes.Discrete(StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of State and reinterpret it to the correct enum if required.
            self.State = StateRawValue
        
        # 5 bit fill
        unpacker.skip(5);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Used by external Tools to reformat the NV File System.
                The Node must be "Stopped", "Non-Participating", or in an equivalent application defined safe state for this to work.
                AVX3 performs the reformat based on handling a Request, but sends an Ack rather than the requested PG.
                Other HJ Node Apps (possibly also future versions of AVX3), perform the reformat based on handling a Command.
                Direct transmission of this PG (not as a Request or Command) has no effect for any implementations.
                Requests/Commands for this PG must always be addressed to a specific Node on a Network, broadcast will be ignored (not even a NACK).: 0xfff9
/////////////////////////////////////////////////////////////////////////// """
class ReformatNVFileSystem:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ):


        self.PGN = PGNumber.PGNReformatNVFileSystem
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
        ""

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())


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

        return True


""" ///////////////////////////////////////////////////////////////////////////
Used by external Tools to erase a directory from the NV File System.
                Only used by Command so always addressed to a specific Node on a Network,
                and in AVX3 the Node must be 'Stopped' for this to work.: 0xfffa
/////////////////////////////////////////////////////////////////////////// """
class NVEraseDirectory:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, directory=HJTypes.DirectoryID(0)):

        self.Directory = directory

        self.PGN = PGNumber.PGNNVEraseDirectory
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Directory=" + str(self.Directory)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Directory), 4)
        
        # 4 bit fill
        packer.add( (1 << 4) - 1, 4 )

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

        
        DirectoryRawValue = (unpacker.get(4))
        try:
            self.Directory = HJTypes.DirectoryID(DirectoryRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Directory and reinterpret it to the correct enum if required.
            self.Directory = DirectoryRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xfffc
/////////////////////////////////////////////////////////////////////////// """
class HWVCommandBlock:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, block=None):

        self.Block = block

        self.PGN = PGNumber.PGNHWVCommandBlock
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Block=" + str(self.Block)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0 + (0 if self.Block is None else len(self.Block))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        
        if self.Block is not None:
            for i in range(len(self.Block)):
                packer.add(self.Block[i], 8)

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
        if self.Block is not None:
            for i in range(len(self.Block)):
                temp.append(unpacker.get(8))
        self.Block = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xfffd
/////////////////////////////////////////////////////////////////////////// """
class HWVDataBlock:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, block=None):

        self.Block = block

        self.PGN = PGNumber.PGNHWVDataBlock
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Block=" + str(self.Block)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0 + (0 if self.Block is None else len(self.Block))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        
        if self.Block is not None:
            for i in range(len(self.Block)):
                packer.add(self.Block[i], 8)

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
        if self.Block is not None:
            for i in range(len(self.Block)):
                temp.append(unpacker.get(8))
        self.Block = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Command sent to or response sent by the Bootloader, OR Reset-to-Boot
            commands sent to the application.
            All Bootloader commands are encapsulated within this one PGN in a "NMEA2000 Group
            Function" style, where the first field identifies the sub-command.
            The "Sequence" field is used only for the Start Write and Write sub-commands.
            Additional data (0-6 bytes) may be attached in the "Data" field.: 0xffff
/////////////////////////////////////////////////////////////////////////// """
class BootMessage:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, messageid=HJTypes.BootMessageID(0), sequence=0, data=None):

        self.MessageID = messageid
        self.Sequence = sequence
        self.Data = data

        self.PGN = PGNumber.PGNBootMessage
        self.Priority = 7
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "MessageID=" + str(self.MessageID)
                 + " " +
                "Sequence=" + str(self.Sequence)
                 + " " +
                "Data=" + str(self.Data)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 2 + (0 if self.Data is None else len(self.Data))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.MessageID), 8)
        

        packer.add(staticCast32(self.Sequence), 8)
        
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

        
        MessageIDRawValue = (unpacker.get(8))
        try:
            self.MessageID = HJTypes.BootMessageID(MessageIDRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of MessageID and reinterpret it to the correct enum if required.
            self.MessageID = MessageIDRawValue
        
        self.Sequence = (unpacker.get(8))
        
        temp = []
        if self.Data is not None:
            for i in range(len(self.Data)):
                temp.append(unpacker.get(8))
        self.Data = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Diagnostic that reports the range of a simple value.: 0x1ffd0
/////////////////////////////////////////////////////////////////////////// """
class ValueDiagnosticRange:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, diagnostic=HJTypes.DiagnosticCode(0), reading=0, count=0, maximum=0, average=0, minimum=0, standarddeviation=0, failurecount=0):

        self.Diagnostic = diagnostic
        self.Reading = reading
        self.Count = count
        self.Maximum = maximum
        self.Average = average
        self.Minimum = minimum
        self.StandardDeviation = standarddeviation
        self.FailureCount = failurecount

        self.PGN = PGNumber.PGNValueDiagnosticRange
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Diagnostic=" + str(self.Diagnostic)
                 + " " +
                "Reading=" + str(self.Reading)
                 + " " +
                "Count=" + str(self.Count)
                 + " " +
                "Maximum=" + str(self.Maximum)
                 + " " +
                "Average=" + str(self.Average)
                 + " " +
                "Minimum=" + str(self.Minimum)
                 + " " +
                "StandardDeviation=" + str(self.StandardDeviation)
                 + " " +
                "FailureCount=" + str(self.FailureCount)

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

        

        packer.add(staticCast32(self.Diagnostic), 16)
        

        packer.add(staticCast32(self.Reading), 32)
        

        packer.add(staticCast32(self.Count), 16)
        

        packer.add(staticCast32(self.Maximum), 32)
        

        packer.add(staticCast32(self.Average), 32)
        

        packer.add(staticCast32(self.Minimum), 32)
        

        packer.add(staticCast32(self.StandardDeviation), 32)
        

        packer.add(staticCast32(self.FailureCount), 16)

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

        
        DiagnosticRawValue = (unpacker.get(16))
        try:
            self.Diagnostic = HJTypes.DiagnosticCode(DiagnosticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Diagnostic and reinterpret it to the correct enum if required.
            self.Diagnostic = DiagnosticRawValue
        
        self.Reading = (unpacker.get(32))
        
        self.Count = (unpacker.get(16))
        
        self.Maximum = (unpacker.get(32))
        
        self.Average = (unpacker.get(32))
        
        self.Minimum = (unpacker.get(32))
        
        self.StandardDeviation = (unpacker.get(32))
        
        self.FailureCount = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Diagnostic that reports the range of a measured value.: 0x1ffd1
/////////////////////////////////////////////////////////////////////////// """
class LevelDiagnosticRange:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, diagnostic=HJTypes.DiagnosticCode(0), reading=0, count=0, maximum=0, average=0, minimum=0, standarddeviation=0, failurecount=0):

        self.Diagnostic = diagnostic
        self.Reading = reading
        self.Count = count
        self.Maximum = maximum
        self.Average = average
        self.Minimum = minimum
        self.StandardDeviation = standarddeviation
        self.FailureCount = failurecount

        self.PGN = PGNumber.PGNLevelDiagnosticRange
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Diagnostic=" + str(self.Diagnostic)
                 + " " +
                "Reading=" + str(self.Reading)
                 + " " +
                "Count=" + str(self.Count)
                 + " " +
                "Maximum=" + str(self.Maximum)
                 + " " +
                "Average=" + str(self.Average)
                 + " " +
                "Minimum=" + str(self.Minimum)
                 + " " +
                "StandardDeviation=" + str(self.StandardDeviation)
                 + " " +
                "FailureCount=" + str(self.FailureCount)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 16

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Diagnostic), 16)
        

        packer.add(staticCast32(self.Reading), 16)
        

        packer.add(staticCast32(self.Count), 16)
        

        packer.add(staticCast32(self.Maximum), 16)
        

        packer.add(staticCast32(self.Average), 16)
        

        packer.add(staticCast32(self.Minimum), 16)
        

        packer.add(staticCast32(self.StandardDeviation), 16)
        

        packer.add(staticCast32(self.FailureCount), 16)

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

        
        DiagnosticRawValue = (unpacker.get(16))
        try:
            self.Diagnostic = HJTypes.DiagnosticCode(DiagnosticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Diagnostic and reinterpret it to the correct enum if required.
            self.Diagnostic = DiagnosticRawValue
        
        self.Reading = (unpacker.get(16))
        
        self.Count = (unpacker.get(16))
        
        self.Maximum = (unpacker.get(16))
        
        self.Average = (unpacker.get(16))
        
        self.Minimum = (unpacker.get(16))
        
        self.StandardDeviation = (unpacker.get(16))
        
        self.FailureCount = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
A Diagnostic that reports a null terminated UTF-8 string.: 0x1ffd2
/////////////////////////////////////////////////////////////////////////// """
class TextDiagnostic:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, diagnostic=HJTypes.DiagnosticCode(0), failure=HJTypes.FailureCode(0), text=None):

        self.Diagnostic = diagnostic
        self.Failure = failure
        self.Text = text

        self.PGN = PGNumber.PGNTextDiagnostic
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Diagnostic=" + str(self.Diagnostic)
                 + " " +
                "Failure=" + str(self.Failure)
                 + " " +
                "Text=" + str(self.Text)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 3 + (0 if self.Text is None else len(self.Text))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Diagnostic), 16)
        

        packer.add(staticCast32(self.Failure), 4)
        
        if self.Text is not None:
            for i in range(len(self.Text)):
                packer.add(self.Text[i], 8)
        
        # 4 bit fill
        packer.add( (1 << 4) - 1, 4 )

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

        
        DiagnosticRawValue = (unpacker.get(16))
        try:
            self.Diagnostic = HJTypes.DiagnosticCode(DiagnosticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Diagnostic and reinterpret it to the correct enum if required.
            self.Diagnostic = DiagnosticRawValue
        
        FailureRawValue = (unpacker.get(4))
        try:
            self.Failure = HJTypes.FailureCode(FailureRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Failure and reinterpret it to the correct enum if required.
            self.Failure = FailureRawValue
        
        temp = []
        if self.Text is not None:
            for i in range(len(self.Text)):
                temp.append(unpacker.get(8))
        self.Text = temp
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
A label that contains a null terminated Text string as a blob of bytes: 0x1fff0
/////////////////////////////////////////////////////////////////////////// """
class Label:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, labeltype=HJTypes.LabelType(0), text=None):

        self.LabelType = labeltype
        self.Text = text

        self.PGN = PGNumber.PGNLabel
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "LabelType=" + str(self.LabelType)
                 + " " +
                "Text=" + str(self.Text)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 1 + (0 if self.Text is None else len(self.Text))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.LabelType), 8)
        
        if self.Text is not None:
            for i in range(len(self.Text)):
                packer.add(self.Text[i], 8)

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

        
        LabelTypeRawValue = (unpacker.get(8))
        try:
            self.LabelType = HJTypes.LabelType(LabelTypeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of LabelType and reinterpret it to the correct enum if required.
            self.LabelType = LabelTypeRawValue
        
        temp = []
        if self.Text is not None:
            for i in range(len(self.Text)):
                temp.append(unpacker.get(8))
        self.Text = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Provides read file access to a nodes NV file system.
                Only used with Request so always addressed to a specific Node on a Network: 0x1fff1
/////////////////////////////////////////////////////////////////////////// """
class NVFile:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, directory=HJTypes.DirectoryID(0), readnextfile=False, file=HJTypes.FileID(0), content=None):

        self.Directory = directory
        self.ReadNextFile = readnextfile
        self.File = file
        self.Content = content

        self.PGN = PGNumber.PGNNVFile
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Directory=" + str(self.Directory)
                 + " " +
                "ReadNextFile=" + str(self.ReadNextFile)
                 + " " +
                "File=" + str(self.File)
                 + " " +
                "Content=" + str(self.Content)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 5 + (0 if self.Content is None else len(self.Content))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Directory), 4)
        

        packer.add(staticCast32(self.ReadNextFile), 1)
        
        # 3 bit fill
        packer.add( (1 << 3) - 1, 3 )
        

        packer.add(staticCast32(self.File.Value), 32)
        
        if self.Content is not None:
            for i in range(len(self.Content)):
                packer.add(self.Content[i], 8)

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

        
        DirectoryRawValue = (unpacker.get(4))
        try:
            self.Directory = HJTypes.DirectoryID(DirectoryRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Directory and reinterpret it to the correct enum if required.
            self.Directory = DirectoryRawValue
        
        self.ReadNextFile = (unpacker.get(1))
        
        # 3 bit fill
        unpacker.skip(3);
        
        self.File.Value = (unpacker.get(32))
        
        temp = []
        if self.Content is not None:
            for i in range(len(self.Content)):
                temp.append(unpacker.get(8))
        self.Content = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Fast-Packet implementation of HWV Command Block @ 65532 [0xFFFC] (PGN = 0x1FFFC): 0x1fffc
/////////////////////////////////////////////////////////////////////////// """
class HWVCommand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, text=None):

        self.Text = text

        self.PGN = PGNumber.PGNHWVCommand
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Text=" + str(self.Text)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0 + (0 if self.Text is None else len(self.Text))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        
        if self.Text is not None:
            for i in range(len(self.Text)):
                packer.add(self.Text[i], 8)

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
        if self.Text is not None:
            for i in range(len(self.Text)):
                temp.append(unpacker.get(8))
        self.Text = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Fast-Packet implementation of HWV Data Block @ 65533 [0xFFFD] (PGN = 0x1FFFD): 0x1fffd
/////////////////////////////////////////////////////////////////////////// """
class HWVData:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, text=None):

        self.Text = text

        self.PGN = PGNumber.PGNHWVData
        self.Priority = 6
        self.IsFastPacket = True

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Text=" + str(self.Text)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 0 + (0 if self.Text is None else len(self.Text))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        
        if self.Text is not None:
            for i in range(len(self.Text)):
                packer.add(self.Text[i], 8)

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
        if self.Text is not None:
            for i in range(len(self.Text)):
                temp.append(unpacker.get(8))
        self.Text = temp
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






























