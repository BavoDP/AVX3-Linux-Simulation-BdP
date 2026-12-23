""" Packable struct declaration for XC Protocol.
    Protocol Version = 1.5

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/XCProtocol/Protocol.py -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.XCProtocol.PGN import PGNumber
from HamJet.XCTypes import Types as XCTypes


""" ///////////////////////////////////////////////////////////////////////////
: 0xff00
/////////////////////////////////////////////////////////////////////////// """
class SystemStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, incontrol=XCTypes.Address(0), locked=False, inbackup=False, insetup=False, alarmpresent=False, warningpresent=False, cautionpresent=False):

        self.InControl = incontrol
        self.Locked = locked
        self.InBackup = inbackup
        self.InSetup = insetup
        self.AlarmPresent = alarmpresent
        self.WarningPresent = warningpresent
        self.CautionPresent = cautionpresent

        self.PGN = PGNumber.PGNSystemStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "InControl=" + str(self.InControl)
                 + " " +
                "Locked=" + str(self.Locked)
                 + " " +
                "InBackup=" + str(self.InBackup)
                 + " " +
                "InSetup=" + str(self.InSetup)
                 + " " +
                "AlarmPresent=" + str(self.AlarmPresent)
                 + " " +
                "WarningPresent=" + str(self.WarningPresent)
                 + " " +
                "CautionPresent=" + str(self.CautionPresent)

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

        

        packer.add(staticCast32(self.InControl.Value), 8)
        

        packer.add(staticCast32(self.Locked), 1)
        

        packer.add(staticCast32(self.InBackup), 1)
        

        packer.add(staticCast32(self.InSetup), 1)
        

        packer.add(staticCast32(self.AlarmPresent), 1)
        

        packer.add(staticCast32(self.WarningPresent), 1)
        

        packer.add(staticCast32(self.CautionPresent), 1)
        
        # 50 bit fill
        packer.add( (1 << 50) - 1, 50 )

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

        
        self.InControl.Value = (unpacker.get(8))
        
        self.Locked = (unpacker.get(1))
        
        self.InBackup = (unpacker.get(1))
        
        self.InSetup = (unpacker.get(1))
        
        self.AlarmPresent = (unpacker.get(1))
        
        self.WarningPresent = (unpacker.get(1))
        
        self.CautionPresent = (unpacker.get(1))
        
        # 50 bit fill
        unpacker.skip(50);
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message represents the state of an External Control Interface.
                This message is used by an external controller to detect the current control state and to help during transfer.: 0xff01
/////////////////////////////////////////////////////////////////////////// """
class ExternalControlInterface:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, incontrol=False, locked=False, onautopilot=False, transferok=False, onadvancedcontrol=False, ontest=False, onforcedlocal=False, demandtimeout=False, transferdetail=XCTypes.TransferDetail(0), ondpi=False, onoverride=False):

        self.InControl = incontrol
        self.Locked = locked
        self.OnAutopilot = onautopilot
        self.TransferOK = transferok
        self.OnAdvancedControl = onadvancedcontrol
        self.OnTest = ontest
        self.OnForcedLocal = onforcedlocal
        self.DemandTimeout = demandtimeout
        self.TransferDetail = transferdetail
        self.OnDPI = ondpi
        self.OnOverride = onoverride

        self.PGN = PGNumber.PGNExternalControlInterface
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "InControl=" + str(self.InControl)
                 + " " +
                "Locked=" + str(self.Locked)
                 + " " +
                "OnAutopilot=" + str(self.OnAutopilot)
                 + " " +
                "TransferOK=" + str(self.TransferOK)
                 + " " +
                "OnAdvancedControl=" + str(self.OnAdvancedControl)
                 + " " +
                "OnTest=" + str(self.OnTest)
                 + " " +
                "OnForcedLocal=" + str(self.OnForcedLocal)
                 + " " +
                "DemandTimeout=" + str(self.DemandTimeout)
                 + " " +
                "TransferDetail=" + str(self.TransferDetail)
                 + " " +
                "OnDPI=" + str(self.OnDPI)
                 + " " +
                "OnOverride=" + str(self.OnOverride)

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

        

        packer.add(staticCast32(self.InControl), 1)
        

        packer.add(staticCast32(self.Locked), 1)
        

        packer.add(staticCast32(self.OnAutopilot), 1)
        

        packer.add(staticCast32(self.TransferOK), 1)
        

        packer.add(staticCast32(self.OnAdvancedControl), 1)
        

        packer.add(staticCast32(self.OnTest), 1)
        

        packer.add(staticCast32(self.OnForcedLocal), 1)
        

        packer.add(staticCast32(self.DemandTimeout), 1)
        

        packer.add(staticCast32(self.TransferDetail), 8)
        

        packer.add(staticCast32(self.OnDPI), 1)
        

        packer.add(staticCast32(self.OnOverride), 1)
        
        # 46 bit fill
        packer.add( (1 << 46) - 1, 46 )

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

        
        self.InControl = (unpacker.get(1))
        
        self.Locked = (unpacker.get(1))
        
        self.OnAutopilot = (unpacker.get(1))
        
        self.TransferOK = (unpacker.get(1))
        
        self.OnAdvancedControl = (unpacker.get(1))
        
        self.OnTest = (unpacker.get(1))
        
        self.OnForcedLocal = (unpacker.get(1))
        
        self.DemandTimeout = (unpacker.get(1))
        
        TransferDetailRawValue = (unpacker.get(8))
        try:
            self.TransferDetail = XCTypes.TransferDetail(TransferDetailRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of TransferDetail and reinterpret it to the correct enum if required.
            self.TransferDetail = TransferDetailRawValue
        
        self.OnDPI = (unpacker.get(1))
        
        self.OnOverride = (unpacker.get(1))
        
        # 46 bit fill
        unpacker.skip(46);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Describes the state of the autopilot. Does not describe if the autopilot is currently in control.: 0xff02
/////////////////////////////////////////////////////////////////////////// """
class AutopilotStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, order=XCTypes.Percentage(0), engaged=XCTypes.Discrete(0)):

        self.Order = order
        self.Engaged = engaged

        self.PGN = PGNumber.PGNAutopilotStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Order=" + str(self.Order)
                 + " " +
                "Engaged=" + str(self.Engaged)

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

        

        packer.add(staticCast32(self.Order.Value), 16)
        

        packer.add(staticCast32(self.Engaged), 2)
        
        # 46 bit fill
        packer.add( (1 << 46) - 1, 46 )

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

        
        self.Order.Value = (unpacker.get(16))
        
        EngagedRawValue = (unpacker.get(2))
        try:
            self.Engaged = XCTypes.Discrete(EngagedRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Engaged and reinterpret it to the correct enum if required.
            self.Engaged = EngagedRawValue
        
        # 46 bit fill
        unpacker.skip(46);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff03
/////////////////////////////////////////////////////////////////////////// """
class WaterjetSteeringStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, position=XCTypes.Percentage(0)):

        self.Position = position

        self.PGN = PGNumber.PGNWaterjetSteeringStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Position=" + str(self.Position)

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

        

        packer.add(staticCast32(self.Position.Value), 16)
        
        # 48 bit fill
        packer.add( (1 << 48) - 1, 48 )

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

        
        self.Position.Value = (unpacker.get(16))
        
        # 48 bit fill
        unpacker.skip(48);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff04
/////////////////////////////////////////////////////////////////////////// """
class WaterjetReverseStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, position=XCTypes.Percentage(0), linearposition=XCTypes.PercentageSingleSided(0)):

        self.Position = position
        self.LinearPosition = linearposition

        self.PGN = PGNumber.PGNWaterjetReverseStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Position=" + str(self.Position)
                 + " " +
                "LinearPosition=" + str(self.LinearPosition)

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

        

        packer.add(staticCast32(self.Position.Value), 16)
        

        packer.add(staticCast32(self.LinearPosition.Value), 16)
        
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

        
        self.Position.Value = (unpacker.get(16))
        
        self.LinearPosition.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Represents the state of the thrust bearing on the waterjet.: 0xff05
