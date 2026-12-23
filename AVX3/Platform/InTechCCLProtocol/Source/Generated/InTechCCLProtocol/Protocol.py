""" Packable struct declaration for InTech CCL Protocol.
    Protocol Version = 0.21

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
    XML Model:
        BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
    Generator Command Line:
        -t ../../Platform/BaseProtocol/Templates/Protocol.py.tmpl -o Source/Generated/InTechCCLProtocol/Protocol.py -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
"""



from HamJet.Utils.Packer import Packer
from HamJet.Utils.Unpacker import Unpacker

from HamJet.BaseProtocol.FormattedMessage import FormattedMessage
from HamJet.BaseProtocol.FormattedMessage import MessageFormat

from HamJet.InTechCCLProtocol.PGN import PGNumber
from HamJet.InTechCCLTypes import Types as InTechCCLTypes


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff00
/////////////////////////////////////////////////////////////////////////// """
class CCL_Shutdown:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_errornumber=InTechCCLTypes.CCLErrorNumber(0), evse_statuscode=InTechCCLTypes.EVSEStatus(0), ccl_buttonstate=InTechCCLTypes.ButtonState(0), ccl_shutdownrequest=False):

        self.CCL_ErrorNumber = ccl_errornumber
        self.EVSE_StatusCode = evse_statuscode
        self.CCL_ButtonState = ccl_buttonstate
        self.CCL_ShutdownRequest = ccl_shutdownrequest

        self.PGN = PGNumber.PGNCCL_Shutdown
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_ErrorNumber=" + str(self.CCL_ErrorNumber)
                 + " " +
                "EVSE_StatusCode=" + str(self.EVSE_StatusCode)
                 + " " +
                "CCL_ButtonState=" + str(self.CCL_ButtonState)
                 + " " +
                "CCL_ShutdownRequest=" + str(self.CCL_ShutdownRequest)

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

        

        packer.add(staticCast32(self.CCL_ErrorNumber), 16)
        

        packer.add(staticCast32(self.EVSE_StatusCode), 4)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.CCL_ButtonState), 2)
        

        packer.add(staticCast32(self.CCL_ShutdownRequest), 1)
        
        # 40 bit fill
        packer.add( 0, 40 )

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

        
        CCL_ErrorNumberRawValue = (unpacker.get(16))
        try:
            self.CCL_ErrorNumber = InTechCCLTypes.CCLErrorNumber(CCL_ErrorNumberRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ErrorNumber and reinterpret it to the correct enum if required.
            self.CCL_ErrorNumber = CCL_ErrorNumberRawValue
        
        EVSE_StatusCodeRawValue = (unpacker.get(4))
        try:
            self.EVSE_StatusCode = InTechCCLTypes.EVSEStatus(EVSE_StatusCodeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_StatusCode and reinterpret it to the correct enum if required.
            self.EVSE_StatusCode = EVSE_StatusCodeRawValue
        
        # 1 bit fill
        unpacker.skip(1);
        
        CCL_ButtonStateRawValue = (unpacker.get(2))
        try:
            self.CCL_ButtonState = InTechCCLTypes.ButtonState(CCL_ButtonStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ButtonState and reinterpret it to the correct enum if required.
            self.CCL_ButtonState = CCL_ButtonStateRawValue
        
        self.CCL_ShutdownRequest = (unpacker.get(1))
        
        # 40 bit fill
        unpacker.skip(40);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff01
/////////////////////////////////////////////////////////////////////////// """
class CCL_ChargingState:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_wakeupreason=InTechCCLTypes.WakeupReason(0), ccl_lockstate=InTechCCLTypes.LockState(0), ccl_hvswstate=InTechCCLTypes.HighVoltageSwitchState(0), ccl_state=InTechCCLTypes.CCLState(0), ccl_targetcurrent=InTechCCLTypes.CurrentBipolar(0), ccl_chargingmode=InTechCCLTypes.ChargingMode(0), ccl_actualchargingprotocol=InTechCCLTypes.ChargingProtocol(0), ccl_proximitypinresistor=InTechCCLTypes.ResistanceShort(0), ccl_hvswallclosedfbk=InTechCCLTypes.AggregatedSwitchStateFeedback(0)):

        self.CCL_WakeUpReason = ccl_wakeupreason
        self.CCL_LockState = ccl_lockstate
        self.CCL_HVSWState = ccl_hvswstate
        self.CCL_State = ccl_state
        self.CCL_TargetCurrent = ccl_targetcurrent
        self.CCL_ChargingMode = ccl_chargingmode
        self.CCL_ActualChargingProtocol = ccl_actualchargingprotocol
        self.CCL_ProximityPinResistor = ccl_proximitypinresistor
        self.CCL_HVSWAllClosedFbk = ccl_hvswallclosedfbk

        self.PGN = PGNumber.PGNCCL_ChargingState
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_WakeUpReason=" + str(self.CCL_WakeUpReason)
                 + " " +
                "CCL_LockState=" + str(self.CCL_LockState)
                 + " " +
                "CCL_HVSWState=" + str(self.CCL_HVSWState)
                 + " " +
                "CCL_State=" + str(self.CCL_State)
                 + " " +
                "CCL_TargetCurrent=" + str(self.CCL_TargetCurrent)
                 + " " +
                "CCL_ChargingMode=" + str(self.CCL_ChargingMode)
                 + " " +
                "CCL_ActualChargingProtocol=" + str(self.CCL_ActualChargingProtocol)
                 + " " +
                "CCL_ProximityPinResistor=" + str(self.CCL_ProximityPinResistor)
                 + " " +
                "CCL_HVSWAllClosedFbk=" + str(self.CCL_HVSWAllClosedFbk)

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

        

        packer.add(staticCast32(self.CCL_WakeUpReason), 4)
        

        packer.add(staticCast32(self.CCL_LockState), 4)
        

        packer.add(staticCast32(self.CCL_HVSWState), 4)
        

        packer.add(staticCast32(self.CCL_State), 4)
        

        packer.add(staticCast32(self.CCL_TargetCurrent.Value), 16)
        

        packer.add(staticCast32(self.CCL_ChargingMode), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.CCL_ActualChargingProtocol), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.CCL_ProximityPinResistor.Value), 8)
        

        packer.add(staticCast32(self.CCL_HVSWAllClosedFbk), 2)
        
        # 6 bit fill
        packer.add( 0, 6 )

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

        
        CCL_WakeUpReasonRawValue = (unpacker.get(4))
        try:
            self.CCL_WakeUpReason = InTechCCLTypes.WakeupReason(CCL_WakeUpReasonRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_WakeUpReason and reinterpret it to the correct enum if required.
            self.CCL_WakeUpReason = CCL_WakeUpReasonRawValue
        
        CCL_LockStateRawValue = (unpacker.get(4))
        try:
            self.CCL_LockState = InTechCCLTypes.LockState(CCL_LockStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_LockState and reinterpret it to the correct enum if required.
            self.CCL_LockState = CCL_LockStateRawValue
        
        CCL_HVSWStateRawValue = (unpacker.get(4))
        try:
            self.CCL_HVSWState = InTechCCLTypes.HighVoltageSwitchState(CCL_HVSWStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_HVSWState and reinterpret it to the correct enum if required.
            self.CCL_HVSWState = CCL_HVSWStateRawValue
        
        CCL_StateRawValue = (unpacker.get(4))
        try:
            self.CCL_State = InTechCCLTypes.CCLState(CCL_StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_State and reinterpret it to the correct enum if required.
            self.CCL_State = CCL_StateRawValue
        
        self.CCL_TargetCurrent.Value = (unpacker.get(16))
        
        CCL_ChargingModeRawValue = (unpacker.get(4))
        try:
            self.CCL_ChargingMode = InTechCCLTypes.ChargingMode(CCL_ChargingModeRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ChargingMode and reinterpret it to the correct enum if required.
            self.CCL_ChargingMode = CCL_ChargingModeRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        CCL_ActualChargingProtocolRawValue = (unpacker.get(4))
        try:
            self.CCL_ActualChargingProtocol = InTechCCLTypes.ChargingProtocol(CCL_ActualChargingProtocolRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ActualChargingProtocol and reinterpret it to the correct enum if required.
            self.CCL_ActualChargingProtocol = CCL_ActualChargingProtocolRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.CCL_ProximityPinResistor.Value = (unpacker.get(8))
        
        CCL_HVSWAllClosedFbkRawValue = (unpacker.get(2))
        try:
            self.CCL_HVSWAllClosedFbk = InTechCCLTypes.AggregatedSwitchStateFeedback(CCL_HVSWAllClosedFbkRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_HVSWAllClosedFbk and reinterpret it to the correct enum if required.
            self.CCL_HVSWAllClosedFbk = CCL_HVSWAllClosedFbkRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff02
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEChargingValues_1:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_energytobedelivered=InTechCCLTypes.BatteryEnergy(0), evse_peakcurrentripple=InTechCCLTypes.CurrentVeryLowShort(0), evse_currentregtolerance=InTechCCLTypes.CurrentVeryLowShort(0), evse_state=InTechCCLTypes.EVSEState(0), evse_powerlimitachieved=False, evse_currentlimitachieved=False, evse_voltagelimitachieved=False):

        self.EVSE_EnergyToBeDelivered = evse_energytobedelivered
        self.EVSE_PeakCurrentRipple = evse_peakcurrentripple
        self.EVSE_CurrentRegTolerance = evse_currentregtolerance
        self.EVSE_State = evse_state
        self.EVSE_PowerLimitAchieved = evse_powerlimitachieved
        self.EVSE_CurrentLimitAchieved = evse_currentlimitachieved
        self.EVSE_VoltageLimitAchieved = evse_voltagelimitachieved

        self.PGN = PGNumber.PGNCCL_EVSEChargingValues_1
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EnergyToBeDelivered=" + str(self.EVSE_EnergyToBeDelivered)
                 + " " +
                "EVSE_PeakCurrentRipple=" + str(self.EVSE_PeakCurrentRipple)
                 + " " +
                "EVSE_CurrentRegTolerance=" + str(self.EVSE_CurrentRegTolerance)
                 + " " +
                "EVSE_State=" + str(self.EVSE_State)
                 + " " +
                "EVSE_PowerLimitAchieved=" + str(self.EVSE_PowerLimitAchieved)
                 + " " +
                "EVSE_CurrentLimitAchieved=" + str(self.EVSE_CurrentLimitAchieved)
                 + " " +
                "EVSE_VoltageLimitAchieved=" + str(self.EVSE_VoltageLimitAchieved)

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

        

        packer.add(staticCast32(self.EVSE_EnergyToBeDelivered.Value), 16)
        

        packer.add(staticCast32(self.EVSE_PeakCurrentRipple.Value), 8)
        

        packer.add(staticCast32(self.EVSE_CurrentRegTolerance.Value), 8)
        

        packer.add(staticCast32(self.EVSE_State), 4)
        

        packer.add(staticCast32(self.EVSE_PowerLimitAchieved), 1)
        

        packer.add(staticCast32(self.EVSE_CurrentLimitAchieved), 1)
        

        packer.add(staticCast32(self.EVSE_VoltageLimitAchieved), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        
        # 24 bit fill
        packer.add( 0, 24 )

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

        
        self.EVSE_EnergyToBeDelivered.Value = (unpacker.get(16))
        
        self.EVSE_PeakCurrentRipple.Value = (unpacker.get(8))
        
        self.EVSE_CurrentRegTolerance.Value = (unpacker.get(8))
        
        EVSE_StateRawValue = (unpacker.get(4))
        try:
            self.EVSE_State = InTechCCLTypes.EVSEState(EVSE_StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_State and reinterpret it to the correct enum if required.
            self.EVSE_State = EVSE_StateRawValue
        
        self.EVSE_PowerLimitAchieved = (unpacker.get(1))
        
        self.EVSE_CurrentLimitAchieved = (unpacker.get(1))
        
        self.EVSE_VoltageLimitAchieved = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff03
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEMaxLimits:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_maximumcurrentlimit=InTechCCLTypes.CurrentHigh(0), evse_maximumvoltagelimit=InTechCCLTypes.Voltage(0), evse_maximumpowerlimit=InTechCCLTypes.PowerHigh(0), evse_powerramplimitation=InTechCCLTypes.RampRate(0)):

        self.EVSE_MaximumCurrentLimit = evse_maximumcurrentlimit
        self.EVSE_MaximumVoltageLimit = evse_maximumvoltagelimit
        self.EVSE_MaximumPowerLimit = evse_maximumpowerlimit
        self.EVSE_PowerRampLimitation = evse_powerramplimitation

        self.PGN = PGNumber.PGNCCL_EVSEMaxLimits
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_MaximumCurrentLimit=" + str(self.EVSE_MaximumCurrentLimit)
                 + " " +
                "EVSE_MaximumVoltageLimit=" + str(self.EVSE_MaximumVoltageLimit)
                 + " " +
                "EVSE_MaximumPowerLimit=" + str(self.EVSE_MaximumPowerLimit)
                 + " " +
                "EVSE_PowerRampLimitation=" + str(self.EVSE_PowerRampLimitation)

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

        

        packer.add(staticCast32(self.EVSE_MaximumCurrentLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MaximumVoltageLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MaximumPowerLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_PowerRampLimitation.Value), 8)
        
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

        
        self.EVSE_MaximumCurrentLimit.Value = (unpacker.get(16))
        
        self.EVSE_MaximumVoltageLimit.Value = (unpacker.get(16))
        
        self.EVSE_MaximumPowerLimit.Value = (unpacker.get(16))
        
        self.EVSE_PowerRampLimitation.Value = (unpacker.get(8))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff04
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEMinLimits:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_minimumcurrentlimit=InTechCCLTypes.CurrentBipolar(0), evse_minimumvoltagelimit=InTechCCLTypes.Voltage(0)):

        self.EVSE_MinimumCurrentLimit = evse_minimumcurrentlimit
        self.EVSE_MinimumVoltageLimit = evse_minimumvoltagelimit

        self.PGN = PGNumber.PGNCCL_EVSEMinLimits
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_MinimumCurrentLimit=" + str(self.EVSE_MinimumCurrentLimit)
                 + " " +
                "EVSE_MinimumVoltageLimit=" + str(self.EVSE_MinimumVoltageLimit)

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

        

        packer.add(staticCast32(self.EVSE_MinimumCurrentLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MinimumVoltageLimit.Value), 16)
        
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

        
        self.EVSE_MinimumCurrentLimit.Value = (unpacker.get(16))
        
        self.EVSE_MinimumVoltageLimit.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff05
/////////////////////////////////////////////////////////////////////////// """
class CCL_VersionInformation:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_hwversion=0, ccl_canversion=0, ccl_swmajorversion=0, ccl_swbuildversion=0, ccl_swminorversion=0):

        self.CCL_HWVersion = ccl_hwversion
        self.CCL_CANVersion = ccl_canversion
        self.CCL_SWMajorVersion = ccl_swmajorversion
        self.CCL_SWBuildVersion = ccl_swbuildversion
        self.CCL_SWMinorVersion = ccl_swminorversion

        self.PGN = PGNumber.PGNCCL_VersionInformation
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_HWVersion=" + str(self.CCL_HWVersion)
                 + " " +
                "CCL_CANVersion=" + str(self.CCL_CANVersion)
                 + " " +
                "CCL_SWMajorVersion=" + str(self.CCL_SWMajorVersion)
                 + " " +
                "CCL_SWBuildVersion=" + str(self.CCL_SWBuildVersion)
                 + " " +
                "CCL_SWMinorVersion=" + str(self.CCL_SWMinorVersion)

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

        

        packer.add(staticCast32(self.CCL_HWVersion), 8)
        

        packer.add(staticCast32(self.CCL_CANVersion), 8)
        

        packer.add(staticCast32(self.CCL_SWMajorVersion), 8)
        

        packer.add(staticCast32(self.CCL_SWBuildVersion), 8)
        

        packer.add(staticCast32(self.CCL_SWMinorVersion), 8)
        
        # 24 bit fill
        packer.add( 0, 24 )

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

        
        self.CCL_HWVersion = (unpacker.get(8))
        
        self.CCL_CANVersion = (unpacker.get(8))
        
        self.CCL_SWMajorVersion = (unpacker.get(8))
        
        self.CCL_SWBuildVersion = (unpacker.get(8))
        
        self.CCL_SWMinorVersion = (unpacker.get(8))
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff06
/////////////////////////////////////////////////////////////////////////// """
class CCL_SafePlugStates:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_crc=0, ccl_sequencecounter=InTechCCLTypes.CounterShort(0), ccl_hvsw1staterequest=InTechCCLTypes.SwitchStateDemand(0), ccl_hvsw2staterequest=InTechCCLTypes.SwitchStateDemand(0), ccl_plugstate=InTechCCLTypes.PlugState(0), ccl_il1state=InTechCCLTypes.SwitchStateFeedback(0), ccl_il2state=InTechCCLTypes.SwitchStateFeedback(0), ccl_emergencyshutdown=False, ccl_deactivateevisomeasurement=InTechCCLTypes.Discrete(0), ccl_safeproximitypinstate=InTechCCLTypes.CCSPlugType(0)):

        self.CCL_CRC = ccl_crc
        self.CCL_SequenceCounter = ccl_sequencecounter
        self.CCL_HVSW1StateRequest = ccl_hvsw1staterequest
        self.CCL_HVSW2StateRequest = ccl_hvsw2staterequest
        self.CCL_PlugState = ccl_plugstate
        self.CCL_IL1State = ccl_il1state
        self.CCL_IL2State = ccl_il2state
        self.CCL_EmergencyShutdown = ccl_emergencyshutdown
        self.CCL_DeactivateEVIsoMeasurement = ccl_deactivateevisomeasurement
        self.CCL_SafeProximityPinState = ccl_safeproximitypinstate

        self.PGN = PGNumber.PGNCCL_SafePlugStates
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_CRC=" + str(self.CCL_CRC)
                 + " " +
                "CCL_SequenceCounter=" + str(self.CCL_SequenceCounter)
                 + " " +
                "CCL_HVSW1StateRequest=" + str(self.CCL_HVSW1StateRequest)
                 + " " +
                "CCL_HVSW2StateRequest=" + str(self.CCL_HVSW2StateRequest)
                 + " " +
                "CCL_PlugState=" + str(self.CCL_PlugState)
                 + " " +
                "CCL_IL1State=" + str(self.CCL_IL1State)
                 + " " +
                "CCL_IL2State=" + str(self.CCL_IL2State)
                 + " " +
                "CCL_EmergencyShutdown=" + str(self.CCL_EmergencyShutdown)
                 + " " +
                "CCL_DeactivateEVIsoMeasurement=" + str(self.CCL_DeactivateEVIsoMeasurement)
                 + " " +
                "CCL_SafeProximityPinState=" + str(self.CCL_SafeProximityPinState)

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

        

        packer.add(staticCast32(self.CCL_CRC), 8)
        

        packer.add(staticCast32(self.CCL_SequenceCounter.Value), 4)
        

        packer.add(staticCast32(self.CCL_HVSW1StateRequest), 2)
        

        packer.add(staticCast32(self.CCL_HVSW2StateRequest), 2)
        

        packer.add(staticCast32(self.CCL_PlugState), 4)
        

        packer.add(staticCast32(self.CCL_IL1State), 2)
        

        packer.add(staticCast32(self.CCL_IL2State), 2)
        

        packer.add(staticCast32(self.CCL_EmergencyShutdown), 1)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.CCL_DeactivateEVIsoMeasurement), 2)
        

        packer.add(staticCast32(self.CCL_SafeProximityPinState), 4)
        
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

        
        self.CCL_CRC = (unpacker.get(8))
        
        self.CCL_SequenceCounter.Value = (unpacker.get(4))
        
        CCL_HVSW1StateRequestRawValue = (unpacker.get(2))
        try:
            self.CCL_HVSW1StateRequest = InTechCCLTypes.SwitchStateDemand(CCL_HVSW1StateRequestRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_HVSW1StateRequest and reinterpret it to the correct enum if required.
            self.CCL_HVSW1StateRequest = CCL_HVSW1StateRequestRawValue
        
        CCL_HVSW2StateRequestRawValue = (unpacker.get(2))
        try:
            self.CCL_HVSW2StateRequest = InTechCCLTypes.SwitchStateDemand(CCL_HVSW2StateRequestRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_HVSW2StateRequest and reinterpret it to the correct enum if required.
            self.CCL_HVSW2StateRequest = CCL_HVSW2StateRequestRawValue
        
        CCL_PlugStateRawValue = (unpacker.get(4))
        try:
            self.CCL_PlugState = InTechCCLTypes.PlugState(CCL_PlugStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_PlugState and reinterpret it to the correct enum if required.
            self.CCL_PlugState = CCL_PlugStateRawValue
        
        CCL_IL1StateRawValue = (unpacker.get(2))
        try:
            self.CCL_IL1State = InTechCCLTypes.SwitchStateFeedback(CCL_IL1StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_IL1State and reinterpret it to the correct enum if required.
            self.CCL_IL1State = CCL_IL1StateRawValue
        
        CCL_IL2StateRawValue = (unpacker.get(2))
        try:
            self.CCL_IL2State = InTechCCLTypes.SwitchStateFeedback(CCL_IL2StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_IL2State and reinterpret it to the correct enum if required.
            self.CCL_IL2State = CCL_IL2StateRawValue
        
        self.CCL_EmergencyShutdown = (unpacker.get(1))
        
        # 1 bit fill
        unpacker.skip(1);
        
        CCL_DeactivateEVIsoMeasurementRawValue = (unpacker.get(2))
        try:
            self.CCL_DeactivateEVIsoMeasurement = InTechCCLTypes.Discrete(CCL_DeactivateEVIsoMeasurementRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_DeactivateEVIsoMeasurement and reinterpret it to the correct enum if required.
            self.CCL_DeactivateEVIsoMeasurement = CCL_DeactivateEVIsoMeasurementRawValue
        
        CCL_SafeProximityPinStateRawValue = (unpacker.get(4))
        try:
            self.CCL_SafeProximityPinState = InTechCCLTypes.CCSPlugType(CCL_SafeProximityPinStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_SafeProximityPinState and reinterpret it to the correct enum if required.
            self.CCL_SafeProximityPinState = CCL_SafeProximityPinStateRawValue
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff07
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEChargingValues_2:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_presentcurrent=InTechCCLTypes.CurrentBipolar(0), evse_presentvoltage=InTechCCLTypes.Voltage(0)):

        self.EVSE_PresentCurrent = evse_presentcurrent
        self.EVSE_PresentVoltage = evse_presentvoltage

        self.PGN = PGNumber.PGNCCL_EVSEChargingValues_2
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_PresentCurrent=" + str(self.EVSE_PresentCurrent)
                 + " " +
                "EVSE_PresentVoltage=" + str(self.EVSE_PresentVoltage)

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

        

        packer.add(staticCast32(self.EVSE_PresentCurrent.Value), 16)
        

        packer.add(staticCast32(self.EVSE_PresentVoltage.Value), 16)
        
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

        
        self.EVSE_PresentCurrent.Value = (unpacker.get(16))
        
        self.EVSE_PresentVoltage.Value = (unpacker.get(16))
        
        # 32 bit fill
        unpacker.skip(32);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the base variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_EVSEID_Mux'.
                This PG should not be sent directly.: 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid_mux=InTechCCLTypes.EVSEIDSequenceNumber(0)):

        self.EVSE_EVSEID_Mux = evse_evseid_mux

        self.PGN = PGNumber.PGNCCL_EVSEID
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        
        # 56 bit fill
        packer.add( 0, 56 )
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        # 56 bit fill
        unpacker.skip(56);
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '1' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_1:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID1

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid1=InTechCCLTypes.IDSegment(0)):

        self.EVSE_EVSEID1 = evse_evseid1

        self.PGN = PGNumber.PGNCCL_EVSEID_1
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID1=" + str(self.EVSE_EVSEID1)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast64(self.EVSE_EVSEID1.Value), 56)
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID1.Value = (unpacker.get(56))
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '2' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_2:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID2

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid2=InTechCCLTypes.IDSegment(0)):

        self.EVSE_EVSEID2 = evse_evseid2

        self.PGN = PGNumber.PGNCCL_EVSEID_2
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID2=" + str(self.EVSE_EVSEID2)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast64(self.EVSE_EVSEID2.Value), 56)
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID2.Value = (unpacker.get(56))
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '3' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_3:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID3

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid3=InTechCCLTypes.IDSegment(0)):

        self.EVSE_EVSEID3 = evse_evseid3

        self.PGN = PGNumber.PGNCCL_EVSEID_3
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID3=" + str(self.EVSE_EVSEID3)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast64(self.EVSE_EVSEID3.Value), 56)
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID3.Value = (unpacker.get(56))
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '4' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_4:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID4

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid4=InTechCCLTypes.IDSegment(0)):

        self.EVSE_EVSEID4 = evse_evseid4

        self.PGN = PGNumber.PGNCCL_EVSEID_4
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID4=" + str(self.EVSE_EVSEID4)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast64(self.EVSE_EVSEID4.Value), 56)
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID4.Value = (unpacker.get(56))
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '5' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_5:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID5

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid5=InTechCCLTypes.IDSegment(0)):

        self.EVSE_EVSEID5 = evse_evseid5

        self.PGN = PGNumber.PGNCCL_EVSEID_5
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID5=" + str(self.EVSE_EVSEID5)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast64(self.EVSE_EVSEID5.Value), 56)
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID5.Value = (unpacker.get(56))
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the '6' variant for the multiplexed PG 'CCL_EVSEID'.
                All variants share the same PGN: 65288.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEID_6:
    
    EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber.EVSEID6

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_evseid6=InTechCCLTypes.EVSEFinalIDSegmentTruncated(0)):

        self.EVSE_EVSEID6 = evse_evseid6

        self.PGN = PGNumber.PGNCCL_EVSEID_6
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_EVSEID6=" + str(self.EVSE_EVSEID6)
                 + " " +
                "EVSE_EVSEID_Mux=" + str(self.EVSE_EVSEID_Mux)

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

        

        packer.add(staticCast32(self.EVSE_EVSEID6.Value), 24)
        
        # 32 bit fill
        packer.add( 0, 32 )
        

        packer.add(staticCast32(self.EVSE_EVSEID_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )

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

        
        self.EVSE_EVSEID6.Value = (unpacker.get(24))
        
        # 32 bit fill
        unpacker.skip(32);
        
        EVSE_EVSEID_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_EVSEID_Mux = InTechCCLTypes.EVSEIDSequenceNumber(EVSE_EVSEID_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_EVSEID_Mux and reinterpret it to the correct enum if required.
            self.EVSE_EVSEID_Mux = EVSE_EVSEID_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff09
/////////////////////////////////////////////////////////////////////////// """
class CCL_Temperature:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_inletdctemperature=InTechCCLTypes.Temperature(0), ccl_inletpt1temperature=InTechCCLTypes.Temperature(0), ccl_inletpt2temperature=InTechCCLTypes.Temperature(0), ccl_auxiliarytemperature=InTechCCLTypes.Temperature(0)):

        self.CCL_InletDCTemperature = ccl_inletdctemperature
        self.CCL_InletPT1Temperature = ccl_inletpt1temperature
        self.CCL_InletPT2Temperature = ccl_inletpt2temperature
        self.CCL_AuxiliaryTemperature = ccl_auxiliarytemperature

        self.PGN = PGNumber.PGNCCL_Temperature
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_InletDCTemperature=" + str(self.CCL_InletDCTemperature)
                 + " " +
                "CCL_InletPT1Temperature=" + str(self.CCL_InletPT1Temperature)
                 + " " +
                "CCL_InletPT2Temperature=" + str(self.CCL_InletPT2Temperature)
                 + " " +
                "CCL_AuxiliaryTemperature=" + str(self.CCL_AuxiliaryTemperature)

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

        

        packer.add(staticCast32(self.CCL_InletDCTemperature.Value), 16)
        

        packer.add(staticCast32(self.CCL_InletPT1Temperature.Value), 16)
        

        packer.add(staticCast32(self.CCL_InletPT2Temperature.Value), 16)
        

        packer.add(staticCast32(self.CCL_AuxiliaryTemperature.Value), 16)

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

        
        self.CCL_InletDCTemperature.Value = (unpacker.get(16))
        
        self.CCL_InletPT1Temperature.Value = (unpacker.get(16))
        
        self.CCL_InletPT2Temperature.Value = (unpacker.get(16))
        
        self.CCL_AuxiliaryTemperature.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff0a
/////////////////////////////////////////////////////////////////////////// """
class CCL_External_AC:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_proximitypinstate=InTechCCLTypes.CCSPlugType(0), ccl_controlpilotstate=InTechCCLTypes.ControlPilotState(0), ccl_acchargingpossible=False, ccl_controlpilotdutycycle=InTechCCLTypes.DutyCycle(0), ccl_inletactemperature=InTechCCLTypes.Temperature(0)):

        self.CCL_ProximityPinState = ccl_proximitypinstate
        self.CCL_ControlPilotState = ccl_controlpilotstate
        self.CCL_ACChargingPossible = ccl_acchargingpossible
        self.CCL_ControlPilotDutyCycle = ccl_controlpilotdutycycle
        self.CCL_InletACTemperature = ccl_inletactemperature

        self.PGN = PGNumber.PGNCCL_External_AC
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_ProximityPinState=" + str(self.CCL_ProximityPinState)
                 + " " +
                "CCL_ControlPilotState=" + str(self.CCL_ControlPilotState)
                 + " " +
                "CCL_ACChargingPossible=" + str(self.CCL_ACChargingPossible)
                 + " " +
                "CCL_ControlPilotDutyCycle=" + str(self.CCL_ControlPilotDutyCycle)
                 + " " +
                "CCL_InletACTemperature=" + str(self.CCL_InletACTemperature)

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

        
        # 8 bit fill
        packer.add( 0, 8 )
        

        packer.add(staticCast32(self.CCL_ProximityPinState), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.CCL_ControlPilotState), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.CCL_ACChargingPossible), 1)
        

        packer.add(staticCast32(self.CCL_ControlPilotDutyCycle.Value), 7)
        

        packer.add(staticCast32(self.CCL_InletACTemperature.Value), 16)
        
        # 16 bit fill
        packer.add( 0, 16 )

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

        
        # 8 bit fill
        unpacker.skip(8);
        
        CCL_ProximityPinStateRawValue = (unpacker.get(4))
        try:
            self.CCL_ProximityPinState = InTechCCLTypes.CCSPlugType(CCL_ProximityPinStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ProximityPinState and reinterpret it to the correct enum if required.
            self.CCL_ProximityPinState = CCL_ProximityPinStateRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        CCL_ControlPilotStateRawValue = (unpacker.get(4))
        try:
            self.CCL_ControlPilotState = InTechCCLTypes.ControlPilotState(CCL_ControlPilotStateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of CCL_ControlPilotState and reinterpret it to the correct enum if required.
            self.CCL_ControlPilotState = CCL_ControlPilotStateRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.CCL_ACChargingPossible = (unpacker.get(1))
        
        self.CCL_ControlPilotDutyCycle.Value = (unpacker.get(7))
        
        self.CCL_InletACTemperature.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the base variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_ACDCPower_Mux'.
                This PG should not be sent directly.: 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_acdcpower_mux=InTechCCLTypes.EVSEACDCParameterID(0)):

        self.EVSE_ACDCPower_Mux = evse_acdcpower_mux

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)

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

        
        # 12 bit fill
        packer.add( 0, 12 )
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        
        # 48 bit fill
        packer.add( 0, 48 )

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

        
        # 12 bit fill
        unpacker.skip(12);
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        # 48 bit fill
        unpacker.skip(48);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'DC Max Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_DCMaxDischargeValues:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.DCMaxDischargeValues

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_maximumdischargecurrentlim=InTechCCLTypes.CurrentDischarge(0), evse_maximumdischargepowerlimit=InTechCCLTypes.PowerHigh(0)):

        self.EVSE_MaximumDischargeCurrentLim = evse_maximumdischargecurrentlim
        self.EVSE_MaximumDischargePowerLimit = evse_maximumdischargepowerlimit

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_DCMaxDischargeValues
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_MaximumDischargeCurrentLim=" + str(self.EVSE_MaximumDischargeCurrentLim)
                 + " " +
                "EVSE_MaximumDischargePowerLimit=" + str(self.EVSE_MaximumDischargePowerLimit)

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

        
        # 12 bit fill
        packer.add( 0, 12 )
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_MaximumDischargeCurrentLim.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MaximumDischargePowerLimit.Value), 16)
        
        # 16 bit fill
        packer.add( 0, 16 )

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

        
        # 12 bit fill
        unpacker.skip(12);
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_MaximumDischargeCurrentLim.Value = (unpacker.get(16))
        
        self.EVSE_MaximumDischargePowerLimit.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'DC Min Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_DCMinDischargeValues:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.DCMinDischargeValues

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_minimumdischargecurrentlim=InTechCCLTypes.CurrentDischarge(0), evse_minimumdischargepowerlimit=InTechCCLTypes.PowerHigh(0)):

        self.EVSE_MinimumDischargeCurrentLim = evse_minimumdischargecurrentlim
        self.EVSE_MinimumDischargePowerLimit = evse_minimumdischargepowerlimit

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_DCMinDischargeValues
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_MinimumDischargeCurrentLim=" + str(self.EVSE_MinimumDischargeCurrentLim)
                 + " " +
                "EVSE_MinimumDischargePowerLimit=" + str(self.EVSE_MinimumDischargePowerLimit)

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

        
        # 12 bit fill
        packer.add( 0, 12 )
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_MinimumDischargeCurrentLim.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MinimumDischargePowerLimit.Value), 16)
        
        # 16 bit fill
        packer.add( 0, 16 )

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

        
        # 12 bit fill
        unpacker.skip(12);
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_MinimumDischargeCurrentLim.Value = (unpacker.get(16))
        
        self.EVSE_MinimumDischargePowerLimit.Value = (unpacker.get(16))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'AC/DC MinChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_ACDCMinChargePower:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.ACDCMinChargePower

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_minimumchargepowerlimit=InTechCCLTypes.PowerHigh(0), evse_minimumchargepowerlimit_l2=InTechCCLTypes.PowerHigh(0), evse_minimumchargepowerlimit_l3=InTechCCLTypes.PowerHigh(0)):

        self.EVSE_MinimumChargePowerLimit = evse_minimumchargepowerlimit
        self.EVSE_MinimumChargePowerLimit_L2 = evse_minimumchargepowerlimit_l2
        self.EVSE_MinimumChargePowerLimit_L3 = evse_minimumchargepowerlimit_l3

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_ACDCMinChargePower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_MinimumChargePowerLimit=" + str(self.EVSE_MinimumChargePowerLimit)
                 + " " +
                "EVSE_MinimumChargePowerLimit_L2=" + str(self.EVSE_MinimumChargePowerLimit_L2)
                 + " " +
                "EVSE_MinimumChargePowerLimit_L3=" + str(self.EVSE_MinimumChargePowerLimit_L3)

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

        
        # 12 bit fill
        packer.add( 0, 12 )
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_MinimumChargePowerLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MinimumChargePowerLimit_L2.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MinimumChargePowerLimit_L3.Value), 16)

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

        
        # 12 bit fill
        unpacker.skip(12);
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_MinimumChargePowerLimit.Value = (unpacker.get(16))
        
        self.EVSE_MinimumChargePowerLimit_L2.Value = (unpacker.get(16))
        
        self.EVSE_MinimumChargePowerLimit_L3.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'AC Max ChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_ACMaxChargePower:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.ACMaxChargePower

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_nominalfrequency=InTechCCLTypes.Frequency(0), evse_maximumchargepowerlimit=InTechCCLTypes.PowerHigh(0), evse_maximumchargepowerlimit_l2=InTechCCLTypes.PowerHigh(0), evse_maximumchargepowerlimit_l3=InTechCCLTypes.PowerHigh(0)):

        self.EVSE_NominalFrequency = evse_nominalfrequency
        self.EVSE_MaximumChargePowerLimit = evse_maximumchargepowerlimit
        self.EVSE_MaximumChargePowerLimit_L2 = evse_maximumchargepowerlimit_l2
        self.EVSE_MaximumChargePowerLimit_L3 = evse_maximumchargepowerlimit_l3

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_ACMaxChargePower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_NominalFrequency=" + str(self.EVSE_NominalFrequency)
                 + " " +
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_MaximumChargePowerLimit=" + str(self.EVSE_MaximumChargePowerLimit)
                 + " " +
                "EVSE_MaximumChargePowerLimit_L2=" + str(self.EVSE_MaximumChargePowerLimit_L2)
                 + " " +
                "EVSE_MaximumChargePowerLimit_L3=" + str(self.EVSE_MaximumChargePowerLimit_L3)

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

        

        packer.add(staticCast32(self.EVSE_NominalFrequency.Value), 12)
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_MaximumChargePowerLimit.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MaximumChargePowerLimit_L2.Value), 16)
        

        packer.add(staticCast32(self.EVSE_MaximumChargePowerLimit_L3.Value), 16)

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

        
        self.EVSE_NominalFrequency.Value = (unpacker.get(12))
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_MaximumChargePowerLimit.Value = (unpacker.get(16))
        
        self.EVSE_MaximumChargePowerLimit_L2.Value = (unpacker.get(16))
        
        self.EVSE_MaximumChargePowerLimit_L3.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'AC PresentActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_ACPresentActivePower:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.ACPresentActivePower

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_maximumpowerasymmetrylimit=InTechCCLTypes.PowerShortish(0), evse_presentactivepower=InTechCCLTypes.PowerBipolar(0), evse_presentactivepower_l2=InTechCCLTypes.PowerBipolar(0), evse_presentactivepower_l3=InTechCCLTypes.PowerBipolar(0)):

        self.EVSE_MaximumPowerAsymmetryLimit = evse_maximumpowerasymmetrylimit
        self.EVSE_PresentActivePower = evse_presentactivepower
        self.EVSE_PresentActivePower_L2 = evse_presentactivepower_l2
        self.EVSE_PresentActivePower_L3 = evse_presentactivepower_l3

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_ACPresentActivePower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_MaximumPowerAsymmetryLimit=" + str(self.EVSE_MaximumPowerAsymmetryLimit)
                 + " " +
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_PresentActivePower=" + str(self.EVSE_PresentActivePower)
                 + " " +
                "EVSE_PresentActivePower_L2=" + str(self.EVSE_PresentActivePower_L2)
                 + " " +
                "EVSE_PresentActivePower_L3=" + str(self.EVSE_PresentActivePower_L3)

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

        

        packer.add(staticCast32(self.EVSE_MaximumPowerAsymmetryLimit.Value), 12)
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_PresentActivePower.Value), 16)
        

        packer.add(staticCast32(self.EVSE_PresentActivePower_L2.Value), 16)
        

        packer.add(staticCast32(self.EVSE_PresentActivePower_L3.Value), 16)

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

        
        self.EVSE_MaximumPowerAsymmetryLimit.Value = (unpacker.get(12))
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_PresentActivePower.Value = (unpacker.get(16))
        
        self.EVSE_PresentActivePower_L2.Value = (unpacker.get(16))
        
        self.EVSE_PresentActivePower_L3.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'AC TargetActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_ACTargetActivePower:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.ACTargetActivePower

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_targetfrequency=InTechCCLTypes.Frequency(0), evse_targetactivepower=InTechCCLTypes.PowerBipolar(0), evse_targetactivepower_l2=InTechCCLTypes.PowerBipolar(0), evse_targetactivepower_l3=InTechCCLTypes.PowerBipolar(0)):

        self.EVSE_TargetFrequency = evse_targetfrequency
        self.EVSE_TargetActivePower = evse_targetactivepower
        self.EVSE_TargetActivePower_L2 = evse_targetactivepower_l2
        self.EVSE_TargetActivePower_L3 = evse_targetactivepower_l3

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_ACTargetActivePower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_TargetFrequency=" + str(self.EVSE_TargetFrequency)
                 + " " +
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_TargetActivePower=" + str(self.EVSE_TargetActivePower)
                 + " " +
                "EVSE_TargetActivePower_L2=" + str(self.EVSE_TargetActivePower_L2)
                 + " " +
                "EVSE_TargetActivePower_L3=" + str(self.EVSE_TargetActivePower_L3)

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

        

        packer.add(staticCast32(self.EVSE_TargetFrequency.Value), 12)
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_TargetActivePower.Value), 16)
        

        packer.add(staticCast32(self.EVSE_TargetActivePower_L2.Value), 16)
        

        packer.add(staticCast32(self.EVSE_TargetActivePower_L3.Value), 16)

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

        
        self.EVSE_TargetFrequency.Value = (unpacker.get(12))
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_TargetActivePower.Value = (unpacker.get(16))
        
        self.EVSE_TargetActivePower_L2.Value = (unpacker.get(16))
        
        self.EVSE_TargetActivePower_L3.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes

                This is the 'AC TargetReactivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
                All variants share the same PGN: 65291.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
