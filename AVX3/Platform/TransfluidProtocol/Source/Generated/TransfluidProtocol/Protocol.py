""" Packable struct declaration for Transfluid Protocol.
    Protocol Version = 1.0

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/TransfluidProtocol/Protocol.py -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.TransfluidProtocol.PGN import PGNumber
from HamJet.TransfluidTypes import Types as TransfluidTypes


""" ///////////////////////////////////////////////////////////////////////////
: 0x181
/////////////////////////////////////////////////////////////////////////// """
class DrivetrainControlRequestTF:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, stationcommand=False, stationwarm=False, stationcommandrequest=False, synchronised=False, stationactive=False, portgear=TransfluidTypes.GearState(0), portthrottle=TransfluidTypes.Percent(0), starboardgear=TransfluidTypes.GearState(0), starboardthrottle=TransfluidTypes.Percent(0)):

        self.StationCommand = stationcommand
        self.StationWarm = stationwarm
        self.StationCommandRequest = stationcommandrequest
        self.Synchronised = synchronised
        self.StationActive = stationactive
        self.PortGear = portgear
        self.PortThrottle = portthrottle
        self.StarboardGear = starboardgear
        self.StarboardThrottle = starboardthrottle

        self.PGN = PGNumber.PGNDrivetrainControlRequestTF
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "StationCommand=" + str(self.StationCommand)
                 + " " +
                "StationWarm=" + str(self.StationWarm)
                 + " " +
                "StationCommandRequest=" + str(self.StationCommandRequest)
                 + " " +
                "Synchronised=" + str(self.Synchronised)
                 + " " +
                "StationActive=" + str(self.StationActive)
                 + " " +
                "PortGear=" + str(self.PortGear)
                 + " " +
                "PortThrottle=" + str(self.PortThrottle)
                 + " " +
                "StarboardGear=" + str(self.StarboardGear)
                 + " " +
                "StarboardThrottle=" + str(self.StarboardThrottle)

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

        

        packer.add(staticCast32(self.StationCommand), 1)
        

        packer.add(staticCast32(self.StationWarm), 1)
        

        packer.add(staticCast32(self.StationCommandRequest), 1)
        

        packer.add(staticCast32(self.Synchronised), 1)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.StationActive), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.PortGear), 8)
        

        packer.add(staticCast32(self.PortThrottle.Value), 8)
        
        # 8 bit fill
        packer.add( 0, 8 )
        

        packer.add(staticCast32(self.StarboardGear), 8)
        

        packer.add(staticCast32(self.StarboardThrottle.Value), 8)
        
        # 8 bit fill
        packer.add( 0, 8 )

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

        
        self.StationCommand = (unpacker.get(1))
        
        self.StationWarm = (unpacker.get(1))
        
        self.StationCommandRequest = (unpacker.get(1))
        
        self.Synchronised = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.StationActive = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        PortGearRawValue = (unpacker.get(8))
        try:
            self.PortGear = TransfluidTypes.GearState(PortGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PortGear and reinterpret it to the correct enum if required.
            self.PortGear = PortGearRawValue
        
        self.PortThrottle.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        
        StarboardGearRawValue = (unpacker.get(8))
        try:
            self.StarboardGear = TransfluidTypes.GearState(StarboardGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of StarboardGear and reinterpret it to the correct enum if required.
            self.StarboardGear = StarboardGearRawValue
        
        self.StarboardThrottle.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x282
/////////////////////////////////////////////////////////////////////////// """
class DrivetrainControlRequestHJ:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, stationcommand=False, stationwarm=False, stationcommandrequest=False, synchronised=False, stationactive=False, portgear=TransfluidTypes.GearState(0), portthrottle=TransfluidTypes.Percent(0), starboardgear=TransfluidTypes.GearState(0), starboardthrottle=TransfluidTypes.Percent(0)):

        self.StationCommand = stationcommand
        self.StationWarm = stationwarm
        self.StationCommandRequest = stationcommandrequest
        self.Synchronised = synchronised
        self.StationActive = stationactive
        self.PortGear = portgear
        self.PortThrottle = portthrottle
        self.StarboardGear = starboardgear
        self.StarboardThrottle = starboardthrottle

        self.PGN = PGNumber.PGNDrivetrainControlRequestHJ
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "StationCommand=" + str(self.StationCommand)
                 + " " +
                "StationWarm=" + str(self.StationWarm)
                 + " " +
                "StationCommandRequest=" + str(self.StationCommandRequest)
                 + " " +
                "Synchronised=" + str(self.Synchronised)
                 + " " +
                "StationActive=" + str(self.StationActive)
                 + " " +
                "PortGear=" + str(self.PortGear)
                 + " " +
                "PortThrottle=" + str(self.PortThrottle)
                 + " " +
                "StarboardGear=" + str(self.StarboardGear)
                 + " " +
                "StarboardThrottle=" + str(self.StarboardThrottle)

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

        

        packer.add(staticCast32(self.StationCommand), 1)
        

        packer.add(staticCast32(self.StationWarm), 1)
        

        packer.add(staticCast32(self.StationCommandRequest), 1)
        

        packer.add(staticCast32(self.Synchronised), 1)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.StationActive), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.PortGear), 8)
        

        packer.add(staticCast32(self.PortThrottle.Value), 8)
        
        # 8 bit fill
        packer.add( 0, 8 )
        

        packer.add(staticCast32(self.StarboardGear), 8)
        

        packer.add(staticCast32(self.StarboardThrottle.Value), 8)
        
        # 8 bit fill
        packer.add( 0, 8 )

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

        
        self.StationCommand = (unpacker.get(1))
        
        self.StationWarm = (unpacker.get(1))
        
        self.StationCommandRequest = (unpacker.get(1))
        
        self.Synchronised = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.StationActive = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        PortGearRawValue = (unpacker.get(8))
        try:
            self.PortGear = TransfluidTypes.GearState(PortGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PortGear and reinterpret it to the correct enum if required.
            self.PortGear = PortGearRawValue
        
        self.PortThrottle.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        
        StarboardGearRawValue = (unpacker.get(8))
        try:
            self.StarboardGear = TransfluidTypes.GearState(StarboardGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of StarboardGear and reinterpret it to the correct enum if required.
            self.StarboardGear = StarboardGearRawValue
        
        self.StarboardThrottle.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x182
/////////////////////////////////////////////////////////////////////////// """
class DrivetrainControl:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, stationcommand=False, stationwarm=False, synchronised=False, stationactive=False, portgear=TransfluidTypes.GearState(0), portthrottle=TransfluidTypes.Percent(0), generationmode=False, boostmode=False, starboardgear=TransfluidTypes.GearState(0), starboardthrottle=TransfluidTypes.Percent(0), electricmode=False, dieselmode=False):

        self.StationCommand = stationcommand
        self.StationWarm = stationwarm
        self.Synchronised = synchronised
        self.StationActive = stationactive
        self.PortGear = portgear
        self.PortThrottle = portthrottle
        self.GenerationMode = generationmode
        self.BoostMode = boostmode
        self.StarboardGear = starboardgear
        self.StarboardThrottle = starboardthrottle
        self.ElectricMode = electricmode
        self.DieselMode = dieselmode

        self.PGN = PGNumber.PGNDrivetrainControl
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "StationCommand=" + str(self.StationCommand)
                 + " " +
                "StationWarm=" + str(self.StationWarm)
                 + " " +
                "Synchronised=" + str(self.Synchronised)
                 + " " +
                "StationActive=" + str(self.StationActive)
                 + " " +
                "PortGear=" + str(self.PortGear)
                 + " " +
                "PortThrottle=" + str(self.PortThrottle)
                 + " " +
                "GenerationMode=" + str(self.GenerationMode)
                 + " " +
                "BoostMode=" + str(self.BoostMode)
                 + " " +
                "StarboardGear=" + str(self.StarboardGear)
                 + " " +
                "StarboardThrottle=" + str(self.StarboardThrottle)
                 + " " +
                "ElectricMode=" + str(self.ElectricMode)
                 + " " +
                "DieselMode=" + str(self.DieselMode)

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

        

        packer.add(staticCast32(self.StationCommand), 1)
        

        packer.add(staticCast32(self.StationWarm), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.Synchronised), 1)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.StationActive), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.PortGear), 8)
        

        packer.add(staticCast32(self.PortThrottle.Value), 8)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.GenerationMode), 1)
        

        packer.add(staticCast32(self.BoostMode), 1)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.StarboardGear), 8)
        

        packer.add(staticCast32(self.StarboardThrottle.Value), 8)
        
        # 8 bit fill
        packer.add( 0, 8 )
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.ElectricMode), 1)
        

        packer.add(staticCast32(self.DieselMode), 1)
        
        # 2 bit fill
        packer.add( 0, 2 )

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

        
        self.StationCommand = (unpacker.get(1))
        
        self.StationWarm = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        self.Synchronised = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.StationActive = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        PortGearRawValue = (unpacker.get(8))
        try:
            self.PortGear = TransfluidTypes.GearState(PortGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PortGear and reinterpret it to the correct enum if required.
            self.PortGear = PortGearRawValue
        
        self.PortThrottle.Value = (unpacker.get(8))
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.GenerationMode = (unpacker.get(1))
        
        self.BoostMode = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        
        StarboardGearRawValue = (unpacker.get(8))
        try:
            self.StarboardGear = TransfluidTypes.GearState(StarboardGearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of StarboardGear and reinterpret it to the correct enum if required.
            self.StarboardGear = StarboardGearRawValue
        
        self.StarboardThrottle.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.ElectricMode = (unpacker.get(1))
        
        self.DieselMode = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x702
/////////////////////////////////////////////////////////////////////////// """
class Heartbeat:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, status=TransfluidTypes.HeartbeatStatus(0)):

        self.Status = status

        self.PGN = PGNumber.PGNHeartbeat
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Status=" + str(self.Status)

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

        

        packer.add(staticCast32(self.Status), 8)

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

        
        StatusRawValue = (unpacker.get(8))
        try:
            self.Status = TransfluidTypes.HeartbeatStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x387
/////////////////////////////////////////////////////////////////////////// """
class ControlFeedbackPort:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, drivemode=TransfluidTypes.DriveMode(0), dieselmodeavailable=False, electricmodeavailable=False, boostmodeavailable=False, generationmodeavailable=False, rpmoutput=TransfluidTypes.RPM(0)):

        self.DriveMode = drivemode
        self.DieselModeAvailable = dieselmodeavailable
        self.ElectricModeAvailable = electricmodeavailable
        self.BoostModeAvailable = boostmodeavailable
        self.GenerationModeAvailable = generationmodeavailable
        self.RPMOutput = rpmoutput

        self.PGN = PGNumber.PGNControlFeedbackPort
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "DriveMode=" + str(self.DriveMode)
                 + " " +
                "DieselModeAvailable=" + str(self.DieselModeAvailable)
                 + " " +
                "ElectricModeAvailable=" + str(self.ElectricModeAvailable)
                 + " " +
                "BoostModeAvailable=" + str(self.BoostModeAvailable)
                 + " " +
                "GenerationModeAvailable=" + str(self.GenerationModeAvailable)
                 + " " +
                "RPMOutput=" + str(self.RPMOutput)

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

        

        packer.add(staticCast32(self.DriveMode), 8)
        

        packer.add(staticCast32(self.DieselModeAvailable), 1)
        

        packer.add(staticCast32(self.ElectricModeAvailable), 1)
        

        packer.add(staticCast32(self.BoostModeAvailable), 1)
        

        packer.add(staticCast32(self.GenerationModeAvailable), 1)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.RPMOutput.Value), 16)
        
        # 32 bit fill
        packer.add( 0, 32 )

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

        
        DriveModeRawValue = (unpacker.get(8))
        try:
            self.DriveMode = TransfluidTypes.DriveMode(DriveModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of DriveMode and reinterpret it to the correct enum if required.
            self.DriveMode = DriveModeRawValue
        
        self.DieselModeAvailable = (unpacker.get(1))
        
        self.ElectricModeAvailable = (unpacker.get(1))
        
        self.BoostModeAvailable = (unpacker.get(1))
        
        self.GenerationModeAvailable = (unpacker.get(1))
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.RPMOutput.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x388
/////////////////////////////////////////////////////////////////////////// """
class ControlFeedbackStarboard:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, drivemode=TransfluidTypes.DriveMode(0), dieselmodeavailable=False, electricmodeavailable=False, boostmodeavailable=False, generationmodeavailable=False, rpmoutput=TransfluidTypes.RPM(0)):

        self.DriveMode = drivemode
        self.DieselModeAvailable = dieselmodeavailable
        self.ElectricModeAvailable = electricmodeavailable
        self.BoostModeAvailable = boostmodeavailable
        self.GenerationModeAvailable = generationmodeavailable
        self.RPMOutput = rpmoutput

        self.PGN = PGNumber.PGNControlFeedbackStarboard
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "DriveMode=" + str(self.DriveMode)
                 + " " +
                "DieselModeAvailable=" + str(self.DieselModeAvailable)
                 + " " +
                "ElectricModeAvailable=" + str(self.ElectricModeAvailable)
                 + " " +
                "BoostModeAvailable=" + str(self.BoostModeAvailable)
                 + " " +
                "GenerationModeAvailable=" + str(self.GenerationModeAvailable)
                 + " " +
                "RPMOutput=" + str(self.RPMOutput)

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

        

        packer.add(staticCast32(self.DriveMode), 8)
        

        packer.add(staticCast32(self.DieselModeAvailable), 1)
        

        packer.add(staticCast32(self.ElectricModeAvailable), 1)
        

        packer.add(staticCast32(self.BoostModeAvailable), 1)
        

        packer.add(staticCast32(self.GenerationModeAvailable), 1)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.RPMOutput.Value), 16)
        
        # 32 bit fill
        packer.add( 0, 32 )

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

        
        DriveModeRawValue = (unpacker.get(8))
        try:
            self.DriveMode = TransfluidTypes.DriveMode(DriveModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of DriveMode and reinterpret it to the correct enum if required.
            self.DriveMode = DriveModeRawValue
        
        self.DieselModeAvailable = (unpacker.get(1))
        
        self.ElectricModeAvailable = (unpacker.get(1))
        
        self.BoostModeAvailable = (unpacker.get(1))
        
        self.GenerationModeAvailable = (unpacker.get(1))
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.RPMOutput.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x183
/////////////////////////////////////////////////////////////////////////// """
class ThrottleAttenuationPort:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, attenuation=TransfluidTypes.Percent(0)):

        self.Attenuation = attenuation

        self.PGN = PGNumber.PGNThrottleAttenuationPort
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Attenuation=" + str(self.Attenuation)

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

        

        packer.add(staticCast32(self.Attenuation.Value), 8)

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

        
        self.Attenuation.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0x184
/////////////////////////////////////////////////////////////////////////// """
class ThrottleAttenuationStarboard:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, attenuation=TransfluidTypes.Percent(0)):

        self.Attenuation = attenuation

        self.PGN = PGNumber.PGNThrottleAttenuationStarboard
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Attenuation=" + str(self.Attenuation)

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

        

        packer.add(staticCast32(self.Attenuation.Value), 8)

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

        
        self.Attenuation.Value = (unpacker.get(8))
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






