/////////////////////////////////////////////////////////////////////////// """
class ThrustBearing:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, oillevel=XCTypes.PercentageShort(0), oiltemperature=XCTypes.Temperature(0), oillevelok=XCTypes.Discrete(0), oiltemperatureok=XCTypes.Discrete(0), flowok=XCTypes.Discrete(0)):

        self.OilLevel = oillevel
        self.OilTemperature = oiltemperature
        self.OilLevelOK = oillevelok
        self.OilTemperatureOK = oiltemperatureok
        self.FlowOK = flowok

        self.PGN = PGNumber.PGNThrustBearing
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "OilLevel=" + str(self.OilLevel)
                 + " " +
                "OilTemperature=" + str(self.OilTemperature)
                 + " " +
                "OilLevelOK=" + str(self.OilLevelOK)
                 + " " +
                "OilTemperatureOK=" + str(self.OilTemperatureOK)
                 + " " +
                "FlowOK=" + str(self.FlowOK)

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

        

        packer.add(staticCast32(self.OilLevel.Value), 8)
        

        packer.add(staticCast32(self.OilTemperature.Value), 8)
        

        packer.add(staticCast32(self.OilLevelOK), 2)
        

        packer.add(staticCast32(self.OilTemperatureOK), 2)
        

        packer.add(staticCast32(self.FlowOK), 2)
        
        # 42 bit fill
        packer.add( (1 << 42) - 1, 42 )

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

        
        self.OilLevel.Value = (unpacker.get(8))
        
        self.OilTemperature.Value = (unpacker.get(8))
        
        OilLevelOKRawValue = (unpacker.get(2))
        try:
            self.OilLevelOK = XCTypes.Discrete(OilLevelOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OilLevelOK and reinterpret it to the correct enum if required.
            self.OilLevelOK = OilLevelOKRawValue
        
        OilTemperatureOKRawValue = (unpacker.get(2))
        try:
            self.OilTemperatureOK = XCTypes.Discrete(OilTemperatureOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OilTemperatureOK and reinterpret it to the correct enum if required.
            self.OilTemperatureOK = OilTemperatureOKRawValue
        
        FlowOKRawValue = (unpacker.get(2))
        try:
            self.FlowOK = XCTypes.Discrete(FlowOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of FlowOK and reinterpret it to the correct enum if required.
            self.FlowOK = FlowOKRawValue
        
        # 42 bit fill
        unpacker.skip(42);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff06
/////////////////////////////////////////////////////////////////////////// """
class HydraulicPowerUnit:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, oillevel=XCTypes.PercentageShort(0), oiltemperature=XCTypes.Temperature(0), oilpressure=XCTypes.Pressure(0), oillevelok=XCTypes.Discrete(0), oiltemperatureok=XCTypes.Discrete(0), oilpressureok=XCTypes.Discrete(0), powerpresent=XCTypes.Discrete(0)):

        self.OilLevel = oillevel
        self.OilTemperature = oiltemperature
        self.OilPressure = oilpressure
        self.OilLevelOK = oillevelok
        self.OilTemperatureOK = oiltemperatureok
        self.OilPressureOK = oilpressureok
        self.PowerPresent = powerpresent

        self.PGN = PGNumber.PGNHydraulicPowerUnit
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "OilLevel=" + str(self.OilLevel)
                 + " " +
                "OilTemperature=" + str(self.OilTemperature)
                 + " " +
                "OilPressure=" + str(self.OilPressure)
                 + " " +
                "OilLevelOK=" + str(self.OilLevelOK)
                 + " " +
                "OilTemperatureOK=" + str(self.OilTemperatureOK)
                 + " " +
                "OilPressureOK=" + str(self.OilPressureOK)
                 + " " +
                "PowerPresent=" + str(self.PowerPresent)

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

        

        packer.add(staticCast32(self.OilLevel.Value), 8)
        

        packer.add(staticCast32(self.OilTemperature.Value), 8)
        

        packer.add(staticCast32(self.OilPressure.Value), 8)
        

        packer.add(staticCast32(self.OilLevelOK), 2)
        

        packer.add(staticCast32(self.OilTemperatureOK), 2)
        

        packer.add(staticCast32(self.OilPressureOK), 2)
        

        packer.add(staticCast32(self.PowerPresent), 2)
        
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

        
        self.OilLevel.Value = (unpacker.get(8))
        
        self.OilTemperature.Value = (unpacker.get(8))
        
        self.OilPressure.Value = (unpacker.get(8))
        
        OilLevelOKRawValue = (unpacker.get(2))
        try:
            self.OilLevelOK = XCTypes.Discrete(OilLevelOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OilLevelOK and reinterpret it to the correct enum if required.
            self.OilLevelOK = OilLevelOKRawValue
        
        OilTemperatureOKRawValue = (unpacker.get(2))
        try:
            self.OilTemperatureOK = XCTypes.Discrete(OilTemperatureOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OilTemperatureOK and reinterpret it to the correct enum if required.
            self.OilTemperatureOK = OilTemperatureOKRawValue
        
        OilPressureOKRawValue = (unpacker.get(2))
        try:
            self.OilPressureOK = XCTypes.Discrete(OilPressureOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OilPressureOK and reinterpret it to the correct enum if required.
            self.OilPressureOK = OilPressureOKRawValue
        
        PowerPresentRawValue = (unpacker.get(2))
        try:
            self.PowerPresent = XCTypes.Discrete(PowerPresentRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PowerPresent and reinterpret it to the correct enum if required.
            self.PowerPresent = PowerPresentRawValue
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Represents the state of the module controlling the waterjet.: 0xff07
/////////////////////////////////////////////////////////////////////////// """
class WaterjetControllerStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, inbackup=False, jetavailable=False, underlocalcontrol=XCTypes.Discrete(0), waterjethasfault=XCTypes.Discrete(0)):

        self.InBackup = inbackup
        self.JetAvailable = jetavailable
        self.UnderLocalControl = underlocalcontrol
        self.WaterjetHasFault = waterjethasfault

        self.PGN = PGNumber.PGNWaterjetControllerStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "InBackup=" + str(self.InBackup)
                 + " " +
                "JetAvailable=" + str(self.JetAvailable)
                 + " " +
                "UnderLocalControl=" + str(self.UnderLocalControl)
                 + " " +
                "WaterjetHasFault=" + str(self.WaterjetHasFault)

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

        

        packer.add(staticCast32(self.InBackup), 1)
        

        packer.add(staticCast32(self.JetAvailable), 1)
        

        packer.add(staticCast32(self.UnderLocalControl), 2)
        

        packer.add(staticCast32(self.WaterjetHasFault), 2)
        
        # 58 bit fill
        packer.add( (1 << 58) - 1, 58 )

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

        
        self.InBackup = (unpacker.get(1))
        
        self.JetAvailable = (unpacker.get(1))
        
        UnderLocalControlRawValue = (unpacker.get(2))
        try:
            self.UnderLocalControl = XCTypes.Discrete(UnderLocalControlRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of UnderLocalControl and reinterpret it to the correct enum if required.
            self.UnderLocalControl = UnderLocalControlRawValue
        
        WaterjetHasFaultRawValue = (unpacker.get(2))
        try:
            self.WaterjetHasFault = XCTypes.Discrete(WaterjetHasFaultRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of WaterjetHasFault and reinterpret it to the correct enum if required.
            self.WaterjetHasFault = WaterjetHasFaultRawValue
        
        # 58 bit fill
        unpacker.skip(58);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff08
/////////////////////////////////////////////////////////////////////////// """
class TransmissionStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, gear=XCTypes.TransmissionGear(0), shiftinhibit=XCTypes.Discrete(0), shiftok=False, shiftdetail=XCTypes.ShiftDetail(0)):

        self.Gear = gear
        self.ShiftInhibit = shiftinhibit
        self.ShiftOK = shiftok
        self.ShiftDetail = shiftdetail

        self.PGN = PGNumber.PGNTransmissionStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Gear=" + str(self.Gear)
                 + " " +
                "ShiftInhibit=" + str(self.ShiftInhibit)
                 + " " +
                "ShiftOK=" + str(self.ShiftOK)
                 + " " +
                "ShiftDetail=" + str(self.ShiftDetail)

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

        

        packer.add(staticCast32(self.Gear), 4)
        

        packer.add(staticCast32(self.ShiftInhibit), 2)
        

        packer.add(staticCast32(self.ShiftOK), 1)
        
        # 1 bit fill
        packer.add( (1 << 1) - 1, 1 )
        

        packer.add(staticCast32(self.ShiftDetail), 8)
        
        # 48 bit fill
        packer.add( (1 << 48) - 1, 48 )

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

        
        GearRawValue = (unpacker.get(4))
        try:
            self.Gear = XCTypes.TransmissionGear(GearRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Gear and reinterpret it to the correct enum if required.
            self.Gear = GearRawValue
        
        ShiftInhibitRawValue = (unpacker.get(2))
        try:
            self.ShiftInhibit = XCTypes.Discrete(ShiftInhibitRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShiftInhibit and reinterpret it to the correct enum if required.
            self.ShiftInhibit = ShiftInhibitRawValue
        
        self.ShiftOK = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        ShiftDetailRawValue = (unpacker.get(8))
        try:
            self.ShiftDetail = XCTypes.ShiftDetail(ShiftDetailRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShiftDetail and reinterpret it to the correct enum if required.
            self.ShiftDetail = ShiftDetailRawValue
        
        # 48 bit fill
        unpacker.skip(48);
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff09
/////////////////////////////////////////////////////////////////////////// """
class ShaftStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, speed=XCTypes.RPM(0), direction=XCTypes.ShaftDirection(0), shaftbrakestate=XCTypes.ShaftBrakeStatus(0), powerlimitisactive=XCTypes.Discrete.NotFitted):

        self.Speed = speed
        self.Direction = direction
        self.ShaftBrakeState = shaftbrakestate
        self.PowerLimitIsActive = powerlimitisactive

        self.PGN = PGNumber.PGNShaftStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Speed=" + str(self.Speed)
                 + " " +
                "Direction=" + str(self.Direction)
                 + " " +
                "ShaftBrakeState=" + str(self.ShaftBrakeState)
                 + " " +
                "PowerLimitIsActive=" + str(self.PowerLimitIsActive)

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

        

        packer.add(staticCast32(self.Speed.Value), 16)
        

        packer.add(staticCast32(self.Direction), 4)
        

        packer.add(staticCast32(self.ShaftBrakeState), 3)
        

        packer.add(staticCast32(self.PowerLimitIsActive), 2)
        
        # 39 bit fill
        packer.add( (1 << 39) - 1, 39 )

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

        
        self.Speed.Value = (unpacker.get(16))
        
        DirectionRawValue = (unpacker.get(4))
        try:
            self.Direction = XCTypes.ShaftDirection(DirectionRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Direction and reinterpret it to the correct enum if required.
            self.Direction = DirectionRawValue
        
        ShaftBrakeStateRawValue = (unpacker.get(3))
        try:
            self.ShaftBrakeState = XCTypes.ShaftBrakeStatus(ShaftBrakeStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShaftBrakeState and reinterpret it to the correct enum if required.
            self.ShaftBrakeState = ShaftBrakeStateRawValue
        
        if (unpacker.remaining_bytes * 8) < 2:
            return False
        PowerLimitIsActiveRawValue = (unpacker.get(2))
        try:
            self.PowerLimitIsActive = XCTypes.Discrete(PowerLimitIsActiveRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PowerLimitIsActive and reinterpret it to the correct enum if required.
            self.PowerLimitIsActive = PowerLimitIsActiveRawValue
        
        # 39 bit fill
        unpacker.skip(39);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Describes the state of an engine.: 0xff0a
/////////////////////////////////////////////////////////////////////////// """
class EngineStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, speed=XCTypes.RPM(0), running=XCTypes.Discrete(0), warmup=XCTypes.Discrete(0), underlocalcontrol=XCTypes.Discrete(0)):

        self.Speed = speed
        self.Running = running
        self.Warmup = warmup
        self.UnderLocalControl = underlocalcontrol

        self.PGN = PGNumber.PGNEngineStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Speed=" + str(self.Speed)
                 + " " +
                "Running=" + str(self.Running)
                 + " " +
                "Warmup=" + str(self.Warmup)
                 + " " +
                "UnderLocalControl=" + str(self.UnderLocalControl)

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

        

        packer.add(staticCast32(self.Speed.Value), 16)
        

        packer.add(staticCast32(self.Running), 2)
        

        packer.add(staticCast32(self.Warmup), 2)
        

        packer.add(staticCast32(self.UnderLocalControl), 2)
        
        # 42 bit fill
        packer.add( (1 << 42) - 1, 42 )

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

        
        self.Speed.Value = (unpacker.get(16))
        
        RunningRawValue = (unpacker.get(2))
        try:
            self.Running = XCTypes.Discrete(RunningRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Running and reinterpret it to the correct enum if required.
            self.Running = RunningRawValue
        
        WarmupRawValue = (unpacker.get(2))
        try:
            self.Warmup = XCTypes.Discrete(WarmupRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Warmup and reinterpret it to the correct enum if required.
            self.Warmup = WarmupRawValue
        
        UnderLocalControlRawValue = (unpacker.get(2))
        try:
            self.UnderLocalControl = XCTypes.Discrete(UnderLocalControlRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of UnderLocalControl and reinterpret it to the correct enum if required.
            self.UnderLocalControl = UnderLocalControlRawValue
        
        # 42 bit fill
        unpacker.skip(42);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Describes the state of the module controlling the engine.: 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class EngineControllerStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, inshutdown=False, inbackup=False, startallowed=XCTypes.Discrete(0)):

        self.InShutdown = inshutdown
        self.InBackup = inbackup
        self.StartAllowed = startallowed

        self.PGN = PGNumber.PGNEngineControllerStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "InShutdown=" + str(self.InShutdown)
                 + " " +
                "InBackup=" + str(self.InBackup)
                 + " " +
                "StartAllowed=" + str(self.StartAllowed)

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

        

        packer.add(staticCast32(self.InShutdown), 1)
        

        packer.add(staticCast32(self.InBackup), 1)
        

        packer.add(staticCast32(self.StartAllowed), 2)
        
        # 60 bit fill
        packer.add( (1 << 60) - 1, 60 )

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

        
        self.InShutdown = (unpacker.get(1))
        
        self.InBackup = (unpacker.get(1))
        
        StartAllowedRawValue = (unpacker.get(2))
        try:
            self.StartAllowed = XCTypes.Discrete(StartAllowedRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of StartAllowed and reinterpret it to the correct enum if required.
            self.StartAllowed = StartAllowedRawValue
        
        # 60 bit fill
        unpacker.skip(60);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Describes the state of a power supply into one module.: 0xff0c
/////////////////////////////////////////////////////////////////////////// """
class SupplyStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, voltage=XCTypes.Voltage(0), source=XCTypes.SupplySource(0), voltageok=XCTypes.Discrete(0)):

        self.Voltage = voltage
        self.Source = source
        self.VoltageOK = voltageok

        self.PGN = PGNumber.PGNSupplyStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Voltage=" + str(self.Voltage)
                 + " " +
                "Source=" + str(self.Source)
                 + " " +
                "VoltageOK=" + str(self.VoltageOK)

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

        

        packer.add(staticCast32(self.Voltage.Value), 16)
        

        packer.add(staticCast32(self.Source), 4)
        

        packer.add(staticCast32(self.VoltageOK), 2)
        
        # 42 bit fill
        packer.add( (1 << 42) - 1, 42 )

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

        
        self.Voltage.Value = (unpacker.get(16))
        
        SourceRawValue = (unpacker.get(4))
        try:
            self.Source = XCTypes.SupplySource(SourceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Source and reinterpret it to the correct enum if required.
            self.Source = SourceRawValue
        
        VoltageOKRawValue = (unpacker.get(2))
        try:
            self.VoltageOK = XCTypes.Discrete(VoltageOKRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VoltageOK and reinterpret it to the correct enum if required.
            self.VoltageOK = VoltageOKRawValue
        
        # 42 bit fill
        unpacker.skip(42);
        return True


""" ///////////////////////////////////////////////////////////////////////////
The alarm message represents one alarm on one module. An alarm is uniquely identified by the combination
                of source module, code, sub-code, and origin.
                Only one alarm with that combination may exist at any one time.: 0xff0d
/////////////////////////////////////////////////////////////////////////// """
class Alarm:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, code=XCTypes.AlarmCode(0), subcode=XCTypes.AlarmSubcode(0), origin=XCTypes.AlarmOrigin(0), severity=XCTypes.AlarmSeverity(2), acknowledged=False, cleared=False, silenced=False, retriggered=False):

        self.Code = code
        self.Subcode = subcode
        self.Origin = origin
        self.Severity = severity
        self.Acknowledged = acknowledged
        self.Cleared = cleared
        self.Silenced = silenced
        self.Retriggered = retriggered

        self.PGN = PGNumber.PGNAlarm
        self.Priority = 4
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Code=" + str(self.Code)
                 + " " +
                "Subcode=" + str(self.Subcode)
                 + " " +
                "Origin=" + str(self.Origin)
                 + " " +
                "Severity=" + str(self.Severity)
                 + " " +
                "Acknowledged=" + str(self.Acknowledged)
                 + " " +
                "Cleared=" + str(self.Cleared)
                 + " " +
                "Silenced=" + str(self.Silenced)
                 + " " +
                "Retriggered=" + str(self.Retriggered)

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

        

        packer.add(staticCast32(self.Code.Value), 16)
        

        packer.add(staticCast32(self.Subcode.Value), 16)
        

        packer.add(staticCast32(self.Origin.Value), 8)
        

        packer.add(staticCast32(self.Severity), 4)
        

        packer.add(staticCast32(self.Acknowledged), 1)
        

        packer.add(staticCast32(self.Cleared), 1)
        

        packer.add(staticCast32(self.Silenced), 1)
        

        packer.add(staticCast32(self.Retriggered), 1)
        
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

        
        self.Code.Value = (unpacker.get(16))
        
        self.Subcode.Value = (unpacker.get(16))
        
        self.Origin.Value = (unpacker.get(8))
        
        SeverityRawValue = (unpacker.get(4))
        try:
            self.Severity = XCTypes.AlarmSeverity(SeverityRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Severity and reinterpret it to the correct enum if required.
            self.Severity = SeverityRawValue
        
        self.Acknowledged = (unpacker.get(1))
        
        self.Cleared = (unpacker.get(1))
        
        self.Silenced = (unpacker.get(1))
        
        self.Retriggered = (unpacker.get(1))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
The text of the alarm in an appropriate form to show the operator.
                The text may be different for a different code, sub-code, source address, or origin.
                The module will provide text in only one language. It is the responsibility of the external
                controller to translate this into the appropriate language for the operator.: 0xff0e
/////////////////////////////////////////////////////////////////////////// """
class AlarmText:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, code=XCTypes.AlarmCode(0), subcode=XCTypes.AlarmSubcode(0), origin=XCTypes.AlarmOrigin(0), text=None):

        self.Code = code
        self.Subcode = subcode
        self.Origin = origin
        self.Text = text

        self.PGN = PGNumber.PGNAlarmText
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Code=" + str(self.Code)
                 + " " +
                "Subcode=" + str(self.Subcode)
                 + " " +
                "Origin=" + str(self.Origin)
                 + " " +
                "Text=" + str(self.Text)

                );
    

    """ @return  The total encoded size of this packet in bytes. """
    def EncodedSize(self):
        return 5 + (0 if self.Text is None else len(self.Text))

    """ Pack the fields into bytes and store in the buffer.
        @param pbuffer  The buffer to pack the fields into.
        @param bufferCapacity  The maximum number of encoded bytes that can be written.

        @return  The number of bytes encoded into the buffer.
    """
    def PackIntoBytes( self, pbuffer ):
        packer = Packer(self.EncodedSize())

        

        packer.add(staticCast32(self.Code.Value), 16)
        

        packer.add(staticCast32(self.Subcode.Value), 16)
        

        packer.add(staticCast32(self.Origin.Value), 8)
        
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

        
        self.Code.Value = (unpacker.get(16))
        
        self.Subcode.Value = (unpacker.get(16))
        
        self.Origin.Value = (unpacker.get(8))
        
        temp = []
        if self.Text is not None:
            for i in range(len(self.Text)):
                temp.append(unpacker.get(8))
        self.Text = temp
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the steering nozzle position.: 0xff0f
/////////////////////////////////////////////////////////////////////////// """
class WaterjetSteeringDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), position=XCTypes.Percentage(0)):

        self.Target = target
        self.Position = position

        self.PGN = PGNumber.PGNWaterjetSteeringDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Position=" + str(self.Position)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Position.Value), 16)
        
        # 40 bit fill
        packer.add( (1 << 40) - 1, 40 )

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

        
        self.Target.Value = (unpacker.get(8))
        
        self.Position.Value = (unpacker.get(16))
        
        # 40 bit fill
        unpacker.skip(40);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the reverse duct position.: 0xff10
/////////////////////////////////////////////////////////////////////////// """
class WaterjetReverseDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), position=XCTypes.Percentage(0)):

        self.Target = target
        self.Position = position

        self.PGN = PGNumber.PGNWaterjetReverseDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Position=" + str(self.Position)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Position.Value), 16)
        
        # 40 bit fill
        packer.add( (1 << 40) - 1, 40 )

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

        
        self.Target.Value = (unpacker.get(8))
        
        self.Position.Value = (unpacker.get(16))
        
        # 40 bit fill
        unpacker.skip(40);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the engine throttle.: 0xff11
/////////////////////////////////////////////////////////////////////////// """
class EngineDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), position=XCTypes.PercentageSingleSided(0)):

        self.Target = target
        self.Position = position

        self.PGN = PGNumber.PGNEngineDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Position=" + str(self.Position)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Position.Value), 16)
        
        # 40 bit fill
        packer.add( (1 << 40) - 1, 40 )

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

        
        self.Target.Value = (unpacker.get(8))
        
        self.Position.Value = (unpacker.get(16))
        
        # 40 bit fill
        unpacker.skip(40);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the Idle RPM for all Engines.: 0xff1c
/////////////////////////////////////////////////////////////////////////// """
class IdleRPMDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, idle=XCTypes.PercentageSingleSided(0)):

        self.Idle = idle

        self.PGN = PGNumber.PGNIdleRPMDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Idle=" + str(self.Idle)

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

        

        packer.add(staticCast32(self.Idle.Value), 16)
        
        # 48 bit fill
        packer.add( (1 << 48) - 1, 48 )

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

        
        self.Idle.Value = (unpacker.get(16))
        
        # 48 bit fill
        unpacker.skip(48);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the overall thrust on the boat by appropriately setting the
                steering, reverse, and throttle positions on all engines and waterjets.

                The vessel thrust demand is limited to the manoeuvring thrust envelope intended
                for low speed manoeuvring of the vessel.

                This thrust may be an approximation, may be non-linear, and may require
                calibration of the vessel at commissioning time. Contact your HamiltonJet
                representative for details on the implementation and your vessel.: 0xff12
/////////////////////////////////////////////////////////////////////////// """
class VesselThrustDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, surge=XCTypes.Percentage(0), sway=XCTypes.Percentage(0), yaw=XCTypes.Percentage(0)):

        self.Surge = surge
        self.Sway = sway
        self.Yaw = yaw

        self.PGN = PGNumber.PGNVesselThrustDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Surge=" + str(self.Surge)
                 + " " +
                "Sway=" + str(self.Sway)
                 + " " +
                "Yaw=" + str(self.Yaw)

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

        

        packer.add(staticCast32(self.Surge.Value), 16)
        

        packer.add(staticCast32(self.Sway.Value), 16)
        

        packer.add(staticCast32(self.Yaw.Value), 16)
        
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

        
        self.Surge.Value = (unpacker.get(16))
        
        self.Sway.Value = (unpacker.get(16))
        
        self.Yaw.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the gear on a transmission. The gear may not change if the interlocks are present.: 0xff13
/////////////////////////////////////////////////////////////////////////// """
class TransmissionDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), position=XCTypes.TransmissionGear(0)):

        self.Target = target
        self.Position = position

        self.PGN = PGNumber.PGNTransmissionDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Position=" + str(self.Position)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Position), 4)
        
        # 52 bit fill
        packer.add( (1 << 52) - 1, 52 )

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

        
        self.Target.Value = (unpacker.get(8))
        
        PositionRawValue = (unpacker.get(4))
        try:
            self.Position = XCTypes.TransmissionGear(PositionRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Position and reinterpret it to the correct enum if required.
            self.Position = PositionRawValue
        
        # 52 bit fill
        unpacker.skip(52);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Represents the requested state of transfer and the intended control
                location. Sent by the external controller to take control, lock, and to engage and
                disengage the autopilot.

                An interlock may stop control from transferring. The external system should monitor
                the `Transfer detail` field in the External Control Interface message for the deny
                reason.: 0xff14
/////////////////////////////////////////////////////////////////////////// """
class TransferDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, takecontrol=False, lockcontrol=False, autopilotallowed=False):

        self.TakeControl = takecontrol
        self.LockControl = lockcontrol
        self.AutopilotAllowed = autopilotallowed

        self.PGN = PGNumber.PGNTransferDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "TakeControl=" + str(self.TakeControl)
                 + " " +
                "LockControl=" + str(self.LockControl)
                 + " " +
                "AutopilotAllowed=" + str(self.AutopilotAllowed)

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

        

        packer.add(staticCast32(self.TakeControl), 1)
        

        packer.add(staticCast32(self.LockControl), 1)
        

        packer.add(staticCast32(self.AutopilotAllowed), 1)
        
        # 61 bit fill
        packer.add( (1 << 61) - 1, 61 )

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

        
        self.TakeControl = (unpacker.get(1))
        
        self.LockControl = (unpacker.get(1))
        
        self.AutopilotAllowed = (unpacker.get(1))
        
        # 61 bit fill
        unpacker.skip(61);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Acknowledges an alarm. Sent by the external controller.
                If sent to the global address, acknowledges all alarms of this code and sub code.: 0xff15
/////////////////////////////////////////////////////////////////////////// """
class AlarmAcknowledge:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), code=XCTypes.AlarmCode(0), subcode=XCTypes.AlarmSubcode(0), origin=XCTypes.AlarmOrigin(0)):

        self.Target = target
        self.Code = code
        self.Subcode = subcode
        self.Origin = origin

        self.PGN = PGNumber.PGNAlarmAcknowledge
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Code=" + str(self.Code)
                 + " " +
                "Subcode=" + str(self.Subcode)
                 + " " +
                "Origin=" + str(self.Origin)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Code.Value), 16)
        

        packer.add(staticCast32(self.Subcode.Value), 16)
        

        packer.add(staticCast32(self.Origin.Value), 8)
        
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

        
        self.Target.Value = (unpacker.get(8))
        
        self.Code.Value = (unpacker.get(16))
        
        self.Subcode.Value = (unpacker.get(16))
        
        self.Origin.Value = (unpacker.get(8))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Represents the current state of a control set from a defined operating position.: 0xff3c