/////////////////////////////////////////////////////////////////////////// """
class CCL_EVSEAcDcPower_ACTargetReactivePower:
    
    EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID.ACTargetReactivePower

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_targetreactivepower=InTechCCLTypes.PowerBipolar(0), evse_targetreactivepower_l2=InTechCCLTypes.PowerBipolar(0), evse_targetreactivepower_l3=InTechCCLTypes.PowerBipolar(0)):

        self.EVSE_TargetReactivePower = evse_targetreactivepower
        self.EVSE_TargetReactivePower_L2 = evse_targetreactivepower_l2
        self.EVSE_TargetReactivePower_L3 = evse_targetreactivepower_l3

        self.PGN = PGNumber.PGNCCL_EVSEAcDcPower_ACTargetReactivePower
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_ACDCPower_Mux=" + str(self.EVSE_ACDCPower_Mux)
                 + " " +
                "EVSE_TargetReactivePower=" + str(self.EVSE_TargetReactivePower)
                 + " " +
                "EVSE_TargetReactivePower_L2=" + str(self.EVSE_TargetReactivePower_L2)
                 + " " +
                "EVSE_TargetReactivePower_L3=" + str(self.EVSE_TargetReactivePower_L3)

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

        
        # 12 bit fill
        packer.add( 0, 12 )
        

        packer.add(staticCast32(self.EVSE_ACDCPower_Mux), 4)
        

        packer.add(staticCast32(self.EVSE_TargetReactivePower.Value), 16)
        

        packer.add(staticCast32(self.EVSE_TargetReactivePower_L2.Value), 16)
        

        packer.add(staticCast32(self.EVSE_TargetReactivePower_L3.Value), 16)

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

        
        # 12 bit fill
        unpacker.skip(12);
        
        EVSE_ACDCPower_MuxRawValue = (unpacker.get(4))
        try:
            self.EVSE_ACDCPower_Mux = InTechCCLTypes.EVSEACDCParameterID(EVSE_ACDCPower_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_ACDCPower_Mux and reinterpret it to the correct enum if required.
            self.EVSE_ACDCPower_Mux = EVSE_ACDCPower_MuxRawValue
        
        self.EVSE_TargetReactivePower.Value = (unpacker.get(16))
        
        self.EVSE_TargetReactivePower_L2.Value = (unpacker.get(16))
        
        self.EVSE_TargetReactivePower_L3.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff0c
/////////////////////////////////////////////////////////////////////////// """
class CCL_Vdv261:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, evse_vdv261_driveoff=InTechCCLTypes.TimeInterval(0), evse_vdv261_prec_dsrd=InTechCCLTypes.EVSEPrecondition(0), evse_vdv261_prec_hvac=InTechCCLTypes.AirConditioningPrecondition(0), evse_vdv261_ambienttemp=InTechCCLTypes.TemperatureAmbient(0)):

        self.EVSE_VDV261_Driveoff = evse_vdv261_driveoff
        self.EVSE_VDV261_Prec_Dsrd = evse_vdv261_prec_dsrd
        self.EVSE_VDV261_Prec_Hvac = evse_vdv261_prec_hvac
        self.EVSE_VDV261_Ambienttemp = evse_vdv261_ambienttemp

        self.PGN = PGNumber.PGNCCL_Vdv261
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "EVSE_VDV261_Driveoff=" + str(self.EVSE_VDV261_Driveoff)
                 + " " +
                "EVSE_VDV261_Prec_Dsrd=" + str(self.EVSE_VDV261_Prec_Dsrd)
                 + " " +
                "EVSE_VDV261_Prec_Hvac=" + str(self.EVSE_VDV261_Prec_Hvac)
                 + " " +
                "EVSE_VDV261_Ambienttemp=" + str(self.EVSE_VDV261_Ambienttemp)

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

        

        packer.add(staticCast32(self.EVSE_VDV261_Driveoff.Value), 16)
        

        packer.add(staticCast32(self.EVSE_VDV261_Prec_Dsrd), 8)
        

        packer.add(staticCast32(self.EVSE_VDV261_Prec_Hvac), 2)
        
        # 6 bit fill
        packer.add( 0, 6 )
        

        packer.add(staticCast32(self.EVSE_VDV261_Ambienttemp.Value), 8)
        
        # 24 bit fill
        packer.add( 0, 24 )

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

        
        self.EVSE_VDV261_Driveoff.Value = (unpacker.get(16))
        
        EVSE_VDV261_Prec_DsrdRawValue = (unpacker.get(8))
        try:
            self.EVSE_VDV261_Prec_Dsrd = InTechCCLTypes.EVSEPrecondition(EVSE_VDV261_Prec_DsrdRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_VDV261_Prec_Dsrd and reinterpret it to the correct enum if required.
            self.EVSE_VDV261_Prec_Dsrd = EVSE_VDV261_Prec_DsrdRawValue
        
        EVSE_VDV261_Prec_HvacRawValue = (unpacker.get(2))
        try:
            self.EVSE_VDV261_Prec_Hvac = InTechCCLTypes.AirConditioningPrecondition(EVSE_VDV261_Prec_HvacRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of EVSE_VDV261_Prec_Hvac and reinterpret it to the correct enum if required.
            self.EVSE_VDV261_Prec_Hvac = EVSE_VDV261_Prec_HvacRawValue
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.EVSE_VDV261_Ambienttemp.Value = (unpacker.get(8))
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff0d
/////////////////////////////////////////////////////////////////////////// """
class CCL_TemperatureResistors:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_pt1resistor=InTechCCLTypes.Resistance(0), ccl_pt2resistor=InTechCCLTypes.Resistance(0), ccl_pt3resistor=InTechCCLTypes.Resistance(0), ccl_pt4resistor=InTechCCLTypes.Resistance(0)):

        self.CCL_Pt1Resistor = ccl_pt1resistor
        self.CCL_Pt2Resistor = ccl_pt2resistor
        self.CCL_Pt3Resistor = ccl_pt3resistor
        self.CCL_Pt4Resistor = ccl_pt4resistor

        self.PGN = PGNumber.PGNCCL_TemperatureResistors
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_Pt1Resistor=" + str(self.CCL_Pt1Resistor)
                 + " " +
                "CCL_Pt2Resistor=" + str(self.CCL_Pt2Resistor)
                 + " " +
                "CCL_Pt3Resistor=" + str(self.CCL_Pt3Resistor)
                 + " " +
                "CCL_Pt4Resistor=" + str(self.CCL_Pt4Resistor)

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

        

        packer.add(staticCast32(self.CCL_Pt1Resistor.Value), 16)
        

        packer.add(staticCast32(self.CCL_Pt2Resistor.Value), 16)
        

        packer.add(staticCast32(self.CCL_Pt3Resistor.Value), 16)
        

        packer.add(staticCast32(self.CCL_Pt4Resistor.Value), 16)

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

        
        self.CCL_Pt1Resistor.Value = (unpacker.get(16))
        
        self.CCL_Pt2Resistor.Value = (unpacker.get(16))
        
        self.CCL_Pt3Resistor.Value = (unpacker.get(16))
        
        self.CCL_Pt4Resistor.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff10
/////////////////////////////////////////////////////////////////////////// """
class VCU_ChargingValues:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evtargetcurrent=InTechCCLTypes.CurrentBipolar(0), vcu_evtargetvoltage=InTechCCLTypes.Voltage(0), vcu_evsoc=InTechCCLTypes.StateOfCharge(0), vcu_everror=InTechCCLTypes.VCUErrorNumber(0), vcu_evenergyrequest=InTechCCLTypes.BatteryEnergyBipolar(0)):

        self.VCU_EVTargetCurrent = vcu_evtargetcurrent
        self.VCU_EVTargetVoltage = vcu_evtargetvoltage
        self.VCU_EVSOC = vcu_evsoc
        self.VCU_EVError = vcu_everror
        self.VCU_EVEnergyRequest = vcu_evenergyrequest

        self.PGN = PGNumber.PGNVCU_ChargingValues
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_EVTargetCurrent=" + str(self.VCU_EVTargetCurrent)
                 + " " +
                "VCU_EVTargetVoltage=" + str(self.VCU_EVTargetVoltage)
                 + " " +
                "VCU_EVSOC=" + str(self.VCU_EVSOC)
                 + " " +
                "VCU_EVError=" + str(self.VCU_EVError)
                 + " " +
                "VCU_EVEnergyRequest=" + str(self.VCU_EVEnergyRequest)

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

        

        packer.add(staticCast32(self.VCU_EVTargetCurrent.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVTargetVoltage.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVSOC.Value), 8)
        

        packer.add(staticCast32(self.VCU_EVError), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.VCU_EVEnergyRequest.Value), 16)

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

        
        self.VCU_EVTargetCurrent.Value = (unpacker.get(16))
        
        self.VCU_EVTargetVoltage.Value = (unpacker.get(16))
        
        self.VCU_EVSOC.Value = (unpacker.get(8))
        
        VCU_EVErrorRawValue = (unpacker.get(4))
        try:
            self.VCU_EVError = InTechCCLTypes.VCUErrorNumber(VCU_EVErrorRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_EVError and reinterpret it to the correct enum if required.
            self.VCU_EVError = VCU_EVErrorRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_EVEnergyRequest.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff11
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitsSettings:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evmaximumcurrentlimit=InTechCCLTypes.CurrentHigh(0), vcu_evmaximumpowerlimit=InTechCCLTypes.PowerHigh(0), vcu_evmaximumvoltagelimit=InTechCCLTypes.Voltage(0), vcu_evenergycapacity=InTechCCLTypes.BatteryEnergy(0)):

        self.VCU_EVMaximumCurrentLimit = vcu_evmaximumcurrentlimit
        self.VCU_EVMaximumPowerLimit = vcu_evmaximumpowerlimit
        self.VCU_EVMaximumVoltageLimit = vcu_evmaximumvoltagelimit
        self.VCU_EVEnergyCapacity = vcu_evenergycapacity

        self.PGN = PGNumber.PGNVCU_LimitsSettings
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_EVMaximumCurrentLimit=" + str(self.VCU_EVMaximumCurrentLimit)
                 + " " +
                "VCU_EVMaximumPowerLimit=" + str(self.VCU_EVMaximumPowerLimit)
                 + " " +
                "VCU_EVMaximumVoltageLimit=" + str(self.VCU_EVMaximumVoltageLimit)
                 + " " +
                "VCU_EVEnergyCapacity=" + str(self.VCU_EVEnergyCapacity)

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

        

        packer.add(staticCast32(self.VCU_EVMaximumCurrentLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumPowerLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumVoltageLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVEnergyCapacity.Value), 16)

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

        
        self.VCU_EVMaximumCurrentLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumPowerLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumVoltageLimit.Value = (unpacker.get(16))
        
        self.VCU_EVEnergyCapacity.Value = (unpacker.get(16))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff12
