""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the xJUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.py Definitions/xJUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class xJUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the xJUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLBBHHbb Lhbb Lhbb LhBBHHLhbb Lhbb LhBBHHLhbb Lhbb LhBBBb HHHHHHBb HHBb HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'AxisRFitted', 'AxisRSPIFitted', 'AxisRRangeLow', 'AxisRRangeHigh',
                     'FILL', 'FILL', 'FieldRLow', 'AxisRLow',
                     'FILL', 'FILL', 'FieldRMid', 'AxisRMid',
                     'FILL', 'FILL', 'FieldRHigh', 'AxisRHigh',
                     'AxisXFitted', 'AxisXSPIFitted', 'AxisXRangeLow', 'AxisXRangeHigh',
                     'FieldXLow', 'AxisXLow', 'FILL', 'FILL',
                     'FieldXMid', 'AxisXMid', 'FILL', 'FILL',
                     'FieldXHigh', 'AxisXHigh', 'AxisYFitted', 'AxisYSPIFitted',
                     'AxisYRangeLow', 'AxisYRangeHigh', 'FieldYLow', 'AxisYLow',
                     'FILL', 'FILL', 'FieldYMid', 'AxisYMid',
                     'FILL', 'FILL', 'FieldYHigh', 'AxisYHigh',
                     'BTNVAFitted', 'BTNSKFitted', 'BTNTCFitted', 'FILL',
                     'BTNVANotPressedThreshold', 'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold', 'BTNSKPressedThreshold',
                     'BTNTCNotPressedThreshold', 'BTNTCPressedThreshold', 'DMSWFitted', 'FILL',
                     'DMSWEngagedThreshold', 'DMSWDisengagedThreshold', 'BEEPFitted', 'FILL',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'BUF5VCRHigh', 'BUF5VCRLow', 'InternalADCVREF', 'BTNVABalancedIlluminationMax',
                     'BTNVABalancedIlluminationMin', 'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin', 'BTNTCBalancedIlluminationMax',
                     'BTNTCBalancedIlluminationMin', 'WarningBalancedIlluminationMax', 'WarningBalancedIlluminationMin', 'Indication1BalancedIlluminationMax',
                     'Indication1BalancedIlluminationMin', 'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin', 'LOCK1BalancedIlluminationMax',
                     'LOCK1BalancedIlluminationMin', 'LOCK2BalancedIlluminationMax', 'LOCK2BalancedIlluminationMin', 'Indication2BalancedIlluminationMax',
                     'Indication2BalancedIlluminationMin', 'JETanchorBalancedIlluminationMax', 'JETanchorBalancedIlluminationMin', 'SKBalancedIlluminationMax',
                     'SKBalancedIlluminationMin', 'VABalancedIlluminationMax', 'VABalancedIlluminationMin',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLBBHHxx Lhxx Lhxx LhBBHHLhxx Lhxx LhBBHHLhxx Lhxx LhBBBx HHHHHHBx HHBx HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'AxisRFitted', 'AxisRSPIFitted', 'AxisRRangeLow', 'AxisRRangeHigh',
                     'FieldRLow', 'AxisRLow', 'FieldRMid', 'AxisRMid',
                     'FieldRHigh', 'AxisRHigh', 'AxisXFitted', 'AxisXSPIFitted',
                     'AxisXRangeLow', 'AxisXRangeHigh', 'FieldXLow', 'AxisXLow',
                     'FieldXMid', 'AxisXMid', 'FieldXHigh', 'AxisXHigh',
                     'AxisYFitted', 'AxisYSPIFitted', 'AxisYRangeLow', 'AxisYRangeHigh',
                     'FieldYLow', 'AxisYLow', 'FieldYMid', 'AxisYMid',
                     'FieldYHigh', 'AxisYHigh', 'BTNVAFitted', 'BTNSKFitted',
                     'BTNTCFitted', 'BTNVANotPressedThreshold', 'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold',
                     'BTNSKPressedThreshold', 'BTNTCNotPressedThreshold', 'BTNTCPressedThreshold', 'DMSWFitted',
                     'DMSWEngagedThreshold', 'DMSWDisengagedThreshold', 'BEEPFitted', 'MON48VRHigh',
                     'MON48VRLow', 'MON5VRHigh', 'MON5VRLow', 'BUF5VCRHigh',
                     'BUF5VCRLow', 'InternalADCVREF', 'BTNVABalancedIlluminationMax', 'BTNVABalancedIlluminationMin',
                     'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin', 'BTNTCBalancedIlluminationMax', 'BTNTCBalancedIlluminationMin',
                     'WarningBalancedIlluminationMax', 'WarningBalancedIlluminationMin', 'Indication1BalancedIlluminationMax', 'Indication1BalancedIlluminationMin',
                     'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin', 'LOCK1BalancedIlluminationMax', 'LOCK1BalancedIlluminationMin',
                     'LOCK2BalancedIlluminationMax', 'LOCK2BalancedIlluminationMin', 'Indication2BalancedIlluminationMax', 'Indication2BalancedIlluminationMin',
                     'JETanchorBalancedIlluminationMax', 'JETanchorBalancedIlluminationMin', 'SKBalancedIlluminationMax', 'SKBalancedIlluminationMin',
                     'VABalancedIlluminationMax', 'VABalancedIlluminationMin',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'AxisRFitted', 'AxisRSPIFitted', 'AxisRRangeLow', 'AxisRRangeHigh',
        'FieldRLow', 'AxisRLow', 'FieldRMid', 'AxisRMid',
        'FieldRHigh', 'AxisRHigh', 'AxisXFitted', 'AxisXSPIFitted',
        'AxisXRangeLow', 'AxisXRangeHigh', 'FieldXLow', 'AxisXLow',
        'FieldXMid', 'AxisXMid', 'FieldXHigh', 'AxisXHigh',
        'AxisYFitted', 'AxisYSPIFitted', 'AxisYRangeLow', 'AxisYRangeHigh',
        'FieldYLow', 'AxisYLow', 'FieldYMid', 'AxisYMid',
        'FieldYHigh', 'AxisYHigh', 'BTNVAFitted', 'BTNSKFitted',
        'BTNTCFitted', 'BTNVANotPressedThreshold', 'BTNVAPressedThreshold', 'BTNSKNotPressedThreshold',
        'BTNSKPressedThreshold', 'BTNTCNotPressedThreshold', 'BTNTCPressedThreshold', 'DMSWFitted',
        'DMSWEngagedThreshold', 'DMSWDisengagedThreshold', 'BEEPFitted', 'MON48VRHigh',
        'MON48VRLow', 'MON5VRHigh', 'MON5VRLow', 'BUF5VCRHigh',
        'BUF5VCRLow', 'InternalADCVREF', 'BTNVABalancedIlluminationMax', 'BTNVABalancedIlluminationMin',
        'BTNSKBalancedIlluminationMax', 'BTNSKBalancedIlluminationMin', 'BTNTCBalancedIlluminationMax', 'BTNTCBalancedIlluminationMin',
        'WarningBalancedIlluminationMax', 'WarningBalancedIlluminationMin', 'Indication1BalancedIlluminationMax', 'Indication1BalancedIlluminationMin',
        'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin', 'LOCK1BalancedIlluminationMax', 'LOCK1BalancedIlluminationMin',
        'LOCK2BalancedIlluminationMax', 'LOCK2BalancedIlluminationMin', 'Indication2BalancedIlluminationMax', 'Indication2BalancedIlluminationMin',
        'JETanchorBalancedIlluminationMax', 'JETanchorBalancedIlluminationMin', 'SKBalancedIlluminationMax', 'SKBalancedIlluminationMin',
        'VABalancedIlluminationMax', 'VABalancedIlluminationMin',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'AxisRFitted'                                     : 0,
        'AxisRSPIFitted'                                  : 0,
        'AxisRRangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'AxisRRangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'FieldRLow'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisRLow'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldRMid'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisRMid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldRHigh'                                      : HJTypes.FieldValue.Values.Error.value,
        'AxisRHigh'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'AxisXFitted'                                     : 0,
        'AxisXSPIFitted'                                  : 0,
        'AxisXRangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'AxisXRangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'FieldXLow'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisXLow'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldXMid'                                       : HJTypes.FieldValue.Values.Error.value,
        'AxisXMid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'FieldXHigh'                                      : HJTypes.FieldValue.Values.Error.value,
        'AxisXHigh'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'AxisYFitted'                                     : 0,
        'AxisYSPIFitted'                                  : 0,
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
        'BTNVANotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNVAPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'BTNSKNotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNSKPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'BTNTCNotPressedThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'BTNTCPressedThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'DMSWFitted'                                      : 0,
        'DMSWEngagedThreshold'                            : HJTypes.Voltage.Values.Error.value,
        'DMSWDisengagedThreshold'                         : HJTypes.Voltage.Values.Error.value,
        'BEEPFitted'                                      : 0,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'BUF5VCRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'BUF5VCRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'BTNVABalancedIlluminationMax'                    : 0xFFFF,
        'BTNVABalancedIlluminationMin'                    : 0,
        'BTNSKBalancedIlluminationMax'                    : 0xFFFF,
        'BTNSKBalancedIlluminationMin'                    : 0,
        'BTNTCBalancedIlluminationMax'                    : 0xFFFF,
        'BTNTCBalancedIlluminationMin'                    : 0,
        'WarningBalancedIlluminationMax'                  : 0xFFFF,
        'WarningBalancedIlluminationMin'                  : 0,
        'Indication1BalancedIlluminationMax'              : 0xFFFF,
        'Indication1BalancedIlluminationMin'              : 0,
        'CTRLBalancedIlluminationMax'                     : 0xFFFF,
        'CTRLBalancedIlluminationMin'                     : 0,
        'LOCK1BalancedIlluminationMax'                    : 0xFFFF,
        'LOCK1BalancedIlluminationMin'                    : 0,
        'LOCK2BalancedIlluminationMax'                    : 0xFFFF,
        'LOCK2BalancedIlluminationMin'                    : 0,
        'Indication2BalancedIlluminationMax'              : 0xFFFF,
        'Indication2BalancedIlluminationMin'              : 0,
        'JETanchorBalancedIlluminationMax'                : 0xFFFF,
        'JETanchorBalancedIlluminationMin'                : 0,
        'SKBalancedIlluminationMax'                       : 0xFFFF,
        'SKBalancedIlluminationMin'                       : 0,
        'VABalancedIlluminationMax'                       : 0xFFFF,
        'VABalancedIlluminationMin'                       : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