/////////////////////////////////////////////////////////////////////////// """
class ControlSetFeedback:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, controlstation=XCTypes.ControlStation(0), operatorposition=XCTypes.OperatorPosition(0), controlset=XCTypes.ControlSet(0), incontrol=False, locked=False, threeaxis=False, position0=XCTypes.PercentageShortish(0), position1=XCTypes.PercentageShortish(0), position2=XCTypes.PercentageShortish(0), position3=XCTypes.PercentageShortish(0), position4=XCTypes.PercentageShortish(0)):

        self.ControlStation = controlstation
        self.OperatorPosition = operatorposition
        self.ControlSet = controlset
        self.InControl = incontrol
        self.Locked = locked
        self.ThreeAxis = threeaxis
        self.Position0 = position0
        self.Position1 = position1
        self.Position2 = position2
        self.Position3 = position3
        self.Position4 = position4

        self.PGN = PGNumber.PGNControlSetFeedback
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlStation=" + str(self.ControlStation)
                 + " " +
                "OperatorPosition=" + str(self.OperatorPosition)
                 + " " +
                "ControlSet=" + str(self.ControlSet)
                 + " " +
                "InControl=" + str(self.InControl)
                 + " " +
                "Locked=" + str(self.Locked)
                 + " " +
                "ThreeAxis=" + str(self.ThreeAxis)
                 + " " +
                "Position0=" + str(self.Position0)
                 + " " +
                "Position1=" + str(self.Position1)
                 + " " +
                "Position2=" + str(self.Position2)
                 + " " +
                "Position3=" + str(self.Position3)
                 + " " +
                "Position4=" + str(self.Position4)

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

        

        packer.add(staticCast32(self.ControlStation.Value), 3)
        

        packer.add(staticCast32(self.OperatorPosition.Value), 3)
        

        packer.add(staticCast32(self.ControlSet.Value), 3)
        

        packer.add(staticCast32(self.InControl), 1)
        

        packer.add(staticCast32(self.Locked), 1)
        

        packer.add(staticCast32(self.ThreeAxis), 1)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )
        

        packer.add(staticCast32(self.Position0.Value), 10)
        

        packer.add(staticCast32(self.Position1.Value), 10)
        

        packer.add(staticCast32(self.Position2.Value), 10)
        

        packer.add(staticCast32(self.Position3.Value), 10)
        

        packer.add(staticCast32(self.Position4.Value), 10)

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

        
        self.ControlStation.Value = (unpacker.get(3))
        
        self.OperatorPosition.Value = (unpacker.get(3))
        
        self.ControlSet.Value = (unpacker.get(3))
        
        self.InControl = (unpacker.get(1))
        
        self.Locked = (unpacker.get(1))
        
        self.ThreeAxis = (unpacker.get(1))
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.Position0.Value = (unpacker.get(10))
        
        self.Position1.Value = (unpacker.get(10))
        
        self.Position2.Value = (unpacker.get(10))
        
        self.Position3.Value = (unpacker.get(10))
        
        self.Position4.Value = (unpacker.get(10))
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message describes the state of the Advanced Control.: 0xff17
/////////////////////////////////////////////////////////////////////////// """
class AdvancedControlStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, advancedcontrolok=False, advancedcontrolmode=XCTypes.AdvancedControlMode(1), sensorstatus=XCTypes.SensorStatus(0), controlstatus=XCTypes.ControlStatus(0), advancedcontroldetail=XCTypes.AdvancedControlDetail(0)):

        self.AdvancedControlOK = advancedcontrolok
        self.AdvancedControlMode = advancedcontrolmode
        self.SensorStatus = sensorstatus
        self.ControlStatus = controlstatus
        self.AdvancedControlDetail = advancedcontroldetail

        self.PGN = PGNumber.PGNAdvancedControlStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "AdvancedControlOK=" + str(self.AdvancedControlOK)
                 + " " +
                "AdvancedControlMode=" + str(self.AdvancedControlMode)
                 + " " +
                "SensorStatus=" + str(self.SensorStatus)
                 + " " +
                "ControlStatus=" + str(self.ControlStatus)
                 + " " +
                "AdvancedControlDetail=" + str(self.AdvancedControlDetail)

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

        

        packer.add(staticCast32(self.AdvancedControlOK), 1)
        
        # 7 bit fill
        packer.add( (1 << 7) - 1, 7 )
        

        packer.add(staticCast32(self.AdvancedControlMode), 8)
        

        packer.add(staticCast32(self.SensorStatus), 8)
        

        packer.add(staticCast32(self.ControlStatus), 8)
        

        packer.add(staticCast32(self.AdvancedControlDetail), 8)
        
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

        
        self.AdvancedControlOK = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        
        AdvancedControlModeRawValue = (unpacker.get(8))
        try:
            self.AdvancedControlMode = XCTypes.AdvancedControlMode(AdvancedControlModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of AdvancedControlMode and reinterpret it to the correct enum if required.
            self.AdvancedControlMode = AdvancedControlModeRawValue
        
        SensorStatusRawValue = (unpacker.get(8))
        try:
            self.SensorStatus = XCTypes.SensorStatus(SensorStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of SensorStatus and reinterpret it to the correct enum if required.
            self.SensorStatus = SensorStatusRawValue
        
        ControlStatusRawValue = (unpacker.get(8))
        try:
            self.ControlStatus = XCTypes.ControlStatus(ControlStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ControlStatus and reinterpret it to the correct enum if required.
            self.ControlStatus = ControlStatusRawValue
        
        AdvancedControlDetailRawValue = (unpacker.get(8))
        try:
            self.AdvancedControlDetail = XCTypes.AdvancedControlDetail(AdvancedControlDetailRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of AdvancedControlDetail and reinterpret it to the correct enum if required.
            self.AdvancedControlDetail = AdvancedControlDetailRawValue
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message outputs the errors in the internal control loop.: 0xff18
/////////////////////////////////////////////////////////////////////////// """
class AdvancedControlErrors:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, errorsurge=XCTypes.ErrorDistance(0), errorsway=XCTypes.ErrorDistance(0), erroryaw=XCTypes.ErrorAngular(0)):

        self.ErrorSurge = errorsurge
        self.ErrorSway = errorsway
        self.ErrorYaw = erroryaw

        self.PGN = PGNumber.PGNAdvancedControlErrors
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ErrorSurge=" + str(self.ErrorSurge)
                 + " " +
                "ErrorSway=" + str(self.ErrorSway)
                 + " " +
                "ErrorYaw=" + str(self.ErrorYaw)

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

        

        packer.add(staticCast32(self.ErrorSurge.Value), 16)
        

        packer.add(staticCast32(self.ErrorSway.Value), 16)
        

        packer.add(staticCast32(self.ErrorYaw.Value), 16)
        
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

        
        self.ErrorSurge.Value = (unpacker.get(16))
        
        self.ErrorSway.Value = (unpacker.get(16))
        
        self.ErrorYaw.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message outputs the dynamic information from the GPS.: 0xff19
/////////////////////////////////////////////////////////////////////////// """
class AdvancedControlGPSDynamics:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, gpsvelocitynorth=XCTypes.Velocity(0), gpsvelocityeast=XCTypes.Velocity(0), gpsheading=XCTypes.Heading(0), gpsrateofturn=XCTypes.RateOfTurn(0)):

        self.GPSVelocityNorth = gpsvelocitynorth
        self.GPSVelocityEast = gpsvelocityeast
        self.GPSHeading = gpsheading
        self.GPSRateOfTurn = gpsrateofturn

        self.PGN = PGNumber.PGNAdvancedControlGPSDynamics
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "GPSVelocityNorth=" + str(self.GPSVelocityNorth)
                 + " " +
                "GPSVelocityEast=" + str(self.GPSVelocityEast)
                 + " " +
                "GPSHeading=" + str(self.GPSHeading)
                 + " " +
                "GPSRateOfTurn=" + str(self.GPSRateOfTurn)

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

        

        packer.add(staticCast32(self.GPSVelocityNorth.Value), 16)
        

        packer.add(staticCast32(self.GPSVelocityEast.Value), 16)
        

        packer.add(staticCast32(self.GPSHeading.Value), 16)
        

        packer.add(staticCast32(self.GPSRateOfTurn.Value), 16)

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

        
        self.GPSVelocityNorth.Value = (unpacker.get(16))
        
        self.GPSVelocityEast.Value = (unpacker.get(16))
        
        self.GPSHeading.Value = (unpacker.get(16))
        
        self.GPSRateOfTurn.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message outputs the information from the GPS.: 0xff1a
/////////////////////////////////////////////////////////////////////////// """
class AdvancedControlGPSPositionAndAccuracy:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, gpslatitudedegrees=XCTypes.LatitudeDegrees(0), gpslatitudefraction=XCTypes.FractionOfADegree(0), gpslongitudedegrees=XCTypes.LongitudeDegrees(0), gpslongitudefraction=XCTypes.FractionOfADegree(0), gpsnumberofsatellites=XCTypes.Satellites(0), gpshdop=XCTypes.HDOP(0)):

        self.GPSLatitudeDegrees = gpslatitudedegrees
        self.GPSLatitudeFraction = gpslatitudefraction
        self.GPSLongitudeDegrees = gpslongitudedegrees
        self.GPSLongitudeFraction = gpslongitudefraction
        self.GPSNumberOfSatellites = gpsnumberofsatellites
        self.GPSHDOP = gpshdop

        self.PGN = PGNumber.PGNAdvancedControlGPSPositionAndAccuracy
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "GPSLatitudeDegrees=" + str(self.GPSLatitudeDegrees)
                 + " " +
                "GPSLatitudeFraction=" + str(self.GPSLatitudeFraction)
                 + " " +
                "GPSLongitudeDegrees=" + str(self.GPSLongitudeDegrees)
                 + " " +
                "GPSLongitudeFraction=" + str(self.GPSLongitudeFraction)
                 + " " +
                "GPSNumberOfSatellites=" + str(self.GPSNumberOfSatellites)
                 + " " +
                "GPSHDOP=" + str(self.GPSHDOP)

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

        

        packer.add(staticCast32(self.GPSLatitudeDegrees.Value), 8)
        

        packer.add(staticCast32(self.GPSLatitudeFraction.Value), 32)
        

        packer.add(staticCast32(self.GPSLongitudeDegrees.Value), 16)
        

        packer.add(staticCast32(self.GPSLongitudeFraction.Value), 32)
        

        packer.add(staticCast32(self.GPSNumberOfSatellites.Value), 8)
        

        packer.add(staticCast32(self.GPSHDOP.Value), 8)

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

        
        self.GPSLatitudeDegrees.Value = (unpacker.get(8))
        
        self.GPSLatitudeFraction.Value = (unpacker.get(32))
        
        self.GPSLongitudeDegrees.Value = (unpacker.get(16))
        
        self.GPSLongitudeFraction.Value = (unpacker.get(32))
        
        self.GPSNumberOfSatellites.Value = (unpacker.get(8))
        
        self.GPSHDOP.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Enable Advanced Control modes.: 0xff1b
/////////////////////////////////////////////////////////////////////////// """
class AdvancedControlDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, enablestationkeeping=False, enablevirtualanchor=False):

        self.EnableStationKeeping = enablestationkeeping
        self.EnableVirtualAnchor = enablevirtualanchor

        self.PGN = PGNumber.PGNAdvancedControlDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EnableStationKeeping=" + str(self.EnableStationKeeping)
                 + " " +
                "EnableVirtualAnchor=" + str(self.EnableVirtualAnchor)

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

        

        packer.add(staticCast32(self.EnableStationKeeping), 1)
        

        packer.add(staticCast32(self.EnableVirtualAnchor), 1)
        
        # 62 bit fill
        packer.add( (1 << 62) - 1, 62 )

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

        
        self.EnableStationKeeping = (unpacker.get(1))
        
        self.EnableVirtualAnchor = (unpacker.get(1))
        
        # 62 bit fill
        unpacker.skip(62);
        return True


""" ///////////////////////////////////////////////////////////////////////////
This message outputs the information from the vessel controller.: 0xff25
/////////////////////////////////////////////////////////////////////////// """
class VesselHeadingAndVelocityStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, heading=XCTypes.Heading(0), velocity=XCTypes.Velocity(0), rateofturn=XCTypes.RateOfTurn(0)):

        self.Heading = heading
        self.Velocity = velocity
        self.RateOfTurn = rateofturn

        self.PGN = PGNumber.PGNVesselHeadingAndVelocityStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Heading=" + str(self.Heading)
                 + " " +
                "Velocity=" + str(self.Velocity)
                 + " " +
                "RateOfTurn=" + str(self.RateOfTurn)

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

        

        packer.add(staticCast32(self.Heading.Value), 16)
        

        packer.add(staticCast32(self.Velocity.Value), 16)
        

        packer.add(staticCast32(self.RateOfTurn.Value), 16)
        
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

        
        self.Heading.Value = (unpacker.get(16))
        
        self.Velocity.Value = (unpacker.get(16))
        
        self.RateOfTurn.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the vessel heading and velocity demand.: 0xff39
/////////////////////////////////////////////////////////////////////////// """
class VesselHeadingAndVelocityDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, heading=XCTypes.Heading(0), velocity=XCTypes.Velocity(0), maximumrateofturn=XCTypes.MaximumRateOfTurn(0), maximumsurgeacceleration=XCTypes.MaximumAcceleration(0)):

        self.Heading = heading
        self.Velocity = velocity
        self.MaximumRateOfTurn = maximumrateofturn
        self.MaximumSurgeAcceleration = maximumsurgeacceleration

        self.PGN = PGNumber.PGNVesselHeadingAndVelocityDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Heading=" + str(self.Heading)
                 + " " +
                "Velocity=" + str(self.Velocity)
                 + " " +
                "MaximumRateOfTurn=" + str(self.MaximumRateOfTurn)
                 + " " +
                "MaximumSurgeAcceleration=" + str(self.MaximumSurgeAcceleration)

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

        

        packer.add(staticCast32(self.Heading.Value), 16)
        

        packer.add(staticCast32(self.Velocity.Value), 16)
        

        packer.add(staticCast32(self.MaximumRateOfTurn.Value), 8)
        

        packer.add(staticCast32(self.MaximumSurgeAcceleration.Value), 8)
        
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

        
        self.Heading.Value = (unpacker.get(16))
        
        self.Velocity.Value = (unpacker.get(16))
        
        self.MaximumRateOfTurn.Value = (unpacker.get(8))
        
        self.MaximumSurgeAcceleration.Value = (unpacker.get(8))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the vessel heading and surge thrust demand.: 0xff3a