/////////////////////////////////////////////////////////////////////////// """
class VCU_ChargingPermission:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_lockpermission=False, vcu_unlockpermission=False, vcu_hvready=False, vcu_chargepermission=False, vcu_restartchargingcycle=InTechCCLTypes.RestartSignal(0), vcu_pauserequest=False, vcu_renegotiation=False, vcu_sleeprequest=InTechCCLTypes.SleepRequest(0), vcu_silentrequest=InTechCCLTypes.SilentRequest(0), vcu_fakedisconnect=InTechCCLTypes.FakeDisconnectDemand(0)):

        self.VCU_LockPermission = vcu_lockpermission
        self.VCU_UnlockPermission = vcu_unlockpermission
        self.VCU_HVReady = vcu_hvready
        self.VCU_ChargePermission = vcu_chargepermission
        self.VCU_RestartChargingCycle = vcu_restartchargingcycle
        self.VCU_PauseRequest = vcu_pauserequest
        self.VCU_Renegotiation = vcu_renegotiation
        self.VCU_SleepRequest = vcu_sleeprequest
        self.VCU_SilentRequest = vcu_silentrequest
        self.VCU_FakeDisconnect = vcu_fakedisconnect

        self.PGN = PGNumber.PGNVCU_ChargingPermission
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LockPermission=" + str(self.VCU_LockPermission)
                 + " " +
                "VCU_UnlockPermission=" + str(self.VCU_UnlockPermission)
                 + " " +
                "VCU_HVReady=" + str(self.VCU_HVReady)
                 + " " +
                "VCU_ChargePermission=" + str(self.VCU_ChargePermission)
                 + " " +
                "VCU_RestartChargingCycle=" + str(self.VCU_RestartChargingCycle)
                 + " " +
                "VCU_PauseRequest=" + str(self.VCU_PauseRequest)
                 + " " +
                "VCU_Renegotiation=" + str(self.VCU_Renegotiation)
                 + " " +
                "VCU_SleepRequest=" + str(self.VCU_SleepRequest)
                 + " " +
                "VCU_SilentRequest=" + str(self.VCU_SilentRequest)
                 + " " +
                "VCU_FakeDisconnect=" + str(self.VCU_FakeDisconnect)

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

        

        packer.add(staticCast32(self.VCU_LockPermission), 1)
        

        packer.add(staticCast32(self.VCU_UnlockPermission), 1)
        

        packer.add(staticCast32(self.VCU_HVReady), 1)
        

        packer.add(staticCast32(self.VCU_ChargePermission), 1)
        

        packer.add(staticCast32(self.VCU_RestartChargingCycle), 2)
        

        packer.add(staticCast32(self.VCU_PauseRequest), 1)
        

        packer.add(staticCast32(self.VCU_Renegotiation), 1)
        

        packer.add(staticCast32(self.VCU_SleepRequest), 2)
        

        packer.add(staticCast32(self.VCU_SilentRequest), 2)
        

        packer.add(staticCast32(self.VCU_FakeDisconnect), 2)
        
        # 50 bit fill
        packer.add( 0, 50 )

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

        
        self.VCU_LockPermission = (unpacker.get(1))
        
        self.VCU_UnlockPermission = (unpacker.get(1))
        
        self.VCU_HVReady = (unpacker.get(1))
        
        self.VCU_ChargePermission = (unpacker.get(1))
        
        VCU_RestartChargingCycleRawValue = (unpacker.get(2))
        try:
            self.VCU_RestartChargingCycle = InTechCCLTypes.RestartSignal(VCU_RestartChargingCycleRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_RestartChargingCycle and reinterpret it to the correct enum if required.
            self.VCU_RestartChargingCycle = VCU_RestartChargingCycleRawValue
        
        self.VCU_PauseRequest = (unpacker.get(1))
        
        self.VCU_Renegotiation = (unpacker.get(1))
        
        VCU_SleepRequestRawValue = (unpacker.get(2))
        try:
            self.VCU_SleepRequest = InTechCCLTypes.SleepRequest(VCU_SleepRequestRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_SleepRequest and reinterpret it to the correct enum if required.
            self.VCU_SleepRequest = VCU_SleepRequestRawValue
        
        VCU_SilentRequestRawValue = (unpacker.get(2))
        try:
            self.VCU_SilentRequest = InTechCCLTypes.SilentRequest(VCU_SilentRequestRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_SilentRequest and reinterpret it to the correct enum if required.
            self.VCU_SilentRequest = VCU_SilentRequestRawValue
        
        VCU_FakeDisconnectRawValue = (unpacker.get(2))
        try:
            self.VCU_FakeDisconnect = InTechCCLTypes.FakeDisconnectDemand(VCU_FakeDisconnectRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_FakeDisconnect and reinterpret it to the correct enum if required.
            self.VCU_FakeDisconnect = VCU_FakeDisconnectRawValue
        
        # 50 bit fill
        unpacker.skip(50);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff13
/////////////////////////////////////////////////////////////////////////// """
class VCU_EVEnergyOfferSchedule:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evpowerscheduleduration=InTechCCLTypes.TimeIntervalLong(0), vcu_evpowerscheduleindex=InTechCCLTypes.PowerScheduleIndex(0), vcu_evpowerschedulepower=InTechCCLTypes.PowerBipolar(0)):

        self.VCU_EVPowerScheduleDuration = vcu_evpowerscheduleduration
        self.VCU_EVPowerScheduleIndex = vcu_evpowerscheduleindex
        self.VCU_EVPowerSchedulePower = vcu_evpowerschedulepower

        self.PGN = PGNumber.PGNVCU_EVEnergyOfferSchedule
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_EVPowerScheduleDuration=" + str(self.VCU_EVPowerScheduleDuration)
                 + " " +
                "VCU_EVPowerScheduleIndex=" + str(self.VCU_EVPowerScheduleIndex)
                 + " " +
                "VCU_EVPowerSchedulePower=" + str(self.VCU_EVPowerSchedulePower)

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

        

        packer.add(staticCast32(self.VCU_EVPowerScheduleDuration.Value), 32)
        

        packer.add(staticCast32(self.VCU_EVPowerScheduleIndex.Value), 8)
        

        packer.add(staticCast32(self.VCU_EVPowerSchedulePower.Value), 16)
        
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

        
        self.VCU_EVPowerScheduleDuration.Value = (unpacker.get(32))
        
        self.VCU_EVPowerScheduleIndex.Value = (unpacker.get(8))
        
        self.VCU_EVPowerSchedulePower.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff14
/////////////////////////////////////////////////////////////////////////// """
class VCU_StateOfCharge:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evremainingtimetobulksoc=InTechCCLTypes.TimeIntervalLongish(0), vcu_evcabinconditioning=InTechCCLTypes.Discrete(0), vcu_evressconditioning=InTechCCLTypes.Discrete(0), vcu_evbulksoc=InTechCCLTypes.StateOfCharge(0), vcu_evremainingtimetofullsoc=InTechCCLTypes.TimeIntervalLongish(0), vcu_evbulkchargingcomplete=InTechCCLTypes.Discrete(0), vcu_evfullsoc=InTechCCLTypes.StateOfCharge(0)):

        self.VCU_EVRemainingTimeToBulkSoC = vcu_evremainingtimetobulksoc
        self.VCU_EVCabinConditioning = vcu_evcabinconditioning
        self.VCU_EVRESSConditioning = vcu_evressconditioning
        self.VCU_EVBulkSOC = vcu_evbulksoc
        self.VCU_EVRemainingTimeToFullSoC = vcu_evremainingtimetofullsoc
        self.VCU_EVBulkChargingComplete = vcu_evbulkchargingcomplete
        self.VCU_EVFullSOC = vcu_evfullsoc

        self.PGN = PGNumber.PGNVCU_StateOfCharge
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_EVRemainingTimeToBulkSoC=" + str(self.VCU_EVRemainingTimeToBulkSoC)
                 + " " +
                "VCU_EVCabinConditioning=" + str(self.VCU_EVCabinConditioning)
                 + " " +
                "VCU_EVRESSConditioning=" + str(self.VCU_EVRESSConditioning)
                 + " " +
                "VCU_EVBulkSOC=" + str(self.VCU_EVBulkSOC)
                 + " " +
                "VCU_EVRemainingTimeToFullSoC=" + str(self.VCU_EVRemainingTimeToFullSoC)
                 + " " +
                "VCU_EVBulkChargingComplete=" + str(self.VCU_EVBulkChargingComplete)
                 + " " +
                "VCU_EVFullSOC=" + str(self.VCU_EVFullSOC)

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

        

        packer.add(staticCast32(self.VCU_EVRemainingTimeToBulkSoC.Value), 18)
        

        packer.add(staticCast32(self.VCU_EVCabinConditioning), 2)
        

        packer.add(staticCast32(self.VCU_EVRESSConditioning), 2)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.VCU_EVBulkSOC.Value), 8)
        

        packer.add(staticCast32(self.VCU_EVRemainingTimeToFullSoC.Value), 18)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.VCU_EVBulkChargingComplete), 2)
        
        # 2 bit fill
        packer.add( 0, 2 )
        

        packer.add(staticCast32(self.VCU_EVFullSOC.Value), 8)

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

        
        self.VCU_EVRemainingTimeToBulkSoC.Value = (unpacker.get(18))
        
        VCU_EVCabinConditioningRawValue = (unpacker.get(2))
        try:
            self.VCU_EVCabinConditioning = InTechCCLTypes.Discrete(VCU_EVCabinConditioningRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_EVCabinConditioning and reinterpret it to the correct enum if required.
            self.VCU_EVCabinConditioning = VCU_EVCabinConditioningRawValue
        
        VCU_EVRESSConditioningRawValue = (unpacker.get(2))
        try:
            self.VCU_EVRESSConditioning = InTechCCLTypes.Discrete(VCU_EVRESSConditioningRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_EVRESSConditioning and reinterpret it to the correct enum if required.
            self.VCU_EVRESSConditioning = VCU_EVRESSConditioningRawValue
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.VCU_EVBulkSOC.Value = (unpacker.get(8))
        
        self.VCU_EVRemainingTimeToFullSoC.Value = (unpacker.get(18))
        
        # 2 bit fill
        unpacker.skip(2);
        
        VCU_EVBulkChargingCompleteRawValue = (unpacker.get(2))
        try:
            self.VCU_EVBulkChargingComplete = InTechCCLTypes.Discrete(VCU_EVBulkChargingCompleteRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_EVBulkChargingComplete and reinterpret it to the correct enum if required.
            self.VCU_EVBulkChargingComplete = VCU_EVBulkChargingCompleteRawValue
        
        # 2 bit fill
        unpacker.skip(2);
        
        self.VCU_EVFullSOC.Value = (unpacker.get(8))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff15
/////////////////////////////////////////////////////////////////////////// """
class VCU_SafeSignals:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_crc=0, vcu_sequencecounter=InTechCCLTypes.CounterShort(0), vcu_hvsw1state=InTechCCLTypes.SwitchStateFeedback(0), vcu_hvsw2state=InTechCCLTypes.SwitchStateFeedback(0), vcu_vehiclevoltage=InTechCCLTypes.Voltage(0), vcu_inletvoltage=InTechCCLTypes.Voltage(0), vcu_emergencyseparation=False):

        self.VCU_CRC = vcu_crc
        self.VCU_SequenceCounter = vcu_sequencecounter
        self.VCU_HVSW1State = vcu_hvsw1state
        self.VCU_HVSW2State = vcu_hvsw2state
        self.VCU_VehicleVoltage = vcu_vehiclevoltage
        self.VCU_InletVoltage = vcu_inletvoltage
        self.VCU_EmergencySeparation = vcu_emergencyseparation

        self.PGN = PGNumber.PGNVCU_SafeSignals
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_CRC=" + str(self.VCU_CRC)
                 + " " +
                "VCU_SequenceCounter=" + str(self.VCU_SequenceCounter)
                 + " " +
                "VCU_HVSW1State=" + str(self.VCU_HVSW1State)
                 + " " +
                "VCU_HVSW2State=" + str(self.VCU_HVSW2State)
                 + " " +
                "VCU_VehicleVoltage=" + str(self.VCU_VehicleVoltage)
                 + " " +
                "VCU_InletVoltage=" + str(self.VCU_InletVoltage)
                 + " " +
                "VCU_EmergencySeparation=" + str(self.VCU_EmergencySeparation)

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

        

        packer.add(staticCast32(self.VCU_CRC), 8)
        

        packer.add(staticCast32(self.VCU_SequenceCounter.Value), 4)
        

        packer.add(staticCast32(self.VCU_HVSW1State), 2)
        

        packer.add(staticCast32(self.VCU_HVSW2State), 2)
        

        packer.add(staticCast32(self.VCU_VehicleVoltage.Value), 16)
        

        packer.add(staticCast32(self.VCU_InletVoltage.Value), 16)
        

        packer.add(staticCast32(self.VCU_EmergencySeparation), 1)
        
        # 7 bit fill
        packer.add( 0, 7 )
        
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

        
        self.VCU_CRC = (unpacker.get(8))
        
        self.VCU_SequenceCounter.Value = (unpacker.get(4))
        
        VCU_HVSW1StateRawValue = (unpacker.get(2))
        try:
            self.VCU_HVSW1State = InTechCCLTypes.SwitchStateFeedback(VCU_HVSW1StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_HVSW1State and reinterpret it to the correct enum if required.
            self.VCU_HVSW1State = VCU_HVSW1StateRawValue
        
        VCU_HVSW2StateRawValue = (unpacker.get(2))
        try:
            self.VCU_HVSW2State = InTechCCLTypes.SwitchStateFeedback(VCU_HVSW2StateRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_HVSW2State and reinterpret it to the correct enum if required.
            self.VCU_HVSW2State = VCU_HVSW2StateRawValue
        
        self.VCU_VehicleVoltage.Value = (unpacker.get(16))
        
        self.VCU_InletVoltage.Value = (unpacker.get(16))
        
        self.VCU_EmergencySeparation = (unpacker.get(1))
        
        # 7 bit fill
        unpacker.skip(7);
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff16
/////////////////////////////////////////////////////////////////////////// """
class VCU_LEDControl:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_led1pwm=InTechCCLTypes.LEDBrightness(0), vcu_led2pwm=InTechCCLTypes.LEDBrightness(0), vcu_led3pwm=InTechCCLTypes.LEDBrightness(0), vcu_led4pwm=InTechCCLTypes.LEDBrightness(0)):

        self.VCU_LED1PWM = vcu_led1pwm
        self.VCU_LED2PWM = vcu_led2pwm
        self.VCU_LED3PWM = vcu_led3pwm
        self.VCU_LED4PWM = vcu_led4pwm

        self.PGN = PGNumber.PGNVCU_LEDControl
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LED1PWM=" + str(self.VCU_LED1PWM)
                 + " " +
                "VCU_LED2PWM=" + str(self.VCU_LED2PWM)
                 + " " +
                "VCU_LED3PWM=" + str(self.VCU_LED3PWM)
                 + " " +
                "VCU_LED4PWM=" + str(self.VCU_LED4PWM)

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

        

        packer.add(staticCast32(self.VCU_LED1PWM.Value), 10)
        
        # 6 bit fill
        packer.add( 0, 6 )
        

        packer.add(staticCast32(self.VCU_LED2PWM.Value), 10)
        
        # 6 bit fill
        packer.add( 0, 6 )
        

        packer.add(staticCast32(self.VCU_LED3PWM.Value), 10)
        
        # 6 bit fill
        packer.add( 0, 6 )
        

        packer.add(staticCast32(self.VCU_LED4PWM.Value), 10)
        
        # 6 bit fill
        packer.add( 0, 6 )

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

        
        self.VCU_LED1PWM.Value = (unpacker.get(10))
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.VCU_LED2PWM.Value = (unpacker.get(10))
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.VCU_LED3PWM.Value = (unpacker.get(10))
        
        # 6 bit fill
        unpacker.skip(6);
        
        self.VCU_LED4PWM.Value = (unpacker.get(10))
        
        # 6 bit fill
        unpacker.skip(6);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff17
/////////////////////////////////////////////////////////////////////////// """
class VCU_EVCCID:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evccidfield=0):

        self.VCU_EVCCIDField = vcu_evccidfield

        self.PGN = PGNumber.PGNVCU_EVCCID
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_EVCCIDField=" + str(self.VCU_EVCCIDField)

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

        

        packer.add(staticCast64(self.VCU_EVCCIDField), 64)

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

        
        self.VCU_EVCCIDField = (unpacker.get(64))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the base variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                When received, the actual variant must be determined using the multiplex discriminant field 'VCU_VDV261_Mux'.
                This PG should not be sent directly.: 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_mux=InTechCCLTypes.VDV261VehicleConditioningParameterID(0)):

        self.VCU_VDV261_Mux = vcu_vdv261_mux

        self.PGN = PGNumber.PGNVCU_Vdv261
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        
        # 56 bit fill
        packer.add( 0, 56 )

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        # 56 bit fill
        unpacker.skip(56);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '0' variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261_0:
    
    VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo0

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_vin0=InTechCCLTypes.IDSegment(0)):

        self.VCU_VDV261_Vin0 = vcu_vdv261_vin0

        self.PGN = PGNumber.PGNVCU_Vdv261_0
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)
                 + " " +
                "VCU_VDV261_Vin0=" + str(self.VCU_VDV261_Vin0)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast64(self.VCU_VDV261_Vin0.Value), 56)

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_VDV261_Vin0.Value = (unpacker.get(56))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '1' variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261_1:
    
    VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo1

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_vin1=InTechCCLTypes.IDSegment(0)):

        self.VCU_VDV261_Vin1 = vcu_vdv261_vin1

        self.PGN = PGNumber.PGNVCU_Vdv261_1
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)
                 + " " +
                "VCU_VDV261_Vin1=" + str(self.VCU_VDV261_Vin1)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast64(self.VCU_VDV261_Vin1.Value), 56)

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_VDV261_Vin1.Value = (unpacker.get(56))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '2' variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261_2:
    
    VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo2

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_vin2=InTechCCLTypes.VDC261FinalIDSegmentTruncated(0), vcu_vdv261_odo=InTechCCLTypes.DistanceOdometer(0)):

        self.VCU_VDV261_Vin2 = vcu_vdv261_vin2
        self.VCU_VDV261_Odo = vcu_vdv261_odo

        self.PGN = PGNumber.PGNVCU_Vdv261_2
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)
                 + " " +
                "VCU_VDV261_Vin2=" + str(self.VCU_VDV261_Vin2)
                 + " " +
                "VCU_VDV261_Odo=" + str(self.VCU_VDV261_Odo)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.VCU_VDV261_Vin2.Value), 24)
        

        packer.add(staticCast32(self.VCU_VDV261_Odo.Value), 32)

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_VDV261_Vin2.Value = (unpacker.get(24))
        
        self.VCU_VDV261_Odo.Value = (unpacker.get(32))
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '3' variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261_3:
    
    VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo3

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_prec_reqtime=InTechCCLTypes.TimeIntervalShort(0), vcu_vdv261_bat_reqtime=InTechCCLTypes.TimeIntervalShort(0), vcu_vdv261_chrg_stat=InTechCCLTypes.VDV261ChargeState(0)):

        self.VCU_VDV261_Prec_Reqtime = vcu_vdv261_prec_reqtime
        self.VCU_VDV261_Bat_Reqtime = vcu_vdv261_bat_reqtime
        self.VCU_VDV261_Chrg_Stat = vcu_vdv261_chrg_stat

        self.PGN = PGNumber.PGNVCU_Vdv261_3
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)
                 + " " +
                "VCU_VDV261_Prec_Reqtime=" + str(self.VCU_VDV261_Prec_Reqtime)
                 + " " +
                "VCU_VDV261_Bat_Reqtime=" + str(self.VCU_VDV261_Bat_Reqtime)
                 + " " +
                "VCU_VDV261_Chrg_Stat=" + str(self.VCU_VDV261_Chrg_Stat)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.VCU_VDV261_Prec_Reqtime.Value), 8)
        

        packer.add(staticCast32(self.VCU_VDV261_Bat_Reqtime.Value), 8)
        

        packer.add(staticCast32(self.VCU_VDV261_Chrg_Stat), 16)
        
        # 24 bit fill
        packer.add( 0, 24 )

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_VDV261_Prec_Reqtime.Value = (unpacker.get(8))
        
        self.VCU_VDV261_Bat_Reqtime.Value = (unpacker.get(8))
        
        VCU_VDV261_Chrg_StatRawValue = (unpacker.get(16))
        try:
            self.VCU_VDV261_Chrg_Stat = InTechCCLTypes.VDV261ChargeState(VCU_VDV261_Chrg_StatRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Chrg_Stat and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Chrg_Stat = VCU_VDV261_Chrg_StatRawValue
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '4' variant for the multiplexed PG 'VCU_Vdv261'.
                All variants share the same PGN: 65304.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
/////////////////////////////////////////////////////////////////////////// """
class VCU_Vdv261_4:
    
    VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo4

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_vdv261_prec_eamount=InTechCCLTypes.BatteryEnergyCoarse(0), vcu_vdv261_bat_eamount=InTechCCLTypes.BatteryEnergyCoarse(0)):

        self.VCU_VDV261_Prec_Eamount = vcu_vdv261_prec_eamount
        self.VCU_VDV261_Bat_Eamount = vcu_vdv261_bat_eamount

        self.PGN = PGNumber.PGNVCU_Vdv261_4
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_VDV261_Mux=" + str(self.VCU_VDV261_Mux)
                 + " " +
                "VCU_VDV261_Prec_Eamount=" + str(self.VCU_VDV261_Prec_Eamount)
                 + " " +
                "VCU_VDV261_Bat_Eamount=" + str(self.VCU_VDV261_Bat_Eamount)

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

        

        packer.add(staticCast32(self.VCU_VDV261_Mux), 4)
        
        # 4 bit fill
        packer.add( 0, 4 )
        

        packer.add(staticCast32(self.VCU_VDV261_Prec_Eamount.Value), 16)
        

        packer.add(staticCast32(self.VCU_VDV261_Bat_Eamount.Value), 16)
        
        # 24 bit fill
        packer.add( 0, 24 )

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

        
        VCU_VDV261_MuxRawValue = (unpacker.get(4))
        try:
            self.VCU_VDV261_Mux = InTechCCLTypes.VDV261VehicleConditioningParameterID(VCU_VDV261_MuxRawValue)
        except ValueError:
            # Must be a value not in this enum (perhaps this enum is just a baseline and this value belongs to an extension).
            # The caller should check the type of VCU_VDV261_Mux and reinterpret it to the correct enum if required.
            self.VCU_VDV261_Mux = VCU_VDV261_MuxRawValue
        
        # 4 bit fill
        unpacker.skip(4);
        
        self.VCU_VDV261_Prec_Eamount.Value = (unpacker.get(16))
        
        self.VCU_VDV261_Bat_Eamount.Value = (unpacker.get(16))
        
        # 24 bit fill
        unpacker.skip(24);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the base variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                When received, the actual variant must be determined using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux'.
                This PG should not be sent directly.: 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_limitsettings_iso20_mux=InTechCCLTypes.ISO1511820LimitSettingsParameterID(0)):

        self.VCU_LimitSettings_ISO20_Mux = vcu_limitsettings_iso20_mux

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        
        # 56 bit fill
        packer.add( 0, 56 )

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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        # 56 bit fill
        unpacker.skip(56);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '0' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20_0:
    
    VCU_LimitSettings_ISO20_Mux = 0x0

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evminimumdischargecurrentlim=InTechCCLTypes.CurrentHigh(0), vcu_evmaximumdischargepowerlimit=InTechCCLTypes.PowerHigh(0), vcu_evminimumdischargepowerlimit=InTechCCLTypes.PowerHigh(0)):

        self.VCU_EVMinimumDischargeCurrentLim = vcu_evminimumdischargecurrentlim
        self.VCU_EVMaximumDischargePowerLimit = vcu_evmaximumdischargepowerlimit
        self.VCU_EVMinimumDischargePowerLimit = vcu_evminimumdischargepowerlimit

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20_0
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)
                 + " " +
                "VCU_EVMinimumDischargeCurrentLim=" + str(self.VCU_EVMinimumDischargeCurrentLim)
                 + " " +
                "VCU_EVMaximumDischargePowerLimit=" + str(self.VCU_EVMaximumDischargePowerLimit)
                 + " " +
                "VCU_EVMinimumDischargePowerLimit=" + str(self.VCU_EVMinimumDischargePowerLimit)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        

        packer.add(staticCast32(self.VCU_EVMinimumDischargeCurrentLim.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumDischargePowerLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMinimumDischargePowerLimit.Value), 16)
        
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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.VCU_EVMinimumDischargeCurrentLim.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumDischargePowerLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMinimumDischargePowerLimit.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '1' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20_1:
    
    VCU_LimitSettings_ISO20_Mux = 0x1

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evmaximumpowerlimit_l2=InTechCCLTypes.PowerHigh(0), vcu_evmaximumpowerlimit_l3=InTechCCLTypes.PowerHigh(0), vcu_evmaximumv2xenergyrequestlim=InTechCCLTypes.BatteryEnergyBipolarShortish(0)):

        self.VCU_EVMaximumPowerLimit_L2 = vcu_evmaximumpowerlimit_l2
        self.VCU_EVMaximumPowerLimit_L3 = vcu_evmaximumpowerlimit_l3
        self.VCU_EVMaximumV2XEnergyRequestLim = vcu_evmaximumv2xenergyrequestlim

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20_1
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)
                 + " " +
                "VCU_EVMaximumPowerLimit_L2=" + str(self.VCU_EVMaximumPowerLimit_L2)
                 + " " +
                "VCU_EVMaximumPowerLimit_L3=" + str(self.VCU_EVMaximumPowerLimit_L3)
                 + " " +
                "VCU_EVMaximumV2XEnergyRequestLim=" + str(self.VCU_EVMaximumV2XEnergyRequestLim)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        

        packer.add(staticCast32(self.VCU_EVMaximumPowerLimit_L2.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumPowerLimit_L3.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumV2XEnergyRequestLim.Value), 15)
        
        # 1 bit fill
        packer.add( 0, 1 )
        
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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.VCU_EVMaximumPowerLimit_L2.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumPowerLimit_L3.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumV2XEnergyRequestLim.Value = (unpacker.get(15))
        
        # 1 bit fill
        unpacker.skip(1);
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '2' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20_2:
    
    VCU_LimitSettings_ISO20_Mux = 0x2

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evminimumvoltagelimit=InTechCCLTypes.VoltageReducedRange(0), vcu_evminimumenergyrequestlimit=InTechCCLTypes.BatteryEnergyBipolar(0), vcu_evminimumcurrentlimit=InTechCCLTypes.Current(0)):

        self.VCU_EVMinimumVoltageLimit = vcu_evminimumvoltagelimit
        self.VCU_EVMinimumEnergyRequestLimit = vcu_evminimumenergyrequestlimit
        self.VCU_EVMinimumCurrentLimit = vcu_evminimumcurrentlimit

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20_2
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)
                 + " " +
                "VCU_EVMinimumVoltageLimit=" + str(self.VCU_EVMinimumVoltageLimit)
                 + " " +
                "VCU_EVMinimumEnergyRequestLimit=" + str(self.VCU_EVMinimumEnergyRequestLimit)
                 + " " +
                "VCU_EVMinimumCurrentLimit=" + str(self.VCU_EVMinimumCurrentLimit)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        

        packer.add(staticCast32(self.VCU_EVMinimumVoltageLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMinimumEnergyRequestLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMinimumCurrentLimit.Value), 16)
        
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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.VCU_EVMinimumVoltageLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMinimumEnergyRequestLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMinimumCurrentLimit.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '3' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20_3:
    
    VCU_LimitSettings_ISO20_Mux = 0x3

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evminimumpowerlimit_l3=InTechCCLTypes.PowerHigh(0), vcu_evminimumpowerlimit_l2=InTechCCLTypes.PowerHigh(0), vcu_evminimumpowerlimit=InTechCCLTypes.PowerHigh(0)):

        self.VCU_EVMinimumPowerLimit_L3 = vcu_evminimumpowerlimit_l3
        self.VCU_EVMinimumPowerLimit_L2 = vcu_evminimumpowerlimit_l2
        self.VCU_EVMinimumPowerLimit = vcu_evminimumpowerlimit

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20_3
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)
                 + " " +
                "VCU_EVMinimumPowerLimit_L3=" + str(self.VCU_EVMinimumPowerLimit_L3)
                 + " " +
                "VCU_EVMinimumPowerLimit_L2=" + str(self.VCU_EVMinimumPowerLimit_L2)
                 + " " +
                "VCU_EVMinimumPowerLimit=" + str(self.VCU_EVMinimumPowerLimit)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        

        packer.add(staticCast32(self.VCU_EVMinimumPowerLimit_L3.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMinimumPowerLimit_L2.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMinimumPowerLimit.Value), 16)
        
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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.VCU_EVMinimumPowerLimit_L3.Value = (unpacker.get(16))
        
        self.VCU_EVMinimumPowerLimit_L2.Value = (unpacker.get(16))
        
        self.VCU_EVMinimumPowerLimit.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes

                This is the '4' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
                All variants share the same PGN: 65305.
                This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
