""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the MBUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.py Definitions/MBUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class MBUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the MBUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHLhbb Lhbb Lhbb HHLhbb Lhbb Lhbb HHLhbb Lhbb Lhbb BBBb HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'AxisRRangeLow', 'AxisRRangeHigh', 'FieldRLow', 'AxisRLow',
                     'FILL', 'FILL', 'FieldRMid', 'AxisRMid',
                     'FILL', 'FILL', 'FieldRHigh', 'AxisRHigh',
                     'FILL', 'FILL', 'AxisXRangeLow', 'AxisXRangeHigh',
                     'FieldXLow', 'AxisXLow', 'FILL', 'FILL',
                     'FieldXMid', 'AxisXMid', 'FILL', 'FILL',
                     'FieldXHigh', 'AxisXHigh', 'FILL', 'FILL',
                     'AxisYRangeLow', 'AxisYRangeHigh', 'FieldYLow', 'AxisYLow',
                     'FILL', 'FILL', 'FieldYMid', 'AxisYMid',
                     'FILL', 'FILL', 'FieldYHigh', 'AxisYHigh',
                     'FILL', 'FILL', 'BTNVAFitted', 'BTNSKFitted',
                     'BTNTCFitted', 'FILL', 'InternalADCVREF', 'BTNVANotPressedThreshold',
                     'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold', 'BTNSKPressedThreshold', 'BTNTCNotPressedThreshold',
                     'BTNTCPressedThreshold', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
                     'MON5VRLow', 'MON5VMBRHigh', 'MON5VMBRLow', 'MON5VMHRHigh',
                     'MON5VMHRLow', 'MON5VMSRHigh', 'MON5VMSRLow', 'BTNVABalancedIlluminationMax',
                     'BTNVABalancedIlluminationMin', 'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin', 'BTNTCBalancedIlluminationMax',
                     'BTNTCBalancedIlluminationMin', 'HDLWarningBalancedIlluminationMax', 'HDLWarningBalancedIlluminationMin', 'HDLIndicationBalancedIlluminationMax',
                     'HDLIndicationBalancedIlluminationMin', 'HDLIndicationDIMBalancedIlluminationMax', 'HDLIndicationDIMBalancedIlluminationMin', 'CTRLBalancedIlluminationMax',
                     'CTRLBalancedIlluminationMin', 'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHLhxx Lhxx Lhxx HHLhxx Lhxx Lhxx HHLhxx Lhxx Lhxx BBBx HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'AxisRRangeLow', 'AxisRRangeHigh', 'FieldRLow', 'AxisRLow',
                     'FieldRMid', 'AxisRMid', 'FieldRHigh', 'AxisRHigh',
                     'AxisXRangeLow', 'AxisXRangeHigh', 'FieldXLow', 'AxisXLow',
                     'FieldXMid', 'AxisXMid', 'FieldXHigh', 'AxisXHigh',
                     'AxisYRangeLow', 'AxisYRangeHigh', 'FieldYLow', 'AxisYLow',
                     'FieldYMid', 'AxisYMid', 'FieldYHigh', 'AxisYHigh',
                     'BTNVAFitted', 'BTNSKFitted', 'BTNTCFitted', 'InternalADCVREF',
                     'BTNVANotPressedThreshold', 'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold', 'BTNSKPressedThreshold',
                     'BTNTCNotPressedThreshold', 'BTNTCPressedThreshold', 'MON48VRHigh', 'MON48VRLow',
                     'MON5VRHigh', 'MON5VRLow', 'MON5VMBRHigh', 'MON5VMBRLow',
                     'MON5VMHRHigh', 'MON5VMHRLow', 'MON5VMSRHigh', 'MON5VMSRLow',
                     'BTNVABalancedIlluminationMax', 'BTNVABalancedIlluminationMin', 'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin',
                     'BTNTCBalancedIlluminationMax', 'BTNTCBalancedIlluminationMin', 'HDLWarningBalancedIlluminationMax', 'HDLWarningBalancedIlluminationMin',
                     'HDLIndicationBalancedIlluminationMax', 'HDLIndicationBalancedIlluminationMin', 'HDLIndicationDIMBalancedIlluminationMax', 'HDLIndicationDIMBalancedIlluminationMin',
                     'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin', 'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'AxisRRangeLow', 'AxisRRangeHigh', 'FieldRLow', 'AxisRLow',
        'FieldRMid', 'AxisRMid', 'FieldRHigh', 'AxisRHigh',
        'AxisXRangeLow', 'AxisXRangeHigh', 'FieldXLow', 'AxisXLow',
        'FieldXMid', 'AxisXMid', 'FieldXHigh', 'AxisXHigh',
        'AxisYRangeLow', 'AxisYRangeHigh', 'FieldYLow', 'AxisYLow',
        'FieldYMid', 'AxisYMid', 'FieldYHigh', 'AxisYHigh',
        'BTNVAFitted', 'BTNSKFitted', 'BTNTCFitted', 'InternalADCVREF',
        'BTNVANotPressedThreshold', 'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold', 'BTNSKPressedThreshold',
        'BTNTCNotPressedThreshold', 'BTNTCPressedThreshold', 'MON48VRHigh', 'MON48VRLow',
        'MON5VRHigh', 'MON5VRLow', 'MON5VMBRHigh', 'MON5VMBRLow',
        'MON5VMHRHigh', 'MON5VMHRLow', 'MON5VMSRHigh', 'MON5VMSRLow',
        'BTNVABalancedIlluminationMax', 'BTNVABalancedIlluminationMin', 'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin',
        'BTNTCBalancedIlluminationMax', 'BTNTCBalancedIlluminationMin', 'HDLWarningBalancedIlluminationMax', 'HDLWarningBalancedIlluminationMin',
        'HDLIndicationBalancedIlluminationMax', 'HDLIndicationBalancedIlluminationMin', 'HDLIndicationDIMBalancedIlluminationMax', 'HDLIndicationDIMBalancedIlluminationMin',
        'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin', 'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'AxisRRangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'AxisRRangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'FieldRLow'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisRLow'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldRMid'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisRMid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldRHigh'                                      : HJTypes.FieldValue.Values.Error.value,
        'AxisRHigh'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'AxisXRangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'AxisXRangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'FieldXLow'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisXLow'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldXMid'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisXMid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldXHigh'                                      : HJTypes.FieldValue.Values.Error.value,
        'AxisXHigh'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'AxisYRangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'AxisYRangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'FieldYLow'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisYLow'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldYMid'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisYMid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldYHigh'                                      : HJTypes.FieldValue.Values.Error.value,
        'AxisYHigh'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'BTNVAFitted'                                     : 0,
        'BTNSKFitted'                                     : 0,
        'BTNTCFitted'                                     : 0,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'BTNVANotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNVAPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'BTNSKNotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNSKPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'BTNTCNotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNTCPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMBRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMBRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMHRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMHRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMSRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMSRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'BTNVABalancedIlluminationMax'                    : 0xFFFF,
        'BTNVABalancedIlluminationMin'                    : 0,
        'BTNSKBalancedIlluminationMax'                    : 0xFFFF,
        'BTNSKBalancedIlluminationMin'                    : 0,
        'BTNTCBalancedIlluminationMax'                    : 0xFFFF,
        'BTNTCBalancedIlluminationMin'                    : 0,
        'HDLWarningBalancedIlluminationMax'               : 0xFFFF,
        'HDLWarningBalancedIlluminationMin'               : 0,
        'HDLIndicationBalancedIlluminationMax'            : 0xFFFF,
        'HDLIndicationBalancedIlluminationMin'            : 0,
        'HDLIndicationDIMBalancedIlluminationMax'         : 0xFFFF,
        'HDLIndicationDIMBalancedIlluminationMin'         : 0,
        'CTRLBalancedIlluminationMax'                     : 0xFFFF,
        'CTRLBalancedIlluminationMin'                     : 0,
        'LOCKBalancedIlluminationMax'                     : 0xFFFF,
        'LOCKBalancedIlluminationMin'                     : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