/////////////////////////////////////////////////////////////////////////// """
class VesselHeadingAndSurgeThrustDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, heading=XCTypes.Heading(0), surgethrust=XCTypes.Percentage(0), maximumrateofturn=XCTypes.MaximumRateOfTurn(0)):

        self.Heading = heading
        self.SurgeThrust = surgethrust
        self.MaximumRateOfTurn = maximumrateofturn

        self.PGN = PGNumber.PGNVesselHeadingAndSurgeThrustDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Heading=" + str(self.Heading)
                 + " " +
                "SurgeThrust=" + str(self.SurgeThrust)
                 + " " +
                "MaximumRateOfTurn=" + str(self.MaximumRateOfTurn)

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

        

        packer.add(staticCast32(self.Heading.Value), 16)
        

        packer.add(staticCast32(self.SurgeThrust.Value), 16)
        

        packer.add(staticCast32(self.MaximumRateOfTurn.Value), 8)
        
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

        
        self.Heading.Value = (unpacker.get(16))
        
        self.SurgeThrust.Value = (unpacker.get(16))
        
        self.MaximumRateOfTurn.Value = (unpacker.get(8))
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Controls the vessel velocity and yaw thrust demand.: 0xff3b
/////////////////////////////////////////////////////////////////////////// """
class VesselYawThrustAndVelocityDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, yawthrust=XCTypes.Percentage(0), velocity=XCTypes.Velocity(0), maximumsurgeacceleration=XCTypes.MaximumAcceleration(0)):

        self.YawThrust = yawthrust
        self.Velocity = velocity
        self.MaximumSurgeAcceleration = maximumsurgeacceleration

        self.PGN = PGNumber.PGNVesselYawThrustAndVelocityDemand
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "YawThrust=" + str(self.YawThrust)
                 + " " +
                "Velocity=" + str(self.Velocity)
                 + " " +
                "MaximumSurgeAcceleration=" + str(self.MaximumSurgeAcceleration)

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

        

        packer.add(staticCast32(self.YawThrust.Value), 16)
        

        packer.add(staticCast32(self.Velocity.Value), 16)
        

        packer.add(staticCast32(self.MaximumSurgeAcceleration.Value), 8)
        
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

        
        self.YawThrust.Value = (unpacker.get(16))
        
        self.Velocity.Value = (unpacker.get(16))
        
        self.MaximumSurgeAcceleration.Value = (unpacker.get(8))
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Demands for the mode and RPM specific electric machine.: 0xff3d
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), operatingmode=XCTypes.ElectricMachineMode(0), rpm=XCTypes.RPMBipolar(0)):

        self.Location = location
        self.OperatingMode = operatingmode
        self.RPM = rpm

        self.PGN = PGNumber.PGNElectricMachineDemand
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "OperatingMode=" + str(self.OperatingMode)
                 + " " +
                "RPM=" + str(self.RPM)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast32(self.OperatingMode), 3)
        
        # 5 bit fill
        packer.add( (1 << 5) - 1, 5 )
        

        packer.add(staticCast32(self.RPM.Value), 16)
        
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

        
        self.Location.Value = (unpacker.get(8))
        
        OperatingModeRawValue = (unpacker.get(3))
        try:
            self.OperatingMode = XCTypes.ElectricMachineMode(OperatingModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OperatingMode and reinterpret it to the correct enum if required.
            self.OperatingMode = OperatingModeRawValue
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.RPM.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Feedback for a specific electric machine.: 0xff3e
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineFeedback:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), operatingmode=XCTypes.ElectricMachineMode(0), gearboxinterlock=False, electricmodeavailable=False, generationmodeavailable=False, rpmcontrolisok=False, powerisok=False, rpm=XCTypes.RPMBipolar(0), power=XCTypes.PowerBipolar(0), torque=XCTypes.TorqueBipolar(0)):

        self.Location = location
        self.OperatingMode = operatingmode
        self.GearboxInterlock = gearboxinterlock
        self.ElectricModeAvailable = electricmodeavailable
        self.GenerationModeAvailable = generationmodeavailable
        self.RPMControlIsOK = rpmcontrolisok
        self.PowerIsOK = powerisok
        self.RPM = rpm
        self.Power = power
        self.Torque = torque

        self.PGN = PGNumber.PGNElectricMachineFeedback
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "OperatingMode=" + str(self.OperatingMode)
                 + " " +
                "GearboxInterlock=" + str(self.GearboxInterlock)
                 + " " +
                "ElectricModeAvailable=" + str(self.ElectricModeAvailable)
                 + " " +
                "GenerationModeAvailable=" + str(self.GenerationModeAvailable)
                 + " " +
                "RPMControlIsOK=" + str(self.RPMControlIsOK)
                 + " " +
                "PowerIsOK=" + str(self.PowerIsOK)
                 + " " +
                "RPM=" + str(self.RPM)
                 + " " +
                "Power=" + str(self.Power)
                 + " " +
                "Torque=" + str(self.Torque)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast32(self.OperatingMode), 3)
        

        packer.add(staticCast32(self.GearboxInterlock), 1)
        

        packer.add(staticCast32(self.ElectricModeAvailable), 1)
        

        packer.add(staticCast32(self.GenerationModeAvailable), 1)
        

        packer.add(staticCast32(self.RPMControlIsOK), 1)
        

        packer.add(staticCast32(self.PowerIsOK), 1)
        

        packer.add(staticCast32(self.RPM.Value), 16)
        

        packer.add(staticCast32(self.Power.Value), 16)
        

        packer.add(staticCast32(self.Torque.Value), 16)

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

        
        self.Location.Value = (unpacker.get(8))
        
        OperatingModeRawValue = (unpacker.get(3))
        try:
            self.OperatingMode = XCTypes.ElectricMachineMode(OperatingModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of OperatingMode and reinterpret it to the correct enum if required.
            self.OperatingMode = OperatingModeRawValue
        
        self.GearboxInterlock = (unpacker.get(1))
        
        self.ElectricModeAvailable = (unpacker.get(1))
        
        self.GenerationModeAvailable = (unpacker.get(1))
        
        self.RPMControlIsOK = (unpacker.get(1))
        
        self.PowerIsOK = (unpacker.get(1))
        
        self.RPM.Value = (unpacker.get(16))
        
        self.Power.Value = (unpacker.get(16))
        
        self.Torque.Value = signExtend(unpacker.get(16), 16)
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff3f
/////////////////////////////////////////////////////////////////////////// """
class ElectricalSystemFaults:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), faults=0):

        self.Location = location
        self.Faults = faults

        self.PGN = PGNumber.PGNElectricalSystemFaults
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "Faults=" + str(self.Faults)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast64(self.Faults), 56)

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

        
        self.Location.Value = (unpacker.get(8))
        
        self.Faults = (unpacker.get(56))
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff40
/////////////////////////////////////////////////////////////////////////// """
class ElectricPropulsionFaults:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), faults=0):

        self.Location = location
        self.Faults = faults

        self.PGN = PGNumber.PGNElectricPropulsionFaults
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "Faults=" + str(self.Faults)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast64(self.Faults), 56)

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

        
        self.Location.Value = (unpacker.get(8))
        
        self.Faults = (unpacker.get(56))
        return True


""" ///////////////////////////////////////////////////////////////////////////
: 0xff41
/////////////////////////////////////////////////////////////////////////// """
class EnergyStorageSystemStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), stateofcharge=XCTypes.PercentageShort(0), dischargepower=XCTypes.PowerBipolar(0), status=XCTypes.EnergyStorageSystemStatus(0)):

        self.Location = location
        self.StateOfCharge = stateofcharge
        self.DischargePower = dischargepower
        self.Status = status

        self.PGN = PGNumber.PGNEnergyStorageSystemStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "StateOfCharge=" + str(self.StateOfCharge)
                 + " " +
                "DischargePower=" + str(self.DischargePower)
                 + " " +
                "Status=" + str(self.Status)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast32(self.StateOfCharge.Value), 8)
        

        packer.add(staticCast32(self.DischargePower.Value), 16)
        

        packer.add(staticCast32(self.Status), 4)
        
        # 28 bit fill
        packer.add( (1 << 28) - 1, 28 )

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

        
        self.Location.Value = (unpacker.get(8))
        
        self.StateOfCharge.Value = (unpacker.get(8))
        
        self.DischargePower.Value = (unpacker.get(16))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.EnergyStorageSystemStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        # 28 bit fill
        unpacker.skip(28);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Demands for the mode and RPM specific electric machine.: 0xff42
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineDemandFlagBased:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), ptimoderequest=False, ptomoderequest=False, ptimodestop=False, ptomodestop=False, resetfaultssequence=0, rpm=XCTypes.RPMBipolar(0)):

        self.Location = location
        self.PTIModeRequest = ptimoderequest
        self.PTOModeRequest = ptomoderequest
        self.PTIModeStop = ptimodestop
        self.PTOModeStop = ptomodestop
        self.ResetFaultsSequence = resetfaultssequence
        self.RPM = rpm

        self.PGN = PGNumber.PGNElectricMachineDemandFlagBased
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "PTIModeRequest=" + str(self.PTIModeRequest)
                 + " " +
                "PTOModeRequest=" + str(self.PTOModeRequest)
                 + " " +
                "PTIModeStop=" + str(self.PTIModeStop)
                 + " " +
                "PTOModeStop=" + str(self.PTOModeStop)
                 + " " +
                "ResetFaultsSequence=" + str(self.ResetFaultsSequence)
                 + " " +
                "RPM=" + str(self.RPM)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast32(self.PTIModeRequest), 1)
        

        packer.add(staticCast32(self.PTOModeRequest), 1)
        

        packer.add(staticCast32(self.PTIModeStop), 1)
        

        packer.add(staticCast32(self.PTOModeStop), 1)
        

        packer.add(staticCast32(self.ResetFaultsSequence), 2)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )
        

        packer.add(staticCast32(self.RPM.Value), 16)
        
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

        
        self.Location.Value = (unpacker.get(8))
        
        self.PTIModeRequest = (unpacker.get(1))
        
        self.PTOModeRequest = (unpacker.get(1))
        
        self.PTIModeStop = (unpacker.get(1))
        
        self.PTOModeStop = (unpacker.get(1))
        
        self.ResetFaultsSequence = (unpacker.get(2))
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.RPM.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Feedback for a specific electric machine.: 0xff43
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineFeedbackFlagBased:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, location=XCTypes.Address(0), ptimodeactive=False, ptomodeactive=False, ptimodeavailable=False, ptomodeavailable=False, rpm=XCTypes.RPMBipolar(0)):

        self.Location = location
        self.PTIModeActive = ptimodeactive
        self.PTOModeActive = ptomodeactive
        self.PTIModeAvailable = ptimodeavailable
        self.PTOModeAvailable = ptomodeavailable
        self.RPM = rpm

        self.PGN = PGNumber.PGNElectricMachineFeedbackFlagBased
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Location=" + str(self.Location)
                 + " " +
                "PTIModeActive=" + str(self.PTIModeActive)
                 + " " +
                "PTOModeActive=" + str(self.PTOModeActive)
                 + " " +
                "PTIModeAvailable=" + str(self.PTIModeAvailable)
                 + " " +
                "PTOModeAvailable=" + str(self.PTOModeAvailable)
                 + " " +
                "RPM=" + str(self.RPM)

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

        

        packer.add(staticCast32(self.Location.Value), 8)
        

        packer.add(staticCast32(self.PTIModeActive), 1)
        

        packer.add(staticCast32(self.PTOModeActive), 1)
        

        packer.add(staticCast32(self.PTIModeAvailable), 1)
        

        packer.add(staticCast32(self.PTOModeAvailable), 1)
        
        # 4 bit fill
        packer.add( (1 << 4) - 1, 4 )
        

        packer.add(staticCast32(self.RPM.Value), 16)
        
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

        
        self.Location.Value = (unpacker.get(8))
        
        self.PTIModeActive = (unpacker.get(1))
        
        self.PTOModeActive = (unpacker.get(1))
        
        self.PTIModeAvailable = (unpacker.get(1))
        
        self.PTOModeAvailable = (unpacker.get(1))
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.RPM.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the status of an electrical system's DC-Link. This is reported for each DC-Link on the vessel,
                which can be maximum of one per electrical system.: 0xff44
/////////////////////////////////////////////////////////////////////////// """
class DCLinkStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, status=XCTypes.OperationalStatus(0), voltage=None, hasfault=False, insulationfault=XCTypes.Discrete(0), busfault=False):

        self.Status = status
        self.Voltage = voltage
        self.HasFault = hasfault
        self.InsulationFault = insulationfault
        self.BusFault = busfault

        self.PGN = PGNumber.PGNDCLinkStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Status=" + str(self.Status)
                 + " " +
                "Voltage=" + str(self.Voltage)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InsulationFault=" + str(self.InsulationFault)
                 + " " +
                "BusFault=" + str(self.BusFault)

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

        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.Voltage), 14)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InsulationFault), 2)
        

        packer.add(staticCast32(self.BusFault), 1)
        
        # 42 bit fill
        packer.add( (1 << 42) - 1, 42 )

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

        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.Voltage = (unpacker.get(14))
        
        self.HasFault = (unpacker.get(1))
        
        InsulationFaultRawValue = (unpacker.get(2))
        try:
            self.InsulationFault = XCTypes.Discrete(InsulationFaultRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of InsulationFault and reinterpret it to the correct enum if required.
            self.InsulationFault = InsulationFaultRawValue
        
        self.BusFault = (unpacker.get(1))
        
        # 42 bit fill
        unpacker.skip(42);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the overall operational status of a Genset (Generator Set), output loading, and faults.
                The Genset instance within the electrical system is specified in the "Genset" field.: 0xff45
/////////////////////////////////////////////////////////////////////////// """
class GensetStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, genset=XCTypes.Genset(0), status=XCTypes.GensetStatus(0), hasfault=False, inlocal=False, loadpercentage=None, power=None, torque=None, warmupinprogress=False):

        self.Genset = genset
        self.Status = status
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.LoadPercentage = loadpercentage
        self.Power = power
        self.Torque = torque
        self.WarmUpInProgress = warmupinprogress

        self.PGN = PGNumber.PGNGensetStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Genset=" + str(self.Genset)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "LoadPercentage=" + str(self.LoadPercentage)
                 + " " +
                "Power=" + str(self.Power)
                 + " " +
                "Torque=" + str(self.Torque)
                 + " " +
                "WarmUpInProgress=" + str(self.WarmUpInProgress)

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

        

        packer.add(staticCast32(self.Genset.Value), 4)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.LoadPercentage), 10)
        

        packer.add(staticCast32(self.Power), 18)
        

        packer.add(staticCast32(self.Torque), 18)
        

        packer.add(staticCast32(self.WarmUpInProgress), 1)
        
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

        
        self.Genset.Value = (unpacker.get(4))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.GensetStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.LoadPercentage = (unpacker.get(10))
        
        self.Power = (unpacker.get(18))
        
        self.Torque = (unpacker.get(18))
        
        self.WarmUpInProgress = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of a Genset's engine, its speed, and faults.: 0xff46
/////////////////////////////////////////////////////////////////////////// """
class GensetEngineStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, genset=XCTypes.Genset(0), enginestatus=XCTypes.OperationalStatus(0), hasfault=False, inlocal=False, rpm=XCTypes.RPM(0)):

        self.Genset = genset
        self.EngineStatus = enginestatus
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.RPM = rpm

        self.PGN = PGNumber.PGNGensetEngineStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Genset=" + str(self.Genset)
                 + " " +
                "EngineStatus=" + str(self.EngineStatus)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "RPM=" + str(self.RPM)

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

        

        packer.add(staticCast32(self.Genset.Value), 4)
        

        packer.add(staticCast32(self.EngineStatus), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.RPM.Value), 16)
        
        # 38 bit fill
        packer.add( (1 << 38) - 1, 38 )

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

        
        self.Genset.Value = (unpacker.get(4))
        
        EngineStatusRawValue = (unpacker.get(4))
        try:
            self.EngineStatus = XCTypes.OperationalStatus(EngineStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EngineStatus and reinterpret it to the correct enum if required.
            self.EngineStatus = EngineStatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.RPM.Value = (unpacker.get(16))
        
        # 38 bit fill
        unpacker.skip(38);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of a Genset's electric machine, its fault status, and temperatures.: 0xff47
/////////////////////////////////////////////////////////////////////////// """
class GensetElectricMachineStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, genset=XCTypes.Genset(0), status=XCTypes.OperationalStatus(0), hasfault=False, uwindingtemperature=None, vwindingtemperature=None, wwindingtemperature=None, dbearingtemperature=None, nbearingtemperature=None):

        self.Genset = genset
        self.Status = status
        self.HasFault = hasfault
        self.UWindingTemperature = uwindingtemperature
        self.VWindingTemperature = vwindingtemperature
        self.WWindingTemperature = wwindingtemperature
        self.DBearingTemperature = dbearingtemperature
        self.NBearingTemperature = nbearingtemperature

        self.PGN = PGNumber.PGNGensetElectricMachineStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Genset=" + str(self.Genset)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "UWindingTemperature=" + str(self.UWindingTemperature)
                 + " " +
                "VWindingTemperature=" + str(self.VWindingTemperature)
                 + " " +
                "WWindingTemperature=" + str(self.WWindingTemperature)
                 + " " +
                "DBearingTemperature=" + str(self.DBearingTemperature)
                 + " " +
                "NBearingTemperature=" + str(self.NBearingTemperature)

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

        

        packer.add(staticCast32(self.Genset.Value), 4)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.UWindingTemperature), 10)
        

        packer.add(staticCast32(self.VWindingTemperature), 10)
        

        packer.add(staticCast32(self.WWindingTemperature), 10)
        

        packer.add(staticCast32(self.DBearingTemperature), 10)
        

        packer.add(staticCast32(self.NBearingTemperature), 10)
        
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

        
        self.Genset.Value = (unpacker.get(4))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.UWindingTemperature = (unpacker.get(10))
        
        self.VWindingTemperature = (unpacker.get(10))
        
        self.WWindingTemperature = (unpacker.get(10))
        
        self.DBearingTemperature = (unpacker.get(10))
        
        self.NBearingTemperature = (unpacker.get(10))
        
        # 5 bit fill
        unpacker.skip(5);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of an electrical system's Battery System, its fault status, and state of charge.: 0xff48
/////////////////////////////////////////////////////////////////////////// """
class BatterySystemStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, status=XCTypes.OperationalStatus(0), hasfault=False, inlocal=False, stateofcharge=XCTypes.PercentageShort(0), chargelevel=XCTypes.BatteryChargeLevel(0), packvoltage=XCTypes.Voltage(0), current=XCTypes.CurrentBipolarUltraHigh(0), availableenergy=XCTypes.EnergyShortish(0)):

        self.Status = status
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.StateOfCharge = stateofcharge
        self.ChargeLevel = chargelevel
        self.PackVoltage = packvoltage
        self.Current = current
        self.AvailableEnergy = availableenergy

        self.PGN = PGNumber.PGNBatterySystemStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "StateOfCharge=" + str(self.StateOfCharge)
                 + " " +
                "ChargeLevel=" + str(self.ChargeLevel)
                 + " " +
                "PackVoltage=" + str(self.PackVoltage)
                 + " " +
                "Current=" + str(self.Current)
                 + " " +
                "AvailableEnergy=" + str(self.AvailableEnergy)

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

        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.StateOfCharge.Value), 8)
        

        packer.add(staticCast32(self.ChargeLevel), 4)
        

        packer.add(staticCast32(self.PackVoltage.Value), 16)
        

        packer.add(staticCast32(self.Current.Value), 16)
        

        packer.add(staticCast32(self.AvailableEnergy.Value), 14)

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

        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.StateOfCharge.Value = (unpacker.get(8))
        
        ChargeLevelRawValue = (unpacker.get(4))
        try:
            self.ChargeLevel = XCTypes.BatteryChargeLevel(ChargeLevelRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ChargeLevel and reinterpret it to the correct enum if required.
            self.ChargeLevel = ChargeLevelRawValue
        
        self.PackVoltage.Value = (unpacker.get(16))
        
        self.Current.Value = signExtend(unpacker.get(16), 16)
        
        self.AvailableEnergy.Value = (unpacker.get(14))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the power of a Battery System, and also its available charge and discharge powers.: 0xff49
/////////////////////////////////////////////////////////////////////////// """
class BatterySystemPowerStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, power=XCTypes.PowerBipolar(0), powerpercentage=XCTypes.PercentageShort(0), availabledischargepower=XCTypes.PowerBipolar(0), availablechargepower=XCTypes.PowerBipolar(0)):

        self.Power = power
        self.PowerPercentage = powerpercentage
        self.AvailableDischargePower = availabledischargepower
        self.AvailableChargePower = availablechargepower

        self.PGN = PGNumber.PGNBatterySystemPowerStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Power=" + str(self.Power)
                 + " " +
                "PowerPercentage=" + str(self.PowerPercentage)
                 + " " +
                "AvailableDischargePower=" + str(self.AvailableDischargePower)
                 + " " +
                "AvailableChargePower=" + str(self.AvailableChargePower)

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

        

        packer.add(staticCast32(self.Power.Value), 16)
        

        packer.add(staticCast32(self.PowerPercentage.Value), 8)
        

        packer.add(staticCast32(self.AvailableDischargePower.Value), 16)
        

        packer.add(staticCast32(self.AvailableChargePower.Value), 16)
        
        # 8 bit fill
        packer.add( (1 << 8) - 1, 8 )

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

        
        self.Power.Value = (unpacker.get(16))
        
        self.PowerPercentage.Value = (unpacker.get(8))
        
        self.AvailableDischargePower.Value = (unpacker.get(16))
        
        self.AvailableChargePower.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the temperature and humidity of a Battery System's environment, i.e., the battery space.: 0xff4a