/////////////////////////////////////////////////////////////////////////// """
class VCU_LimitSettings_ISO20_4:
    
    VCU_LimitSettings_ISO20_Mux = 0x4

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_evminimumv2xenergyrequestlim=InTechCCLTypes.BatteryEnergyBipolarShortish(0), vcu_evmaximumenergyrequestlimit=InTechCCLTypes.BatteryEnergyBipolar(0), vcu_evmaximumdischargecurrentlim=InTechCCLTypes.CurrentHigh(0)):

        self.VCU_EVMinimumV2XEnergyRequestLim = vcu_evminimumv2xenergyrequestlim
        self.VCU_EVMaximumEnergyRequestLimit = vcu_evmaximumenergyrequestlimit
        self.VCU_EVMaximumDischargeCurrentLim = vcu_evmaximumdischargecurrentlim

        self.PGN = PGNumber.PGNVCU_LimitSettings_ISO20_4
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_LimitSettings_ISO20_Mux=" + str(self.VCU_LimitSettings_ISO20_Mux)
                 + " " +
                "VCU_EVMinimumV2XEnergyRequestLim=" + str(self.VCU_EVMinimumV2XEnergyRequestLim)
                 + " " +
                "VCU_EVMaximumEnergyRequestLimit=" + str(self.VCU_EVMaximumEnergyRequestLimit)
                 + " " +
                "VCU_EVMaximumDischargeCurrentLim=" + str(self.VCU_EVMaximumDischargeCurrentLim)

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

        

        packer.add(staticCast32(self.VCU_LimitSettings_ISO20_Mux.Value), 3)
        
        # 5 bit fill
        packer.add( 0, 5 )
        

        packer.add(staticCast32(self.VCU_EVMinimumV2XEnergyRequestLim.Value), 15)
        
        # 1 bit fill
        packer.add( 0, 1 )
        

        packer.add(staticCast32(self.VCU_EVMaximumEnergyRequestLimit.Value), 16)
        

        packer.add(staticCast32(self.VCU_EVMaximumDischargeCurrentLim.Value), 16)
        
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

        
        self.VCU_LimitSettings_ISO20_Mux.Value = (unpacker.get(3))
        
        # 5 bit fill
        unpacker.skip(5);
        
        self.VCU_EVMinimumV2XEnergyRequestLim.Value = (unpacker.get(15))
        
        # 1 bit fill
        unpacker.skip(1);
        
        self.VCU_EVMaximumEnergyRequestLimit.Value = (unpacker.get(16))
        
        self.VCU_EVMaximumDischargeCurrentLim.Value = (unpacker.get(16))
        
        # 8 bit fill
        unpacker.skip(8);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by VCU Nodes: 0xff1a