/////////////////////////////////////////////////////////////////////////// """
class BatterySystemEnvironmentStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ambienttemperature=None, ambienthumidity=None):

        self.AmbientTemperature = ambienttemperature
        self.AmbientHumidity = ambienthumidity

        self.PGN = PGNumber.PGNBatterySystemEnvironmentStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "AmbientTemperature=" + str(self.AmbientTemperature)
                 + " " +
                "AmbientHumidity=" + str(self.AmbientHumidity)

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

        

        packer.add(staticCast32(self.AmbientTemperature), 10)
        

        packer.add(staticCast32(self.AmbientHumidity), 10)
        
        # 44 bit fill
        packer.add( (1 << 44) - 1, 44 )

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

        
        self.AmbientTemperature = (unpacker.get(10))
        
        self.AmbientHumidity = (unpacker.get(10))
        
        # 44 bit fill
        unpacker.skip(44);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports a Battery String Group's operational status, fault status, and electrical status.
                A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
                to connect to the DC-Link.: 0xff4b
/////////////////////////////////////////////////////////////////////////// """
class BatteryStringGroupStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystringgroup=XCTypes.BatteryStringGroup(0), status=XCTypes.BatteryStringGroupStatus(0), hasfault=False, inlocal=False, power=None, batterybusvoltage=None, current=None):

        self.BatteryStringGroup = batterystringgroup
        self.Status = status
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.Power = power
        self.BatteryBusVoltage = batterybusvoltage
        self.Current = current

        self.PGN = PGNumber.PGNBatteryStringGroupStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryStringGroup=" + str(self.BatteryStringGroup)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "Power=" + str(self.Power)
                 + " " +
                "BatteryBusVoltage=" + str(self.BatteryBusVoltage)
                 + " " +
                "Current=" + str(self.Current)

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

        

        packer.add(staticCast32(self.BatteryStringGroup.Value), 5)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.Power), 18)
        

        packer.add(staticCast32(self.BatteryBusVoltage), 14)
        

        packer.add(staticCast32(self.Current), 16)
        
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

        
        self.BatteryStringGroup.Value = (unpacker.get(5))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.BatteryStringGroupStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.Power = (unpacker.get(18))
        
        self.BatteryBusVoltage = (unpacker.get(14))
        
        self.Current = (unpacker.get(16))
        
        # 5 bit fill
        unpacker.skip(5);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the status of the filter attached to the Battery String Group's DC/DC converter.
                A Battery String Group's filter typically contains 3 physical windings, named U, V, and W. These are
                reported in the associated fields.
                A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
                to connect to the DC-Link.: 0xff4c
/////////////////////////////////////////////////////////////////////////// """
class BatteryStringGroupFilterStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystringgroup=XCTypes.BatteryStringGroup(0), hasfault=False, uwindingtemperature=None, vwindingtemperature=None, wwindingtemperature=None):

        self.BatteryStringGroup = batterystringgroup
        self.HasFault = hasfault
        self.UWindingTemperature = uwindingtemperature
        self.VWindingTemperature = vwindingtemperature
        self.WWindingTemperature = wwindingtemperature

        self.PGN = PGNumber.PGNBatteryStringGroupFilterStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryStringGroup=" + str(self.BatteryStringGroup)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "UWindingTemperature=" + str(self.UWindingTemperature)
                 + " " +
                "VWindingTemperature=" + str(self.VWindingTemperature)
                 + " " +
                "WWindingTemperature=" + str(self.WWindingTemperature)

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

        

        packer.add(staticCast32(self.BatteryStringGroup.Value), 5)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.UWindingTemperature), 10)
        

        packer.add(staticCast32(self.VWindingTemperature), 10)
        

        packer.add(staticCast32(self.WWindingTemperature), 10)
        
        # 28 bit fill
        packer.add( (1 << 28) - 1, 28 )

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

        
        self.BatteryStringGroup.Value = (unpacker.get(5))
        
        self.HasFault = (unpacker.get(1))
        
        self.UWindingTemperature = (unpacker.get(10))
        
        self.VWindingTemperature = (unpacker.get(10))
        
        self.WWindingTemperature = (unpacker.get(10))
        
        # 28 bit fill
        unpacker.skip(28);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the status of a Battery String including: operational status, disconnector state, fault status,
                local control status, state of charge, and cell balancing state.: 0xff4d
/////////////////////////////////////////////////////////////////////////// """
class BatteryStringStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystring=XCTypes.BatteryString(0), status=XCTypes.OperationalStatus(0), disconnectorstate=XCTypes.Discrete(0), stringhasfault=False, disconnectorhasfault=False, inlocal=False, stateofcharge=XCTypes.PercentageShort(0), chargelevel=XCTypes.BatteryChargeLevel(0), absolutestateofcharge=XCTypes.PercentageShort(0), stateofhealth=XCTypes.PercentageShort(0)):

        self.BatteryString = batterystring
        self.Status = status
        self.DisconnectorState = disconnectorstate
        self.StringHasFault = stringhasfault
        self.DisconnectorHasFault = disconnectorhasfault
        self.InLocal = inlocal
        self.StateOfCharge = stateofcharge
        self.ChargeLevel = chargelevel
        self.AbsoluteStateOfCharge = absolutestateofcharge
        self.StateOfHealth = stateofhealth

        self.PGN = PGNumber.PGNBatteryStringStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryString=" + str(self.BatteryString)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "DisconnectorState=" + str(self.DisconnectorState)
                 + " " +
                "StringHasFault=" + str(self.StringHasFault)
                 + " " +
                "DisconnectorHasFault=" + str(self.DisconnectorHasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "StateOfCharge=" + str(self.StateOfCharge)
                 + " " +
                "ChargeLevel=" + str(self.ChargeLevel)
                 + " " +
                "AbsoluteStateOfCharge=" + str(self.AbsoluteStateOfCharge)
                 + " " +
                "StateOfHealth=" + str(self.StateOfHealth)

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

        

        packer.add(staticCast32(self.BatteryString.Value), 8)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.DisconnectorState), 2)
        

        packer.add(staticCast32(self.StringHasFault), 1)
        

        packer.add(staticCast32(self.DisconnectorHasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.StateOfCharge.Value), 8)
        

        packer.add(staticCast32(self.ChargeLevel), 4)
        

        packer.add(staticCast32(self.AbsoluteStateOfCharge.Value), 8)
        

        packer.add(staticCast32(self.StateOfHealth.Value), 8)
        
        # 19 bit fill
        packer.add( (1 << 19) - 1, 19 )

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

        
        self.BatteryString.Value = (unpacker.get(8))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        DisconnectorStateRawValue = (unpacker.get(2))
        try:
            self.DisconnectorState = XCTypes.Discrete(DisconnectorStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of DisconnectorState and reinterpret it to the correct enum if required.
            self.DisconnectorState = DisconnectorStateRawValue
        
        self.StringHasFault = (unpacker.get(1))
        
        self.DisconnectorHasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.StateOfCharge.Value = (unpacker.get(8))
        
        ChargeLevelRawValue = (unpacker.get(4))
        try:
            self.ChargeLevel = XCTypes.BatteryChargeLevel(ChargeLevelRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ChargeLevel and reinterpret it to the correct enum if required.
            self.ChargeLevel = ChargeLevelRawValue
        
        self.AbsoluteStateOfCharge.Value = (unpacker.get(8))
        
        self.StateOfHealth.Value = (unpacker.get(8))
        
        # 19 bit fill
        unpacker.skip(19);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the electrical status of a Battery String including: Voltage, Current, and Power.: 0xff4e
/////////////////////////////////////////////////////////////////////////// """
class BatteryStringElectricalStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystring=XCTypes.BatteryString(0), voltage=None, current=XCTypes.CurrentBipolarUltraHigh(0), power=XCTypes.PowerBipolar(0)):

        self.BatteryString = batterystring
        self.Voltage = voltage
        self.Current = current
        self.Power = power

        self.PGN = PGNumber.PGNBatteryStringElectricalStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryString=" + str(self.BatteryString)
                 + " " +
                "Voltage=" + str(self.Voltage)
                 + " " +
                "Current=" + str(self.Current)
                 + " " +
                "Power=" + str(self.Power)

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

        

        packer.add(staticCast32(self.BatteryString.Value), 8)
        

        packer.add(staticCast32(self.Voltage), 14)
        

        packer.add(staticCast32(self.Current.Value), 16)
        

        packer.add(staticCast32(self.Power.Value), 16)
        
        # 10 bit fill
        packer.add( (1 << 10) - 1, 10 )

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

        
        self.BatteryString.Value = (unpacker.get(8))
        
        self.Voltage = (unpacker.get(14))
        
        self.Current.Value = signExtend(unpacker.get(16), 16)
        
        self.Power.Value = (unpacker.get(16))
        
        # 10 bit fill
        unpacker.skip(10);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the Battery String's Cell Voltage status.: 0xff4f
/////////////////////////////////////////////////////////////////////////// """
class BatteryCellVoltages:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystring=XCTypes.BatteryString(0), minimumcellvoltage=None, averagecellvoltage=None, maximumcellvoltage=None):

        self.BatteryString = batterystring
        self.MinimumCellVoltage = minimumcellvoltage
        self.AverageCellVoltage = averagecellvoltage
        self.MaximumCellVoltage = maximumcellvoltage

        self.PGN = PGNumber.PGNBatteryCellVoltages
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryString=" + str(self.BatteryString)
                 + " " +
                "MinimumCellVoltage=" + str(self.MinimumCellVoltage)
                 + " " +
                "AverageCellVoltage=" + str(self.AverageCellVoltage)
                 + " " +
                "MaximumCellVoltage=" + str(self.MaximumCellVoltage)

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

        

        packer.add(staticCast32(self.BatteryString.Value), 8)
        

        packer.add(staticCast32(self.MinimumCellVoltage), 18)
        

        packer.add(staticCast32(self.AverageCellVoltage), 18)
        

        packer.add(staticCast32(self.MaximumCellVoltage), 18)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )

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

        
        self.BatteryString.Value = (unpacker.get(8))
        
        self.MinimumCellVoltage = (unpacker.get(18))
        
        self.AverageCellVoltage = (unpacker.get(18))
        
        self.MaximumCellVoltage = (unpacker.get(18))
        
        # 2 bit fill
        unpacker.skip(2);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the Battery String's Cell status.: 0xff50
/////////////////////////////////////////////////////////////////////////// """
class BatteryCellStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystring=XCTypes.BatteryString(0), cellbalanceminimum=XCTypes.PercentageShort(0), cellbalancemaximum=XCTypes.PercentageShort(0), cellbalanceaverage=XCTypes.PercentageShort(0), cellbalancingisactive=XCTypes.Discrete(0)):

        self.BatteryString = batterystring
        self.CellBalanceMinimum = cellbalanceminimum
        self.CellBalanceMaximum = cellbalancemaximum
        self.CellBalanceAverage = cellbalanceaverage
        self.CellBalancingIsActive = cellbalancingisactive

        self.PGN = PGNumber.PGNBatteryCellStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryString=" + str(self.BatteryString)
                 + " " +
                "CellBalanceMinimum=" + str(self.CellBalanceMinimum)
                 + " " +
                "CellBalanceMaximum=" + str(self.CellBalanceMaximum)
                 + " " +
                "CellBalanceAverage=" + str(self.CellBalanceAverage)
                 + " " +
                "CellBalancingIsActive=" + str(self.CellBalancingIsActive)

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

        

        packer.add(staticCast32(self.BatteryString.Value), 8)
        

        packer.add(staticCast32(self.CellBalanceMinimum.Value), 8)
        

        packer.add(staticCast32(self.CellBalanceMaximum.Value), 8)
        

        packer.add(staticCast32(self.CellBalanceAverage.Value), 8)
        

        packer.add(staticCast32(self.CellBalancingIsActive), 2)
        
        # 30 bit fill
        packer.add( (1 << 30) - 1, 30 )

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

        
        self.BatteryString.Value = (unpacker.get(8))
        
        self.CellBalanceMinimum.Value = (unpacker.get(8))
        
        self.CellBalanceMaximum.Value = (unpacker.get(8))
        
        self.CellBalanceAverage.Value = (unpacker.get(8))
        
        CellBalancingIsActiveRawValue = (unpacker.get(2))
        try:
            self.CellBalancingIsActive = XCTypes.Discrete(CellBalancingIsActiveRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CellBalancingIsActive and reinterpret it to the correct enum if required.
            self.CellBalancingIsActive = CellBalancingIsActiveRawValue
        
        # 30 bit fill
        unpacker.skip(30);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of a House Load attached to an electrical system.
                Also reports its fault status, local control status, and its input (DC-Link) Voltage.: 0xff51
/////////////////////////////////////////////////////////////////////////// """
class HouseLoadStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, houseload=XCTypes.HouseLoad(0), status=XCTypes.HouseLoadStatus(0), hasfault=False, inlocal=False, dclinkvoltage=None, breakerstate=XCTypes.BreakerState(0)):

        self.HouseLoad = houseload
        self.Status = status
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.DCLinkVoltage = dclinkvoltage
        self.BreakerState = breakerstate

        self.PGN = PGNumber.PGNHouseLoadStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "HouseLoad=" + str(self.HouseLoad)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "DCLinkVoltage=" + str(self.DCLinkVoltage)
                 + " " +
                "BreakerState=" + str(self.BreakerState)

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

        

        packer.add(staticCast32(self.HouseLoad.Value), 4)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.DCLinkVoltage), 14)
        

        packer.add(staticCast32(self.BreakerState), 3)
        
        # 37 bit fill
        packer.add( (1 << 37) - 1, 37 )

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

        
        self.HouseLoad.Value = (unpacker.get(4))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.HouseLoadStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        self.DCLinkVoltage = (unpacker.get(14))
        
        BreakerStateRawValue = (unpacker.get(3))
        try:
            self.BreakerState = XCTypes.BreakerState(BreakerStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of BreakerState and reinterpret it to the correct enum if required.
            self.BreakerState = BreakerStateRawValue
        
        # 37 bit fill
        unpacker.skip(37);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports a House Load's electrical status including: AC Voltage, Output Power, Output Current, and Frequency.: 0xff52
/////////////////////////////////////////////////////////////////////////// """
class HouseLoadFeedback:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, houseload=XCTypes.HouseLoad(0), acvoltage=None, power=None, current=None, frequency=None):

        self.HouseLoad = houseload
        self.ACVoltage = acvoltage
        self.Power = power
        self.Current = current
        self.Frequency = frequency

        self.PGN = PGNumber.PGNHouseLoadFeedback
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "HouseLoad=" + str(self.HouseLoad)
                 + " " +
                "ACVoltage=" + str(self.ACVoltage)
                 + " " +
                "Power=" + str(self.Power)
                 + " " +
                "Current=" + str(self.Current)
                 + " " +
                "Frequency=" + str(self.Frequency)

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

        

        packer.add(staticCast32(self.HouseLoad.Value), 4)
        

        packer.add(staticCast32(self.ACVoltage), 14)
        

        packer.add(staticCast32(self.Power), 18)
        

        packer.add(staticCast32(self.Current), 16)
        

        packer.add(staticCast32(self.Frequency), 10)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )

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

        
        self.HouseLoad.Value = (unpacker.get(4))
        
        self.ACVoltage = (unpacker.get(14))
        
        self.Power = (unpacker.get(18))
        
        self.Current = (unpacker.get(16))
        
        self.Frequency = (unpacker.get(10))
        
        # 2 bit fill
        unpacker.skip(2);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the status of a House Load's transformer and filter, including: fault status, winding temperatures, and filter temperature.
                A House transformer typically has 3 windings, named U, V, and W.: 0xff53
/////////////////////////////////////////////////////////////////////////// """
class HouseLoadTransformerStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, houseload=XCTypes.HouseLoad(0), filterhasfault=False, transformerhasfault=False, uwindingtemperature=None, vwindingtemperature=None, wwindingtemperature=None, filtertemperature=None):

        self.HouseLoad = houseload
        self.FilterHasFault = filterhasfault
        self.TransformerHasFault = transformerhasfault
        self.UWindingTemperature = uwindingtemperature
        self.VWindingTemperature = vwindingtemperature
        self.WWindingTemperature = wwindingtemperature
        self.FilterTemperature = filtertemperature

        self.PGN = PGNumber.PGNHouseLoadTransformerStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "HouseLoad=" + str(self.HouseLoad)
                 + " " +
                "FilterHasFault=" + str(self.FilterHasFault)
                 + " " +
                "TransformerHasFault=" + str(self.TransformerHasFault)
                 + " " +
                "UWindingTemperature=" + str(self.UWindingTemperature)
                 + " " +
                "VWindingTemperature=" + str(self.VWindingTemperature)
                 + " " +
                "WWindingTemperature=" + str(self.WWindingTemperature)
                 + " " +
                "FilterTemperature=" + str(self.FilterTemperature)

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

        

        packer.add(staticCast32(self.HouseLoad.Value), 4)
        

        packer.add(staticCast32(self.FilterHasFault), 1)
        

        packer.add(staticCast32(self.TransformerHasFault), 1)
        

        packer.add(staticCast32(self.UWindingTemperature), 10)
        

        packer.add(staticCast32(self.VWindingTemperature), 10)
        

        packer.add(staticCast32(self.WWindingTemperature), 10)
        

        packer.add(staticCast32(self.FilterTemperature), 10)
        
        # 18 bit fill
        packer.add( (1 << 18) - 1, 18 )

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

        
        self.HouseLoad.Value = (unpacker.get(4))
        
        self.FilterHasFault = (unpacker.get(1))
        
        self.TransformerHasFault = (unpacker.get(1))
        
        self.UWindingTemperature = (unpacker.get(10))
        
        self.VWindingTemperature = (unpacker.get(10))
        
        self.WWindingTemperature = (unpacker.get(10))
        
        self.FilterTemperature = (unpacker.get(10))
        
        # 18 bit fill
        unpacker.skip(18);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the overall status of all Shore Charging systems within the electrical system.: 0xff54
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingSystemStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, status=XCTypes.OperationalStatus(0), targetstateofcharge=XCTypes.PercentageShort(0), chargetimeremaining=XCTypes.TimeIntervalCoarse(0), hasfault=False, chargepermissionisgranted=False):

        self.Status = status
        self.TargetStateOfCharge = targetstateofcharge
        self.ChargeTimeRemaining = chargetimeremaining
        self.HasFault = hasfault
        self.ChargePermissionIsGranted = chargepermissionisgranted

        self.PGN = PGNumber.PGNShoreChargingSystemStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Status=" + str(self.Status)
                 + " " +
                "TargetStateOfCharge=" + str(self.TargetStateOfCharge)
                 + " " +
                "ChargeTimeRemaining=" + str(self.ChargeTimeRemaining)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "ChargePermissionIsGranted=" + str(self.ChargePermissionIsGranted)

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

        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.TargetStateOfCharge.Value), 8)
        

        packer.add(staticCast32(self.ChargeTimeRemaining.Value), 16)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.ChargePermissionIsGranted), 1)
        
        # 34 bit fill
        packer.add( (1 << 34) - 1, 34 )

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

        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.TargetStateOfCharge.Value = (unpacker.get(8))
        
        self.ChargeTimeRemaining.Value = (unpacker.get(16))
        
        self.HasFault = (unpacker.get(1))
        
        self.ChargePermissionIsGranted = (unpacker.get(1))
        
        # 34 bit fill
        unpacker.skip(34);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the status of a Shore Charging Inlet within an electrical system. Includes the plug state,
                charge state, disconnector state, and fuse state.: 0xff55
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingInletStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, inlet=XCTypes.ShoreChargingInlet(0), plugstate=XCTypes.ShoreChargingPlugState(0), chargestate=XCTypes.ShoreChargingChargeState(0), faults=0, highsidedisconnectorstate=XCTypes.Discrete(0), lowsidedisconnectorstate=XCTypes.Discrete(0), highsidefusestate=XCTypes.Discrete(0), lowsidefusestate=XCTypes.Discrete(0)):

        self.Inlet = inlet
        self.PlugState = plugstate
        self.ChargeState = chargestate
        self.Faults = faults
        self.HighSideDisconnectorState = highsidedisconnectorstate
        self.LowSideDisconnectorState = lowsidedisconnectorstate
        self.HighSideFuseState = highsidefusestate
        self.LowSideFuseState = lowsidefusestate

        self.PGN = PGNumber.PGNShoreChargingInletStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Inlet=" + str(self.Inlet)
                 + " " +
                "PlugState=" + str(self.PlugState)
                 + " " +
                "ChargeState=" + str(self.ChargeState)
                 + " " +
                "Faults=" + str(self.Faults)
                 + " " +
                "HighSideDisconnectorState=" + str(self.HighSideDisconnectorState)
                 + " " +
                "LowSideDisconnectorState=" + str(self.LowSideDisconnectorState)
                 + " " +
                "HighSideFuseState=" + str(self.HighSideFuseState)
                 + " " +
                "LowSideFuseState=" + str(self.LowSideFuseState)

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

        

        packer.add(staticCast32(self.Inlet.Value), 4)
        

        packer.add(staticCast32(self.PlugState), 3)
        

        packer.add(staticCast32(self.ChargeState), 4)
        

        packer.add(staticCast32(self.Faults), 4)
        

        packer.add(staticCast32(self.HighSideDisconnectorState), 2)
        

        packer.add(staticCast32(self.LowSideDisconnectorState), 2)
        

        packer.add(staticCast32(self.HighSideFuseState), 2)
        

        packer.add(staticCast32(self.LowSideFuseState), 2)
        
        # 41 bit fill
        packer.add( (1 << 41) - 1, 41 )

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

        
        self.Inlet.Value = (unpacker.get(4))
        
        PlugStateRawValue = (unpacker.get(3))
        try:
            self.PlugState = XCTypes.ShoreChargingPlugState(PlugStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PlugState and reinterpret it to the correct enum if required.
            self.PlugState = PlugStateRawValue
        
        ChargeStateRawValue = (unpacker.get(4))
        try:
            self.ChargeState = XCTypes.ShoreChargingChargeState(ChargeStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ChargeState and reinterpret it to the correct enum if required.
            self.ChargeState = ChargeStateRawValue
        
        self.Faults = (unpacker.get(4))
        
        HighSideDisconnectorStateRawValue = (unpacker.get(2))
        try:
            self.HighSideDisconnectorState = XCTypes.Discrete(HighSideDisconnectorStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HighSideDisconnectorState and reinterpret it to the correct enum if required.
            self.HighSideDisconnectorState = HighSideDisconnectorStateRawValue
        
        LowSideDisconnectorStateRawValue = (unpacker.get(2))
        try:
            self.LowSideDisconnectorState = XCTypes.Discrete(LowSideDisconnectorStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of LowSideDisconnectorState and reinterpret it to the correct enum if required.
            self.LowSideDisconnectorState = LowSideDisconnectorStateRawValue
        
        HighSideFuseStateRawValue = (unpacker.get(2))
        try:
            self.HighSideFuseState = XCTypes.Discrete(HighSideFuseStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HighSideFuseState and reinterpret it to the correct enum if required.
            self.HighSideFuseState = HighSideFuseStateRawValue
        
        LowSideFuseStateRawValue = (unpacker.get(2))
        try:
            self.LowSideFuseState = XCTypes.Discrete(LowSideFuseStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of LowSideFuseState and reinterpret it to the correct enum if required.
            self.LowSideFuseState = LowSideFuseStateRawValue
        
        # 41 bit fill
        unpacker.skip(41);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the electrical state of a Shore Charging Inlet within an electrical system.: 0xff56
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingInletElectricalStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, inlet=XCTypes.ShoreChargingInlet(0), voltage=XCTypes.Voltage(0), current=XCTypes.CurrentBipolarUltraHigh(0), power=XCTypes.PowerBipolar(0)):

        self.Inlet = inlet
        self.Voltage = voltage
        self.Current = current
        self.Power = power

        self.PGN = PGNumber.PGNShoreChargingInletElectricalStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Inlet=" + str(self.Inlet)
                 + " " +
                "Voltage=" + str(self.Voltage)
                 + " " +
                "Current=" + str(self.Current)
                 + " " +
                "Power=" + str(self.Power)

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

        

        packer.add(staticCast32(self.Inlet.Value), 4)
        

        packer.add(staticCast32(self.Voltage.Value), 16)
        

        packer.add(staticCast32(self.Current.Value), 16)
        

        packer.add(staticCast32(self.Power.Value), 16)
        
        # 12 bit fill
        packer.add( (1 << 12) - 1, 12 )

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

        
        self.Inlet.Value = (unpacker.get(4))
        
        self.Voltage.Value = (unpacker.get(16))
        
        self.Current.Value = signExtend(unpacker.get(16), 16)
        
        self.Power.Value = (unpacker.get(16))
        
        # 12 bit fill
        unpacker.skip(12);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the temperature state of a Shore Charging Inlet within an electrical system.: 0xff57
/////////////////////////////////////////////////////////////////////////// """
class ShoreChargingInletTemperatureStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, inlet=XCTypes.ShoreChargingInlet(0), highsideinlettemperature=XCTypes.Temperature(0), lowsideinlettemperature=XCTypes.Temperature(0)):

        self.Inlet = inlet
        self.HighSideInletTemperature = highsideinlettemperature
        self.LowSideInletTemperature = lowsideinlettemperature

        self.PGN = PGNumber.PGNShoreChargingInletTemperatureStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Inlet=" + str(self.Inlet)
                 + " " +
                "HighSideInletTemperature=" + str(self.HighSideInletTemperature)
                 + " " +
                "LowSideInletTemperature=" + str(self.LowSideInletTemperature)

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

        

        packer.add(staticCast32(self.Inlet.Value), 4)
        

        packer.add(staticCast32(self.HighSideInletTemperature.Value), 8)
        

        packer.add(staticCast32(self.LowSideInletTemperature.Value), 8)
        
        # 44 bit fill
        packer.add( (1 << 44) - 1, 44 )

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

        
        self.Inlet.Value = (unpacker.get(4))
        
        self.HighSideInletTemperature.Value = (unpacker.get(8))
        
        self.LowSideInletTemperature.Value = (unpacker.get(8))
        
        # 44 bit fill
        unpacker.skip(44);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of an Electric Converter within an electrical system.
                An Electric Converter generically refers to a variety of devices.
                The specific function is identified in the Function field.: 0xff58
/////////////////////////////////////////////////////////////////////////// """
class ElectricConverterStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, function=XCTypes.ElectricConverterFunction(0), functioninstance=0, converter=XCTypes.ElectricConverter(0), status=XCTypes.OperationalStatus(0), hasfault=False, inlocal=False, disconnectorstate=XCTypes.Discrete(0), fusestate=XCTypes.Discrete(0), junctiontemperature=None, baseplatetemperature=None):

        self.Function = function
        self.FunctionInstance = functioninstance
        self.Converter = converter
        self.Status = status
        self.HasFault = hasfault
        self.InLocal = inlocal
        self.DisconnectorState = disconnectorstate
        self.FuseState = fusestate
        self.JunctionTemperature = junctiontemperature
        self.BaseplateTemperature = baseplatetemperature

        self.PGN = PGNumber.PGNElectricConverterStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Function=" + str(self.Function)
                 + " " +
                "FunctionInstance=" + str(self.FunctionInstance)
                 + " " +
                "Converter=" + str(self.Converter)
                 + " " +
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "InLocal=" + str(self.InLocal)
                 + " " +
                "DisconnectorState=" + str(self.DisconnectorState)
                 + " " +
                "FuseState=" + str(self.FuseState)
                 + " " +
                "JunctionTemperature=" + str(self.JunctionTemperature)
                 + " " +
                "BaseplateTemperature=" + str(self.BaseplateTemperature)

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

        

        packer.add(staticCast32(self.Function), 4)
        

        packer.add(staticCast32(self.FunctionInstance), 4)
        

        packer.add(staticCast32(self.Converter.Value), 4)
        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.InLocal), 1)
        

        packer.add(staticCast32(self.DisconnectorState), 2)
        

        packer.add(staticCast32(self.FuseState), 2)
        

        packer.add(staticCast32(self.JunctionTemperature), 10)
        

        packer.add(staticCast32(self.BaseplateTemperature), 10)
        
        # 22 bit fill
        packer.add( (1 << 22) - 1, 22 )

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

        
        FunctionRawValue = (unpacker.get(4))
        try:
            self.Function = XCTypes.ElectricConverterFunction(FunctionRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Function and reinterpret it to the correct enum if required.
            self.Function = FunctionRawValue
        
        self.FunctionInstance = (unpacker.get(4))
        
        self.Converter.Value = (unpacker.get(4))
        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.InLocal = (unpacker.get(1))
        
        DisconnectorStateRawValue = (unpacker.get(2))
        try:
            self.DisconnectorState = XCTypes.Discrete(DisconnectorStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of DisconnectorState and reinterpret it to the correct enum if required.
            self.DisconnectorState = DisconnectorStateRawValue
        
        FuseStateRawValue = (unpacker.get(2))
        try:
            self.FuseState = XCTypes.Discrete(FuseStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of FuseState and reinterpret it to the correct enum if required.
            self.FuseState = FuseStateRawValue
        
        self.JunctionTemperature = (unpacker.get(10))
        
        self.BaseplateTemperature = (unpacker.get(10))
        
        # 22 bit fill
        unpacker.skip(22);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the overall status of the Electrical System.: 0xff59
/////////////////////////////////////////////////////////////////////////// """
class HighVoltagePowerSystemStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, startstopstatus=XCTypes.ElectricalSystemStartStopStatus.NotFitted, powermode=XCTypes.ElectricalSystemPowerMode(0), resetisrequired=False):

        self.StartStopStatus = startstopstatus
        self.PowerMode = powermode
        self.ResetIsRequired = resetisrequired

        self.PGN = PGNumber.PGNHighVoltagePowerSystemStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "StartStopStatus=" + str(self.StartStopStatus)
                 + " " +
                "PowerMode=" + str(self.PowerMode)
                 + " " +
                "ResetIsRequired=" + str(self.ResetIsRequired)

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

        

        packer.add(staticCast32(self.StartStopStatus), 4)
        

        packer.add(staticCast32(self.PowerMode), 4)
        

        packer.add(staticCast32(self.ResetIsRequired), 1)
        
        # 55 bit fill
        packer.add( (1 << 55) - 1, 55 )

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

        
        if (unpacker.remaining_bytes * 8) < 4:
            return False
        StartStopStatusRawValue = (unpacker.get(4))
        try:
            self.StartStopStatus = XCTypes.ElectricalSystemStartStopStatus(StartStopStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of StartStopStatus and reinterpret it to the correct enum if required.
            self.StartStopStatus = StartStopStatusRawValue
        
        PowerModeRawValue = (unpacker.get(4))
        try:
            self.PowerMode = XCTypes.ElectricalSystemPowerMode(PowerModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PowerMode and reinterpret it to the correct enum if required.
            self.PowerMode = PowerModeRawValue
        
        self.ResetIsRequired = (unpacker.get(1))
        
        # 55 bit fill
        unpacker.skip(55);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the Demand (control set point) values provided to the powertrain's control system.: 0xff5a
/////////////////////////////////////////////////////////////////////////// """
class HybridPowertrainDemand:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, propulsionlinerpm=XCTypes.RPM(0)):

        self.PropulsionLineRPM = propulsionlinerpm

        self.PGN = PGNumber.PGNHybridPowertrainDemand
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "PropulsionLineRPM=" + str(self.PropulsionLineRPM)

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

        

        packer.add(staticCast32(self.PropulsionLineRPM.Value), 16)
        
        # 48 bit fill
        packer.add( (1 << 48) - 1, 48 )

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

        
        self.PropulsionLineRPM.Value = (unpacker.get(16))
        
        # 48 bit fill
        unpacker.skip(48);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the state of a Hybrid Powertrain.: 0xff5b
/////////////////////////////////////////////////////////////////////////// """
class HybridPowertrainStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, electricpropulsionstatus=XCTypes.ElectricPropulsionStatus(0), electricpropulsionhasfault=False, electricpropulsioninlocal=False, propulsionlinerpm=XCTypes.RPMBipolar(0), powermode=XCTypes.PropulsionLinePowerMode(0), shaftengagement=XCTypes.TransmissionGear(0), zerothrustelectricstopstatus=XCTypes.Discrete(0), zerothrustelectricstoptimeout=XCTypes.TimeIntervalShort(0), enginestoptimeout=XCTypes.TimeIntervalShort(0)):

        self.ElectricPropulsionStatus = electricpropulsionstatus
        self.ElectricPropulsionHasFault = electricpropulsionhasfault
        self.ElectricPropulsionInLocal = electricpropulsioninlocal
        self.PropulsionLineRPM = propulsionlinerpm
        self.PowerMode = powermode
        self.ShaftEngagement = shaftengagement
        self.ZeroThrustElectricStopStatus = zerothrustelectricstopstatus
        self.ZeroThrustElectricStopTimeout = zerothrustelectricstoptimeout
        self.EngineStopTimeout = enginestoptimeout

        self.PGN = PGNumber.PGNHybridPowertrainStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ElectricPropulsionStatus=" + str(self.ElectricPropulsionStatus)
                 + " " +
                "ElectricPropulsionHasFault=" + str(self.ElectricPropulsionHasFault)
                 + " " +
                "ElectricPropulsionInLocal=" + str(self.ElectricPropulsionInLocal)
                 + " " +
                "PropulsionLineRPM=" + str(self.PropulsionLineRPM)
                 + " " +
                "PowerMode=" + str(self.PowerMode)
                 + " " +
                "ShaftEngagement=" + str(self.ShaftEngagement)
                 + " " +
                "ZeroThrustElectricStopStatus=" + str(self.ZeroThrustElectricStopStatus)
                 + " " +
                "ZeroThrustElectricStopTimeout=" + str(self.ZeroThrustElectricStopTimeout)
                 + " " +
                "EngineStopTimeout=" + str(self.EngineStopTimeout)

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

        

        packer.add(staticCast32(self.ElectricPropulsionStatus), 4)
        

        packer.add(staticCast32(self.ElectricPropulsionHasFault), 1)
        

        packer.add(staticCast32(self.ElectricPropulsionInLocal), 1)
        

        packer.add(staticCast32(self.PropulsionLineRPM.Value), 16)
        

        packer.add(staticCast32(self.PowerMode), 4)
        

        packer.add(staticCast32(self.ShaftEngagement), 4)
        

        packer.add(staticCast32(self.ZeroThrustElectricStopStatus), 2)
        

        packer.add(staticCast32(self.ZeroThrustElectricStopTimeout.Value), 8)
        

        packer.add(staticCast32(self.EngineStopTimeout.Value), 8)
        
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

        
        ElectricPropulsionStatusRawValue = (unpacker.get(4))
        try:
            self.ElectricPropulsionStatus = XCTypes.ElectricPropulsionStatus(ElectricPropulsionStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ElectricPropulsionStatus and reinterpret it to the correct enum if required.
            self.ElectricPropulsionStatus = ElectricPropulsionStatusRawValue
        
        self.ElectricPropulsionHasFault = (unpacker.get(1))
        
        self.ElectricPropulsionInLocal = (unpacker.get(1))
        
        self.PropulsionLineRPM.Value = (unpacker.get(16))
        
        PowerModeRawValue = (unpacker.get(4))
        try:
            self.PowerMode = XCTypes.PropulsionLinePowerMode(PowerModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of PowerMode and reinterpret it to the correct enum if required.
            self.PowerMode = PowerModeRawValue
        
        ShaftEngagementRawValue = (unpacker.get(4))
        try:
            self.ShaftEngagement = XCTypes.TransmissionGear(ShaftEngagementRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShaftEngagement and reinterpret it to the correct enum if required.
            self.ShaftEngagement = ShaftEngagementRawValue
        
        ZeroThrustElectricStopStatusRawValue = (unpacker.get(2))
        try:
            self.ZeroThrustElectricStopStatus = XCTypes.Discrete(ZeroThrustElectricStopStatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ZeroThrustElectricStopStatus and reinterpret it to the correct enum if required.
            self.ZeroThrustElectricStopStatus = ZeroThrustElectricStopStatusRawValue
        
        self.ZeroThrustElectricStopTimeout.Value = (unpacker.get(8))
        
        self.EngineStopTimeout.Value = (unpacker.get(8))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the maximum available RPM value for each Propulsion-Line mode.
                Modes that are not available will be set to NotFitted.: 0xff5c
/////////////////////////////////////////////////////////////////////////// """
class HybridPowertrainModeLimits:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, maximumelectricrpm=XCTypes.RPM(0), maximumdieselrpm=XCTypes.RPM(0), maximumgenerationrpm=XCTypes.RPM(0), maximumboostrpm=XCTypes.RPM(0)):

        self.MaximumElectricRPM = maximumelectricrpm
        self.MaximumDieselRPM = maximumdieselrpm
        self.MaximumGenerationRPM = maximumgenerationrpm
        self.MaximumBoostRPM = maximumboostrpm

        self.PGN = PGNumber.PGNHybridPowertrainModeLimits
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "MaximumElectricRPM=" + str(self.MaximumElectricRPM)
                 + " " +
                "MaximumDieselRPM=" + str(self.MaximumDieselRPM)
                 + " " +
                "MaximumGenerationRPM=" + str(self.MaximumGenerationRPM)
                 + " " +
                "MaximumBoostRPM=" + str(self.MaximumBoostRPM)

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

        

        packer.add(staticCast32(self.MaximumElectricRPM.Value), 16)
        

        packer.add(staticCast32(self.MaximumDieselRPM.Value), 16)
        

        packer.add(staticCast32(self.MaximumGenerationRPM.Value), 16)
        

        packer.add(staticCast32(self.MaximumBoostRPM.Value), 16)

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

        
        self.MaximumElectricRPM.Value = (unpacker.get(16))
        
        self.MaximumDieselRPM.Value = (unpacker.get(16))
        
        self.MaximumGenerationRPM.Value = (unpacker.get(16))
        
        self.MaximumBoostRPM.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the overall RPM limits of the Propulsion-Line.: 0xff5d
/////////////////////////////////////////////////////////////////////////// """
class HybridPowertrainLimits:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, idlerpm=XCTypes.RPM(0), maximumrpm=XCTypes.RPM(0), maximumgenerationpowerpoint=XCTypes.RPM(0)):

        self.IdleRPM = idlerpm
        self.MaximumRPM = maximumrpm
        self.MaximumGenerationPowerPoint = maximumgenerationpowerpoint

        self.PGN = PGNumber.PGNHybridPowertrainLimits
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "IdleRPM=" + str(self.IdleRPM)
                 + " " +
                "MaximumRPM=" + str(self.MaximumRPM)
                 + " " +
                "MaximumGenerationPowerPoint=" + str(self.MaximumGenerationPowerPoint)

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

        

        packer.add(staticCast32(self.IdleRPM.Value), 16)
        

        packer.add(staticCast32(self.MaximumRPM.Value), 16)
        

        packer.add(staticCast32(self.MaximumGenerationPowerPoint.Value), 16)
        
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

        
        self.IdleRPM.Value = (unpacker.get(16))
        
        self.MaximumRPM.Value = (unpacker.get(16))
        
        self.MaximumGenerationPowerPoint.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the operational status of a Propulsion-Line's Electric Machine. Also reports its fault status and load percentage.: 0xff5e
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, status=XCTypes.OperationalStatus(0), hasfault=False, loadpercentage=None):

        self.Status = status
        self.HasFault = hasfault
        self.LoadPercentage = loadpercentage

        self.PGN = PGNumber.PGNElectricMachineStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Status=" + str(self.Status)
                 + " " +
                "HasFault=" + str(self.HasFault)
                 + " " +
                "LoadPercentage=" + str(self.LoadPercentage)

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

        

        packer.add(staticCast32(self.Status), 4)
        

        packer.add(staticCast32(self.HasFault), 1)
        

        packer.add(staticCast32(self.LoadPercentage), 10)
        
        # 49 bit fill
        packer.add( (1 << 49) - 1, 49 )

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

        
        StatusRawValue = (unpacker.get(4))
        try:
            self.Status = XCTypes.OperationalStatus(StatusRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of Status and reinterpret it to the correct enum if required.
            self.Status = StatusRawValue
        
        self.HasFault = (unpacker.get(1))
        
        self.LoadPercentage = (unpacker.get(10))
        
        # 49 bit fill
        unpacker.skip(49);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the temperature of a Propulsion-Line's Electric Machine. Includes winding and bearing temperatures.
                An Electric Machine typically contains 3 physical windings, named U, V, and W. And it typically
                has two bearings, named D (drive) and N (neutral).: 0xff5f
/////////////////////////////////////////////////////////////////////////// """
class ElectricMachineTemperatures:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, uwindingtemperature=None, vwindingtemperature=None, wwindingtemperature=None, dbearingtemperature=None, nbearingtemperature=None):

        self.UWindingTemperature = uwindingtemperature
        self.VWindingTemperature = vwindingtemperature
        self.WWindingTemperature = wwindingtemperature
        self.DBearingTemperature = dbearingtemperature
        self.NBearingTemperature = nbearingtemperature

        self.PGN = PGNumber.PGNElectricMachineTemperatures
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "UWindingTemperature=" + str(self.UWindingTemperature)
                 + " " +
                "VWindingTemperature=" + str(self.VWindingTemperature)
                 + " " +
                "WWindingTemperature=" + str(self.WWindingTemperature)
                 + " " +
                "DBearingTemperature=" + str(self.DBearingTemperature)
                 + " " +
                "NBearingTemperature=" + str(self.NBearingTemperature)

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

        

        packer.add(staticCast32(self.UWindingTemperature), 10)
        

        packer.add(staticCast32(self.VWindingTemperature), 10)
        

        packer.add(staticCast32(self.WWindingTemperature), 10)
        

        packer.add(staticCast32(self.DBearingTemperature), 10)
        

        packer.add(staticCast32(self.NBearingTemperature), 10)
        
        # 14 bit fill
        packer.add( (1 << 14) - 1, 14 )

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

        
        self.UWindingTemperature = (unpacker.get(10))
        
        self.VWindingTemperature = (unpacker.get(10))
        
        self.WWindingTemperature = (unpacker.get(10))
        
        self.DBearingTemperature = (unpacker.get(10))
        
        self.NBearingTemperature = (unpacker.get(10))
        
        # 14 bit fill
        unpacker.skip(14);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the vessel's estimated remaining range in distance and time.: 0xff60
/////////////////////////////////////////////////////////////////////////// """
class ElectricRangeFeedback:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, distanceremaining=XCTypes.RangeDistance(0), timeremaining=XCTypes.RangeTime(0), timetofullcharge=XCTypes.RangeTime(0)):

        self.DistanceRemaining = distanceremaining
        self.TimeRemaining = timeremaining
        self.TimeToFullCharge = timetofullcharge

        self.PGN = PGNumber.PGNElectricRangeFeedback
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "DistanceRemaining=" + str(self.DistanceRemaining)
                 + " " +
                "TimeRemaining=" + str(self.TimeRemaining)
                 + " " +
                "TimeToFullCharge=" + str(self.TimeToFullCharge)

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

        

        packer.add(staticCast32(self.DistanceRemaining.Value), 16)
        

        packer.add(staticCast32(self.TimeRemaining.Value), 16)
        

        packer.add(staticCast32(self.TimeToFullCharge.Value), 16)
        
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

        
        self.DistanceRemaining.Value = (unpacker.get(16))
        
        self.TimeRemaining.Value = (unpacker.get(16))
        
        self.TimeToFullCharge.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Vessel power mode and mode availability information for Electric and Hybrid vessels.: 0xff61
/////////////////////////////////////////////////////////////////////////// """
class ElectricAndHybridVesselStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vesselpowermode=XCTypes.VesselPowerMode(0), hybridautomaticisavailable=False, hybridelectricisavailable=False, hybridboostisavailable=False, hybriddieselisavailable=False, hybridgenerationisavailable=False, shorechargingstartisavailable=False, shorechargingstopisavailable=False, electricalsystemstopisavailable=[False] * 2, electricalsystemswitchboardstartisavailable=[False] * 2, electricalsystemgensetstartisavailable=[False] * 2, begingensetwarmupisavailable=[False] * 2, cancelgensetwarmupisavailable=[False] * 2):

        self.VesselPowerMode = vesselpowermode
        self.HybridAutomaticIsAvailable = hybridautomaticisavailable
        self.HybridElectricIsAvailable = hybridelectricisavailable
        self.HybridBoostIsAvailable = hybridboostisavailable
        self.HybridDieselIsAvailable = hybriddieselisavailable
        self.HybridGenerationIsAvailable = hybridgenerationisavailable
        self.ShoreChargingStartIsAvailable = shorechargingstartisavailable
        self.ShoreChargingStopIsAvailable = shorechargingstopisavailable
        self.ElectricalSystemStopIsAvailable = electricalsystemstopisavailable
        self.ElectricalSystemSwitchboardStartIsAvailable = electricalsystemswitchboardstartisavailable
        self.ElectricalSystemGensetStartIsAvailable = electricalsystemgensetstartisavailable
        self.BeginGensetWarmUpIsAvailable = begingensetwarmupisavailable
        self.CancelGensetWarmUpIsAvailable = cancelgensetwarmupisavailable

        self.PGN = PGNumber.PGNElectricAndHybridVesselStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VesselPowerMode=" + str(self.VesselPowerMode)
                 + " " +
                "HybridAutomaticIsAvailable=" + str(self.HybridAutomaticIsAvailable)
                 + " " +
                "HybridElectricIsAvailable=" + str(self.HybridElectricIsAvailable)
                 + " " +
                "HybridBoostIsAvailable=" + str(self.HybridBoostIsAvailable)
                 + " " +
                "HybridDieselIsAvailable=" + str(self.HybridDieselIsAvailable)
                 + " " +
                "HybridGenerationIsAvailable=" + str(self.HybridGenerationIsAvailable)
                 + " " +
                "ShoreChargingStartIsAvailable=" + str(self.ShoreChargingStartIsAvailable)
                 + " " +
                "ShoreChargingStopIsAvailable=" + str(self.ShoreChargingStopIsAvailable)
                 + " " +
                "ElectricalSystemStopIsAvailable=" + str(self.ElectricalSystemStopIsAvailable)
                 + " " +
                "ElectricalSystemSwitchboardStartIsAvailable=" + str(self.ElectricalSystemSwitchboardStartIsAvailable)
                 + " " +
                "ElectricalSystemGensetStartIsAvailable=" + str(self.ElectricalSystemGensetStartIsAvailable)
                 + " " +
                "BeginGensetWarmUpIsAvailable=" + str(self.BeginGensetWarmUpIsAvailable)
                 + " " +
                "CancelGensetWarmUpIsAvailable=" + str(self.CancelGensetWarmUpIsAvailable)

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

        

        packer.add(staticCast32(self.VesselPowerMode), 4)
        

        packer.add(staticCast32(self.HybridAutomaticIsAvailable), 1)
        

        packer.add(staticCast32(self.HybridElectricIsAvailable), 1)
        

        packer.add(staticCast32(self.HybridBoostIsAvailable), 1)
        

        packer.add(staticCast32(self.HybridDieselIsAvailable), 1)
        

        packer.add(staticCast32(self.HybridGenerationIsAvailable), 1)
        

        packer.add(staticCast32(self.ShoreChargingStartIsAvailable), 1)
        

        packer.add(staticCast32(self.ShoreChargingStopIsAvailable), 1)
        

        for i in range(2):
            if i < len(self.ElectricalSystemStopIsAvailable):
                packer.add(staticCast32(self.ElectricalSystemStopIsAvailable[i]), 1)
            else:
                packer.add(0x00, 1)
        

        for i in range(2):
            if i < len(self.ElectricalSystemSwitchboardStartIsAvailable):
                packer.add(staticCast32(self.ElectricalSystemSwitchboardStartIsAvailable[i]), 1)
            else:
                packer.add(0x00, 1)
        

        for i in range(2):
            if i < len(self.ElectricalSystemGensetStartIsAvailable):
                packer.add(staticCast32(self.ElectricalSystemGensetStartIsAvailable[i]), 1)
            else:
                packer.add(0x00, 1)
        

        for i in range(2):
            if i < len(self.BeginGensetWarmUpIsAvailable):
                packer.add(staticCast32(self.BeginGensetWarmUpIsAvailable[i]), 1)
            else:
                packer.add(0x00, 1)
        

        for i in range(2):
            if i < len(self.CancelGensetWarmUpIsAvailable):
                packer.add(staticCast32(self.CancelGensetWarmUpIsAvailable[i]), 1)
            else:
                packer.add(0x00, 1)
        
        # 43 bit fill
        packer.add( (1 << 43) - 1, 43 )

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

        
        VesselPowerModeRawValue = (unpacker.get(4))
        try:
            self.VesselPowerMode = XCTypes.VesselPowerMode(VesselPowerModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VesselPowerMode and reinterpret it to the correct enum if required.
            self.VesselPowerMode = VesselPowerModeRawValue
        
        self.HybridAutomaticIsAvailable = (unpacker.get(1))
        
        self.HybridElectricIsAvailable = (unpacker.get(1))
        
        self.HybridBoostIsAvailable = (unpacker.get(1))
        
        self.HybridDieselIsAvailable = (unpacker.get(1))
        
        self.HybridGenerationIsAvailable = (unpacker.get(1))
        
        self.ShoreChargingStartIsAvailable = (unpacker.get(1))
        
        self.ShoreChargingStopIsAvailable = (unpacker.get(1))
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(1)))
        self.ElectricalSystemStopIsAvailable = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(1)))
        self.ElectricalSystemSwitchboardStartIsAvailable = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(1)))
        self.ElectricalSystemGensetStartIsAvailable = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(1)))
        self.BeginGensetWarmUpIsAvailable = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(1)))
        self.CancelGensetWarmUpIsAvailable = temp
        
        # 43 bit fill
        unpacker.skip(43);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Electric and hybrid-specific button input for associated input to an Operator Position.: 0xff62