/////////////////////////////////////////////////////////////////////////// """
class VCU_SecuritySettings:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, vcu_securityunixtime=InTechCCLTypes.UnixTime(0)):

        self.VCU_SecurityUnixTime = vcu_securityunixtime

        self.PGN = PGNumber.PGNVCU_SecuritySettings
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "VCU_SecurityUnixTime=" + str(self.VCU_SecurityUnixTime)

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

        

        packer.add(staticCast64(self.VCU_SecurityUnixTime.Value), 48)
        
        # 16 bit fill
        packer.add( 0, 16 )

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

        
        self.VCU_SecurityUnixTime.Value = (unpacker.get(48))
        
        # 16 bit fill
        unpacker.skip(16);
        return True


""" ///////////////////////////////////////////////////////////////////////////
Sent by CCL Nodes: 0xff1b
/////////////////////////////////////////////////////////////////////////// """
class CCL_ParameterChecksums:
    

    """ Create a new parameter group filled with the given values. """
    def __init__(self, ccl_parameterstructchecksum=InTechCCLTypes.Checksum32(0), ccl_parametervaluechecksum=InTechCCLTypes.Checksum32(0)):

        self.CCL_ParameterStructChecksum = ccl_parameterstructchecksum
        self.CCL_ParameterValueChecksum = ccl_parametervaluechecksum

        self.PGN = PGNumber.PGNCCL_ParameterChecksums
        self.Priority = 6
        self.IsFastPacket = False

    

    """ @return  A string containing the fields of this class in a format suitable for output. """
    def ToString(self):
        return (
                "CCL_ParameterStructChecksum=" + str(self.CCL_ParameterStructChecksum)
                 + " " +
                "CCL_ParameterValueChecksum=" + str(self.CCL_ParameterValueChecksum)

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

        

        packer.add(staticCast32(self.CCL_ParameterStructChecksum.Value), 32)
        

        packer.add(staticCast32(self.CCL_ParameterValueChecksum.Value), 32)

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

        
        self.CCL_ParameterStructChecksum.Value = (unpacker.get(32))
        
        self.CCL_ParameterValueChecksum.Value = (unpacker.get(32))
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






