/////////////////////////////////////////////////////////////////////////// """
class ElectricAndHybridButtonInput:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, hybridautomatic=XCTypes.Discrete(0), hybridelectric=XCTypes.Discrete(0), hybriddiesel=XCTypes.Discrete(0), hybridgeneration=XCTypes.Discrete(0), hybridboost=XCTypes.Discrete(0), clearelectricalsystemfaults=[XCTypes.Discrete(0)] * 2, shorechargingstart=XCTypes.Discrete(0), shorechargingstop=XCTypes.Discrete(0), hybridgensetnominal=XCTypes.Discrete(0), hybridgensetmaximum=XCTypes.Discrete(0), electricalsystemstop=[XCTypes.Discrete(0)] * 2, electricalsystemswitchboardstart=[XCTypes.Discrete(0)] * 2, electricalsystemgensetstart=[XCTypes.Discrete(0)] * 2, begingensetwarmup=[XCTypes.Discrete(0)] * 2, cancelgensetwarmup=[XCTypes.Discrete(0)] * 2):

        self.HybridAutomatic = hybridautomatic
        self.HybridElectric = hybridelectric
        self.HybridDiesel = hybriddiesel
        self.HybridGeneration = hybridgeneration
        self.HybridBoost = hybridboost
        self.ClearElectricalSystemFaults = clearelectricalsystemfaults
        self.ShoreChargingStart = shorechargingstart
        self.ShoreChargingStop = shorechargingstop
        self.HybridGensetNominal = hybridgensetnominal
        self.HybridGensetMaximum = hybridgensetmaximum
        self.ElectricalSystemStop = electricalsystemstop
        self.ElectricalSystemSwitchboardStart = electricalsystemswitchboardstart
        self.ElectricalSystemGensetStart = electricalsystemgensetstart
        self.BeginGensetWarmUp = begingensetwarmup
        self.CancelGensetWarmUp = cancelgensetwarmup

        self.PGN = PGNumber.PGNElectricAndHybridButtonInput
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "HybridAutomatic=" + str(self.HybridAutomatic)
                 + " " +
                "HybridElectric=" + str(self.HybridElectric)
                 + " " +
                "HybridDiesel=" + str(self.HybridDiesel)
                 + " " +
                "HybridGeneration=" + str(self.HybridGeneration)
                 + " " +
                "HybridBoost=" + str(self.HybridBoost)
                 + " " +
                "ClearElectricalSystemFaults=" + str(self.ClearElectricalSystemFaults)
                 + " " +
                "ShoreChargingStart=" + str(self.ShoreChargingStart)
                 + " " +
                "ShoreChargingStop=" + str(self.ShoreChargingStop)
                 + " " +
                "HybridGensetNominal=" + str(self.HybridGensetNominal)
                 + " " +
                "HybridGensetMaximum=" + str(self.HybridGensetMaximum)
                 + " " +
                "ElectricalSystemStop=" + str(self.ElectricalSystemStop)
                 + " " +
                "ElectricalSystemSwitchboardStart=" + str(self.ElectricalSystemSwitchboardStart)
                 + " " +
                "ElectricalSystemGensetStart=" + str(self.ElectricalSystemGensetStart)
                 + " " +
                "BeginGensetWarmUp=" + str(self.BeginGensetWarmUp)
                 + " " +
                "CancelGensetWarmUp=" + str(self.CancelGensetWarmUp)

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

        

        packer.add(staticCast32(self.HybridAutomatic), 2)
        

        packer.add(staticCast32(self.HybridElectric), 2)
        

        packer.add(staticCast32(self.HybridDiesel), 2)
        

        packer.add(staticCast32(self.HybridGeneration), 2)
        

        packer.add(staticCast32(self.HybridBoost), 2)
        

        for i in range(2):
            if i < len(self.ClearElectricalSystemFaults):
                packer.add(staticCast32(self.ClearElectricalSystemFaults[i].value), 2)
            else:
                packer.add(0x00, 2)
        

        packer.add(staticCast32(self.ShoreChargingStart), 2)
        

        packer.add(staticCast32(self.ShoreChargingStop), 2)
        

        packer.add(staticCast32(self.HybridGensetNominal), 2)
        

        packer.add(staticCast32(self.HybridGensetMaximum), 2)
        

        for i in range(2):
            if i < len(self.ElectricalSystemStop):
                packer.add(staticCast32(self.ElectricalSystemStop[i].value), 2)
            else:
                packer.add(0x00, 2)
        

        for i in range(2):
            if i < len(self.ElectricalSystemSwitchboardStart):
                packer.add(staticCast32(self.ElectricalSystemSwitchboardStart[i].value), 2)
            else:
                packer.add(0x00, 2)
        

        for i in range(2):
            if i < len(self.ElectricalSystemGensetStart):
                packer.add(staticCast32(self.ElectricalSystemGensetStart[i].value), 2)
            else:
                packer.add(0x00, 2)
        

        for i in range(2):
            if i < len(self.BeginGensetWarmUp):
                packer.add(staticCast32(self.BeginGensetWarmUp[i].value), 2)
            else:
                packer.add(0x00, 2)
        

        for i in range(2):
            if i < len(self.CancelGensetWarmUp):
                packer.add(staticCast32(self.CancelGensetWarmUp[i].value), 2)
            else:
                packer.add(0x00, 2)
        
        # 22 bit fill
        packer.add( (1 << 22) - 1, 22 )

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

        
        HybridAutomaticRawValue = (unpacker.get(2))
        try:
            self.HybridAutomatic = XCTypes.Discrete(HybridAutomaticRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridAutomatic and reinterpret it to the correct enum if required.
            self.HybridAutomatic = HybridAutomaticRawValue
        
        HybridElectricRawValue = (unpacker.get(2))
        try:
            self.HybridElectric = XCTypes.Discrete(HybridElectricRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridElectric and reinterpret it to the correct enum if required.
            self.HybridElectric = HybridElectricRawValue
        
        HybridDieselRawValue = (unpacker.get(2))
        try:
            self.HybridDiesel = XCTypes.Discrete(HybridDieselRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridDiesel and reinterpret it to the correct enum if required.
            self.HybridDiesel = HybridDieselRawValue
        
        HybridGenerationRawValue = (unpacker.get(2))
        try:
            self.HybridGeneration = XCTypes.Discrete(HybridGenerationRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridGeneration and reinterpret it to the correct enum if required.
            self.HybridGeneration = HybridGenerationRawValue
        
        HybridBoostRawValue = (unpacker.get(2))
        try:
            self.HybridBoost = XCTypes.Discrete(HybridBoostRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridBoost and reinterpret it to the correct enum if required.
            self.HybridBoost = HybridBoostRawValue
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.ClearElectricalSystemFaults = temp
        
        ShoreChargingStartRawValue = (unpacker.get(2))
        try:
            self.ShoreChargingStart = XCTypes.Discrete(ShoreChargingStartRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShoreChargingStart and reinterpret it to the correct enum if required.
            self.ShoreChargingStart = ShoreChargingStartRawValue
        
        ShoreChargingStopRawValue = (unpacker.get(2))
        try:
            self.ShoreChargingStop = XCTypes.Discrete(ShoreChargingStopRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of ShoreChargingStop and reinterpret it to the correct enum if required.
            self.ShoreChargingStop = ShoreChargingStopRawValue
        
        HybridGensetNominalRawValue = (unpacker.get(2))
        try:
            self.HybridGensetNominal = XCTypes.Discrete(HybridGensetNominalRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridGensetNominal and reinterpret it to the correct enum if required.
            self.HybridGensetNominal = HybridGensetNominalRawValue
        
        HybridGensetMaximumRawValue = (unpacker.get(2))
        try:
            self.HybridGensetMaximum = XCTypes.Discrete(HybridGensetMaximumRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of HybridGensetMaximum and reinterpret it to the correct enum if required.
            self.HybridGensetMaximum = HybridGensetMaximumRawValue
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.ElectricalSystemStop = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.ElectricalSystemSwitchboardStart = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.ElectricalSystemGensetStart = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.BeginGensetWarmUp = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(2)))
        self.CancelGensetWarmUp = temp
        
        # 22 bit fill
        unpacker.skip(22);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Button input for associated input to an Operator Position.: 0xff63
/////////////////////////////////////////////////////////////////////////// """
class OperatorPositionButtonInput:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, alarmackorsilence=XCTypes.Discrete(0)):

        self.AlarmAckOrSilence = alarmackorsilence

        self.PGN = PGNumber.PGNOperatorPositionButtonInput
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "AlarmAckOrSilence=" + str(self.AlarmAckOrSilence)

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

        

        packer.add(staticCast32(self.AlarmAckOrSilence), 2)
        
        # 62 bit fill
        packer.add( (1 << 62) - 1, 62 )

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

        
        AlarmAckOrSilenceRawValue = (unpacker.get(2))
        try:
            self.AlarmAckOrSilence = XCTypes.Discrete(AlarmAckOrSilenceRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of AlarmAckOrSilence and reinterpret it to the correct enum if required.
            self.AlarmAckOrSilence = AlarmAckOrSilenceRawValue
        
        # 62 bit fill
        unpacker.skip(62);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Operator Position Alarm Status: 0xff64
/////////////////////////////////////////////////////////////////////////// """
class OperatorPositionStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, controlstation=XCTypes.ControlStation(0), operatorposition=XCTypes.OperatorPosition(0), indicatedalarmcode=XCTypes.AlarmCode(0), indicatedalarmsource=XCTypes.Address(0), indicatedalarmsubcode=XCTypes.AlarmSubcode(0), indicatedalarmorigin=XCTypes.AlarmOrigin(0), incontrol=False):

        self.ControlStation = controlstation
        self.OperatorPosition = operatorposition
        self.IndicatedAlarmCode = indicatedalarmcode
        self.IndicatedAlarmSource = indicatedalarmsource
        self.IndicatedAlarmSubcode = indicatedalarmsubcode
        self.IndicatedAlarmOrigin = indicatedalarmorigin
        self.InControl = incontrol

        self.PGN = PGNumber.PGNOperatorPositionStatus
        self.Priority = 3
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ControlStation=" + str(self.ControlStation)
                 + " " +
                "OperatorPosition=" + str(self.OperatorPosition)
                 + " " +
                "IndicatedAlarmCode=" + str(self.IndicatedAlarmCode)
                 + " " +
                "IndicatedAlarmSource=" + str(self.IndicatedAlarmSource)
                 + " " +
                "IndicatedAlarmSubcode=" + str(self.IndicatedAlarmSubcode)
                 + " " +
                "IndicatedAlarmOrigin=" + str(self.IndicatedAlarmOrigin)
                 + " " +
                "InControl=" + str(self.InControl)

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

        

        packer.add(staticCast32(self.ControlStation.Value), 3)
        

        packer.add(staticCast32(self.OperatorPosition.Value), 3)
        

        packer.add(staticCast32(self.IndicatedAlarmCode.Value), 16)
        

        packer.add(staticCast32(self.IndicatedAlarmSource.Value), 8)
        

        packer.add(staticCast32(self.IndicatedAlarmSubcode.Value), 16)
        

        packer.add(staticCast32(self.IndicatedAlarmOrigin.Value), 8)
        

        packer.add(staticCast32(self.InControl), 1)
        
        # 9 bit fill
        packer.add( (1 << 9) - 1, 9 )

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

        
        self.ControlStation.Value = (unpacker.get(3))
        
        self.OperatorPosition.Value = (unpacker.get(3))
        
        self.IndicatedAlarmCode.Value = (unpacker.get(16))
        
        self.IndicatedAlarmSource.Value = (unpacker.get(8))
        
        self.IndicatedAlarmSubcode.Value = (unpacker.get(16))
        
        self.IndicatedAlarmOrigin.Value = (unpacker.get(8))
        
        self.InControl = (unpacker.get(1))
        
        # 9 bit fill
        unpacker.skip(9);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Attempt to reset the sub-system related to an alarm.
                Not supported on all systems, and may not be supported for all alarm codes.: 0xff65
/////////////////////////////////////////////////////////////////////////// """
class SubSystemReset:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, target=XCTypes.Address(0), code=XCTypes.AlarmCode(0), subcode=XCTypes.AlarmSubcode(0), origin=XCTypes.AlarmOrigin(0)):

        self.Target = target
        self.Code = code
        self.Subcode = subcode
        self.Origin = origin

        self.PGN = PGNumber.PGNSubSystemReset
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Target=" + str(self.Target)
                 + " " +
                "Code=" + str(self.Code)
                 + " " +
                "Subcode=" + str(self.Subcode)
                 + " " +
                "Origin=" + str(self.Origin)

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

        

        packer.add(staticCast32(self.Target.Value), 8)
        

        packer.add(staticCast32(self.Code.Value), 16)
        

        packer.add(staticCast32(self.Subcode.Value), 16)
        

        packer.add(staticCast32(self.Origin.Value), 8)
        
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

        
        self.Target.Value = (unpacker.get(8))
        
        self.Code.Value = (unpacker.get(16))
        
        self.Subcode.Value = (unpacker.get(16))
        
        self.Origin.Value = (unpacker.get(8))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the fault status and coolant temperature values of a stack of battery modules.: 0xff66
/////////////////////////////////////////////////////////////////////////// """
class BatteryStackStatus:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, stack=XCTypes.BatteryStack(0), inletcoolanttemperature=None, outletcoolanttemperature=None, minimumrequiredcoolantflow=XCTypes.PercentageShort(0), hasfault=False):

        self.Stack = stack
        self.InletCoolantTemperature = inletcoolanttemperature
        self.OutletCoolantTemperature = outletcoolanttemperature
        self.MinimumRequiredCoolantFlow = minimumrequiredcoolantflow
        self.HasFault = hasfault

        self.PGN = PGNumber.PGNBatteryStackStatus
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "Stack=" + str(self.Stack)
                 + " " +
                "InletCoolantTemperature=" + str(self.InletCoolantTemperature)
                 + " " +
                "OutletCoolantTemperature=" + str(self.OutletCoolantTemperature)
                 + " " +
                "MinimumRequiredCoolantFlow=" + str(self.MinimumRequiredCoolantFlow)
                 + " " +
                "HasFault=" + str(self.HasFault)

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

        

        packer.add(staticCast32(self.Stack.Value), 8)
        

        packer.add(staticCast32(self.InletCoolantTemperature), 10)
        

        packer.add(staticCast32(self.OutletCoolantTemperature), 10)
        

        packer.add(staticCast32(self.MinimumRequiredCoolantFlow.Value), 8)
        

        packer.add(staticCast32(self.HasFault), 1)
        
        # 27 bit fill
        packer.add( (1 << 27) - 1, 27 )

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

        
        self.Stack.Value = (unpacker.get(8))
        
        self.InletCoolantTemperature = (unpacker.get(10))
        
        self.OutletCoolantTemperature = (unpacker.get(10))
        
        self.MinimumRequiredCoolantFlow.Value = (unpacker.get(8))
        
        self.HasFault = (unpacker.get(1))
        
        # 27 bit fill
        unpacker.skip(27);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Reports the Battery String's Cell Temperature status.: 0xff67
/////////////////////////////////////////////////////////////////////////// """
class BatteryCellTemperatures:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, batterystring=XCTypes.BatteryString(0), minimumcelltemperature=None, averagecelltemperature=None, maximumcelltemperature=None):

        self.BatteryString = batterystring
        self.MinimumCellTemperature = minimumcelltemperature
        self.AverageCellTemperature = averagecelltemperature
        self.MaximumCellTemperature = maximumcelltemperature

        self.PGN = PGNumber.PGNBatteryCellTemperatures
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "BatteryString=" + str(self.BatteryString)
                 + " " +
                "MinimumCellTemperature=" + str(self.MinimumCellTemperature)
                 + " " +
                "AverageCellTemperature=" + str(self.AverageCellTemperature)
                 + " " +
                "MaximumCellTemperature=" + str(self.MaximumCellTemperature)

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

        

        packer.add(staticCast32(self.BatteryString.Value), 8)
        

        packer.add(staticCast32(self.MinimumCellTemperature), 18)
        

        packer.add(staticCast32(self.AverageCellTemperature), 18)
        

        packer.add(staticCast32(self.MaximumCellTemperature), 18)
        
        # 2 bit fill
        packer.add( (1 << 2) - 1, 2 )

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

        
        self.BatteryString.Value = (unpacker.get(8))
        
        self.MinimumCellTemperature = (unpacker.get(18))
        
        self.AverageCellTemperature = (unpacker.get(18))
        
        self.MaximumCellTemperature = (unpacker.get(18))
        
        # 2 bit fill
        unpacker.skip(2);
        return True


""" ///////////////////////////////////////////////////////////////////////////
An Error Page contains up to two (Error Code, Error Subcode) pairs. Each error is uniquely identified
                by the combination of Error Code, Error Subcode, and sending address. The sending address identifies
                the origin. Multiple Error Pages are sent to comprise an error list of active errors. Each unique error
                only occurs once in the error list.
                The encoding of the Error Code and Error Subcode depends on the sending address.
                The encoding is implementation specific, and not documented here.: 0xff6e
/////////////////////////////////////////////////////////////////////////// """
class ErrorPage:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, errorcodes=[XCTypes.ErrorCode(0)] * 2, errorsubcodes=[XCTypes.ErrorSubcode(0)] * 2):

        self.ErrorCodes = errorcodes
        self.ErrorSubcodes = errorsubcodes

        self.PGN = PGNumber.PGNErrorPage
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "ErrorCodes=" + str(self.ErrorCodes)
                 + " " +
                "ErrorSubcodes=" + str(self.ErrorSubcodes)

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

        

        for i in range(2):
            if i < len(self.ErrorCodes):
                packer.add(staticCast32(self.ErrorCodes[i].Value), 16)
            else:
                packer.add(0x00, 16)
        

        for i in range(2):
            if i < len(self.ErrorSubcodes):
                packer.add(staticCast32(self.ErrorSubcodes[i].Value), 16)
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

        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(16)))
        self.ErrorCodes = temp
        

        temp = []
        for i in range(2):
            temp.append((unpacker.get(16)))
        self.ErrorSubcodes = temp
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






























